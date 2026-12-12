# TigerBuilder / Airoha Emulator

A three-layer emulator for TigerBuilder (Airoha AB1571AM / AB157x) earbuds, built
from the protocol and format evidence in AirReps Studio. It lives entirely in this
`emulator/` directory (plus `docs/firmware-analysis.md`) so upstream syncs of
`src/` stay conflict-free.

**Fork baseline:** `Xpl0itU/airreps-studio` @ `91a25b34ba93d39cb809973dd64386c14415047b` (v1.4.0).

## Architecture

```
emulator/
  fotaPackage.ts    Layer A — clean-room FOTA package parser + partition table
  virtualDevice.ts  Layer B — VirtualTbDevice: stateful RACE endpoint (ByteTransport)
  cpu.ts            Layer C (AB157x) — flash memory map, ARM vector-table decode, stub CM4 core
  ab157x.ts         Layer C (AB157x) — REAL-image loader: segments at mover dsts, SHA-verified, boot decode
  models.ts         Verified TB model map (docs/model-map.md, machine-readable)
  unpack.ts         Family-agnostic segment layout (AB157x + AB1562), parse-only
  decrypt.ts        AB157x AES-CBC decrypt hooks (env FOTA_KEY_HEX/FOTA_IV_HEX)
  ab1562.ts         Layer C (AB1562) — Xtensa image loader + MMIO stubs, stub core
  emulator.test.ts  Golden + device + loader tests (AB157x)
  ab157x.test.ts    Real-image loader golden tests (skip when the out-of-repo plaintext is absent)
  anc.test.ts       ANC mode end-to-end, byte-exact frames + device state + read-back
  ab1562.test.ts    Model map + AB1562 golden/loader + decrypt-hook tests
  ab1562.golden.ts  Golden values from scripts/unpack_tb.py on the real AB1562 corpus
  ui/               Browser UI for the virtual device (see "Emulator UI" below)
index.ts            Barrel export
scripts/unpack_tb.py  Standalone unpacker (AB1562 full unpack; AB157x when keys are set)
```

## Safety — the emulator is the safe test bench

**Standing rule: real hardware must never be bricked or fried by bad code.**
Everything in this directory runs against the *virtual* device only. The UI
imports no real transport (no Web Bluetooth / Web Serial, no device pickers)
and its FOTA runs exclusively against `VirtualTbDevice`'s simulated flash —
that is precisely why this emulator exists: protocol, ANC/PEQ and FOTA work is
proven here first, where a bug costs nothing. Flashing or otherwise modifying
real buds is **out of scope** for this project phase and requires the
maintainer's explicit per-step approval in a later phase.

### Layer A — FOTA package parser (`fotaPackage.ts`)
`parseFotaPackageEmu()` parses and SHA-256-verifies an AB157x FOTA `.bin` exactly
as Studio does (header SHA over `file[0x100:]`, TLVs 0x0011/0x0012/0x0013/0x0014/
0x0020/0x0021/0x00F0, payload descriptor at 0x106), and `partitionTable()` exposes
the 4 mover regions (bootloader, CM4, NVDM, ROFS) with unpacked offsets, flash
destinations and region SHA-256s. It is an independent reimplementation — the
golden tests byte-match it against Studio's original parser on all 6 bundled
firmware packages.

### Layer B — Virtual TB device (`virtualDevice.ts`)
`VirtualTbDevice` implements Studio's `ByteTransport` interface — **the same
interface `DemoTransport` implements in `src/lib/transport.ts`** — so it plugs in
anywhere the demo simulator does:

```ts
import { VirtualTbDevice } from "./emulator";
import { RaceClient } from "./src/lib/race";
import { YfyDevice } from "./src/lib/yfy";
import { flashTwsFota } from "./src/lib/fota";

const device = new VirtualTbDevice({ version: "V310.1.865.10" });
const race = new RaceClient(device);          // unmodified Studio client
const yfy = new YfyDevice(race);              // handshake, settings, serials…
const { commit } = await flashTwsFota(race, pkgBytes, 90, 90, { onProgress });
await commit();                               // device reboots into the new version
device.reconnect();                           // state (NVKEYs, flash, settings) persists
```

Implemented behaviour:
- RACE framing via Studio's own `RaceStreamParser` semantics (0x05 and 0x15 FOTA heads, fragmented streams).
- NVKEY read/write (agent + AWS-peer maps), relay `0x0D00`/`0x0D01` (peer = {type 5, id 6}; other destinations rejected like real 865.x buds).
- YFY `0x2100` channel: CHECK_DEVICE (with battery bytes), GET_SETTINGS (38-byte array, index = setting id), SET_SETTING, legacy whole-array set.
- Battery (`0x0C02`, `0x0CD6`), SDK version (`0x0301`), build info (`0x1E08`), HostAudio MMI enum + realtime PEQ acks (`0x0900/0x0901/0x0E03`).
- Storage: page read `0x0403`, page program `0x0402` with FlyCC CRC-8 verification and **NOR semantics** (program only clears bits), dual erase `0x0432`, erase-status bitmap `0x0433`, partition SHA-256 `0x0431` (computed over virtual flash; catalogued active CM4/ROFS partitions answer with their catalogued digests, updated on commit).
- FOTA session: query partition (staging `0x4A0000`, len `0x260000`), start / start-transaction / TWS variants, write-state tracking per bud, integrity check, TWS query state, and **commit**: the staged image is parsed, its version becomes NVKEY 0xFC06, its region SHAs become the active partitions, and the link drops (reboot) — persistent across `reconnect()`.
- Dual-bud model: separate flash, erased-sector sets and NVKEY stores for agent (role 0) and partner (role 1); the case is represented in the YFY battery bytes (R/L/Case).

### Layer C — CPU / firmware execution (`cpu.ts`, `ab157x.ts`) — loader real, execution stub
Evidence identifies the application core as ARM Cortex-M4 (Thumb-2): Studio calls
the partition "CM4", Airoha's product page says Cortex-M4F, and the community
builders patch Thumb-2 instructions in the unpacked image. This layer provides
an evidenced flash memory map, a `MemoryMap`, ARM vector-table decoding, and a
`StubCm4Core` whose `step()` **throws `UnimplementedExecution`** instead of
pretending to run code.

`loadAb157xImage()` (ab157x.ts) loads the **real decrypted plaintext** (produced
locally by `scripts/unpack_tb.py` with the maintainer's `fota-keys.env`) at the
mover destinations and verifies every segment against the package's TLV 0x0014
SHA-256 digests — golden tests pin this on the real S865/S705 images.

**Boot decode, as the real images actually are:** the CM4 segment does *not*
start with a vector table. It starts with the Reset_Handler code itself
(`LDR.W SP, [PC, #0xD0]`), and the initial SP is a literal-pool word at
CM4+0xD4 — **0x04030000** (top of the CM4 SRAM block) on both the S865 and
S705 stock images. `decodeCm4Boot()` reports the classic vector-table decode
honestly (not plausible — word 0 is an instruction) and extracts the real boot
parameters (entry = segment base 0x081CA000 XIP, SP from the literal pool).
There is no reset-handler pointer to decode: the boot ROM / mover jumps
straight to the segment base.

## Accuracy — stated plainly, per layer

| Layer | Accuracy | Basis |
|---|---|---|
| A. Package parsing | **Byte-exact** vs Studio's parser on all 6 real packages (golden tests) + independent Python cross-check | `emulator.test.ts` |
| B. Protocol / device behaviour | **Byte-exact framing** (Studio's own codec + tests); command semantics match Studio's client expectations and the FlyCC-derived constants in `src/` — proven by running Studio's unmodified `RaceClient`/`YfyDevice`/`flashTwsFota` end-to-end against it | `emulator.test.ts`, `protocol.test.ts` patterns |
| B. Timing / radio / AWS sync | **Not modelled** — replies are ~1 ms, no MCSync/AWS over-the-air behaviour, no audio/DSP, no battery drain | — |
| C. Image loading (AB157x) | **Real-data correct**: real plaintext loaded at mover destinations, every segment SHA-256 verified against the package; boot parameters (entry, SP literal) decoded from the actual reset code and golden-tested on S865 + S705 | `ab157x.test.ts` |
| C. CPU execution (AB157x) | **Not implemented — 0 % execution accuracy claimed.** No instruction execution, no peripherals, no DSP (HiFi) core at all. `StubCm4Core.step()` throws | Needs a Thumb-2 core, see roadmap |
| UI | Thin DOM layer over the same unmodified Studio clients + `VirtualTbDevice`; bundle verified to contain **no real-hardware transport code** | `emulator/ui/` |
| ANC audition panel | **A model, not a measurement and not firmware DSP output** — a configurable attenuation curve rendered through a 10-band EQ approximation. Deep ANC testing belongs to the separate ANC test lab (`dsp-emu/`), not this panel | `emulator/ui/ancModel.ts` + tests |
| A′. AB1562 package parsing | **Byte-exact** vs the Python unpacker's manifests on all 12 real AB1562 packages (golden tests, skipped when the out-of-repo corpus is absent) | `ab1562.test.ts`, `ab1562.golden.ts` |
| C′. AB1562 image loading | **Implemented + tested**: unpacked image loaded at its own mover destinations (0x14000/0x15000/0x19B000/0x1A6000), size verification, vector-table probes | `ab1562.ts`, `ab1562.test.ts` |
| C′. AB1562 execution | **Stub only — 0 % claimed.** The AB1562 app is **Xtensa (windowed ABI) + HiFi DSP, not Cortex-M** (byte-level proof in the analysis doc): no vector table exists, no entry point is identifiable from the package, no register/MMIO map is public. `StubXtensaCore.step()` throws | Blocked on entry-point + register-map evidence |
| Decrypt (AB157x) | **Done for real**: maintainer-supplied key/IV (local `fota-keys.env`, never committed) decrypt all 9 corpus packages; every segment SHA-256 verified | `decrypt.ts`, `scripts/unpack_tb.py` |

This is **not** a "100 % accurate emulator" yet, and no layer fakes it: what is
verified is the package format and the host-visible RACE/YFY/FOTA protocol —
which is everything Studio (and FlyCC) can observe from the buds.

## Why Layer C stops where it does
The AB157x FOTA payload is AES-CBC-encrypted + LZMA-compressed. The key/IV are **not in
this repo** (the community builders inject them via `FOTA_KEY_HEX`/`FOTA_IV_HEX`
environment variables — `scripts/build_ultra_launch.py`); the maintainer keeps
them in a local gitignored `fota-keys.env`. With those, plaintext exists today
and the loader above consumes it. What is still missing for *execution* is a
Thumb-2 core and a peripheral/register model — no public datasheet/register
map exists for AB157x (see `docs/firmware-analysis.md` §8/§10), so execution
stays an honest stub rather than a partial guess.

**AB1562 is different**: its packages are LZMA-only, so plaintext exists today
(`scripts/unpack_tb.py` unpacks all 12 corpus packages, segment SHAs verified).
Its loader is implemented — but the code is Xtensa, the package carries no
identifiable entry point, and no AB1562 register map is public, so execution
is still a stub there too (different blocker: architecture evidence, not crypto).

## AB157x plaintext (already unlocked locally)

The maintainer has supplied the key/IV (kept in the gitignored
`fota-keys.env` at the repo root — never committed). The env contract, for
reference: `FOTA_KEY_HEX` = AES key as hex (32/48/64 chars for
AES-128/192/256), `FOTA_IV_HEX` = exactly 32 hex chars (16 bytes). With them
sourced, `python3 scripts/unpack_tb.py <any AB157x package>` produces the
plaintext image that `loadAb157xImage()` (ab157x.ts) loads, and
`decryptFotaPayload()` in `emulator/decrypt.ts` covers the AES step in TS.
All 9 corpus packages decrypt with every segment SHA-256 verified.

## Emulator UI (`emulator/ui/`)

A plain, functional browser page that hosts `VirtualTbDevice` and drives it
with Studio's own unmodified clients (`RaceClient`, `YfyDevice`,
`PeqController`, `flashTwsFota`):

- **Connect / disconnect / reconnect** the virtual buds (reconnect is the
  post-FOTA-reboot path; device state persists across it).
- **Device info** exactly as Studio queries it: firmware/SDK/build, model,
  serials, battery (L/R/case + agent/partner), peer link.
- **ANC mode** — Off / ANC / Transparency / Adaptive buttons; watch the YFY
  settings byte (settings[9]) and the full 38-byte settings array change.
  The byte-exact protocol path is pinned by `emulator/anc.test.ts`: for each
  mode it asserts the exact SET_SETTING frame Studio computes
  (`055a080000210f0900000<code>00`, codes off=1/anc=2/transparency=3/
  adaptive=4), the exact device-side settings bytes, and the read-back —
  and that no NVKEY write is involved (on this firmware path ANC mode is a
  YFY setting, not an NVKEY).
- **10-band PEQ** — sliders per band; the packed Airoha coefficient bytes
  (Studio's `packAirohaCoefShorts`, 48 kHz) update live; apply realtime
  (0x0E03) or save a custom slot and read its NVKEY (0xF27C+slot−1) back.
- **Simulated FOTA** — pick a bundled package (or a local .bin), watch
  `flashTwsFota` stages progress, commit, watch the virtual buds reboot into
  the new version, reconnect and see it. Virtual flash only — see Safety.
- **RACE frame log** — every frame both directions, hex + decoded command
  names (incl. YFY subcommands), via `RaceClient.onLog`.
- **ANC audition** — a clearly-labelled **model** (see the accuracy table):
  give it a mixed clip or separate music + noise files, adjust the
  attenuation model, and play/download before/after renders. It does not run
  firmware DSP code; real ANC cancels ambient sound acoustically, so treat
  this as auditioning the model's shape only.

Build and open it:

```bash
# from the repo root — rebuild the bundle after changing emulator/ui/*.ts
npx esbuild emulator/ui/main.ts --bundle --format=iife --target=es2022 \
  --alias:node:crypto=./emulator/ui/nodeCryptoShim.ts \
  --outfile=emulator/ui/ui.bundle.js
# serve the repo root any way you like, then open /emulator/ui/
python3 -m http.server        # or: npx vite
```

(The `node:crypto` alias swaps in a small pure-TS SHA-256 —
`emulator/ui/nodeCryptoShim.ts`, NIST-vector-tested — for the one hash the
package parser needs in a browser. Typecheck the UI with
`npx tsc -p emulator/ui/tsconfig.json`.)

## Run

```bash
npm ci
npx vitest run emulator     # emulator suites only (AB1562/AB157x real-image suites skip if the out-of-repo corpus is absent)
npm test                    # everything (Studio + emulator)
```

## Roadmap to cycle-accuracy
1. ~~Obtain plaintext~~ — done: the maintainer supplied the key/IV; all 9 corpus packages are decrypted and SHA-verified, and `ab157x.ts` loads them.
2. Implement a Thumb-2 core behind the `CpuCore` interface (or embed Unicorn, as the community builders already use for patch verification) with the evidenced flash map; validate against the builders' known patch sites (e.g. popup gate function at 0x08263B0C must disassemble to the documented bytes). Boot starts at the CM4 segment base with SP = 0x04030000 (see Layer C).
3. Model the HiFi DSP only if a DSP image is identified in the unpacked regions.
4. Peripheral/MMIO model — needs a register map (SDK headers or RE from the plaintext image); none is public today.
5. Timing model (RACE response latencies, erase/program durations, AWS relay) from captures on real hardware; then double-connection/stability work can be reproduced in-emulator.

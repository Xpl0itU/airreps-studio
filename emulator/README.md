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
  cpu.ts            Layer C (AB157x) — flash memory map, ARM vector-table loader, stub CM4 core
  models.ts         Verified TB model map (docs/model-map.md, machine-readable)
  unpack.ts         Family-agnostic segment layout (AB157x + AB1562), parse-only
  decrypt.ts        KEY-READY AB157x AES-CBC decrypt hooks (env FOTA_KEY_HEX/FOTA_IV_HEX)
  ab1562.ts         Layer C (AB1562) — Xtensa image loader + MMIO stubs, stub core
  emulator.test.ts  Golden + device + loader tests (AB157x)
  ab1562.test.ts    Model map + AB1562 golden/loader + decrypt-hook tests
  ab1562.golden.ts  Golden values from scripts/unpack_tb.py on the real AB1562 corpus
index.ts            Barrel export
scripts/unpack_tb.py  Standalone unpacker (AB1562 full unpack; AB157x when keys are set)
```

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

### Layer C — CPU / firmware execution (`cpu.ts`) — scaffold only
Evidence identifies the application core as ARM Cortex-M4 (Thumb-2): Studio calls
the partition "CM4", Airoha's product page says Cortex-M4F, and the community
builders patch Thumb-2 instructions in the unpacked image. This layer provides
an evidenced flash memory map, a `MemoryMap` loader for an *unpacked* image, ARM
vector-table decoding (initial SP + reset handler plausibility), and a
`StubCm4Core` whose `reset()` performs the vector fetch and whose `step()`
**throws `UnimplementedExecution`** instead of pretending to run code.

## Accuracy — stated plainly, per layer

| Layer | Accuracy | Basis |
|---|---|---|
| A. Package parsing | **Byte-exact** vs Studio's parser on all 6 real packages (golden tests) + independent Python cross-check | `emulator.test.ts` |
| B. Protocol / device behaviour | **Byte-exact framing** (Studio's own codec + tests); command semantics match Studio's client expectations and the FlyCC-derived constants in `src/` — proven by running Studio's unmodified `RaceClient`/`YfyDevice`/`flashTwsFota` end-to-end against it | `emulator.test.ts`, `protocol.test.ts` patterns |
| B. Timing / radio / AWS sync | **Not modelled** — replies are ~1 ms, no MCSync/AWS over-the-air behaviour, no audio/DSP, no battery drain | — |
| C. CPU execution (AB157x) | **Scaffold only — 0 % execution accuracy claimed.** No instruction execution, no peripherals, no DSP (HiFi) core at all | Blocked, see below |
| A′. AB1562 package parsing | **Byte-exact** vs the Python unpacker's manifests on all 12 real AB1562 packages (golden tests, skipped when the out-of-repo corpus is absent) | `ab1562.test.ts`, `ab1562.golden.ts` |
| C′. AB1562 image loading | **Implemented + tested**: unpacked image loaded at its own mover destinations (0x14000/0x15000/0x19B000/0x1A6000), size verification, vector-table probes | `ab1562.ts`, `ab1562.test.ts` |
| C′. AB1562 execution | **Stub only — 0 % claimed.** The AB1562 app is **Xtensa (windowed ABI) + HiFi DSP, not Cortex-M** (byte-level proof in the analysis doc): no vector table exists, no entry point is identifiable from the package, no register/MMIO map is public. `StubXtensaCore.step()` throws | Blocked on entry-point + register-map evidence |
| Key-ready decrypt (AB157x) | AES-CBC layer **proven with random test keys** on synthetic ciphertext + NIST vectors; real-key decrypt is a config change (env vars), not new code | `decrypt.ts`, `scripts/unpack_tb.py --selftest` |

This is **not** a "100 % accurate emulator" yet, and no layer fakes it: what is
verified is the package format and the host-visible RACE/YFY/FOTA protocol —
which is everything Studio (and FlyCC) can observe from the buds.

## Why Layer C stops where it does
The AB157x FOTA payload is AES-CBC-encrypted + LZMA-compressed. The key/IV are **not in
this repo** (the community builders inject them via `FOTA_KEY_HEX`/`FOTA_IV_HEX`
environment variables — `scripts/build_ultra_launch.py`). Without them (or a
RACE `0x0403` flash dump from real hardware) there is no plaintext CM4 code to
execute, and no public datasheet/register map exists for the peripherals
(see `docs/firmware-analysis.md` §8/§10).

**AB1562 is different**: its packages are LZMA-only, so plaintext exists today
(`scripts/unpack_tb.py` unpacks all 12 corpus packages, segment SHAs verified).
Its loader is implemented — but the code is Xtensa, the package carries no
identifiable entry point, and no AB1562 register map is public, so execution
is still a stub there too (different blocker: architecture evidence, not crypto).

## What the maintainer needs to provide to unlock AB157x (exact format)

Two hex strings — the same ones the community builders keep in their local
environment (they are *not* in any repo, and should be shared the same way,
not committed):

- `FOTA_KEY_HEX` — the AES key in hex. Accepted lengths: **32 hex chars
  (AES-128), 48 (AES-192), or 64 (AES-256)**. The builders pass
  `bytes.fromhex(FOTA_KEY_HEX)` straight into `algorithms.AES(...)`, so
  whichever length the real key is will be self-evident from the value.
- `FOTA_IV_HEX` — the CBC IV in hex: **exactly 32 hex chars (16 bytes)**.

With those set in the environment, both paths unlock with no code changes:
`python3 scripts/unpack_tb.py <any AB157x package>` and
`decryptFotaPayload()` in `emulator/decrypt.ts`. Both were proven end-to-end
with random test keys (`unpack_tb.py --selftest`; `ab1562.test.ts`).

## Run

```bash
npm ci
npx vitest run emulator     # emulator suites only (36 tests; AB1562 golden suite skips if the out-of-repo corpus is absent)
npm test                    # everything (Studio + emulator)
```

## Roadmap to cycle-accuracy
1. Obtain plaintext: community packer key/IV, or a full 8 MB `0x0403` dump from a real V7 TB (dumper presets already exist) — unblocks disassembly and Layer C.
2. Implement a Thumb-2 core behind the `CpuCore` interface (or embed Unicorn, as the community builders already use for patch verification) with the evidenced flash map; validate against the builders' known patch sites (e.g. popup gate function at 0x08263B0C must disassemble to the documented bytes).
3. Model the HiFi DSP only if a DSP image is identified in the unpacked regions.
4. Peripheral/MMIO model — needs a register map (SDK headers or RE from the plaintext image); none is public today.
5. Timing model (RACE response latencies, erase/program durations, AWS relay) from captures on real hardware; then double-connection/stability work can be reproduced in-emulator.

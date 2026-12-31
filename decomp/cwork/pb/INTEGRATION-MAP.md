# INTEGRATION-MAP — Task PB tranche 1 (Phase A recon)

Recon only. No source changed. Sources win over dossier text.
Branch `pb-tranche1`, worktree `~/workspace/airreps/pb-wt`.
Dossier copies read: `~/workspace/airreps/pb-scratch/pa/` (RESULTS-PA
PA-1/2/10/13/15, SPEC-anc §2.1 + §3 T1/T3, SPEC-connection-pairing
§1c, SPEC-power §2 + §4 items 2/6).

## 0. NVKEY discrepancy — RESOLVED (read first)

Both dossier numbers are real PEQ bases, for different chip families.
For the PB target (S865 = AB1571AM, AB157x family) **RESULTS-PA is
right and SPEC-anc T1 is wrong**:

- AB157x (target): preset coef base `0xE410`; custom slots 1..4 =
  `0xE410 + 28` = **`0xE42C..0xE42F`**. Source: `src/lib/peq.ts:333-343`
  (`PEQ_NVKEY_AB157X`, citing `AirohaPeqMgr.setChipType` +
  `MgrPeqData`); default export `CUSTOM_PEQ_COEF_NVKEY_BASE =
  CUSTOM_PEQ_COEF_NVKEY_BASE_AB157X` at `src/lib/peq.ts:358-363`.
  `detectPeqChipFamily` (`peq.ts:365-376`) maps AB157x/AB158x/AB1568
  strings to this family, AB1562/AB155x to the other.
- AB1562/legacy: preset base `0xF260`, custom slots `0xF27C..0xF27F`
  (`peq.ts:346-356`, `PEQ_NVKEY_AB1562`). SPEC-anc T1's
  "0xF27C+slot, 10 slots × 10 int16/band" is this legacy family,
  and its "10 slots" is also wrong for both families: each family
  has **4 custom slots** (the "10" is bands per record, not slots).
- Firmware-side corroboration (AB157x): `dsp-emu/docs/
  dsp-control-parameters.md:123` (custom slots `0xE42C..0xE42F`,
  base `0xE410`); §3.1 (stock records `0xE410` size 424, `0xE42B`,
  `0xE449` parse under the host layout); §3.8/§9.2: `0xE42C..0xE42F`
  appear in **no** NVDM registry entry and **no** stock NVDM record
  — they are runtime-created items, known to CM4 only via the
  packed u16 factory-reset item list at raw `0x15F10C`. No `0xE42C`
  literal exists in the image; apply-path resolution goes through
  `0xE401`/`0xE402` (see §3 below). Consequence: PA-1 records beside
  the PEQ slots are likewise runtime-created NVKEY items; no
  registry/flash-default entry is required or possible from source.
- **Stale source flagged:** `decomp/src/include/nvkey.h:28-31`
  defines `NVKEY_PEQ_SLOT_BASE 0xF27C`, `NVKEY_PEQ_SLOT_COUNT 10`
  for "the TB firmware (S865/S705)" — that is the AB1562 family
  pasted into the firmware header. Phase B must not build on it;
  correcting it is a shared-file edit (see §8, serial order).

Free / adjacent NVKEY space (evidence-graded):

- `0xE437..0xE43F` (9 ids): stock AB157x PEQ coef records occupy
  `0xE410..0xE436` (`src/lib/peq.ts:6,276`); `0xE440` is taken
  (A2DP latency, `src/lib/dspControls.ts:28`); `0xE449` is a stock
  PEQ record (dsp-control-parameters §3.1). No source in `src/`,
  `decomp/src/`, `docs/`, `dsp-emu/docs/` assigns `0xE437..0xE43F`
  (searched 2026-12-31). Grade: **absence evidence only** — the
  NVDM registry table (102 entries, raw `0x15EA38`, §3.8) was not
  re-dumped in this recon. Candidate home for PA-1 delta records
  if "beside the PEQ slots" is literal; Phase B must confirm
  against the registry dump before writing any id.
- `0xFC23..0xFC2F`: the programme's own custom-record block.
  `0xFC20` MagicPairing (`decomp/src/include/nvkey.h:50`),
  `0xFC21` MP diagnostics, analysis-only, never release
  (`decomp/src/magicpairing/magicpairing.c:21,125`),
  `0xFC22` FastPair record — **still defined** in
  `decomp/src/include/fastpair.h:33` (`FP_NVKEY_RECORD 0xFC22u`)
  despite the FastPair cancellation; treat as reserved, do not
  reuse. `docs/fast-pair-plan.md:421-430` records the check:
  zero code hits for `0xFC22..0xFC2F` as keys, no NVDM item
  attested in that range except `FC20` itself. Grade: evidenced
  free in sources, same registry-dump caveat.
- Recommendation for Phase B: PA-1/PA-13 records in the FC block
  (programme precedent, no collision risk with Airoha's E4xx
  allocation), PA-15 wake-cause record likewise; keep the E437
  gap as the fallback if the coordinator wants literal adjacency.

## 1. Rust custom-module conventions

- **MagicPairing-Rust (the precedent module):**
  `decomp/src/rust/magicpairing.rs` (1,853 lines, `#![no_std]`,
  release form only) + submodule `decomp/src/rust/magicpairing/
  siv_crypto.rs` (447 lines) pulled in by `#[path]` (magicpairing.rs
  :36-39), plus `#[path = "shared/mod.rs"] mod shared;` (:33-36).
  C baseline it must match behaviourally: `decomp/src/magicpairing/
  magicpairing.c` + `siv_crypto.c` + `trampoline.S` (trampolines
  NOT ported — register-level hook shims, stay as-is).
- **Module shape:** one file = one crate (`--crate-type lib`,
  single `rustc` invocation, no Cargo). Per-target stock addresses
  in `#[cfg(TARGET_705)] / #[cfg(TARGET_605)] / #[cfg]` (865 =
  no flag) `mod targets` blocks (magicpairing.rs:54-135, mirroring
  `decomp/src/magicpairing/airoha_targets.h`). Firmware access only
  through `fw_*` wrappers (:307-470): each is one scoped transmute
  of a Thumb-bit-set stock address to its fn type, called
  immediately; control flow in safe code. Public surface =
  `#[no_mangle] pub extern "C" fn` entry points (e.g.
  `mp_aacp_handle_ext`, :1196). State = one packed struct +
  100-byte NVKEY record struct (`NvRecord`, :218).
- **build_segment.py integration:** `decomp/tools/build_segment.py`:
  - `build_mp_module_rust(model, tcfg, module_len, mpwork)` at
    :221-… — selected by env **`MP_RUST=1`** (:329 in
    `build_mp_module`); default (unset) = C path, byte-identical.
  - Recorded recipe (:244-258): `rustc --edition 2021
    --crate-type lib --emit obj --target thumbv7em-none-eabi
    -C opt-level=z -C target-cpu=cortex-m4 -C codegen-units=1
    -C panic=abort -C overflow-checks=off -C debuginfo=0
    -C llvm-args=-enable-machine-outliner=never --cfg
    <tcfg define>`; `.ARM.exidx/.ARM.extab` stripped after.
    Tool overrides: `MP_RUSTC`, `MP_GCC` env.
  - Links standalone at its slot with a wildcard script (not
    `targets.json` link_order); placement data =
    `decomp/src/magicpairing/targets.json` (consumed :1417, :1890).
    Oracle: `decomp/tools/verify_magicpairing_oracle.py` is the
    reference the build is diffed against, never a build input
    (:319-328).
  - PB implication: a second custom module follows this exact
    shape — new `build_*_module_rust` fn + its own env switch,
    default off. build_segment.py is a shared file (§8).
- **93-step feature harness:** `scripts/magicpairing/
  unicorn_harness.py` (Unicorn Cortex-M4; stubs AES/RNG/NVKEY/
  malloc/L2CAP/AWS/BLE with recording Python mocks; crypto vectors
  vs independent RFC 5297/4493 Python reference). Driven by
  `scripts/build_custom_firmware.py:410-447` `run_harness(model,
  seg_dir)`:
  `unicorn_harness.py --model <865|705|605> --module
  <seg_dir>/module.bin --elf <seg_dir>/mp-module/module.elf
  --expect-deletekeys fixed --expect-f5 fixed --anydevice
  --case-sounds --swipe-volume-memory`; pass = rc 0 +
  `RESULT: all checks passed`; count = `[PASS]` lines (= 93).
  NT precedent: same battery on C and Rust builds, outputs
  byte-identical, 93/93 × 3 models (`decomp/cwork/RESULTS-NT.md`
  §4(ii)).
- **Idiom standard + IX table:** standard =
  `docs/rust-idiom-standard.md` (v2, adopted 2026-12-28, Task IX;
  applies to all of `decomp/src/rust/` and every new module);
  compatibility table = `decomp/cwork/ix-idiom-table.json`
  (7 REFUSED / 14 COMPATIBLE / 2 COMPATIBLE-WITH-CARE; method +
  evidence in `decomp/cwork/RESULTS-IX.md`; runner
  `decomp/cwork/ix/ix_run.py`). Chain-REFUSED (stay refused):
  `copy_from_slice`, `fill`/`ptr::write_bytes`, `sort_unstable`,
  dynamic slice indexing, zero-init array literals (`[0u8; N]`
  when read), `unwrap`, `get_unchecked`. A construct with no
  table row does not enter new code until it has one.
- Per-record ports (different population, for reference):
  `decomp/src/rust/<name>__<addr>.rs`, one `extern "C"` entry per
  record, shared helpers via `decomp/src/rust/shared/mod.rs` +
  `shared/handover_cluster.rs` (`#[path]` import, `#[inline
  (always)]` only — the chain refuses extra defined symbols).

## 2. PEQ / NVKEY

- **Actual PEQ ids (target family):** see §0. Firmware-side
  attributed-key header: `decomp/src/include/nvkey.h` (only place
  NVKEY ids are `#define`d firmware-side; contains the stale PEQ
  defines flagged in §0). NVDM primitives: `decomp/src/include/
  nvdm.h`, `decomp/src/nvdm/nvdm_cksum.c` (checksum only — no
  registry in source; the stock registry is a flash table, raw
  `0x15EA38`, 102 × `{default ptr, key u32, size u32}`,
  dsp-control-parameters §3.8). RACE NVKEY commands:
  `decomp/src/include/race.h`.
- **Tooling/Studio-side definitions:** `src/lib/peq.ts` (maps,
  above); `src/lib/dspControls.ts` — `NVKEY_ANC_STATUS 0xE1E0`
  (:31), `NVKEY_A2DP_LATENCY 0xE440` (:28), plus the existing
  write-side clamp precedent PA-1 mirrors: `clampAncGainDb` /
  `clampPassthruGainDb` (:406-421, bounds −6..+3 / −6..+6 dB,
  0.01 dB rounding) and `encodeAncStatusNvkey` (:438-…) /
  `parseAncRuntimeGain` (:423-…) for the 12-byte `0xE1E0` record
  (gains = s16 LE 0.01 dB at bytes 4..7). `src/lib/settingsBackup
  .ts:58,385-427` enumerates the PEQ slots for backup/restore.
- **Studio NVKEY lab (existing):** page `src/tabs/LabTab.tsx`
  (panels are sibling components in a grid; new panel = import +
  one grid cell). Generic inspector: `src/device/lab/
  NvkeyInspector.tsx` (Card `RACE 0x0A00 / 0x0A01`) + logic
  `src/device/lab/nvkey.ts` (`QUICK_KEYS` list :8-18,
  `identityWriteGate`, outcome copy). Write path: inspector →
  `useSession().act("nvWrite", s => asYfy(s).yfy.writeCustomNvkey
  (key, bytes, relay))` (NvkeyInspector.tsx:110) →
  `YfySession.writeCustomNvkey` (`src/lib/yfy.ts:1595-1634`) →
  `RaceClient.writeNvkey` (`src/lib/race.ts:780`) on the agent,
  then partner relay via `race.relayFrame(buildWriteNvkeyFrame
  …)` + partner read-back verification. Read: `readCustomNvkey`
  (`yfy.ts:1585`) → `race.readNvkey` (`race.ts:766`).
- **Named editor view precedent:** `src/controls/
  tigerBuilderExpert.tsx` — one exported component per named
  feature (`FineLevel` :100, `SoundDelay` :153, `ChimeVolume`
  :198, `FitTest` :255, `OutsideNoise` :323), each built on
  `src/lib/dspControls.ts` parse/encode/clamp functions, mounted
  as control cards in `src/controls/yfy.tsx` (`FineLevel` at
  :889, `OutsideNoise` at :916, import :51). PA-1's editor
  follows this: new lib module (parse/encode/clamp for the delta
  records) + one new component + one mount line in yfy.tsx
  (shared file, §8) — or, if the coordinator prefers the lab,
  one new panel component under `src/device/lab/` + one cell in
  LabTab.tsx. i18n strings go through `src/i18n` MessageKeys
  (pattern in every lab/control component).

## 3. ANC apply path (CCNI 0x0D33)

Full chain proven in `dsp-emu/docs/dsp-control-parameters.md`
§9.1/§9.3 (all S865 flash addresses):

| Stage | Fn | Converted source |
|---|---|---|
| RACE parse | `0x08252064` accepts RACE `0x0E06`, subcmds `0x0A/0x0B/0x0F` → `0x0824D820`; `0x0F`: `gain = ldrsh [pkt+0xC]`, selector `[pkt+0xE]` | census only (538 B); no tree file |
| Apply | `0x0824D420(ctx, gain)` — busy-byte gate (`0x1423AF58+0xA`), stores gain at `state+8`, posts event `0x6B` via `0x0825576C` or calls event fn directly | **`decomp/src/app/0824/app_fn_0824d420.c`** (C-semantic, Task GE) |
| Event | `0x082FD8AE(gain, ctx)` — `0x7FFF` = no-op sentinel; builds audio-common event (id 8, subtype 3, gain s16 at +0x1C) via `0x082FBECC`, dispatch ptr `0x14208D18` | **`decomp/src/app/082f/app_fn_082fd8ae.c`** (C-semantic, Task FZ) |
| Handler | `audio_common_ANC_handler 0x082FDC7C` — calls the DSP-push fn 7× | **`decomp/src/bt/lc/lc_fn_082fdc7c.c`** (C-semantic, Task FA2; also the `.S` form `lc_082f.S`) |
| DSP push | `anc_control 0x082F981C` — collects six s16 gains via getter `0x082F83E0` (indices {0,1,2,3,6,7}), sends msgid `0x0D33`, param `0x063F`, word1 → 12-byte block, site `0x082F9BC4`, `wait_flag=1` | **NOT converted.** No tree file, not in census, not in `modules.json`; only `ext_082f981c` calls from `decomp/src/bt/lc/lc_082f.S` (7 sites: lines 9470, 9510, 9530, 9596, 9761, 9802, 9920) |
| Send funnel | wrapper `0x081D9428(id, param, word1, wait_flag)` → funnel `0x081D92F8` (`word0 = id<<16 \| param`, `ccni_send` veneer `0x08309870`, channel 0); staging helper `0x081D96B0` → shared window `0x04258500` | census only |

Sibling `0x0D33` uses: param `0xB000` + 0x1E0-byte ANC config
block from NVKEY `0xE1E8`, fn `0x082FBF0C` site `0x082FBF86`
(census, 154 B, unconverted); per-item upload loop `0x082F8B70`
(param `0x1000|bits`, five 0xBC-byte items, unconverted);
`0x0D31` from `0x082FBBB0`. The `anc_control` island
`0x082F97B0–0x082FC8C0` is listed in `decomp/MODULES.md` §4 as a
census module with **no tree function inside it** (the fn_082f9*
files beside it in `src/app/082f/` are S705-image records, not
this island).

**Where the PA-1 clamp sits (CM4-side, no DSP code touched):**
the delta values enter at the two converted chokepoints —
`app_fn_0824d420` (single gain value, before the `state+8` store)
and `app_fn_082fd8ae` (event construction). The Rust
parse/validate/clamp module is called from there (thin C-facing
surface per STATE-PB). Clamping at `0x082F981C` itself is **not**
available to Phase B without a stock-conversion tranche first —
flagged as a named gap, not silently assumed. Persisted-side
clamp already exists Studio-side for `0xE1E0` (§2); PA-1 adds
the same at its own record write. Note the six-s16 block is in
DSP fixed-point, not 0.01 dB — the 0.01 dB → fixed-point
conversion lives in anc_control context maintenance, not the
send path (§9.3 grades) — Phase B's clamp works in 0.01 dB at
the RACE/apply boundary, before that conversion.

## 4. Teardown sites (PA-2)

Log mechanism (the only one in converted connection code):
**kernel syslog** — logger fn `0x081FC310`, called in converted
C as `ext_081fc310(tag_ptr, msg_id, level, args…)` (variadic;
e.g. `decomp/src/app/0829/aws_mce_context_reset__0829548c.c:21,28`:
tag `0x0832E2E4`, id `0x06030F27`, level 0, tail call). Family
variants in-tree: `ext_08309e10` / `ext_08309260` (log-print
veneers, `rhos_retry_check` header), `ext_081fc2e4` (HCI RHO
rollback log), and the assert/log fn `0x081FC7FC`
(`ext_081fc7fc(a0..a3)`, used on delivery-failure paths).
MODULES.md: the plumbing is `kernel syslog
(syslog_version_2_variant.c)`, anchors `0x08266A58–0x08346294`.
PA-2's "existing RACE/UART log" = this syslog output; no second
log channel exists in the converted code. 107 converted files
call `ext_081fc310`.

Sites where a teardown / role outcome is delivered or logged
(converted C, all in `decomp/src/app/` unless noted):

| Site | File | What happens there |
|---|---|---|
| RHOS event handler (NR fix sites) | `081f/rhos_event_handler__081fab14.c` (0x081FAB14) + refresh fn 0x081FA540 | Role-adoption finalisation — the convicted NR decision point; JV4 NR fix realised in `src/…/cluster_081f8000.S` byte form, C semantic record in this file (commits 3a22d4470, b1756eea0). Primary PA-2 hook site. |
| RHOS schedule | `081f/rhos_schedule__081fa608.c` | Logs via syslog (tag `0x08338D4C`, id `0x0602715F`, level 2) when both ctx fields +0x1C/+0x20 are zero (header :10-11) |
| RHOS retry check | `081f/rhos_retry_check__081fa390.c` | Two log arms (header :15-18): `ext_08309e10(0x08338D4C, 0x06026F0B, 2, ctx->byte6, …)`, `ext_08309260(0x08338D4C, 0x06026F55, 0)` |
| AWS partner-state update | `0829/aws_mce_partner_state_update__082954dc.c` | Writes `link_up_code` (AwsMceState +8, global `0x1424193C`): arg on lookup success else 0; values 0x34/0x38/0x40 (handover_cluster.rs recovery table); syslog call :112 |
| AWS partner-state query | `0829/aws_mce_partner_state_query__08295d64.c` + Rust port `decomp/src/rust/aws_mce_partner_state_query__08295d64.rs` | Gate on link_up_code == 0x40; role scan trigger |
| AWS role scan | `0829/aws_mce_role_scan__082966b8.c` + Rust port | Exit path stores `0x081FC7D8()` result at `0x14241950`; syslog :129 |
| AWS link proc | `0829/aws_mce_link_proc__08295a78.c` | Failure log (tag `0x0832E2E4`, id `0x0603138B`, level 2, state byte as arg) + sentinel `0x03FFFFF1` return; 0x87-byte delivery path asserts via `ext_081fc7fc` when state lacks bit 0x20 (:79) |
| AWS conn proc | `0829/aws_mce_conn_proc__08296038.c` | syslog :84, :160; assert/log :165 |
| AWS channel event | `0829/aws_mce_channel_event__0829552c.c` | syslog :134, :164, :188 |
| AWS context reset | `0829/aws_mce_context_reset__0829548c.c` | Whole body = one syslog line (above) — the teardown-reset log point |
| HCI RHO rollback | `0826/bt_hci_rho_rollback_rx_queue__0826df18.c` + Rust `decomp/src/rust/bt_hci_rho_rollback_rx_queue.rs` | Queue drain at teardown; refusal logged via `0x081FC2E4` (tag `0x0830F7B1`, header :14) |
| HCI RHO release | `decomp/src/rust/bt_hci_rho_release_rx_queue.rs` (C twin in cluster) | Queue release at teardown (handover_cluster.rs:53) |
| L2CAP RHO context | `0827/bt_l2cap_rho_update_context_internal__0827cbd8.c` + Rust port; `0827/bt_l2cap_rho_update_context__0827ce58.c` | Context republish on role change; assert/log :79, :119 |

Shared state model for all of the above: `decomp/src/rust/
shared/handover_cluster.rs` (AwsMceState at `0x1424193C`, RHOS
ctx at `0x142318B0` field map).

**Least-invasive hook shape:** one thin C call per site,
immediately beside the existing syslog/assert call, of the form
`pb_log_teardown(reason_code, role, site_id)` → Rust formatter →
same `ext_081fc310(tag, id, level, …)` the site already uses.
No return value consumed, no branch added, no state written:
log-only by construction. New tag/id pair needed (one new
syslog id in the site's existing tag family — Phase B picks per
site family: AWS `0x0832E2E4`, RHOS `0x08338D4C`).

## 5. Sleep / wake (PA-15)

Honest headline: **converted code has almost no PM surface.**
`grep -i sleep` over all of `decomp/src` (C, Rust, .S, headers)
returns zero hits; census `names.json` likewise. No sleep/wake
registration list, no PM hook struct, no retained-register
abstraction exists in converted code — SPEC-power §4 items 2/6
are design inputs ("ideas only"), not TB findings.

What does exist:

- **The WFI site:** fn `0x08344E98` — gates twice on
  `ext_08366a38(0x17)` / `(0x1A)`; nonzero first answer routes to
  the arm at `0x08344EA8` executing `wfi` (core waits for
  interrupt), with `ext_08343148` pre/post calls and accumulator
  updates after wake. Converted: `decomp/src/app/0834/
  app_fn_08344e98.c` (C-semantic, Task FI2; header :14-40 —
  the record is one of the six FP-arithmetic records; the wfi
  arm is its environment/idle case, modelled in the runner by
  `verify_dz.ENV_MODEL`). Assembly form: `decomp/src/bt/lc/
  lc_0834.S` (`fn_08344e98`, wfi at line ~703). This is the
  only converted sleep-entry/wake-exit point; the FreeRTOS idle
  / tickless path around it is unconverted residue.
- **Registration points for PA-15:** none to hook today. The
  shim therefore lands as (a) a call beside the wfi arm in
  `app_fn_08344e98.c` (sleep-entry + wake-exit log pair), and
  (b) the SLEEP-transition registration log as a new Rust-side
  registry the PA-2/PA-15 module owns — Phase B must state
  plainly that (b) is new mechanism, not a hook into an existing
  TB registration list, because none is evidenced.
- **Wake-cause persistence options:** (1) NVKEY record —
  evidenced route (MagicPairing `0xFC20` precedent; free FC
  block §0); readable back from Studio with zero new plumbing
  via the generic NVKEY lab (§2). (2) Retained RAM/register —
  **no evidence** in converted code; do not propose as primary.
- **RACE readback path:** `RaceClient.readNvkey`
  (`src/lib/race.ts:766`, RACE NVKEY read) + NvkeyInspector —
  any NVKEY wake-cause record is Studio-readable the day it is
  written. No dedicated wake-cause RACE command exists.

## 6. AACP caps (PA-10)

Data vs code, explicitly:

| Piece | Kind | Where |
|---|---|---|
| Opcode-`0x0002` caps blob | **DATA** — rodata in the stock image: a recorded session fragment (sequence of complete AACP packets) at flash **`0x0830AE32`** (S865), header `04 00 04 00 \| 02 00 \| 27 01` + ~35 (id, value) pairs. Dissection: `~/workspace/airreps/librepods-aacp-reference.md` §9 (outside the repo; the reference itself is not in pb-wt). **No converted source names or contains it** — not code, not NVKEY, not ROFS (searched `decomp/src`, `decomp/*.md`: zero hits for `0830AE32`). | stock image only |
| Blob replay | CODE (stock, unconverted) | AACP session-setup path in the Newton/AACP subsystem; the only converted-adjacent surface is MagicPairing's hook on the stock parser's **unknown-opcode** path (below). The replay site itself has no tree file. |
| Host feature flags `0x004D` | CODE path (host→bud packet), DATA payload (`D7 00 00 00 …`, reference §2/§5) | Stock AACP handler; not converted, not hooked by MagicPairing today. Whether TB requires 0x004D before enabling adaptive mode is **unknown** (reference §9, gaps). |
| Identity `0x001D` | DATA packet (bud→host, unsolicited on connect) | Stock handler; model-number → capability mapping happens host-side (reference §5 layer 1). |
| MagicPairing serviced set | **CODE** | `decomp/src/rust/magicpairing.rs`, dispatch `mp_aacp_handle_ext` (:1196-…): opcodes 0x30 RequestKeys / 0x31 SendKeys / 0x32 DeleteKeys consumed (return 1); opcode 0x09 control writes: **only identifiers 0x31 (case-tone enable) and 0x40 (case-tone volume) serviced** (:1231-1252); every other identifier — incl. **0x1F (buds' own chime volume) — returns 0** = stock handling continues (:1231-1233; C twin comment `decomp/src/magicpairing/magicpairing.c:614-618`). Legacy bearer `12 3A…` also consumed (:1199-1222). State push: `mp_send_case_tone_config` (:1054) / `mp_send_case_tone_volume` advertise exactly the serviced pair. |
| PA-10 flags | **DATA** (.CUSTOM options) | No build-time option mechanism exists yet for module behaviour: `build_custom_firmware.py` / `build_segment.py` switches are env vars (`MP_RUST`, `MP_GCC`, `MP_RUSTC`); Studio-side, `.CUSTOM` content is described by `src/lib/custom-manifest.json` + `src/lib/customFirmware.ts` (manifest, not options UI). Phase B designs the flag surface; default must reproduce the stock advertised set exactly (additive-only rule). |

**Integration point for the advertised-set evaluation:** inside
the Rust AACP module, beside `mp_aacp_handle_ext` — the module
is the only live AACP code the programme owns, and it already
knows its serviced set statically (0x30/0x31/0x32 opcodes;
0x31/0x40 control ids). The evaluation module derives
*advertised = serviced ∩ Studio flags*. Actually rewriting the
stock blob's replay is **out of Phase B's reach from source**
(replay site unconverted) — Phase B delivers the evaluation
module + a payload proposal in RESULTS-PB.md (per STATE-PB:
no package built, nothing into any package), not a blob patch.

## 7. Gate tooling (how Phase B runs them — not run here)

- **New Rust module harness proof (NT/MagicPairing precedent):**
  1. Build both flavours: `decomp/tools/build_segment.py
     --baseline custom` with the module switch off (C/baseline)
     and on (Rust), × 3 models (865/705/605).
  2. Feature harness (§1): `scripts/build_custom_firmware.py`'s
     `run_harness` invocation (exact flags §1) against each
     model's `module.bin` + `module.elf`; require rc 0 +
     `RESULT: all checks passed`, count `[PASS]`; Rust output
     must equal the C baseline's output (NT: byte-identical,
     93/93 × 3).
  3. Confinement: segment diff vs baseline — every differing
     byte inside the module slot or its declared hook/pointer
     sites, 0 unexplained (NT §4(iii)).
  4. Boot trace: `scripts/build_custom_firmware.py --model
     865` packages (scratch only) + emulator CLI trace,
     50,000,001-cycle budget; fault events identical to stock
     control (NT §4(iv)).
  For a *new* module (PA-1/2/10 have no C twin), the harness is
  a new Unicorn battery in the same shape (stub the fw_*
  boundary, assert against an independent reference model —
  cf. `emulator/aacpCaseSounds.ts` as the reference-model
  precedent for the case-tone checks).
- **Per-record gates (if Phase B touches a converted record):**
  `decomp/tools/fw-opt/fw_opt_driver_rs.py` (Rust) /
  `fw_opt_driver.py` (C) — the chain drivers; keep rule:
  comparable ≥ baseline, 0 failures, full block coverage,
  tier ≥ baseline, increase explained.
- **fn_diff on the production daemon:** entry point
  `decomp/cwork/tools/fn_diff_test.py <addr> [--corpora a|b|c]`
  (Task LZ; verdicts IDENTICAL / DIVERGENT / UNTESTABLE). It
  never adjudicates in Python: every case runs through the
  native ae2run daemon via the **standing resolver**
  `decomp/tools/gl/ae2run_host.py::ensure_binary()` (called by
  `decomp/tools/gl/ae2run_client.py::_resolve_bin`, :40-45),
  which serves the production Blood pin
  (`decomp/tools/ae2run/target-blood/release/ae2run`, md5
  `3244bc5e…`, OJ build, adopted by OS — `decomp/cwork/
  RESULTS-OS.md`) from its cached admission
  (`admitted.json`, keyed by (md5, hostsig), hostsig
  `ce3fd0536697590d`) or re-admits via `gv_admit`. **No
  fallback exists**: if admission fails the resolver raises
  ("Python adjudication is banned"); `AE2RUN_DAEMON=rust` is a
  deliberate switch, not a fallback, and Phase B does not use
  it. Smoke precedent: `fn_diff_test.py 0x0834615c --corpora a`
  → `IDENTICAL [a:35]` (RESULTS-OS §E2(b)).

## 8. File ownership — Phase B

Three areas: **B1 = PA-1+PA-13** (ANC delta), **B2 = PA-2+PA-15**
(diagnostics), **B3 = PA-10** (caps). New files are per-area;
shared files listed after, with serial order.

### B1 — PA-1 + PA-13 (ANC delta records + seal byte)

May create:
- `decomp/src/rust/anc_delta.rs` (parse/validate/clamp module;
  PA-13 model byte rides in its record layout)
- `decomp/src/rust/anc_delta/` (submodules if needed)
- `decomp/cwork/pb/b1/` (harness, reference model, notes)
- `src/lib/ancDelta.ts` (Studio parse/encode/clamp; mirrors
  `dspControls.ts` shape)
- `src/lib/ancDelta.test.ts`
- `src/controls/AncDeltaEditor.tsx` (named editor view)

May edit:
- `decomp/src/app/0824/app_fn_0824d420.c` (apply-boundary clamp
  call)
- `decomp/src/app/082f/app_fn_082fd8ae.c` (event-boundary clamp
  call)
- `decomp/src/include/nvkey.h` — **shared, see serial order**
  (new PA-1 id defines + the stale PEQ defines correction)

### B2 — PA-2 + PA-15 (teardown reasons + sleep/wake log)

May create:
- `decomp/src/rust/teardown_log.rs` (15-code taxonomy +
  formatter + PA-15 wake/sleep shim registry)
- `decomp/cwork/pb/b2/` (harness, notes)
- No Studio files (diagnostic output only, per RESULTS-PA).

May edit (thin log call beside existing syslog call, §4):
- `decomp/src/app/081f/rhos_event_handler__081fab14.c`
- `decomp/src/app/081f/rhos_schedule__081fa608.c`
- `decomp/src/app/081f/rhos_retry_check__081fa390.c`
- `decomp/src/app/0829/aws_mce_partner_state_update__082954dc.c`
- `decomp/src/app/0829/aws_mce_role_scan__082966b8.c`
- `decomp/src/app/0829/aws_mce_link_proc__08295a78.c`
- `decomp/src/app/0829/aws_mce_conn_proc__08296038.c`
- `decomp/src/app/0829/aws_mce_channel_event__0829552c.c`
- `decomp/src/app/0829/aws_mce_context_reset__0829548c.c`
- `decomp/src/app/0834/app_fn_08344e98.c` (PA-15 wfi-arm pair)
- NVKEY wake-cause id define — via the shared nvkey.h edit
  (serial order), not a separate edit.

### B3 — PA-10 (caps discipline)

May create:
- `decomp/src/rust/aacp_caps.rs` (flag-evaluation module:
  advertised = serviced ∩ flags)
- `decomp/cwork/pb/b3/` (harness, notes)
- `src/lib/aacpCaps.ts` + `src/lib/aacpCaps.test.ts` (flag
  definitions/defaults for Studio)

May edit:
- `decomp/src/rust/magicpairing.rs` — **exclusively B3** in
  Phase B (evaluation hook beside `mp_aacp_handle_ext`); B1/B2
  do not touch it.

### Shared files — unavoidable, serial order

| File | Who needs it | Order |
|---|---|---|
| `decomp/src/include/nvkey.h` | B1 (delta + seal ids, PEQ-define correction), B2 (wake-cause id) | **1st, single edit by B1** carrying B2's one define (B2 submits the line, B1 lands it); nobody else edits it in Phase B |
| `decomp/tools/build_segment.py` | B1, B2, B3 (one `build_*_module_rust` fn + env switch each) | **2nd, serial: B1 → B2 → B3**, each appending its own fn/switch in its own region; coordinator reviews the combined diff before Phase C |
| `src/controls/yfy.tsx` | B1 (editor mount, 1 import + 1 card line) | B1 only; single small edit, after nvkey.h |
| `src/i18n/*` (MessageKeys + locale files) | B1 (editor strings), B3 (flag labels) | **3rd, serial: B1 then B3**; keys namespaced `ancDelta.*` / `aacpCaps.*` so the edits cannot collide textually |
| `src/lib/custom-manifest.json` | B3 (flag list documentation) — only if Phase C wants the flags listed | Last, B3 only, coordinator-approved |

Disjointness check: no converted-C file appears in two areas;
the only Rust file touched by two areas is none (magicpairing.rs
= B3 only; new modules are per-area). `decomp/ledger.json` and
all package/manifest artefacts: **nobody edits** (STATE-PB rule).

## 9. Named gaps (not papered over)

1. `anc_control 0x082F981C` (the actual 0x0D33 sender) is
   unconverted — clamp sits at the converted apply/event
   boundary (§3), not at the send.
2. NVKEY free-space grades rest on source absence + the
   fast-pair-plan check, not a fresh registry dump (§0).
3. No TB sleep/wake registration structure exists in converted
   code; PA-15's registry is new mechanism (§5).
4. The 0x0002 blob replay site is unconverted; PA-10 Phase B
   delivers evaluation + payload proposal only (§6).
5. Whether TB honours/requires host 0x004D flags is unknown
   (librepods reference §9) — B3 must not assume it.

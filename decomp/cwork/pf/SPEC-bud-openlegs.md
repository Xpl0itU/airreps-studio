# SPEC — PA open legs, deeper pass (bud firmware, build 9B47)

Date: 2026-12-31. Task PF Phase 1, worker B. Same build as PA, so this is
depth, not delta. Method = PA's proven one: flat Thumb-2 (rkof VA ≡ file
offset), literal-pool xrefs, targeted Capstone disassembly
(`pf-scratch/p1b/dis2.py`, listings in `pf-scratch/p1b/dis_*.txt`).
Segments from `apple-firmware/ftab_Pro3_9B47/`. Inferred items labelled
**inferred**. PE bounds cited where relevant: endpoint names confirmed
bud-side, numeric endpoint ids NOT confirmed, `CLHE` crashlog container
NOT found in bud segments (`RESULTS-PE.md`, branch `pe-rtkit`,
`decomp/cwork/pe/RESULTS-PE.md`) — nothing below contradicts or extends
those bounds; no RTKit endpoint work was needed for these legs.

## Leg (a) — rkof decompile-level detail: two targets, chosen and why

Chosen: (1) the watchdog path and (2) the ULLA wait-resp-timeout log —
they are PA's open legs 2's two halves, they sit in code PA had only at
string level, and both feed live programme items (PA SPEC-power §4.3's
deadline+dump pattern; the NR/OV diagnosis chain). The Ghidra shortcut
was retried first and failed again (§5), so both are Capstone-decoded
call paths, not decompiler output.

### (a1) Watchdog — decoded call path (rkof)

- Log wrapper at rkof **0x1a2804**: loads format `Watchdog is about to
  expire (p=%lld e=%lld)` (rkof 0x24a4fa) from pool 0x1a282c, channel
  0x21, calls the log core at 0x1a2830, then severity call
  `0x245d8(6)`. Its two `%lld` arguments are read from the global
  watchdog record at **0x20115118**: `p` = 64-bit field at +0x30,
  `e` = 64-bit field at +0x38.
- Reporter at rkof **0x247cc**: calls a vtable method ([obj+0x30]+0x0c,
  obj at 0x2000bfe8) — a clock read, **inferred** — then invokes the log
  wrapper with the record's p/e fields on the stack.
- Checker/armer at rkof **0x247f8** (the function PA could not reach):
  takes two 64-bit args (r0:r1, r2:r3). Computes arg1 − arg2
  (`subs/sbcs` at 0x24802); if arg1 ≥ arg2 it returns silently via tail
  0x1cc8d4. Otherwise it takes a lock via the 0x2000bfe8 object's
  methods (+0x14, then +0x0c with arg 1), **stores arg1 → record+0x30
  and arg2 → record+0x38**, and calls the reporter at 0x247cc. So the
  logged pair is exactly (arg1, arg2) of the most recent below-threshold
  call — p/e semantics beyond that are **inferred** (p = period or
  present tick, e = expiry; the code does not label them further).
- Call sites of 0x247f8 (complete set, found by exhaustive BL scan of
  rkof): **0x20236, 0x24bc8, 0x2505c, 0x25178**. Their constant args:
  - 0x24bc8 site: arg1 = 0, arg2 = **0xF42400 = 16,000,000**.
  - 0x2505c site: arg1 = **0x3D0900 = 4,000,000** (pool 0x250c8),
    arg2 = **0xF42400 = 16,000,000** (pool 0x250cc).
  - 0x20236 site: arg1 = **0xF4240 = 1,000,000** (pool 0x2046c),
    arg2 = 0xF42400, or conditionally (`movwne/movtne`) **0x3D0900 =
    4,000,000**.
  - 0x25178 site: args computed (record pointer 0x20115118 loaded at
    0x25166 immediately before), no new constant.

### (a2) ULLA wait-resp-timeout — log site decoded, post-log flow sharper

- Format string at rkof 0x24be9c; its only literal-pool reference is at
  **0x32704**, loaded at **0x326ec**, log call `bl 0x2456c` at 0x326ee.
- The logged vector is assembled from the ULLA manager record at
  **0x20051b48**: state from +0x0c, event/status from +0x24, substate
  from +0x10 (16-bit); `isPrimary` is a *computed* boolean — byte at
  [0x20114188+0x4c] combined (`ands`) with ([0x200523f8+0x18] != 0) and
  a Flow-Ctrl->4 comparison — not a raw field read. This refines PA's
  "logs the full state vector incl. isPrimary": isPrimary is derived at
  log time from two records, so a logged 0 does not prove the role flag
  itself was 0 (**inferred** reading of the `ands` chain at
  0x326c2–0x326ea).
- Post-log flow: the log block at 0x326b2–0x326f2 is a leaf diagnostic
  (after the call it falls into its literal pool at 0x326f4); the
  timeout's *consequence* is decided by the caller in the ULLA dispatch
  (the function continuing at 0x32710 re-reads the same manager record
  and branches on state/event). Naming the exact post-timeout target
  state still requires decoding that dispatch's jump table — the
  remaining blocker, now narrowed to one named function region
  (0x32710–0x328a8+) instead of "desynced by its literal pool": the pool
  is at 0x32898–0x328b0 and the code around it disassembles cleanly with
  the window-scan method used here.

## Leg (b) — DSP-resident numeric thresholds (sbd segments)

**Verdict: still blocked, with the blocking evidence re-shown and one
new negative result.**

- sbd1 (1,582,080 B): header `a5 00 00 14 00…`, thereafter no readable
  strings — PA's strings dump (`pa-scratch/p1b/strings_sbd1_Pro3.txt`,
  7,854 lines) is uniformly short garbage fragments, i.e. the image is
  encoded/compressed in the same family as CTAB's encoding (SPEC-im4m
  §3 shows that encoding interleaving bytes inside otherwise-DER data).
- New negative: an aligned float32 scan of sbd1 for plausible threshold
  magnitudes (0.001 < |v| < 1000) yields 5,167 distinct values with
  smooth histogram-like frequencies (most common −0.047 ×2,873, 0.094
  ×1,967, 1.0 ×1,931) — the signature of scanning encoded data, not of a
  constants table. No threshold can be quoted from it; quoting one would
  be invention.
- No loader exists: Ghidra 11.4.2 has no processor module for this DSP
  (PA's sbd1 load attempt: "No load spec found"), and that is unchanged.
- What *is* known stays as PA stated: the thresholds' *names and roles*
  are on the rkof property surface (`kAANCStrength`, `kAANCAtten`,
  `kAANCCfg`, CA VAD/duck structure in SPEC-events), the values are
  DSP/AOP-resident. Sharper blocker statement: the missing step is a
  decoder for the sbd/CTAB-family encoding; until that exists, neither
  disassembly nor constant scanning of sbd1/sbd2 can start. (PE's bounds
  are consistent: nothing in the RTKit reference material describes this
  DSP image format.)

## Leg (c) — Watchdog period / consequence

**Period: partially closed. Consequence: closed at rkof level.**

- Period values exist only as call-site constants to 0x247f8 (§a1):
  **16,000,000** (0xF42400, three of four sites), **4,000,000**
  (0x3D0900, one site + one conditional alternative), **1,000,000**
  (0xF4240, one site's first arg). Units are not stated in code;
  **inferred** µs (16 s / 4 s / 1 s) — the tick base is not provable
  from rkof alone, so the numbers are quoted raw with the inference
  labelled. There is no single "the watchdog period": at least two
  distinct values (16,000,000 and 4,000,000) are armed from different
  subsystems, i.e. the facility is per-client, matching the Find My
  "periods are data" pattern PA found in SPEC-power §3.
- Consequence at rkof level: **warning only**. The below-threshold path
  (§a1) locks, updates the p/e record, and logs — it calls no reset,
  panic or reboot primitive. Any actual expiry/reset action lives in
  the kernel copy: rkos carries its own `Watchdog is about to expire`
  string (rkos 0x16975) with its own log wrapper at rkos **0x5f98**
  (pool ref 0x5fc0, log core call at 0x5fb2, channel 0x21, severity
  call `0x3f4c(6)` — structurally identical to rkof's wrapper). No
  direct BL or pointer to rkos 0x5f98 exists anywhere in rkos
  (exhaustive scan), so the kernel-side caller — and with it the reset
  consequence — is reached only via a function-pointer table or from
  rkof; that is the precise remaining blocker for the consequence leg,
  not "period unknown" as PA left it.

## Leg (d) — APMU internals

**Verdict: PA's "opaque, unidentified core format" is superseded —
the segment is a plain Cortex-M RAM image; its state machine remains
unnamed, with evidence.**

- apmu.bin (5,372 B) opens with a standard Cortex-M vector table:
  initial SP **0x2000167c**, reset handler **0x200001e9**, and every
  exception/IRQ entry **0x20000235** (one default handler). VA =
  0x20000000 + file offset (RAM-loaded image), proven by the vector
  values matching file offsets (reset at file 0x1e8, default handler at
  file 0x234).
- Reset handler (file 0x1e8) is a textbook CRT: memset BSS
  0x200014fc–0x20001704 (helper at file 0xfc), a byte-copy pass over the
  0x200014b4–0x20001704 region (helper at file 0xd2 — byte-wise memcpy,
  decoded; exact source/dest split not labelled in code), then writes
  SysTick CTRL at **0xe000e010**
  (file 0x20e–0x212). Helpers at 0xd2/0xfc are generic memcpy/memset —
  identified by their loops, not by symbols.
- The only string in the segment remains the version
  `AccessoryPMUFirmware-38~4816.RELEASE` at file 0x14b4, which sits
  inside the copied data block — i.e. even the version is data, not
  code-referenced text. A literal-pool scan of the code region finds
  **no MMIO peripheral literals** in 0x40000000–0x5fffffff (only the
  0x55555555 fill pattern): whatever the PMU core talks to is not
  addressed by literal-loaded absolute addresses in the decoded code,
  consistent with a mailbox/register-window design — **inferred**.
- Still not determinable, sharper: APMU's *internal state names and
  thresholds* — there are no strings to name them and the bulk of the
  segment (entropy 6.1–6.7 bits/B per 1 KiB block, vs 4.86 in the final
  block) is dense table data whose schema is not self-describing. The
  blocker is no longer "unknown core format" (it is Cortex-M, and the
  code disassembles); it is that the segment is mostly unlabelled
  tables and one default IRQ handler, so a state machine cannot be
  extracted from this segment alone — it would need the rkof↔APMU
  mailbox protocol decoded first (the observable surface PA already
  specced in SPEC-power §2).

## 5. Ghidra retry (PA open leg 1) — outcome

Retried, timeboxed, three attempts (`pf-scratch/p1b/ghidra_retry*.log`):
(1) no `java` on PATH in a bare shell — JDK 21 is at
`decomp-tools/jdk-21.0.13.1+2`, needs `JAVA_HOME` set explicitly;
(2)+(3) with JAVA_HOME set, headless abort before analysis:
`Script not found: Decompile` / `Decompile.java` — the decompile
post-script PA's run used is not resolvable in this 11.4.2 install's
script paths. **No claim in this note depends on Ghidra output.** The
leg stays open with a new, precise blocker: a working decompile script
path (or a scripted single-function decompile via the existing
`rkofproj` project) must be established before the pass can run at all;
contention was not the failure this time.

## 6. Per-leg summary

| Leg | Verdict |
|---|---|
| (a) rkof deeper | Watchdog path + wait-resp log site fully decoded (§a1/a2); post-timeout target state narrowed to the 0x32710 dispatch, not yet named |
| (b) sbd thresholds | Blocked; blocker = sbd/CTAB-family encoding undecodable with on-disk tools; float scan proven non-diagnostic (§b) |
| (c) watchdog | Periods found as constants: 16,000,000 / 4,000,000 / 1,000,000 (units **inferred** µs), per-client not global; rkof consequence = log-only; kernel consequence blocked on the unreferenced rkos 0x5f98 wrapper |
| (d) APMU | Format superseded: Cortex-M RAM image, CRT + SysTick decoded, no MMIO literals; internal states blocked on unlabelled tables + undecoded mailbox protocol |
| Ghidra (PA leg 1) | Retried ×3, failed at script resolution (`Decompile` not found), not contention; no claim depends on it |

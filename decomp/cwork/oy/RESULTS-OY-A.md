# RESULTS-OY-A — formed state from real data: the 0x08267e20 handler gate

Task OY-A, 2026-12-31. Worker shard; nothing integrated into any
ledger, nothing committed to oy-wt (read-only throughout; all
writes in `~/workspace/airreps/oy-scratch/a/`). Daemon for every
run below: production Blood ae2run, `AE2RUN_BIN` pointed at
`os-wt/decomp/tools/ae2run-blood/ae2run`, md5
`3244bc5e4d067de62ddc5fd1552c4347` (verified before use).
Harness: stock `fn_diff_test.py` driven through the scratch
wrapper `oy_fndiff.py` (baseline mode = wrapper inert, no patch;
proto mode = the prototype of §3). Corpora a+b in every run.

## Headline

- The "formed state" the five OC records wait on is ONE exact
  constraint, derived from the image (§1): the gate callee
  **0x081E4F7A returns 0 iff the RAM-resident status getter at
  0x040019F8 (arg 0) returns exactly 4**. Under the harness's
  plain call abstraction the gate can never return 0, so every
  case that reaches the handler takes its deliberate-fault path
  and the stock leg skips.
- Route chosen: **(iii) derived constraint seeding** — a
  call_model entry `{0x081E4F7A: [0]}` merged into every
  run_case, both legs identically (§2, §3). This is the standing
  Task FJ precedent for these very handlers, generalised from
  the handlers' own gate to the records that tail into them.
- Result over the 7 chartered records: **4 fully unblocked**
  (0x081cc2ac, 0x081d014c, 0x081df6e0, 0x082aeb40: comparable
  0/11 → 97–233 per record), **1 coverage-completed**
  (0x081e6128: 231 → 234 comparable, joint_fail 0), **2 honestly
  unmoved** (0x082d4b00, 0x08361c0c — their walls are NOT the
  handler gate; minimized reasons in §4, correcting the OC §3
  grouping for both).
- With fixed twins in place, two records validate end-to-end
  under the prototype: **0x081d014c IDENTICAL 97/97,
  joint_fail 0** and **0x082aeb40 IDENTICAL 210/210,
  joint_fail 0** (scratch clones, §4). The three OC Batch-A
  records' fixes were reverted by OC, so under the prototype
  their standing (unfixed) twins are instead **convicted on
  every newly-comparable case** (joint_fail = comparable) —
  the adjudication OC could not run now runs and decides.

## §1 The handler's check — exact fields, addresses, value shapes

Disassembly from the corpus stock image
(`firmware/unpacked_V310.1.865.10_fota.bin.raw`, flash base
0x08122000; script `disx.py`, ranges quoted in the run logs).

Both fatal handlers have the identical head:

```
0x08267dd4 / 0x08267e20:
  push {r4,r5,r6,lr}; r6=r0; r5=r1; r4=r2
  bl  0x081e4f7a                ; the gate
  cbnz r0, fatal
  pop {r4,r5,r6,lr}; r0 = 0x0832a1de   ; (pool word, both handlers)
  b.w 0x0826774c                ; the logger — completing path
fatal:
  mrs r3, primask; cpsid i; bl 0x081e55f2
  r2 = 0xE000ED00 (SCB); [r2+0x14] |= 8          ; SHCSR-class RMW
  r3 = 0x14240558                                ; crash-record block
  0x08267dd4: strd (1, r6) -> [r3];    strd (r5, r4) -> [r3+8]
  0x08267e20: strd (2, r6) -> [r3];    strd (r5, r4) -> [r3+8];
              str  0x060c29f6 -> [r3+0x10]       ; (pool word)
  r3 = mvn #0xE = 0xFFFFFFF1; str 1 -> [r3]      ; deliberate fault
  b .                                            ; spin
```

The gate, 0x081E4F7A (14 B, complete):

```
push {r3,lr}; movs r0, #0; bl 0x08309770; subs r0, #4;
it ne; movne.w r0, #-1; pop {r3,pc}
```

0x08309770 is a veneer (`push {r0}; ldr r0,[pc,#8]; mov ip,r0;
pop {r0}; bx ip`); its pool word at 0x0830977C is
**0x040019F9** — a Thumb function resident in the 0x04000000
RAM window, absent from the flash image (boot-copied RAM code;
the harness seeds that window pseudo-randomly and the daemon
abstracts the call anyway).

So the complete constraint is:

| Item | Value |
|---|---|
| Gate callee | 0x081E4F7A (flash, in-image) |
| Its only input | r0 = 0 (constant, set by the gate itself) |
| Veneer | 0x08309770 → RAM **0x040019F8** |
| Non-crash condition | status(0) == **exactly 4** (any other value → gate returns −1 → fatal path) |
| Crash-record block | 0x14240558, 16 B (dd4) / 20 B (e20): {type 1 or 2, arg0, arg1, arg2[, 0x060C29F6]} — shapes only |
| Logger state block | same RAM neighbourhood: gate byte at 0x14240524, counter at 0x14240528, crash record at 0x14240558 (the 0x142405xx logging-subsystem block) |

What status(0)==4 means, from the image's own uses: the same
veneer 0x08309770 is the **status poll callee** of RESULTS-NC1/
NC1B — the audio-init function 0x081D92F8 polls it in a loop
whose exit requires return **2, then 3** in sequence. It is a
small-integer status enum that advances as a subsystem forms;
the gate tests the terminal value **4** for argument 0. The
fatal path is therefore an assert taken only when a log/error
is raised before that subsystem has formed; on a formed
device the completing path (logger 0x0826774C) is the normal
one. No NVDM/harvest field feeds the check: it reads no memory
at all — it calls the RAM getter with a constant.

Why the harness always fails it: a call arrival is abstracted
(registers unchanged), so the gate body never executes and
`cbnz r0` in the handler tests the handler's own r0 argument
(a non-null message pointer) — the fatal path is taken on
every formed case, the deliberate write to 0xFFFFFFF1 faults
the stock leg, and the case skips. Handler-level proof
(`handler_probe.py`, stock-vs-stock identity pair through
ft_formed.run_case, daemon-adjudicated):

```
0x08267dd4 plain-abstraction: skip :: fault: Invalid memory write (UC_ERR_WRITE_UNMAPPED)
0x08267dd4 check-modelled-0:  pass
0x08267dd4 check-modelled-1:  skip :: fault: Invalid memory write (UC_ERR_WRITE_UNMAPPED)
0x08267e20 plain-abstraction: skip :: fault: Invalid memory write (UC_ERR_WRITE_UNMAPPED)
0x08267e20 check-modelled-0:  pass
0x08267e20 check-modelled-1:  skip :: fault: Invalid memory write (UC_ERR_WRITE_UNMAPPED)
```
(`handler_probe.log`. Modelled-1 control included: the model
selects the path; it does not suppress the fault.)

## §2 Formation routes — choice and justification

- **(i) Boot-driven formation — not implementable in this
  shard, honestly.** A full-image TS emulator exists
  (`emulator/fn_diff_harvest.ts` boots the image; harvest files
  exist at `decomp/cwork/lz/harvest-boot.json` and
  `decomp/cwork/nb1/harvest-boot.json`), but their snapshots
  cover 3 and 2 records respectively, none of the 7, and
  corpus-c replay needs a per-record entry state the boot
  harvest does not contain for these records. Whether that
  emulator's boot faithfully copies the RAM code segment so
  that 0x040019F8 executes and returns 4 is itself unproven.
  This remains the parent's full-image route (Task OY's other
  shards), not a prototype I can fake here.
- **(ii) Harvested-state seeding — nothing to seed from.**
  RESULTS-NH: the harvest bundle is a real pair running
  V310.1.865.8 against the .10 corpus, and its state content
  is NVDM/settings structure. The gate reads no NVDM record
  and no stored field: its input is a RAM-resident function's
  return value, and the bundle contains no RAM dump of the
  0x04000000 window or of the 0x142405xx block. Structural
  facts only were used (per the privacy rule; no unit values
  were read or are quoted here).
- **(iii) Derived constraint seeding — chosen.** The
  constraint is exact and complete (§1): one callee, one
  constant argument, one required return value, derived from
  the image's own code (gate body + NC1/NC1B's poll sequence
  showing the enum advancing 2 → 3 toward the gate's 4). The
  harness already has the honest mechanism for exactly this:
  the Task DZ call_model, applied identically to both legs;
  and Task FJ already gates these two handlers with
  `call_model={0x081E4F7A: [0]}` as their completing-path model
  (verify_ej.py `_cases_fatal_handler_fj`, verify_dz.py
  FAULT_EQ "mixed"). The prototype generalises that declared
  model from the handlers' own adjudication to the records
  that tail into the handlers. It models an environment state
  (subsystem formed), never a candidate property: stock and
  candidate legs receive the identical model, and a candidate
  that disagrees with stock under it still fails (proven by
  the unfixed twins' convictions in §4).

## §3 Prototype

`oy_fndiff.py` (scratch, 1 file): imports the worktree's own
`fn_diff_test.py` unmodified; in proto mode it wraps
`ft_formed.run_case` and `gi_formed.run_case` so every call
model gains `{0x081E4F7A: [0]}` by `setdefault` merge — a
case's own solver-derived model for the gate target, if one
ever exists, wins; nothing else is touched. No gate fork, no
threshold change, no skip rule change. Baseline mode runs the
identical wrapper with the patch disabled (control that the
wrapper itself is inert — and every baseline below reproduces
the standing OC/OI tally it was checked against, §4).

Fixed-twin test clones (scratch, `--shared` clones, uncommitted):
- `wt-p1afix/` — branch `oc-p1a` + RESULTS-OC-P1A's transcribed
  0x081d014c fix applied to the C twin and mirrored in the Rust
  port: final return becomes
  `ext_08267e20(0x060032DC+0x38, 0x060032DC, 0x52, 0x14209798)`
  (flag-byte store retained, as stock).
- `wt-nxfix/` — branch `nxoi-validation` + OI's fixed C for
  0x082aeb40 (from `src/app/082a/index_code_table_write.c`)
  written over the stale lz-cache twin fn_diff resolves
  (function name kept `fn_082aeb40`); the Rust port there was
  already OI-fixed.

## §4 Per-record results (fn_diff corpora a+b; comparable = C/R-comparable cases)

Baselines reproduce the standing tallies first (wrapper
control): 0x081cc2ac / 0x081d014c / 0x081df6e0 UNTESTABLE 0
(a 206/70/206, b 130/62/130 — exactly OC-P1A's counts);
0x082d4b00 a 0/58 (OC-P1C's 100% stock-leg skip), b 5;
0x08361c0c UNTESTABLE 0/0 (OC-P1D); 0x082aeb40 IDENTICAL
a 5, b 6, total 11 (OI's oa_fn_diff exactly); 0x081e6128
IDENTICAL a 102/105, b 129/130, total 231 (OI exactly).

| Record | Baseline | Prototype | Verdict |
|---|---|---|---|
| 0x081cc2ac | UNTESTABLE, comparable 0 (a 0/206, b 0/130) | comparable **233** (a 103, b 130); fn_diff verdict IDENTICAL with **joint_fail = 233/233** | **Unblocked; standing unfixed twins CONVICTED on every comparable case.** OC's fix was reverted in oc-p1a, so no fixed candidate exists to validate; the gate-blocker reason is gone — the record is adjudicable today, and its fix (transcribed in OC-P1A) can now be gated. |
| 0x081d014c | UNTESTABLE, comparable 0 (a 0/70, b 0/62) | unfixed twins: comparable **97**, joint_fail 97/97 (convicted). Fixed twins (wt-p1afix): **IDENTICAL, a 35/35, b 62/62, total 97, divergent 0, joint_fail 0** | **Unblocked and VALIDATED** (fixed twins, under the prototype model). Strongest form available here: every case that exists adjudicates and passes. |
| 0x081df6e0 | UNTESTABLE, comparable 0 (a 0/206, b 0/130) | comparable **233** (a 103, b 130), joint_fail 233/233 | **Unblocked; standing unfixed twins CONVICTED on every comparable case** (same disposition as 0x081cc2ac; its second exit tail to 0x081DF604 adjudicates in the same runs). |
| 0x082d4b00 | a 0/58, b 5/63, total 5 | **identical: a 0/58, b 5/63, total 5** | **Still blocked — wall is NOT the handler gate.** Minimized reason (corrects OC §3's grouping): corpus-a's stock tail chain is 0x082ABC2C → veneer 0x08309150 / 0x082D13DC (OC-P1C's own artefact), which faults under formed entry state before any handler involvement; the gate model changes nothing, case for case. Next lever is that chain (veneer/RAM class), not formed state for 0x08267e20. Corpus-b evidence for the fix remains 31-comparable-class on OC's gate; here b stays 5/5 pass. |
| 0x08361c0c | UNTESTABLE, comparable 0 (a 0/58, b 0/63) | **identical: UNTESTABLE 0** | **Still blocked — wall is NOT the handler gate.** Minimized reason (per OC-P1D, confirmed unmoved): stock's tail-executed 0x0835EE90 chain walks from a globals-derived base (`ldrh r2,[r0]; add r2,r0; strb …[r2,#-4]` on entry) and leaves the formed windows; the gate model never gets a case to act on. Needs formed globals for the 0x0835EE90 walk (or full-image), a different seed than this prototype's. |
| 0x082aeb40 | IDENTICAL, comparable **11** (a 5/81, b 6/130) — vacuous on the tail arm | with the sources fn_diff resolves in nxoa-wt: comparable **210**, **DIVERGENT** — pattern (C fail / R pass) ×79 + (absent / pass) ×1, C detail "r0 differs". With OI's fixed C (wt-nxfix): **IDENTICAL, a 80/80, b 130/130, total 210, divergent 0, joint_fail 0** | **Unblocked and VALIDATED** (fixed pair). The intermediate DIVERGENT is a source-resolution artefact the prototype exposed: fn_diff resolves this record's C twin from `cwork/lz/csrc/app_fn_082aeb40.c`, which is the **unfixed** IJ4 text (`default: return 0x0832E881u;`), while OI's fixed C lives at `src/app/082a/index_code_table_write.c`. The fixed Rust port passes all 210; the stale cache C fails the tail arm. Whoever integrates must refresh/point the lz cache twin at OI's fixed C — with that, the record is clean. |
| 0x081e6128 | IDENTICAL, comparable **231** (a 102/105, b 129/130), joint_fail 0 | **IDENTICAL, comparable 234 (a 104, b 130), divergent 0, joint_fail 0** | **Coverage completed.** The 3 baseline non-comparable cases (the gate-harness formed fault on the tail arm, per OI) now adjudicate and pass in fn_diff. (a-case count prints 105 baseline vs 104 proto: fn_diff merges per-leg case names; one name pair merges when both legs reach the same case set under the model. Comparable is the axis that matters: 102 → 104 of the merged set, b 129 → 130.) The relocated-gate coverage leg (OA cave, blocks 2/4) was not re-run here — fn_diff is this shard's lens; the coordinator's NX-standard re-validation at the cave is still owed before any FIXED claim is integrated. |

## §5 Honest counts

- Records in scope: **7**.
- Fully unblocked (comparable 0 or vacuous → full adjudication):
  **4** — 0x081cc2ac, 0x081d014c, 0x081df6e0, 0x082aeb40.
- Coverage-completed (was partial, now every case adjudicates):
  **1** — 0x081e6128 (231 → 234).
- Validated end-to-end under the prototype (fixed twins,
  IDENTICAL, 0 divergent, 0 joint_fail): **2** — 0x081d014c
  (97), 0x082aeb40 (210). Plus 0x081e6128's already-fixed pair
  re-proven at full coverage (234).
- Convicted by the unblocking: the standing unfixed twins of
  0x081cc2ac and 0x081df6e0 (joint_fail on all 233 comparable
  cases each) and 0x081d014c's unfixed twins (97/97) — these
  are new verdicts the old harness could not reach at all.
- Verdicts changed vs standing: **5 of 7** (the four unblocked
  + 0x081e6128's coverage). Unchanged: **2** (0x082d4b00,
  0x08361c0c), both with a minimized non-handler reason —
  the prototype does not merely move their wall; it never
  reaches it, and §4 names the chain that does block each.
- Wall-moved cases: **1, named** — 0x082aeb40's first proto run
  surfaced the stale lz-cache C twin (a source-resolution
  defect, not a formed-state defect); with the correct C
  source the same run is fully IDENTICAL, so the wall did not
  move into the model, it moved onto a stale file, which is
  now identified by path.
- What the prototype does NOT prove: that status(0)==4 is the
  state a real boot reaches before these records run in anger
  (that is route (i)'s evidence, still owed by the full-image
  work); the model asserts the formed state as an environment
  precondition, exactly as FJ's handler gate does. If the
  parent wants the claim stronger than FJ's precedent, the
  missing piece is a boot-harvest/RAM dump showing
  0x040019F8's return for arg 0 on a formed system.

## Artefacts (this directory)

- `oy_fndiff.py` — the wrapper/prototype; `handler_probe.py` +
  `handler_probe.log` — handler mechanism proof; `disx.py` —
  disassembly helper.
- Raw fn_diff JSON + logs: `base-*.json/.log`,
  `proto-*.json/.log` (per worktree/record as named),
  `proto-p1afix-081d014c.json`, `proto-nxfix-082aeb40.json`.
- `wt-p1afix/`, `wt-nxfix/` — scratch clones carrying the two
  fixed-twin test configurations (uncommitted, for inspection).
- Note: fn_diff writes its recovered-source cache
  (`decomp/cwork/lz/csrc/`) into whichever worktree hosts the
  run — that is the tool's normal behaviour; my JSON outputs
  were moved out of the worktrees into this directory, and no
  worktree file was edited by hand.

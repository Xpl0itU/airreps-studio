# RESULTS-OC-P1B — Task OC phase 1, batch B: 20 NX-convicted records

Branch `oc-p1b` from `origin/oc-fix` (264e47f35). Outcome:
**15 FIXED, 5 PULLED.** Every fix was made in the C twin first
and mirrored in the Rust port, then re-gated under the Phase-0
fixed runner (one record at a time). No ledger, NY recipe or
JV3 files touched. Pulled records carry no source changes on
this branch (edits reverted and verified; the one never-edited
record is named as such).

## Gate setup and sanity control

Daemon built in-worktree: `decomp/tools/ae2run/build.sh --v2`;
binary `decomp/tools/ae2run/target-v2/release/ae2run`,
md5 `32ef6f1f67b95a773cbee8759916a6a1` — byte-identical to the
Phase-0 pinned binary. Every gate run below ran with that
binary as `AE2RUN_BIN` and the decomp-tools venv python.

Sanity control before any gating:

```
fn_diff_test.py 0x0834615c --corpora a
0x0834615c IDENTICAL [a:35]
```

Exactly the required control. Gate artefacts:
`decomp/cwork/oc/p1b-<addr>.json` (fn_diff `--out` files for
FIXED records; `p1b-0x<addr>.json` for PULLED records — the
with-fix run, or the baseline run for the never-edited one),
plus `p1b-08226c14-directed.txt`. fn_diff does not expose
per-block counts; its formed numbers are cases / comparable /
divergent / joint_fail per corpus per record, quoted in full
below — block coverage is the chain gate's artefact, not
fn_diff's, and is not fabricated here.

Skip accounting: where comparable < cases on a FIXED row, the
missing cases are stock-leg faults under formed entry state,
skipped identically for both candidate legs (the stock run is
the same run for both legs); no candidate-leg nonreturn or
fault occurs in any FIXED row (divergent 0, joint_fail 0
everywhere). The one large instance is named on its row
(0x0828b0ec).

Two compiled-form notes that recur below. (1) Where stock
calls a RAM veneer with a plain `bl` and the twin returns the
call's result, the compilers' sibcall form (pop; b.w into the
veneer) makes the candidate *execute* the seeded RAM where
stock's call is abstracted — a candidate-side fault class
under the fixed runner. The faithful compiled form is a call;
it is restored with an empty asm barrier in C
(`__asm__ volatile ("" : "+r"(r))`) and
`core::hint::black_box` in Rust, which change no source
semantics. (2) Tail arguments that are callee leftovers in
stock are carried as the last value the record itself placed
in the register before the call (the Batch D convention);
each such record gates IDENTICAL with 0 failures — the
callees' models do not consume the difference.

## Ledger

| Address | NX finding | Fix (C twin first, Rust mirrored) | Re-gate evidence (corpora a+b) | Verdict |
|---|---|---|---|---|
| 0x08245604 | R1 F20: unconditional tail call dropped on every path — stock ends `b.w 0x08244bec` with (0, 1, a1, 0) | Ends `return ext_08244bec(0, 1, a1, 0)` | IDENTICAL; a: 28/28 comparable, b: 61/62, divergent 0, joint_fail 0 | FIXED |
| 0x08240a0c | R1 F19: both early-return paths drop the tail call to 0x082409c8 with (result, a1, a2, a3) | Both paths converge on one `return ext_082409c8(t, a1, a2, a3)` (single call site — the two-site form also gated clean in tallies but the merged form is smaller); plus the compiled-form fix for the kept final call: stock calls the RAM veneer 0x08309850 with a plain `bl`, the twins' sibcall form executed seeded RAM and faulted — barrier/black_box added on that call in both twins | IDENTICAL; a: 35/35, b: 62/62, divergent 0, joint_fail 0. Baseline under the same daemon: joint_fail a:35 / b:62 (every case — the dropped tails plus the veneer sibcall) | FIXED |
| 0x08254a7c | R1 F22: v == 0 path tail-calls the log thunk 0x08309e10 with (0x08339008, 0x060AFBDD, 0, 0); the twin returned the constant 0x08339008 | v == 0 path ends `return ext_08309e10(0x08339008, 0x060AFBDD, 0, 0)`; plus the same compiled-form fix as 0x08240a0c on the main path's kept `bl 0x08309260` veneer call (barrier/black_box) | IDENTICAL; a: 103 comparable, b: 130/130, divergent 0, joint_fail 0. Baseline: joint_fail a:12 / b:130 (the main path's veneer sibcall decided every corpus-b case) | FIXED |
| 0x082551bc | R2 F1: arg0 ∈ {2,3} and arg1 == 0xB tail-calls 0x08254b50; port returned 0 | Gated path ends `return ext_08254b50(0, 6, a2, a0)` (registers read off the fresh disassembly at the branch site: r0=0, r1=6, r2=a2, r3=a0, the log call's leftover carried as its pre-call value) | IDENTICAL; a: 104/104, b: 130/130, divergent 0, joint_fail 0 | FIXED |
| 0x0825b18a | R2 F2: low nibble ≤ 2 tail-calls 0x0825a3ac(0, low_nibble); port returned 0 | That path ends `return ext_0825a3ac(0, lo, a2, a3)` (r2/r3 are the preceding callee's leftovers, carried as its argument values) | IDENTICAL; a: 35/35, b: 62/62, divergent 0, joint_fail 0 | FIXED |
| 0x0825e8fc | R2 F3: byte at base+15 == 2 tail-calls 0x0825e1dc; the twin returned the byte on both exits ("two identical return blocks" disproven by NX) | The == 2 exit ends `return ext_0825e1dc(sel, 0x060BA0CF, b, base)` (r0 = the selector byte, r1 = the report call's literal leftover, r2 = the copied byte, r3 = the reloaded table base, all read off the disassembly) | IDENTICAL; a: 88 comparable, b: 128, divergent 0, joint_fail 0. Tallies are unchanged from baseline — the formed corpora do not isolate this path's divergence (the callee is flash-resident, so with the fix both legs execute it and match); the fix is in, gated clean | FIXED |
| 0x0826369c | R2 F4: conditional tail call to 0x08263658 dropped — after the 0x0824079c call, stock tail-calls it when [0x142404B8] == arg and byte [0x142404AF] == 1; the twin returned the 0x0824079c result unconditionally and never read the flag byte | The equal path now reads the flag byte at 0x142404AF (the twin already wrote the neighbouring byte 0x142404AE) and ends `return ext_08263658(u, 4, 1, 0x14)` when it is 1 (r1–r3 are the 0x0824079c call's arguments, its leftovers) | IDENTICAL; a: 123/123, b: 130/130, divergent 0, joint_fail 0 | FIXED |
| 0x0826378c | R2 F5: mode 1, value == 0x40, FLAG_LO == 1 tail-calls 0x08263764; port returned the log result | Mode-1 arm keeps the flag byte it loads and ends `return ext_08263764(ret, 0x060C004C, 5, flag)` when it is 1 (r1/r2 are the log call's arguments, r3 the flag byte itself) | IDENTICAL; a: 125/125, b: 130/130, divergent 0, joint_fail 0 | FIXED |
| 0x08267e78 | R2 F6, two defects: (a) state == 1 tail-calls 0x0826774c(0x0832A20D, w4, w8, w12) — the port returned the pointer constant and kept the loads as discarded reads; (b) states 2/3: callee 0x08267818 walks the caller's stack arguments (its va-walk reads w8 at [sp] and w12 at [sp+4] of the call frame, after the count in r2 and w4 in r3); the port passed no stack arguments | (a) State 1 ends `return ext_0826774c(0x0832A20D, w4, w8, w12)`, loads kept in stock order. (b) `ext_08267818` is now declared and called with six arguments, `(0, v16, 3, v4, w8, w12)` — the 5th/6th parameters land on the stack at [sp]/[sp+4] exactly where stock stores w8/w12 before the `bl` | IDENTICAL; a: 114/114, b: 130/130, divergent 0, joint_fail 0 | FIXED |
| 0x082821ec | R2 F7: count byte [0x142416F8] == 4 tail-calls 0x0828210c(index, key_limit, a2, count_byte); port returned index | That exit ends `return ext_0828210c(a0, a1, a2, b)` | IDENTICAL; a: 35/35, b: 62/62, divergent 0, joint_fail 0 | FIXED |
| 0x0828662c | R2 F9: unconditional tail call to 0x08282cb4(packed, a0, a2, 0x08286315) dropped; port returned packed | Ends `return ext_08282cb4(packed, a0, a2, 0x08286315)` (r3 is the record's own literal-pool word at the branch site) | IDENTICAL; a: 103/103, b: 130/130, divergent 0, joint_fail 0 | FIXED |
| 0x0825e02c | R4 F6: after the (kept) `bl ext_0825d514`, stock tail-calls 0x0825DC38 with the result; the port returned ext_0825d514's result | Ends `return ext_0825dc38(flagged, 0x64, 0, 0x1423B308)` (r1–r3 are the ext_0825d514 call's arguments, its leftovers) | IDENTICAL; a: 103/103, b: 130/130, divergent 0, joint_fail 0 | FIXED |
| 0x0828b0ec | R4 F7: after the log call, stock re-reads the byte at a0+0x58: 1–3 → tail 0x08285ACC(a0), >3 → tail 0x08285CD8(a0); the port returned a0 for every nonzero byte (the C render folded both branches into one return) | Both render branches now end in the tail calls, `return ext_08285acc(r4, r1, r2, r4)` / `return ext_08285cd8(r4, r1, r2, r4)` (r1–r3 are the log call's arguments: 0x06030186, 2, a0) | IDENTICAL; a: 10 comparable of 87 cases, b: 133 of 136, divergent 0, joint_fail 0. The 77 corpus-a non-comparable cases are both-legs stock skips (the record's formed entry state faults the stock leg before any candidate comparison — the record's own header records the original faulting on flat inputs); they are identical for both legs and no candidate fault occurs | FIXED |
| 0x0828be94 | R4 F8: nonzero-channel path tail-calls 0x0828298C(8, a0, 0x0832DAFB, 0x144); the port returned 8 (its header admitted the omission) | Ends `return ext_0828298c(8, a0, 0x0832DAFB, 0x144)` after the kept 0x0828380C call | IDENTICAL; a: 103/103, b: 129/130, divergent 0, joint_fail 0 | FIXED |
| 0x0822f010 | F2 finding (RS-side only): the Rust port faults UC_ERR_INSN_INVALID on the minimised cases with r1 ∈ {0x83155, 0x397284, 0x7fffffff, 0x10000} (and the corpus-b arg1 sweep band); the C twin passes. C twin untouched | Root cause, demonstrated on the compiled candidates: LLVM if-converts the port's `a1 != 0 ? read_word(a1) : a1` into a predicated load inside an IT block (`ite ne; ldrne r0, [r1]; moveq`), where the C twin compiles to a plain `cbz`/`ldr`. When the modelled unmapped-read path services the load, the IT-block form faults the Rust leg (UC_ERR_INSN_INVALID) on the whole a1 band (reproduced in the ground-truth backend for a1 = 0x8000…0x7fffffff; a1 = 0xFFFFFFFF faults both legs READ_UNMAPPED and is not comparable). Fix is RS-only: an empty asm barrier on a1 inside the branch keeps the dereference behind a real branch — the compiled candidate now emits `cbz r1; ldr r0, [r1]; b`, the C twin's shape | IDENTICAL; a: 55/55, b: 129/130, divergent 0, joint_fail 0 (baseline: corpus b 7 divergent cases, all this defect). All six F2 minimised cases (`decomp/cwork/nx/f2/minimized/0822f010-FINDING-0..5.json`) re-run through the F2 driver's own machinery: C pass / R pass on every one | FIXED |
| 0x0823ca1c | R1 F18: v != 0 path ends `b.w 0x08309260` (log) with (0x08339238, 0x0609D290, 0, 1); the twin returned the constant 0x08339238 | Fix was written (both twins end `return ext_08309260(0x08339238, 0x0609D290, 0, 1)` on that path) and then reverted | With the fix: DIVERGENT [a:104 b:130] — corpus a: 12 divergent cases, every one C-leg `skip` (stock-side fault executing the seeded RAM at 0x040039C5: UC_ERR_INSN_INVALID / UC_ERR_EXCEPTION) against R-leg `pass`; corpus b IDENTICAL 130/130 with the fix. Baseline (unfixed): DIVERGENT on corpus a with the same 12 cases, corpus b joint_fail 65. 0x08309260 is the standard veneer (`push {r0}; ldr r0,[pc,#8]; mov ip,r0; pop {r0}; bx ip`) to the RAM-resident log function at 0x040039C5, absent from the flash image; the runner executes pseudo-random seeded RAM for it, and whether it faults is a property of each leg's separately seeded case set, not of the record | PULLED — edits reverted; mechanism at left (same class as Batch D's 0x082deafc / 0x082dec90 / 0x08309870) |
| 0x0823cce8 | R1 F21: three paths drop tail calls (v == 3 → 0x0823c9b4(3, 5); v == 5 → store 7 at state+32, then 0x0823c9b4(5, 0x14); v == 0x14 → after `bl 0x0823cc20`, tail 0x0823cc90) | No edits made | Baseline under the pinned daemon is already DIVERGENT [a:107 b:122 comparable]: corpus a has the same 12 divergent cases as 0x0823ca1c (C-leg stock-side seeded-RAM faults vs R passes) — they are the record's *default* path, whose exit tail-branches through the same veneer 0x08309260 into RAM 0x040039C5, a path NX found correctly transcribed in the twins. The three F21 targets are flash-resident and their transcriptions are clear, but no fix to them can bring the record to IDENTICAL on corpora a+b while its fourth path diverges at baseline under this runner | PULLED — never edited; blocker is the pre-existing RAM-veneer divergence on the default path, stated at left |
| 0x082827a8 | R2 F8: unconditional tail call to 0x08283798(ptr+len, a2, a3, r3) dropped; the copy never happens (also Phase-0 leg-1 convicted) | Fix was written (both twins end `return ext_08283798(a0 + a1, a2, a3, w2)`, w2 the reloaded masked limit in r3 at the branch site; compiled C candidate verified by disassembly to emit the genuine sibcall `pop.w {…}; b.w 0x08283798` with exactly stock's registers) and then reverted | With the fix: DIVERGENT [a:79 b:95 comparable] — corpus a joint_fail 78 with 1 divergent, corpus b joint_fail 6 with 1 divergent (an R-leg nonreturn). The tail target is itself a branch chain: 0x08283798 `b.w 0x081fc7c8`, which is `b.w 0x08309de0`, the thunk to the RAM-resident memcpy at 0x04000379 — the exit tail lands in RAM-resident code absent from the flash image, so seeded-RAM execution decides the cases (identically the mechanism that let Batch D *fix* 0x08308ad0, whose identical thunk call is mid-body and therefore abstracted as a call; as an exit tail it executes). Phase-0's baseline for the unfixed record: C leg 65 fail / 14 skip on corpus a | PULLED — edits reverted; mechanism at left |
| 0x0825d514 | R4 F5: stock stores 1 at 0x1423B384, sets (0x08339008, 0x060B906F, 0, 0x1423B380) and tail-calls the log thunk 0x08309260; the port returned the first argument as its value | Fix was written (store kept, then `return ext_08309260(0x08339008, 0x060B906F, 0, 0x1423B380)` — r3 at the branch site is the config base the record itself loaded) and then reverted | With the fix: DIVERGENT [a:103 b:130] — corpus a: the same 12 divergent cases as 0x0823ca1c (C-leg stock-side seeded-RAM faults vs R passes); corpus b IDENTICAL 130/130 with the fix. Same veneer → RAM 0x040039C5 mechanism as 0x0823ca1c | PULLED — edits reverted; mechanism at left |
| 0x08226c14 | R1 F17 (frame geometry): stock reads its 5th (stack) argument at entry sp+0 (`ldr r3, [sp, #0x78]` after `push {r4-r7,lr}; sub sp, #0x64`); its sole caller thunk 0x08235bd4 forwards that word explicitly (`push {r0,r1,r4,lr}; ldr r4,[sp,#0x10]; str r4,[sp]; bl 0x08226c14`). The twin is a 4-arg function reading `_frame + 1024`, an unwritten word in its own frame; the word lands in the descriptor at +928 and in r3 to 0x08226b20 | Fix was written (both twins take a 5th parameter and use it as the word — the descriptor store and the callee's r3) and then reverted | fn_diff with the fix: IDENTICAL, a: 103/103, b: 130/130, divergent 0, joint_fail 0 — identical tallies to baseline, i.e. the formed gate cannot observe the fix (NX said the same of the defect). Directed case in the dossier's shape (`p1b-08226c14-directed.txt`): entry stack slot poked to 0xA5A5A5A5 over a 0x11-filled stack window — the unfixed C candidate's compiled read site (entry_sp − 0x418) provably holds 0x11111111 while stock's slot holds 0xA5A5A5A5, yet stock, fixed C, fixed R, old C and old R all return `pass` from run_pair. The defect's only effects flow through r3 at the 0x08226b20 call (not in the formed compare set — r0, r4–r11, SP, non-stack memory — and the callee is abstracted; call models cannot propagate an argument value into observable memory) and through the descriptor word on the stack (stack memory is not compared). No leg of this harness can prove the fix | PULLED — edits reverted; per the brief, an unprovable fix is pulled with the reason stated, however unambiguous the transcription (the 5-arg form is the only faithful C expression of the disassembly; it is recorded here for the runner-fix follow-up) |

## Files changed (FIXED records only)

Per record, the C twin under `decomp/cwork/lz/csrc/`
(the recovered source of record fn_diff gates) or in-tree
under `decomp/src/app/`, and the Rust port under
`decomp/src/rust/`:

- C twins (csrc): 0x08240a0c, 0x08245604, 0x08254a7c,
  0x082551bc, 0x0825b18a, 0x0825e8fc, 0x0826369c,
  0x0826378c, 0x08267e78, 0x082821ec, 0x0828662c.
- C twins (in-tree): 0x0825e02c
  (`src/app/0825/app_fn_0825e02c.c`), 0x0828b0ec
  (`src/app/0828/app_fn_0828b0ec.c`), 0x0828be94
  (`src/app/0828/hfp_channel_clear__0828be94.c`).
- Rust ports: the same 15 records (0x0822f010 is RS-only;
  its C twin is byte-identical to the recovered source of
  record and is not in this commit).

Pulled records carry no source changes on this branch
(edits reverted and verified: the checked-out Rust ports
and the regenerated C caches contain no trace of the
fixes).

## Notes

- The RAM-callee class in this batch (0x0823ca1c,
  0x0823cce8's default path, 0x0825d514 — all the
  0x08309260 log veneer to 0x040039C5 — and 0x082827a8's
  chain into the memcpy at 0x04000379) is one mechanism:
  until the runner can model RAM-resident callees from a
  real RAM dump, records whose exit tail lands in RAM
  cannot be re-gated to IDENTICAL, however faithful the
  transcription. In every such case above, corpus b
  (same-seed pair runs) passes or near-passes with the
  fix, and the corpus-a failure is the per-leg seed
  asymmetry on the stock side. The transcriptions are
  recorded in the ledger rows so a future runner fix can
  land them without re-derivation.
- 0x08226c14 is the dual of that class: the fix is
  certainly right and certainly unprovable in this
  harness — the comparison never observes the only two
  channels the defect flows through. It wants a compare
  set that includes r3-at-call or stack memory, or a
  call model that consumes argument values.
- The veneer compiled-form fixes (0x08240a0c, 0x08254a7c)
  are the mirror image of the tail-call class: stock's
  plain `bl` to a veneer is abstracted by the runner,
  but a candidate that *sibcalls* the same veneer
  executes seeded RAM. Any future conversion-render rule
  should transcribe a returned call to a veneer target
  in a form the compiler cannot sibcall, or the chain
  should compile returned calls with tail calls disabled
  for veneer targets.

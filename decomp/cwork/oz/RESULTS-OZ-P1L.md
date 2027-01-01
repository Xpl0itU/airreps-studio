# RESULTS-OZ-P1L — Task OZ Phase 1-L: fix Block-4 shard-1's four source defects from Phase 1-J

Date: 2027-01-01. Worktree `oz-wt`, branch `oz-expansion`.
Evidence: `decomp/cwork/oz/p1l/` (check_blob.py, repro.py,
blob-*-{before,after}.txt, repro-*-{before,after}-{status,
values}.json, verify.py, verify-*.json, gate/fndiff logs +
JSONs for both geometries). Ledger untouched.

## Verdict: all four FIXED AND PROVABLE

| addr | cave (P1-J) | class | fn_diff relocated | fn_diff in-place | gate relocated | gate in-place | disposition |
|---|---|---|---|---|---|---|---|
| 0x081cd8ec | 0x08367084 | C defect | IDENTICAL, 233 comparable, 0 divergent, joint_fail(a+b)=0 | IDENTICAL, 233, 0, 0 | exact-hold 103/103, 0 failures, blocks 2/2, C-semantic | 103/103, 0 failures, blocks 2/2, C-semantic | FIXED (C twin only) |
| 0x081fd3f4 | 0x0836a5a0 | C defect | IDENTICAL, 233 comparable, 0 divergent, joint_fail(a+b)=0 | IDENTICAL, 233, 0, 0 | exact-hold 103/103, 0 failures, blocks 1/1, C-semantic | 103/103, 0 failures, blocks 1/1, C-semantic | FIXED (C twin only) |
| 0x0825a0fc | 0x08369eec | C defect | IDENTICAL, 233 comparable, 0 divergent, joint_fail(a+b)=0 | IDENTICAL, 233, 0, 0 | exact-hold 103/103, 0 failures, blocks 4/4, C-semantic | 103/103, 0 failures, blocks 4/4, C-semantic | FIXED (C twin only) |
| 0x081dd528 | 0x0836a760 | port defect | IDENTICAL, 210 comparable, 0 divergent, joint_fail(a+b)=0 | IDENTICAL, 210, 0, 0 | exact-hold 80/80, 0 failures, blocks 9/9, C-semantic (P1-J: 79/80, 1 failure) | 80/80, 0 failures, blocks 9/9, C-semantic | FIXED (Rust port only) |

Corpus c untestable in every run (no harvest supplied), as in
Phase 1-J. Acceptance met in full for all four records:
exact-hold AND fn_diff IDENTICAL AND joint_fail(a+b)==0 at
the P1-J extended cave, plus in-place fn_diff IDENTICAL, plus
the compiled-blob exit check below.

## Shared root cause (proven from the bytes, all four records)

One class, the Phase 1-H class: the function's final call to
a stock callee is rendered as a bare return of the call, the
compiler (GCC 13 for the C twins, LLVM for the Rust port)
sibling-calls it, and the compiled blob ends in a tail
`b.w <callee>` after frame teardown instead of stock's
`bl <callee>` + epilogue return. The runner abstracts a call
exit (BL/BLX) identically for stock and candidate, but a
non-call exit is not abstracted: the real callee body
executes from the image, with the caller's frame already
torn down. The sibling side (C twin resp. Rust port) passes
everywhere because it keeps a true BL.

Per record, from the pre-fix compiled blobs
(`p1l/blob-*-before.txt`, fn_diff's own compile path) and
the stock spans:

- **0x081cd8ec** (C twin, 2,788 B blob): the final
  `ext_08309260(...)` is followed only by the dead
  non-volatile frame reloads r4..r11 = *(_frame+988..1016),
  whose results are never used. Blob: `addw sp, sp, #0x804`;
  `pop.w {r4..fp, lr}`; `b.w 0x08309260` at 0x081ce35a.
  Stock: final `bl 0x08309260` at 0x081ce0d0, then epilogue.
  The P1-H stack-passed-argument sub-mechanism is EXCLUDED
  here: the callee 0x08309260 is a veneer (`push {r0}; ldr
  r0,[pc]; mov ip,r0; pop {r0}; bx ip`) taking register
  args only and reading no stack word. The defect is the
  bare sibcall itself (the tail branch executes the veneer
  and its real target instead of the modelled return).
- **0x081fd3f4** (C twin, 76 B blob): `return
  ext_08267b0a(...)` as the last action. Blob: `addw sp, sp,
  #0x804`; `pop {r4,r5,r6}`; `b.w 0x08267b0a`. Stock (48 B):
  builds the argument record on the stack (`strd r4,r3,
  [sp,#8]`; `strd r1,r2,[sp]`; `str r3,[sp,#0x14]`), then
  `bl 0x08267b0a`, then epilogue. The P1-H sub-mechanism
  holds in full: the callee is a parameter thunk whose
  first instructions read the stack-passed words back
  (`push {r4}; mov r2,r3; ldrd r4,r3,[sp,#8]; str r4,
  [sp,#0xc]; ldr r4,[sp,#4]; ...; b.w 0x08266ebc`), so with
  the frame torn down it reads caller-leftover stack.
- **0x0825a0fc** (C twin, 160 B blob): `return
  ext_08259ef4(...)` as the last action. Blob ends `b.w
  0x08259ef4` (0x0825a17e). Stock: `bl 0x08259ef4` at
  0x0825a13c with r1 = sp+4, then `add sp,#0x14; pop
  {r4,r5,pc}`. Sub-mechanism in pointer form: the callee
  receives a pointer into the wrapper's frame (the
  descriptor built at _frame+992, byte-stored at [sp,#0xb]
  in stock) and reads it during the call; the frame must
  stay live across a true BL.
- **0x081dd528** (Rust port, 368 B blob): the two early
  `return ext_081cd310(...)` sites (the val==0 site and the
  path_a site) merge into one shared epilogue ending
  `addw sp, sp, #0x804; pop.w {r8,sb,sl,fp}; pop.w
  {r4..r7,lr}; b.w 0x081cd310` at 0x081dd5be. Stock: both
  paths converge on a shared `bl 0x081cd310` at 0x081dd562
  followed by `add sp,#0x1c; pop {r4..r7,pc}`. The C twin's
  blob has the shared BL (0x081dd558) and passes. The long
  path's final call in the port was already a BL
  (0x081dd68a) and is untouched. Sub-mechanism (stack-passed
  argument) excluded: the callee takes register args only;
  the bare sibcall is the defect.

Minimized repro (all four): fn_diff corpus-a case all-zero
(r0..r3 = 0, zero formed image), run via `p1l/repro.py`
(production daemon for status; Python ground-truth read-out
for values, diagnosis only). Pre-fix → post-fix:

| addr | side | pre status | pre r0 (stock / side) | post status | post r0 |
|---|---|---|---|---|---|
| 0x081cd8ec | C | nonreturn (invalid insn) | 0x08339318 / fault | pass | 0x08339318 = stock = Rust |
| 0x081fd3f4 | C | fail (r0 differs) | 0xe777716f / 0x00000f40 | pass | 0xe777716f = stock = Rust |
| 0x0825a0fc | C | nonreturn (invalid insn) | 0x30003800 / fault | pass | 0x30003800 = stock = Rust |
| 0x081dd528 | Rust | fail (r0 differs) | 0x00000000 / 0xffffffff | pass | 0x00000000 = stock = C |

For 0x081dd528 the pre-fix Rust r0 0xffffffff is the real
callee 0x081cd310's own return on this input (its
`mov.w r0,#-1` arm), direct evidence the real callee body
executed instead of the modelled return.

## The fixes

C twins (P1-H form: make the post-call frame work real so
the frame stays live across the call and the compiler
cannot sibling-call it):

- `src/app/081c/app_fn_081cd8ec.c`: the eight post-call
  frame reloads after the final `ext_08309260` became
  `*(volatile uint32_t *)(_frame + N)` (988..1016), with a
  comment naming the reason. C blob 2,788 B → 2,804 B.
- `src/app/081f/app_fn_081fd3f4.c` and
  `src/app/0825/app_fn_0825a0fc.c`: these records' C sources
  of record had been removed from the tree (fn_diff recovers
  them from git history into the lz cache). The fixed twins
  are restored at the in-tree path fn_diff prefers,
  byte-identical to the recovered texts except the fix:
  the final return became `res = ext_...(...); (void)
  *(volatile uint32_t *)(_frame + 984)` (resp. +996)
  `; return res;`, with the reason in a comment. C blobs
  76 B → 76 B and 160 B → 164 B (fn_diff compile path).

Rust port (C twin byte-untouched):

- `src/rust/fn_081dd528.rs`: both early `ext_081cd310`
  return sites now bind the result, then take a volatile
  frame reload through the shared JD helper
  (`let _ = read_frame_word(frame, 996);`) before returning
  it, with comments naming the reason; a header note records
  the fix. Port blob 368 B → 360 B. No other site changed:
  the long path's final call was already a BL.

Untouched, per the triple-source diagnosis: the Rust ports
of the three C-defect records (BL exit in both geometries,
pass on every comparable case pre- and post-fix) and the C
twin of 0x081dd528 (shared BL, passes everywhere).

## Blob-exit verification (post-fix, `p1l/blob-*-after.txt`)

- 0x081cd8ec C: final call is `bl 0x08309260` (0x081ce3ae);
  no `b.w` to any callee remains (the one remaining b.w
  line in the disassembly is a literal-pool word
  mis-decoded as an instruction, present identically
  pre-fix).
- 0x081fd3f4 C: `bl 0x08267b0a` (0x081fd428) + epilogue; no
  tail branch.
- 0x0825a0fc C: `bl 0x08259ef4` (0x0825a178); no tail
  branch.
- 0x081dd528 Rust: no `b.w` to 0x081cd310 anywhere; the
  converged early sites and the final site call with BL
  (final at 0x081dd682 in the printed tail window; the
  branch list for the whole blob contains only internal
  short branches).

Asm checklist re-run for the affected path (each record's
final call exit): compiled candidate now exits the call via
BL to the single stock callee and returns via the epilogue,
matching the stock checklist row (exit form, callee,
no register-indirect transfer introduced, no literal pool
in span changed) — unchanged from the source render except
that the compiled exit form now matches it.

## Re-verification (fresh runs, this phase; `p1l/verify.py`)

Per record, P1-J recipe build (NY rs=o3, c=o2), production
Blood daemon, exactly the brief's acceptance — see the
verdict table above and `p1l/verify-*.json`:

- Relocated gate (oa_gate_driver.py at the P1-J cave):
  exact-hold for all four (comparable = baseline,
  failures 0, blocks full, tier C-semantic).
- Relocated fn_diff (oa_fn_diff.py at the cave, corpora
  a,b,c): IDENTICAL, divergent 0, joint_fail(a+b) = 0, all
  four.
- In-place gate (fw_opt_driver_rs.py at the entry):
  comparable = baseline, failures 0, blocks full, all four.
- In-place fn_diff (fn_diff_test.py): IDENTICAL, divergent
  0, joint_fail(a+b) = 0, all four.

Nothing pulled: all four records were proven and fixed.
Skipped: no survey of other records for the same class
(out of scope; the class is only visible in compiled blobs
or fn_diff, not in source-level audits).

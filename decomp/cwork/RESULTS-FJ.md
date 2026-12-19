# RESULTS-FJ — S865 tail: the three FI2 mechanism ceilings + the five signature records

Task FJ (2026-12-19). Verdicts in `adjudication-fj.json` (the parent
merges by ledger record-diff; the ledgers were not touched here).
Staged sources carry FG2-form proof headers. All figures are fresh
Task FJ chain runs unless a section says otherwise.

**Outcome: 5 promotions, 5 stays with every named signature convicted.**
S865 totals if the parent merges the payload as-is: **839 in C / 160 asm**
(834 + 5 promotions). The convertible remainder drops from 109 (FI2 §8)
to 104, and the by-design stay population drops from 4 to 2 (§2).

## 1. The twins (0x082f3308 / 0x082f359c) — PROMOTED; FI2's ceiling refuted

FI2 convicted a "frame-as-data" ceiling: the function reads the
abstracted callee ext_082f2d80's out-buffer back from its own frame;
a callee writes-model was the briefed fix. **The ceiling does not
exist.** Trace evidence (FJ probes): the bespoke case pokes the
stack-passed 5th argument (r5 = [sp, #0x80] at entry, poked to 3 at
VMA_STACK+0x8000). The poke lands for the original, but the candidate
renders the argument read as `_frame + FRAME_PAD` (gen_band's
caller-memory half, offsets 1024+, never seeded by the harness), so
the candidate's r5 stayed 0 and it ran the wrong (r5 == 0) arm
end-to-end. Decisive signature: the candidate's [sp+4] store carries
fp (0x100000, the first arm's value) where the original's carries
fp + 0x44 (0x100044, the second arm's). The buffer read-backs agree
offset-for-offset (all zero under the plain abstraction, both sides).
No writes-model was built.

Fix (reuse): the bespoke case now goes through the established
Task EI frame-poke conversion — `verify_ej._convert` applied inside
`_cases_stack_arg_fi2` (the case's absolute poke becomes
`frame_pokes={1024: 3}` for the candidate via
frame_poke.split_pokes/FramePoker; the original keeps the absolute
poke). Full chain, both twins: std PASS (128), gen 148, gen2 96,
bespoke 1 compared, zero failures, blocks 7/7. Staged at
`decomp/src/app/082f/app_fn_082f3308.c` and
`decomp/src/app/082f/app_fn_082f359c.c`.

Sweep (brief's follow-up): the twins were the ONLY records whose
bespoke cases carried an unconverted absolute entry-stack/frame
poke. The only other absolute stack poke in the builders (SP0−78 in
`_cases_08272e54`) belongs to a record in FP_RECORDS, so `_builder`
already converts its cases (promoted by FA at 159/159). Sweep
negative.

## 2. The fault-equivalence model (0x08342928 + census) — 3 PROMOTED

The stub (12 B): `strd r5, r4, [r3, #8]; mvn r3, #0xe; str r2, [r3]`
(store to 0xFFFFFFF1); `b .` (spin). **FI2's claim "faults on both
sides at the same store" was never probed and is not what the plain
harness does** (FJ probes): under the standard MEM_INVALID hook the
fault page 0xFFFFF000 IS demand-mapped (mem_map there succeeds),
the store lands (verified: word@0xFFFFFFF1 = entry r2), and both
sides spin to the instruction cap → "did not return" → all cases
skipped → INCONCLUSIVE. With the page REFUSED by the hook, the
store faults deterministically with UC_ERR_WRITE_UNMAPPED at the
store on both sides.

Model built (mechanism-checked, default-off, per-record declared —
the established registry pattern):

- `verify_dz.FAULT_EQ` registry naming (record → fault address +
  access, + `mixed` for the census records below).
- `ae2_probe._run_vma` gained a `fault_page=None` kwarg (default =
  old behaviour): the MEM_INVALID hook refuses the declared page
  for read/write accesses, records (access, addr), and on the
  resulting UcError returns the state snapshot via a new `_snap()`
  helper with the fault descriptor as the third return element.
- `ae2_probe.fault_check_vma(...)`: case generation copied verbatim
  from semantic_check_vma. A case compares when the original faults
  exactly at the declared (addr, access): the candidate must fault
  at the same (addr, access), neither side may complete, and the
  compared memory at the fault (scratch, RAM windows, written
  demand pages; stack excluded) must be identical. A candidate
  completing / not faulting / faulting elsewhere FAILS the case;
  an original completing FAILS (declaration false); originals
  faulting earlier at a different address are skipped. PASS needs
  ≥6 comparable cases.
- **Register/SP compare was removed from the gate on evidence:**
  at the fault, the candidate's machine r0 was 0x401 (its _frame
  zeroing-loop counter) vs the original's 0x7A (entry r0) — a
  compiled candidate's mid-function registers are compiler
  temporaries, not the function's logical registers, and its SP is
  its own prologue's. The gate pins the fault event + every
  pre-fault store. Documented in fault_check_vma's docstring, the
  FAULT_EQ registry comment, and the staged header.
- `verify_dz.run_unit` routes FAULT_EQ records' std verdict to
  fault_check_vma.
- ENTRY_REGS is load-bearing: the stub's strd stores the ENTRY
  r4/r5 as data, so 0x08342928 was added to `gen_band.ENTRY_REGS`
  (declaration in verify_ej.py next to FI's 0x0829AA14 one).
  **Negative control:** a candidate regenerated WITHOUT the
  declaration FAILS the fault check at case 0 (memory writes
  differ, low RAM window win_00000000) — the mechanism has teeth.

Stub chain: std PASS (fault check 128/128 compared, 0 skipped),
gen/gen2 0+0 compared with zero failures (inapplicable by design),
blocks 2/2. Staged at `decomp/src/app/0834/app_fn_08342928.c`
under the **fault-equivalence gate stated verbatim in its
header**.

Census (brief's follow-up): ledger grep for fault/non-return
shapes found exactly two kin records — the design stays
**0x08267dd4 (64 B)** and **0x08267e20 (70 B)**, fatal-error
handlers ending in the same `str` to 0xFFFFFFF1 + `b .`. Each
also has a **completing path** (`bl ext_081e4f7a; cbnz r0, fatal;
pop {...}; b.w 0x0826774c` — tail-branch out, completes under the
harness), so fault_check_vma gained a **mixed variant**
(`decl["mixed"]`): completing cases compare under the standard
state compare (class disagreement FAILs), faulting cases compare
as in the pure gate, and PASS requires ≥6 compared AND ≥1
fault-compared. Both handlers declared in FAULT_EQ
`{"addr": 0xFFFFFFF1, "access": "write", "mixed": True}`. Their
fatal records land at 0x14240558 (a compared RAM window) and the
[r2+0x14] read-modify-write (r2 = 0xE000ED00, the SCB) is
demand-paged identically both sides; their strd values are the
ARGUMENT registers (entry moves), so no ENTRY_REGS declaration
applies.

Both handlers: std PASS (128 fault-compared), gen 75 + gen2 34
compared zero failures (the corpora's callee-model variants
exercise the completing path), bespoke 2 cases (1 compared — the
completing path; 1 spin-coverage witness, skipped as a comparison
by design), blocks 4/4. The witness case pre-maps the fault page
by a poke so the store lands and both sides reach the spin block:
in the directed runner without the pre-map, the demand hook
faults at the store itself (the seeded page write wraps past
2^32 and raises inside the hook), so 0x08267e20's spin block was
covered by luck in the first chain run and 0x08267dd4's was not —
the witness makes it deterministic. Staged at
`decomp/src/app/0826/app_fn_08267dd4.c` and
`decomp/src/app/0826/app_fn_08267e20.c` under the **mixed
fault-equivalence gate stated verbatim in their headers**. The
FE by-design stay population drops from 4 to 2 (0x08305330
FP-protocol signature, 0x0827a380 throughput stay).

Other census grep hits are not this shape: 0x0831841a /
0x08318558 are candidate-fault divergences, 0x082505ac is a
fragment non-return. Not adjudicated here.

## 3. The five signature records

### 3.1 0x082eddb8 — stays; generator convicted + fixed, record ceiling refined

The function calls its own entry at four sites (0x082edfe2,
0x082ee018, 0x082ee10a, 0x082ee148). Pre-fix candidate looped past
a 20,000,000 cap because gen_band rendered the self-calls as
`ext_082eddb8`, handing them to the harness callee abstraction,
which returns without executing them — the recursion's side
effects never happened (321 entry re-entries in 3M instructions
vs the original's 3 entries, completing in 9,912). **Fixed in
gen_band** (sim bl/blx-imm and tail_exit, nat call()): a call or
tail branch to the function's own entry now renders a real
recursive call to the candidate itself.

Post-fix the candidate recurses for real but still does not
terminate: entry traces show level-2 entry registers identical
on both sides (r2 0x18000400, r3 0x1800011d), then the original
tail-recurses from structure data (r3 = 0x300001e8) while the
candidate re-takes the arithmetic path with r2 halved per level
(0x18000400 → 0x0c000200 → 0x06000100 …), 321 entries vs 3. The
recursion carries three stack-passed arguments (call sites store
[sp], [sp+4], [sp+8]; the entry block reads four stack words at
_frame+1024..+1036) that the generated candidate's four-register
signature cannot pass: the callee reads them from its
caller-memory frame half, which a real recursive C call does not
populate from the caller's modelled outgoing-arg stores. Fresh
figures under the fixed generator: std INCONCLUSIVE (case 0),
gen case 0 the same, blocks 51/60. Ceiling: a recursion
trampoline in the sim backend (shared _frame + explicit return
stack), or an execute-the-original call model for self-calls.

Sweep: 33 ledger records contain a self-call; the only promoted
one (0x081ca180, hand-written AE2 conversion) is not a gen_band
candidate and is unaffected; the twins' post-fix chain re-run is
identical (PASS, 7/7). For non-self-call functions the generator
change is inert by construction (the new branch fires only when
the target equals the function's own entry).

### 3.2 0x082ecf3c — stays (coverage); non-return convicted as a cap artefact

Measured: generic case 2 needs ~291,913 instructions on the
original and ~490,339 on the candidate (1.68×), so the candidate
crossed the 300,000 directed cap while the original barely fit
it; std failed at case 7 under the 40,000 default and at case
58 under 300,000; generic case 31 is the long tail (original
completes within 3,000,000, candidate needs ~3,881,503,
comparison identical when both complete). Declared per-record
caps in verify_ej.py (the Task DW mechanisms): STD_CAPS
3,000,000 + CAPS 6,000,000. Fresh full chain under the
declarations: std PASS (101 compared), gen 128 + gen2 82
compared, zero failures — every case that completes compares
identical; the candidate is slower, not wrong. Blocks 78/89:
the 11 uncovered blocks are deep data-dependent paths (byte
table indexed by a computed difference, list walks through the
[sp+0x70]/[sp+0x74] pointer slots, a callee-result == 2 arm).
Ceiling: formed steering (the mining class) for those blocks.

### 3.3 0x0829faa4 — stays (coverage); both signatures convicted

(1) std case 60 non-return = cap artefact (original completes
within 40,000; candidate needs the 300,000 tier; completed
comparison identical). STD_CAPS 300,000 declared; std now PASSes
(127 compared). (2) Generic case 97's scratch divergence = a
never-comparable corpus artefact, proven by traces: the two
sides' write streams over compared memory are identical for all
699 writes except #65, a halfword store to 0x30002941 (original
0x2500, candidate 0x90f5) whose value is loaded through a
pointer chain ending at a word read from a seeded demand page
(0xc5e1c887) equal to 0x0829fbc6 — inside the function's own
span; both sides load the halfword at 0x0829fbc6, the original
reading its own instruction bytes, the candidate its own
compiled bytes. GEN_DROP {"gen": (97,)} declared with the
evidence (the Task ES never-comparable class); gen then
compares 147 + gen2 96, zero failures. Blocks 47/55: a
buffer-release cluster gated on r8 reaching 0x0829fc94, and two
assertion arms (0x0829fb3a, 0x0829fb62) calling the fatal
handler 0x08267dd4 (promoted in §2) with line numbers
0x747/0x753. Ceiling: formed steering for the r8 cluster;
for the assert arms, steering that violates the guarded
invariants or a dead-arm proof.

### 3.4 0x08213c24 — stays (coverage); signature convicted, std slot model built

std case 5's r5/r6 diff is the saved-register slot clobber,
proven by stack-write traces: the function takes r5 = its own
[sp+0x18] buffer address (the abstracted entry callees return
it unchanged) and its field writes [r5+0xc] (byte 0xd6,
0x08213f5c), [r5+0xe] (byte 0x02, 0x08213f94), [r5+0x10] (word
0x3f746e02, 0x08213f7e) land exactly on its saved r5/r6 slots,
so its exit registers are the clobbered pops (0x300200d6 /
0x3f746e02) while the candidate's are ABI-restored entry
values. The candidate's _frame model reproduces the overwrites
at the matching model offsets (_frame+992+0xc = its saved-r5
image at +1004) — only the compiled ABI epilogue discards
them. Task ES's saved-slot model existed for the directed
corpora only; **FJ extends it to the std corpus**
(ae2_probe.semantic_check_vma `saved_push` parameter +
`_slot_explains_std`, the identical predicate; verify_dz
SAVED_SLOT declaration). Fresh chain: std PASS (128 compared,
case 5 explained), gen 148 + gen2 96 zero failures, bespoke 1
compared (the a0 = 0 entry-assert case). Blocks 38/74: the 36
uncovered blocks are the second-half paths (0x08213da2
alternate flow, the 0x08213e00–0x08213e92 region, the
0x08213f34 loop's alternate arms). Ceiling: formed steering.

### 3.5 0x082dbc14 — stays (coverage); both signatures convicted (same class)

Generic corpus 2 case 49 reproduced: the only gated diff is
r9 (sb) — original 0x31bb36c2 vs candidate 0x30000124 (entry
value, ABI-restored); the original's exit r9 equals the word
at its saved-sb slot (0x20007ff0, the ninth slot of the entry
push {r4–r8, sb, sl, fp, lr}) in its final stack image. The
std signature (case 12, r4) is the same class on r4. Declared
under SAVED_SLOT (ES directed model + FJ std extension).
Fresh chain: std PASS (80 compared; model explains cases 12,
33, 112), gen 116 + gen2 57 zero failures (gen2 case 49
explained by the directed slot model). Blocks 51/77: the 26
uncovered blocks (0x082dbe52–0x082dbf32 region,
0x082dc078/0x082dc08a/0x082dc1a8) need formed steering.

## 4. Item 4 (completion-class stays) — not attempted

The queue did not clear early: items 1–3 consumed the session
(two chain runs at 3M/6M caps alone took ~60 minutes of wall
time). 0x0826e178, 0x082686a4, 0x082dfdf4 and the
coverage-partial list keep their FI2 figures and ceilings,
unchanged. No verdicts were written for them.

## 5. Tool changes (all in the working tree, uncommitted)

- `verify_ej.py`: twins' bespoke case via `_convert` (+ rewritten
  diagnosis comment); ENTRY_REGS += 0x08342928; HAND/BUILDERS for
  0x08267dd4 / 0x08267e20 (completing-path case + spin-coverage
  witness) and 0x08213c24 (a0 = 0 entry-assert case); STD_CAPS
  0x082ecf3c = 3,000,000, CAPS 0x082ecf3c = 6,000,000, STD_CAPS
  0x0829faa4 = 300,000; GEN_DROP 0x0829faa4 {"gen": (97,)};
  SAVED_SLOT += 0x08213c24, 0x082dbc14 — every declaration with
  its evidence comment.
- `verify_dz.py`: FAULT_EQ registry (stub + the two mixed
  handler declarations); run_unit routes FAULT_EQ std verdicts
  to fault_check_vma and passes `saved_push` to
  semantic_check_vma; SAVED_SLOT comment updated.
- `ae2_probe.py`: `_run_vma` fault_page kwarg + `_snap()` helper
  + third return element; `fault_check_vma` (pure + mixed);
  `semantic_check_vma` saved_push parameter + `_slot_explains_std`.
- `gen_band.py`: self-call / self-tail-branch renders a real
  recursive call (sim bl/blx-imm, sim tail_exit, nat call()).
- New: `stage_fj.py` (FJ staging helper), `fj_probe_nonreturn.py`
  (cap-escalation probe; its std-case generation replicates
  semantic_check_vma's master-draw sequence exactly).

## 6. Regression sweeps

- Twins re-run post-gen_band-fix: identical PASS (7/7).
- 0x082f359c re-run post-semantic_check_vma change: identical
  PASS (7/7); undeclared records see `saved_push=None` (inert).
- The pre-existing SAVED_SLOT record 0x08248a44 now also
  receives saved_push on its std check; the extension only
  fires on failures the predicate explains, so it cannot turn
  its standing PASS into a FAIL.
- FAULT_EQ routing touches only declared records; all other
  std verdicts take the unchanged semantic_check_vma path.

## 7. Deliverables

- `decomp/cwork/adjudication-fj.json` — 10 entries (5 PROMOTE,
  5 stays), each with the raw chain entry + task / fe_class /
  verdict (+ source on promotions).
- Staged sources (syntax-checked, symbol defined):
  `decomp/src/app/082f/app_fn_082f3308.c`,
  `decomp/src/app/082f/app_fn_082f359c.c`,
  `decomp/src/app/0834/app_fn_08342928.c`,
  `decomp/src/app/0826/app_fn_08267dd4.c`,
  `decomp/src/app/0826/app_fn_08267e20.c`.
- This file. Both files mirrored to the work tree's
  `decomp/cwork/`.

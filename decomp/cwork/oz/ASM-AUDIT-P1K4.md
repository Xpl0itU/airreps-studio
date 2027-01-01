# ASM-AUDIT-P1K4 — static triple-source audit, OZ Phase 1-J4 Block-4 shard 4 (60 records)

Date: 2027-01-01. Auditor: OZ Phase 1-K4 worker (asm + blob leg). AUDIT ONLY — nothing fixed.

## Population

The 60 records gated in Phase 1-J4 (`decomp/cwork/oz/p1j4/ext-assignment-shard4.json`,
verdicts in RESULTS-OZ-P1J4.md: 44 gate-PASS, 16 gate-FAIL), audited at the
committed state of branch `oz-expansion` @ e5822ed7f (the state P1-J4 gated).
Worktree note: no tracked deletions or modifications were present at audit
start (only untracked scratch directories, incl. sibling phases' work);
nothing needed restoring and nothing tracked was touched.

## Method

Replicates ASM-AUDIT-P1K.md / ASM-AUDIT-P1K2.md / ASM-AUDIT-P1K3.md exactly,
including the compiled-blob sibcall leg for both blobs:

- Stock image: `~/workspace/airreps/firmware/unpacked_V310.1.865.10_fota.bin.raw`
  (stock S865 V310.1.865.10), flash base of raw 0 = `0x08122000`.
- Disassembly: Capstone 5.0.7 (`decomp-tools` venv), `CS_ARCH_ARM`,
  `CS_MODE_THUMB | CS_MODE_MCLASS`, linear sweep over exactly the census
  span (`census_span_B` from `oz-worklist-measured.csv`). All 60 spans
  swept to exactly their census size. Literal-pool targets resolved
  against the image and the pool word values read out.
- Sources checked against the ASM checklist (never against each other):
  C twin and Rust port as cited per record in the P1-J4 fn_diff artefacts
  (`p1j4/fndiff-*.json` `record.c_src` / `record.rs_src`). Every record
  in this shard has both a C twin and a Rust port.
- Checklist per record: (a) every exit — return vs tail branch/call +
  target; (b) TBB/TBH dispatch tables — location, length, data-not-code;
  (c) register-indirect branches/calls + register provenance;
  (d) literal-pool loads + constants carried (incl. data-flow provenance
  of loaded/computed values); (e) direct callee set.
- Blob leg: each C twin and each Rust port compiled through fn_diff's own
  compile path (`compile_candidates`, gcc13@-Os for C) and the compiled
  blob's exit form recorded — specifically whether a blob exits by a tail
  branch to a callee with SP restored early (the compiled-sibcall class,
  invisible at source level). Every candidate from the last-branch
  classifier and from a second sweep (any `pop {…, lr}` / SP-restore +
  `b.w` to a stock callee, on any path) was hand-verified; literal-pool
  bytes after a blob's final return are not code and were excluded by
  hand wherever a candidate branch fell in that region (false positives
  so excluded: 0x0825319c C, 0x0828e3dc C, 0x08296b54 C).
- Joint-fail leg: for the 14 P1-J4 FAILs with joint_ab > 0 or a joint
  gate case, the fn_diff corpora a+b were re-run through the P1-J4
  relocation setup (`joint_detail.py`) to name every joint-fail case
  with its detail string. All 14 records' P1-J4 tallies reproduced
  exactly (97 / 230 / 10 / 131 / 233 / 214 / 229 / 233 / 210 / 43 / 9 /
  233 / 4 / 1).
- Git leg: `git log` on this branch (`main..HEAD`) and full history for
  the twelve joint-fail records' sources, and `decomp/ledger.json` (§7).
- Extraction: `asm-audit-p1k4-scratch/audit_p1k2.py` (sweep + checklist,
  adapted from the P1-K3 script), `blob_p1k2.py` (C + Rust blob compile +
  exit form), `compare2.py` (numeric-normalised callee/pool comparison),
  `sibscan.py` (any-path sibcall sweep), `joint_detail.py`; per-record
  listings `dis_*.txt` / `blob_*.txt` / `rblob_*.txt`, machine checklist
  `checklist.json`, blob exits `blob.json`. Every FINDING below was
  hand-verified against the raw disassembly before being written down.

Runner-model fact used throughout (RESULTS-OZ-P1H, proven from the
bytes): the runner abstracts a call exit (BL/BLX) identically for stock
and candidate (modelled return), while a NON-call exit (a tail branch)
is NOT abstracted — the target body executes from the stock image with
SP at the value the branching code left. Two defect shapes follow:
a candidate that DROPS a stock tail call never executes a body stock
executes; a candidate whose compiled form SIBCALLS a call stock makes
by BL executes the real callee with SP restored to the record's entry
value, so any stack-passed argument the callee reads lands on
caller-leftover stack. Both shapes were invisible under the pre-repair
runner, which abstracted tail arrivals.

## Headline result

- Source level: 48 of 60 C twins and 48 of 60 Rust ports CLEAN. Callee
  sets and literal-pool constants match the asm in every record except
  the FINDING records of §2–§3 and the named non-findings of §5
  (one TBB table word, three stack-passed-argument drops, one
  constant carried as a stack argument).
- Twelve source-level FINDING records, each against BOTH sources of
  its record: ten drop a stock tail exit (checklist (a)/(c), §2) —
  0x081d6a90, 0x08202eb8, 0x08204fc4, 0x0822ba44, 0x08255fd8,
  0x0825d288, 0x082603a0, 0x082867b0, 0x082954dc, 0x081d4440 — plus
  0x082de898, a gate-PASS record whose dropped tail is a memset whose
  fill byte is 0 over the harness's zeroed windows (§2.11); and
  0x0836173c substitutes the full tag byte for the masked byte stock
  carries into its walk loop (checklist (d)-provenance, §3).
- Blob leg: 9 records carry a hand-verified compiled-sibcall exit in
  at least one blob. Four are defects that explain gate FAILs (§4):
  0x081dc1c0, 0x0826c8e8 and 0x082d09dc in BOTH blobs, 0x082075e8 in
  the C blob only. Three ride on records already convicted at source
  level (0x081d6a90, 0x082954dc, 0x081d4440 — §4.4). Two sit on
  gate-PASS records and reproduce stock's own tail form or a
  non-divergent path (0x082454dc, 0x08204fc4 C blob — §5 notes).
- Dispatch tables: one TBB (0x082c2154, `[pc, r3]`, table word is
  data, CLEAN in both sources, §5 note 1). No TBH exists in any span.
  Register-indirect transfers: three call sites (0x081cc874 `blx sb`;
  0x082030dc `blx r3` ×2), all CLEAN in both sources (§5 note 2), and
  one register-indirect TAIL call (0x08202eb8 `bx r3`, §2.2 — a
  FINDING, not a note).
- All 16 P1-J4 gate FAILs are addressed by the asm leg (§6): 15 are
  genuine defects (10 shared source-level tail-class, 1 shared
  source-level counter-provenance, 4 compiled-sibcall — of which one
  is C-blob-only and was P1-J4's C-twin-only record), 1 is a
  testability collapse with no asm-visible defect
  (0x08353534, confirmed as classified), and 2 of P1-J4's classes do
  not survive as stated: 0x081d4440 is reclassified from testability
  to a genuine shared tail-drop defect (§2.10), and 0x0836173c is
  reclassified from "C defect" (gate legs pass) to a genuine shared
  source-level defect with the mechanism named (§3). No FAIL in this
  shard is a formed-state artefact of the P1-K2/K3 shape.
- The twelve "baseline no longer reproduces" records are a DEFECT
  class, not a baseline-staleness class: no source or ledger change
  on this branch touches them (§7); nine carry source-level tail
  defects that were present when their baselines were recorded, and
  three are the compiled-sibcall class in both blobs. The baselines
  were all measured under the pre-repair fw-opt runner (tail
  arrivals abstracted); the runner repairs since (Task OS tail-exec,
  formed-state modelling) are what surfaced them. Same answer as
  P1-K3 §7 for its four, derived independently for these twelve.

## §2 — FINDING (a): stock tail exits dropped at the exit (C and Rust)

Common shape: stock restores its frame (`pop.w {…, lr}` or the
`ldr lr, [sp], #4` form), sets the tail callee's argument registers,
and exits `b.w <target>`. Both sources of each record render the
path as a plain return — in most cases returning the tail call's
first argument or the preceding call's result — and no
`ext_<target>` exists in either source's code (occurrences in
gen_band header comments are the quoted stock disassembly, not
calls). Under tail-exec the stock callee body executes and its
result (and writes) replace the returned value; the candidates
never call it. This is the original NX tail class in the C twins,
inherited identically by the ports.

### §2.1 0x081d6a90 — span 118 B — tail to 0x81d6a4c

Stock is a straight chain of 27 BL calls, each receiving the
previous result in r0 (all 27 reproduced verbatim by both sources),
then `pop.w {r3, lr}` @0x081d6afe and exit `b.w 0x81d6a4c`
@0x081d6b02 — a tail call into the neighbouring log/init function
(r0 = the chain's last result, r3 = the restored entry a3).
**FINDING — C:** item (a). The twin ends `return v;` after the
27th call. No `ext_081d6a4c` exists.
**FINDING — Rust:** item (a), same evidence; the port returns `v`.
Both compiled blobs additionally sibcall the 27th call
(0x81d5eb8, §4.4), but the joint signature is the dropped tail:
every comparable case in both corpora (97 joint) fails
`r0 differs` for both legs — the stock return is the tail
callee's result, the candidates return the chain's last result.

### §2.2 0x08202eb8 — span 56 B — register-indirect tail `bx r3` to word[result+0x14]

Stock: two modelled calls (0x830a0c0, log veneer 0x8309260), a
byte-table read (pool table base 0x0830FDD3, index = a1 & 0xFF ≤ 4,
else value 0), then `bl 0x8202d60` @0x08202eda. If that returns 0,
or word[result+0x14] is 0, the record returns by `pop {r4, pc}`
@0x08202eee. Otherwise `pop.w {r4, lr}` @0x08202ee8 and exit
`bx r3` @0x08202eec, where r3 = word[result+0x14] — a
register-indirect TAIL call (the shard's only one; the worklist
flags this record `tail_unknown = yes`) with r0 = the table byte,
r1 = 0.
**FINDING — C:** items (a)+(c). The twin reproduces every step
through the two zero tests and then `return val;`. The `bx r3`
transfer and its target provenance (word at result+0x14) are
absent; the function pointer is never called.
**FINDING — Rust:** items (a)+(c), same evidence; the port
returns `value`.
Gate signature fits: comparable collapses (gate 0/80, fn_diff
1/79 + 10/130 — most cases are non-comparable because the stock
side tail-executes through a formed pointer), and the 10 joint
cases fail across registers and memory (`r0 differs` ×5,
`r6 differs` ×2, `r5 differs`, `r4 differs`, one
`memory writes differ (['win_00000000'])`) — exactly the
clobber/write footprint of a real callee the candidates skip.

### §2.3 0x08204fc4 — span 144 B — second exit tail to 0x81fa474 dropped

Stock has two tail exits. The early exit (byte at pool
0x14232515 nonzero) tail-calls the log veneer: `pop.w {r3, r4,
r5, lr}` @0x08204fcc, `b.w 0x8309260` @0x08204fd6 — both sources
carry this call (as a BL return-form; §5 note 4). The main exit,
after the seven registration calls, is `pop.w {r3, r4, r5, lr}`
@0x08205048, r1 = pool 0x14207088, r0 = 0x13, `b.w 0x81fa474`
@0x08205050.
**FINDING — C:** item (a). The twin performs every registration
call and returns. No `ext_081fa474` exists; the pool constant
0x14207088 (the tail call's r1) is likewise absent — the
compare leg's one `miss_pool 0x14207088` for this record is
this tail argument, not a dropped data constant.
**FINDING — Rust:** item (a), same evidence.
Gate signature fits: corpus a barely reaches the main path
(6 comparable, 1 joint); corpus b formed cases take it and all
130 fail `r0 differs` for both legs (131 joint total).

### §2.4 0x0822ba44 — span 82 B — main-exit tail to 0x822b738

Stock: guarded log call and two 0x822b478 / 0x822b99c calls
(all reproduced), then the main exit sets r1 = r5, r0 = r4,
restores the frame (`add sp, #8` @0x0822ba72, `pop.w {r4, r5,
r6, lr}` @0x0822ba74) and exits `b.w 0x822b738` @0x0822ba78.
**FINDING — C:** item (a). The twin returns after the log call.
No `ext_0822b738` exists.
**FINDING — Rust:** item (a), same evidence.
Gate signature fits exactly: every comparable case in both
corpora (233 joint) fails `r0 differs` for both legs.

### §2.5 0x08255fd8 — span 78 B — both non-return exits are dropped tails

Stock exits three ways: `pop {r4, r5, r6, pc}` @0x08256024 when
the state byte is 6; and two tails — `pop.w {r4, r5, r6, lr}`
@0x08256004, r1 = 0xC, r0 = r2 (= 0), `b.w 0x8255ca0`
@0x0825600c (state ≤ 2 path), and `pop.w {r4, r5, r6, lr}`
@0x0825601c, r0 = r5, `b.w 0x8256e10` @0x08256020 (state 3–5
path).
**FINDING — C:** item (a), both tails. The twin renders the two
paths as plain returns. Neither `ext_08255ca0` nor
`ext_08256e10` exists.
**FINDING — Rust:** item (a), same evidence in
`state_byte_clamp_transition__08255fd8.rs`.
Gate signature fits: all 214 joint cases fail `r0 differs` for
both legs (the state-6 return path is the only one the
candidates get right, and it is the minority path in both
corpora).

### §2.6 0x0825d288 — span 68 B — tail to 0x8244074 on the r4≠0 path

Stock: mode-byte guards, log call, three calls (0x8240ac4,
0x8240e98, 0x825d1f0 — all reproduced with their arguments),
then if r4 == 0 a plain return; else r1 = 0, `pop.w {r4, lr}`
@0x0825d2c2, r0 = r1 (= 0), exit `b.w 0x8244074` @0x0825d2c8.
**FINDING — C:** item (a). The twin makes the three calls and
returns. No `ext_08244074` exists.
**FINDING — Rust:** item (a), same evidence in
`apply_mode_change__0825d288.rs`.
Gate signature fits and is distinctive: all 229 joint cases
fail `memory writes differ (['win_00000000'])` — the tail
callee (a push/pop helper that calls 0x8309830 and writes
through the record's pointers) writes memory in the stock
runs; the candidates never call it, so the writes never happen.

### §2.7 0x082603a0 — span 72 B — tail to 0x81fa474; plus a dropped stack argument

Stock: two log calls, a call to 0x8309920 with a stack-passed
argument (pool word 0x0825F9B1 — a code address — stored at
[sp] @0x082603be), stores of that call's result to pool
0x1423B3D8, two more calls, then r1 = pool 0x14208150,
r0 = 0x31, frame teardown (`add sp, #0xc` @0x082603de,
`ldr lr, [sp], #4` @0x082603e0) and exit `b.w 0x81fa474`
@0x082603e4 — the same callee as §2.3's dropped tail.
**FINDING — C:** item (a). The twin returns after the last BL.
No `ext_081fa474` exists, and the tail's r1 constant 0x14208150
is absent (compare leg `miss_pool 0x14208150` — the tail
argument again). Secondary, item (d): the 0x8309920 call's
stack-passed argument 0x0825F9B1 is also dropped — the twin
calls `ext_08309920(0x08317FDB, 0x1770, 0, 0)` with no fifth
argument (compare leg `miss_pool 0x825f9b1`).
**FINDING — Rust:** items (a)+(d), same evidence.
Gate signature fits the tail drop: all 233 joint cases fail
`r0 differs` for both legs (the tail callee's result replaces
0x31 as the return value).

### §2.8 0x082867b0 — span 98 B — main-exit tail to 0x8286768

Stock: two guarded log calls (0x81fc7fc), the 0x81fc310 log
call, calls to 0x8281ef2 and 0x8281eba (all reproduced), then
r0 = r4, frame teardown (`add sp, #0xc` @0x08286808,
`pop.w {r4, r5, lr}` @0x0828680a) and exit `b.w 0x8286768`
@0x0828680e — a tail call into the neighbouring AWS-cluster
helper with the record's own a0.
**FINDING — C:** item (a). The twin returns the 0x8281eba
result. No `ext_08286768` exists.
**FINDING — Rust:** item (a), same evidence.
Gate signature fits with a named reason for its small size:
the tail callee returns its argument unchanged on its common
path, so most cases agree by accident; the 43 joint cases
(1 corpus-a steering case `joint@082867b6:ptr(arg0)+0=0x0`,
42 corpus-b cases, all `r0 differs` for both legs) are the
cases where the callee's own branches (a0 == 0 log path,
[a0+8] chain) change the result or the state the result
follows.

### §2.9 0x082954dc — span 66 B — tail to 0x82832ec (the NE handover-cluster record)

Stock: calls 0x82832d0, 0x82950f2, 0x8277480, the conditional
0x82954b4, a byte store to pool 0x1424193C+8, and the closing
log call 0x81fc310 (all reproduced, argument by argument, by
both sources — hand-verified, including the ite select on the
0x82950f2 result and the 0x34/0x38 branch), then
`pop.w {r3, r4, r5, lr}` @0x08295516 and exit
`b.w 0x82832ec` @0x0829551a, with r3 = r4 = the entry code and
r0/r1/r2 left by the log call. 0x82832ec is the cluster's
lock-state reader: it returns word[pool 0x1424142C-side global]
in r0, tail-branching to 0x81fc658 when that word is nonzero,
else `bx lr`.
**FINDING — C:** item (a). The gen_band twin ends
`return r0;` after the log call (the 0x82832ec reference in
its file is the header's quoted stock disassembly, not a
call). The tail call is dropped; the returned value is the
log call's result, not the lock reader's.
**FINDING — Rust:** item (a), same evidence. The NE-T1/T3
port ends `unsafe { ext_081fc310(LOG_TAG_BASE, LOG_ID, 1,
code) }` as its return expression.
Both compiled blobs additionally sibcall the log call itself
(§4.4), but the joint signature is the dropped tail: the 9
comparable joint cases (of 233 — the rest are non-comparable
because the stock side's tail execution depends on the
cluster global the formed corpora do not initialise) all fail
`r0 differs` for both legs.
History leg (evidence checked, not taken as a verdict): this
record is one of Task NE's handover-cluster keeps. Its ledger
standing (Task NE-T3, 2026-12-29: 104 comparable, 0 failures,
blocks 4/4) was measured on the fw-opt route — the pre-repair
runner, under which the dropped tail was abstracted. The NX
audit's cluster leg (RESULTS-NX §M1 leg 2: 2,400 joint steps,
0 divergences) states its own bound in the same breath:
"out-of-span callees are modelled (the runner abstraction of
§1.1 bounds this leg too)" — the tail callee is out-of-span
and modelled there, so that leg could not see the drop
either. No prior verdict exercised this exit under tail-exec;
the P1-J4 failure is the first that could.

### §2.10 0x081d4440 — span 126 B — one of two tail exits dropped (reclassified from testability)

Stock exits: a plain return (`pop {r4, r5, pc}` @0x081d44bc,
shared tail block), a tail call `b.w 0x81d40b0` @0x081d449e
on the a0∈{3,4} path (r0 = 0 — both sources carry this call,
as `return ext_081d40b0(0, …)`), and a tail call
`b.w 0x81dd85c` @0x081d4480 on the a0 == 5 path: after the BL
call to 0x830a300 @0x081d4476, frame teardown
(`add sp, #0xc`, `pop.w {r4, r5, lr}` @0x081d447a–7c) and the
branch, with r0 = the 0x830a300 result.
**FINDING — C:** item (a), the 0x81dd85c exit only. On the
a0 == 5 path with both guards set (byte 0x14209B0A ≠ 0,
halfword at 0x14209E70+4 ≠ 0) and the first call's result
v == 0, the twin ends `return ext_0830a300(…);`. No
`ext_081dd85c` exists.
**FINDING — Rust:** item (a), same evidence.
The record's entire failure is this one path, and the joint
leg names it exactly: the single joint case is
`joint@081d4470:arg0=0x5,glob0x14209b0a=0x1,glob0x14209e74=0x1,ret0x81d341c=0x0`
— a0 = 5, both guards on, v = 0 — failing for both legs as a
candidate nonreturn fault (the candidate side's compiled
sibcall of the 0x830a300 call, §4.4, executes the real body
on this path while the stock side tail-executes 0x81dd85c).
The gate's drops (comparable 121/122, blocks 12/13) are this
same case and the tail block it alone reaches. P1-J4's
testability class does not survive the asm leg: there is a
named source defect on the only failing path. The remaining
coverage shape (0 failures anywhere else, fn_diff IDENTICAL)
is what made it look like testability.

### §2.11 0x082de898 — span 314 B — gate-PASS, latent: dropped memset tail

Stock's final exit: after the last BL (log veneer 0x8309200
@0x082de9be), r0 = pool 0x142453B4, r2 = 0x50, r1 = 0, frame
teardown (`add sp, #0x14` @0x082de9c8, `pop.w {r4, r5, r6,
r7, r8, sb, sl, fp, lr}` @0x082de9ca) and `b.w 0x82665c0`
@0x082de9ce. 0x82665c0 is the image's memset: it splats the
byte in r1 across 0x50 bytes at r0 and returns r0 (verified
from its body: byte-expand @0x82665ca–d2, fill loop at
0x82665ee, `pop.w {r0, lr}; bx lr` @0x082665d6–da preserving
r0).
**FINDING — C:** item (a). The twin ends
`return 0x142453B4u;` — it returns the memset's first
argument as if it were the result and never performs the
fill. No `ext_082665c0` exists.
**FINDING — Rust:** item (a), same evidence; the port ends
with the literal `0x142453B4`.
Why the gate passes (44-PASS side, named so the fix round
does not mistake this for a gate contradiction): the fill
byte is r1 = 0 and the harness's compared RAM windows are
zero-initialised, so stock's 80 zero-byte writes at
0x142453B4 are observationally identical to no writes on
every gated case (gate 28/28, fn_diff IDENTICAL, joint 0).
On real hardware that buffer is a live global; a stale
non-zero buffer would survive in the candidates where stock
clears it. Genuine defect, gate-invisible by construction.

## §3 — FINDING (d): 0x0836173c (C and Rust) — walk-loop counter initialised from the unmasked tag byte

Span 82 B, no callees, no literal pool — a pure predicate over
the structure at a0. Stock: if (byte & 6) == 6 return 1; if
(byte & 0x11) != 0, a short path over words at a0+0xE0 / a0+8 /
a0+0xC (both sources reproduce it exactly). The remaining path
— (byte & 0x11) == 0 — enters the walk loop at 0x08361764 with
r3 holding the result of `ands r3, r3, #0x11` @0x08361748,
i.e. r3 == 0 exactly on the only path that reaches the loop.
The loop compares the node count (byte at p1+6, p1 =
word[a0+0x234]) against `uxtb r3` each iteration, increments
r3 by 1, advances cur = word[cur+0x238], and clears the
return flag when a visited node's byte at cur+1 is even.
**FINDING — C:** item (d) provenance. The twin initialises
the loop counter from the full tag byte (`uint32_t i = b;`)
and compares `cnt <= (i & 0xFF)`. For any tag with bits
outside 0x11 set (e.g. 0x40, 0x80) stock walks from 0 while
the twin starts at the tag value: it walks fewer nodes
(max(0, cnt − tag) instead of cnt) and returns 1 without
visiting any node whenever cnt ≤ tag.
**FINDING — Rust:** item (d), same evidence
(`let mut index = tag;`).
Gate signature fits: the gate corpus never builds the walk
structure (54/54, exact_hold True, blocks 11/11); fn_diff
corpus b formed cases do, and the 4 joint cases —
`b-arg0-0`, `b-gradptr-a0-20`, `b-gradptr-a2-1`,
`b-gradptr-a2-4`, all `r0 differs` for both legs — are
exactly the formed cases that reach the loop with a tag
whose high bits truncate the walk. This is NOT the P1-K2/K3
formed-state artefact shape: those records had no asm-visible
defect and a return that was a pure function of a modelled
word; here the asm leg convicts the counter's provenance
directly from the stock bytes. P1-J4's "C defect" class
stands, with the mechanism now named.

## §4 — Blob leg: compiled-sibcall defects (source level CLEAN unless noted)

Mechanism (all four records): the source ends in
`return ext_<final>(…)`, stock makes that call by BL and
returns, and the compiled blob instead restores SP early and
tail-branches. Under the runner the BL is abstracted
(modelled return) for stock, while the candidate's tail
branch executes the real callee body with SP at the record's
entry value. Where the callee (or the body behind a veneer)
reads a stack-passed argument or otherwise depends on the
call-frame SP, the candidate diverges or faults. Source
level, every one of these records matches the asm on
(a)–(e) — the defect exists only in the compiled form (the
Phase 1-H / P1-K2 §3 / P1-K3 §4 class).

### §4.1 0x081dc1c0 — sibcall in BOTH blobs (final log call)

Source level CLEAN in both sources — hand-verified in full:
the (t−1) select with its IT pair, the smulbb product and
its +3 bias, the sxth pack, both stores through G =
0x1420A75C, and the final log call's register arguments
(r0 = 0x08338DBC, r1 = 0x0600F35F, r2 = 2, r3 = byte[G+2]).
Stock makes that call by BL: `bl 0x8309260` @0x081dc20e,
then `add sp, #8; pop {r4, pc}`.
Both compiled blobs exit it by sibling call: C blob
`pop.w {r4, r5, r6, lr}` @blob 0x081dc222, arg reloads, then
`b.w 0x8309260` @0x081dc22e; Rust blob
`pop.w {r4, r5, r6, r7, lr}` @rblob 0x081dc234,
`b.w 0x8309260` @0x081dc238. 0x8309260 is a veneer
(`push {r0}; ldr r0, [pc, #8]; mov ip, r0; pop {r0}; bx ip`),
so the candidate executes the real log body behind it with
entry SP. Gate signature fits exactly: 230 joint cases, of
which 223 are candidate nonreturn faults for BOTH legs
(Invalid instruction ×141, Unhandled CPU exception ×70,
unmapped write ×5, did-not-return ×5, unmapped read ×2) and
3 are `r0 differs` — the real log body running on formed
inputs from a torn-down frame. Secondary source note, item
(d): stock also passes a fifth, stack argument to this call
(`str r1, [sp]` @0x081dc208, the packed q16); both sources'
4-argument render drops it. It is not the joint-fail cause
(the BL form is modelled), but on hardware the log body
receives it, and the fix round should restore it with the
exit form.

### §4.2 0x0826c8e8 — sibcall in BOTH blobs (final call 0x82832ec)

Source level CLEAN in both sources — hand-verified: the
0x82832d0 lock call, the log call, the w == 2 / w == 0 branch
structure on word[0x1424142C], the 0xC03 halfword compare,
the overlapping stack-struct stores at sp+8 (halfword comb,
byte at +0xA, unaligned word a0+3 at +0xB), the 0x826bfb0
call's arguments, and BOTH paths' final-call arguments as
register leftovers (log path: r0 = log result, r1 =
0x060425DF, r2 = 2, r3 = the [a0] halfword; main path:
r0 = 0x826bfb0 result, r1 = 0, r2 = 0, r3 = byte[a0+2]) —
the twins' explicit argument lists match those leftovers
value for value. Stock's final call is a true BL + return:
`bl 0x82832ec` @0x0826c944, `add sp, #0x10; pop {r4, pc}`.
Both compiled blobs sibcall it: C blob `add sp, #0x1c;
pop.w {r4, r5, r6, r7, lr}` @blob 0x0826c92e–30,
`b.w 0x82832ec` @0x0826c934; Rust blob `add sp, #0x18;
pop.w {r8, sb, sl}; pop.w {r4, r5, r6, r7, lr}`
@rblob 0x0826c98c–92, `b.w 0x82832ec` @0x0826c996.
0x82832ec branches onward to 0x81fc658 when its global is
nonzero, so the candidate executes that real body with
entry SP. Gate signature fits: 210 joint cases — 200
candidate nonreturn faults for both legs (Invalid
instruction ×139, Unhandled CPU exception ×55, unmapped
write ×3, unmapped read ×3) and 9 `r0 differs`.

### §4.3 0x082d09dc — sibcall in BOTH blobs (final call 0x81fd344); plus a dropped stack argument

Source level CLEAN in both sources on (a)–(e) register
arguments — the a0 > 7 / a1 == 0 / slot-byte log calls
(0x8267dd4 with ids 0x5A3/0x5A4/0x5A5), the slot write at
G = 0x14242F8C + (a0 << 3), the 0x82d40a4 and 0x82af5a8
calls, and the final call's registers (r0 = 0, r1 =
0x060CAD60, r2 = 2, r3 = a0) all match. Stock makes the
final call by BL: `bl 0x81fd344` @0x082d0a38, then
`add sp, #8; pop {r4, r5, r6, pc}`.
Both compiled blobs sibcall it: C blob
`b.w 0x81fd344` @blob 0x082d0a62 (frame already restored);
Rust blob `pop.w {r8, sb, sl}; pop.w {r4, r5, r6, r7, lr}`
@rblob 0x082d0a7a–7e, `b.w 0x81fd344` @0x082d0a82.
The callee demonstrably reads the caller's stack: 0x81fd344
pushes 10 bytes + 24 bytes and then loads its pointer
argument from [sp+0x18] at its entry frame — i.e. the
stack-passed argument at the caller's [sp]. Gate signature
fits: all 233 joint cases fail `r0 differs` for both legs.
Secondary source FINDING, item (d): that stack-passed
argument is itself dropped by both sources — stock stores
`str r5, [sp]` @0x082d0a30 (r5 = a1) immediately before the
call; both sources call the 4-argument `ext_081fd344(0,
0x060CAD60, 2, a0)` with no fifth argument. As in §4.1 it
is not the runner-visible cause (a BL is modelled), but it
is a real divergence from the stock call that the fix round
must restore together with the exit form.

### §4.4 0x082075e8 — sibcall in the C blob only; and the sibcalls riding on §2 records

Source level CLEAN in both sources — the table walk
(pool 0x14232708 + (byte[a0+0x19] << 5), byte at +0x14), the
sp-struct calls to 0x820756c and 0x82204f0, the log call,
and the final call 0x8206ed8 (r0 = a4-struct pointer a0,
r1 = a1, r2 = entry a2) all match; stock exits BL + return
(`bl 0x8206ed8` @0x08207628, `add sp, #0xc; pop {r4, r5,
r6, r7, pc}`).
The compiled C blob exits the final call by sibling call:
`add sp, #0xc; pop.w {r4, r5, r6, r7, r8, sb, lr}` @blob
0x08207648–4a, `b.w 0x8206ed8` @0x0820764e. The Rust blob
exits BL + return. Gate signature fits exactly and names
the side: fn_diff DIVERGENT with all 208 divergent cases
c_status fail/nonreturn / r_status pass (a 79/79, b
129/130; C-side `r0 differs` plus Unhandled CPU exception /
Invalid instruction faults from the real 0x8206ed8 body
executing with entry SP), joint_ab 0, and the Rust leg
passes the gate in full at the cave (79/79, exact_hold
True). Verdict: compiled-sibcall class, C blob only —
confirming P1-J4's C-twin-only classification and naming
the mechanism.
At-entry vs cave: P1-J4's diagnostic repeated fn_diff with
cave = stock entry and got the identical DIVERGENT result
(a 79 divergent, b 129 divergent, same statuses). There is
no relocation component to explain: the C blob is compiled
from the same source in both runs, its exit form is
address-independent (absolute `b.w` to a stock callee), and
the runner treats the candidate's tail branch the same way
in both geometries. The apparent difference between the two
P1-J4 legs is which candidate each runner exercises — the
gate driver adjudicates the Rust leg only (passes in both
geometries), fn_diff exercises both legs (the C leg
diverges in both geometries). Same defect, both places.

Riding sibcalls (noted, not the joint-fail cause of their
records): 0x081d6a90 both blobs sibcall the chain's last BL
(0x81d5eb8) — the exit path already convicted for the
dropped 0x81d6a4c tail (§2.1); 0x082954dc both blobs
sibcall the closing log call 0x81fc310 (C blob
`pop.w {r4, r5, r6, r7, r8, lr}` @0x0829552a,
`b.w 0x81fc310` @0x08295530; Rust blob likewise
@0x0829554a) — its record is convicted for the dropped
0x82832ec tail (§2.9); 0x081d4440 both blobs sibcall the
0x830a300 call on the a0 == 5 path — the candidate-side
fault form of §2.10's single joint case — and sibcall
0x81d40b0 on the a0∈{3,4} path, where the sibcall
reproduces stock's own tail form and is not a divergence.

## §5 — Notes (CLEAN, flagged as required)

### Note 1. 0x082c2154 — span 188 B — CLEAN both (real TBB, table word is data)

`tbb [pc, r3]` @0x082c2178 (bytes `dfe803f0`), table at
0x082c217c — the word 0x382A0B02 the sweep reads at the
table address is the table itself, data not code (the
compare leg's `miss_pool 0x382a0b02` for both sources is
this table, not a dropped constant — the same shape as
P1-K2 §2 / P1-K3 §5 note 2). Both sources render the
dispatch as a switch over the same arms. Gate-PASS
98/98, fn_diff IDENTICAL. CLEAN in both.

### Note 2. Register-indirect calls — 0x081cc874 (`blx sb`), 0x082030dc (`blx r3` ×2) — CLEAN both

0x081cc874's only transfer to a computed target is
`blx sb` @0x081cc8c6, where sb is loaded from the record's
dispatch structure; both sources render it as a
function-pointer call through the same loaded pointer.
0x082030dc carries `blx r3` @0x08203146 and @0x08203170,
r3 loaded from successive table entries; both sources
render the same indirect calls (its compare-leg
`miss_pool 0x6062b71` for both sources is a log-tag
constant carried inside a computed address expression,
present in both sources' call arguments). These are the
shard's only register-indirect CALLS; the only
register-indirect tail transfer is 0x08202eb8's (§2.2).
CLEAN in both.

### Note 3. Stack-passed arguments dropped at modelled calls (source notes, not gate causes)

Named here so the closing accounting can see the full
population; in each case the runner models the BL, so the
drop is invisible to every gate, and in each case the fix
round for the record's primary defect should restore the
argument with it: 0x081dc1c0 (q16 to the log veneer,
§4.1), 0x082d09dc (a1 to 0x81fd344, §4.3 — the callee
demonstrably reads it), 0x082603a0 (code address
0x0825F9B1 to 0x8309920, §2.7).

### Note 4. Sibcall-shaped blob exits on non-defect records

Hand-verified real sibcall exits (SP restored,
`pop {…, lr}`, `b.w` to a callee) that are NOT findings,
each named so the closing accounting can see the full
population:

- 0x082454dc, both blobs → 0x82454c8: stock itself
  tail-calls this target on the corresponding path
  (`pop.w {r3, r4, r5, r6, r7, lr}` @0x08245506,
  `b.w 0x82454c8` @0x0824550a, r0 = a0+0x5E, r1 = 0x40 —
  the blobs set the same arguments). Form matches stock.
  Gate-PASS, fn_diff IDENTICAL.
- 0x08204fc4, C blob → 0x8309260: the early-exit path,
  where stock itself tail-calls the veneer (§2.3). Form
  matches stock. The same record's Rust blob sibcalls
  0x8309260 at its final exit, where stock's final exit
  is the dropped 0x81fa474 tail — a compiled-form shadow
  of the §2.3 source defect, not a separate cause.

### Note 5. 0x08353534 — MMIO record (see §6)

The record reads hardware registers directly (pool bases
0x04025B98 and 0x0402445C, register block 0xB0010000).
Named here because it is the shard's only comparable-
collapse record with no defect; §6 carries its verdict.

## §6 — The 16 P1-J4 gate FAILs: asm-leg explanation

Joint-fail cases below are from the re-run of fn_diff
corpora a+b through the P1-J4 relocation setup
(`joint_detail.py`); all 14 re-run records' P1-J4 tallies
reproduced exactly.

| Record | P1-J4 class | Asm-explained? | Mechanism |
|---|---|---|---|
| 0x081d6a90 | C defect | YES — confirmed, source-level | Genuine shared defect in BOTH sources (§2.1): stock's exit tail call to 0x81d6a4c (r0 = chain result, r3 = entry a3) is rendered as a plain return of the chain's last result. All 97 joint cases fail `r0 differs`, both legs |
| 0x081dc1c0 | C defect | YES — reclassified as compiled-form defect | Source level CLEAN in both; BOTH compiled blobs sibcall the final log call 0x8309260 (veneer to the real log body) where stock uses BL + return (§4.1). 230 joint cases: 223 candidate nonreturn faults both legs, 3 `r0 differs`. Secondary: stack argument q16 dropped in both sources (note, §5 note 3) |
| 0x08202eb8 | C defect | YES — confirmed, source-level | Genuine shared defect in BOTH sources (§2.2): the register-indirect tail call `bx r3` → word[result+0x14] (r0 = table byte, r1 = 0) is rendered as `return val;`. 10 joint cases across `r0/r4/r5/r6 differs` and one memory-writes case — the skipped callee's footprint. Comparable collapses because the stock side tail-executes through a formed pointer (testability overlay, not the verdict) |
| 0x08204fc4 | C defect | YES — confirmed, source-level | Genuine shared defect in BOTH sources (§2.3): the main-exit tail call to 0x81fa474 (r0 = 0x13, r1 = pool 0x14207088) is dropped; the early log-veneer tail is carried. 131 joint cases, all `r0 differs` both legs (corpus b 130/130) |
| 0x0822ba44 | C defect | YES — confirmed, source-level | Genuine shared defect in BOTH sources (§2.4): main-exit tail call to 0x822b738 (r0 = r4, r1 = r5) rendered as a plain return. All 233 joint cases fail `r0 differs`, both legs |
| 0x08255fd8 | C defect | YES — confirmed, source-level | Genuine shared defect in BOTH sources (§2.5): BOTH non-return exits dropped — tails to 0x8255ca0 (r0 = 0, r1 = 0xC) and 0x8256e10 (r0 = r5). All 214 joint cases fail `r0 differs`, both legs |
| 0x0825d288 | C defect | YES — confirmed, source-level | Genuine shared defect in BOTH sources (§2.6): tail call to 0x8244074 (r0 = 0) on the r4≠0 path dropped. All 229 joint cases fail `memory writes differ (['win_00000000'])`, both legs — the skipped callee's writes |
| 0x082603a0 | C defect | YES — confirmed, source-level | Genuine shared defect in BOTH sources (§2.7): exit tail call to 0x81fa474 (r0 = 0x31, r1 = pool 0x14208150) dropped; secondary, the 0x8309920 call's stack-passed argument 0x0825F9B1 also dropped. All 233 joint cases fail `r0 differs`, both legs |
| 0x0826c8e8 | C defect | YES — reclassified as compiled-form defect | Source level CLEAN in both (final-call leftover arguments match value for value); BOTH compiled blobs sibcall the final call 0x82832ec where stock uses BL + return (§4.2). 210 joint cases: 200 candidate nonreturn faults both legs, 9 `r0 differs` |
| 0x082867b0 | C defect | YES — confirmed, source-level | Genuine shared defect in BOTH sources (§2.8): main-exit tail call to 0x8286768 (r0 = a0) dropped. 43 joint cases, all `r0 differs` both legs; the count is small because the callee returns its argument on its common path |
| 0x082954dc | C defect | YES — confirmed, source-level | Genuine shared defect in BOTH sources (§2.9): exit tail call to the cluster lock reader 0x82832ec (r3 = entry code) rendered as a return of the log call's result. 9 comparable joint cases, all `r0 differs` both legs. The NE keep and the NX cluster leg both rest on runners that model this callee; neither exercised the exit under tail-exec |
| 0x082d09dc | C defect | YES — reclassified as compiled-form defect | Source level CLEAN on register arguments in both; BOTH compiled blobs sibcall the final call 0x81fd344 where stock uses BL + return (§4.3) — and the callee reads its stack-passed argument from the caller's [sp], which both sources also drop (secondary source finding). All 233 joint cases fail `r0 differs`, both legs |
| 0x082075e8 | C defect | YES — confirmed, C blob only | Compiled-sibcall in the C blob only (§4.4): the source-final `return ext_08206ed8(…)` compiles to `pop {…, lr}; b.w 0x8206ed8` where stock uses BL + return. Rust blob BL + return and passes in full. All 208 divergent cases c-fail/nonreturn / r-pass. Identical DIVERGENT at the stock entry — no relocation component; the gate/fn_diff difference is which legs each runner exercises |
| 0x0836173c | C defect | YES — confirmed, source-level, mechanism named | Genuine shared defect in BOTH sources (§3): the walk-loop counter is initialised from the full tag byte where stock carries r3 = byte & 0x11 = 0 into the loop. Gate legs pass (54/54); the 4 joint cases are corpus-b formed cases (`b-arg0-0`, `b-gradptr-a0-20`, `b-gradptr-a2-1`, `b-gradptr-a2-4`), all `r0 differs` both legs. NOT a formed-state artefact — the asm leg convicts the counter's provenance from the stock bytes |
| 0x081d4440 | testability | RECLASSIFIED — genuine shared defect, source-level | §2.10: the a0 == 5 path's tail call to 0x81dd85c is dropped in both sources. The single joint case is exactly that path (`joint@081d4470:arg0=0x5,glob0x14209b0a=0x1,glob0x14209e74=0x1,ret0x81d341c=0x0`, candidate nonreturn via the riding 0x830a300 sibcall); the gate's comparable 121/122 and blocks 12/13 are that case and its block. No other case, block or leg diverges anywhere |
| 0x08353534 | testability | YES — class stands, no defect | Sources CLEAN vs asm (all 3 callees, all 4 pool constants, the 0x800 clamp and the bic field merges against the 0xB0010000 block verified); neither blob sibcalls; 0 failures, 0 divergent, joint_ab 0. The record reads MMIO directly (bases 0x04025B98 / 0x0402445C, block 0xB0010000); formed comparable collapses at the cave (63 of baseline 72) because the harness has no model for those addresses — a coverage property of the record's hardware surface, not a semantic one. P1-J4's testability class confirmed |

## §7 — Git leg: the twelve baseline-regression records

Question: did these records' sources, or their shared helpers /
callees, change on this branch since their ledger baselines were
recorded? Answer: **no** — and the baselines' own commits are the
last commits that touched the Rust ports.

- Branch commits (`main..HEAD` on `oz-expansion`) touching any of
  the 24 source files of 0x081d6a90 / 0x081dc1c0 / 0x08202eb8 /
  0x08204fc4 / 0x0822ba44 / 0x08255fd8 / 0x0825d288 / 0x082603a0 /
  0x0826c8e8 / 0x082867b0 / 0x082954dc / 0x082d09dc: **none**.
  Branch commits touching `decomp/ledger.json`: **none**.
- Last change per source (full history): the C twins of eleven
  records live in the untracked `decomp/cwork/lz/csrc/` tree
  (Task IJ2/IJ3/IJ4 readability rewrites of 2026-12-27/28 per
  their own headers, predating every baseline); the twelfth,
  0x082954dc's gen_band twin, was last touched 2026-12-19
  (Task FG2 rename, 95967c304), also pre-baseline. Rust ports —
  in each case the very task whose ledger entry records the
  baseline: 0x081d6a90 Task IR6 (2026-12-28, f2ce1d806;
  baseline restated by Task MS-D, 2026-12-29), 0x081dc1c0
  Task IR8 (2026-12-28, 68647445d), 0x08202eb8 Task IV4
  (2026-12-28, 73b866361), 0x08204fc4 Task IR8 (2026-12-28,
  35ad4f2fd), 0x0822ba44 Task IV2 (2026-12-28, 4631e4ddd),
  0x08255fd8 Task IV (2026-12-28, 666325ec2), 0x0825d288
  Task IR3 (2026-12-28, 901680042), 0x082603a0 Task IR7
  (2026-12-28, 25990e199), 0x0826c8e8 Task MS2 (2026-12-29,
  6af91fa98), 0x082867b0 Task IV5 (2026-12-28, df79475bb),
  0x082954dc Task NE-T3 (2026-12-29, 8119c87e1), 0x082d09dc
  Task IR6 (2026-12-28, 21f6ceae5). Nothing has touched any
  of the 24 files since its baseline was recorded. (The same
  holds for the other four FAIL records' sources, checked the
  same way: 0x082075e8 Rust last touched by Task MH landing
  Task ME, 2026-12-29, 6e60fb00b; 0x0836173c and 0x081d4440
  and 0x08353534 by their baseline tasks IV5 / IV2 / IR6,
  all 2026-12-28.)
- Callees / shared helpers: the gate and fn_diff legs execute
  the STOCK bytes for every callee; a callee's candidate
  source cannot affect these records' verdicts (the P1-K3 §7
  argument, unchanged). The branch's source-changing commits
  (P1-G / P1-L / P1-L2 / P1-L3 / P1-L4 / P2-A / P2-B fix
  commits) touch other records' files — verified for the 24
  files above; no callee source of the twelve is among the
  files those commits changed in a way these legs could
  observe, because these legs never execute candidate callees.

Verdict on the class, per record: **shared semantic defect**
for the nine source-level records (0x081d6a90, 0x08202eb8,
0x08204fc4, 0x0822ba44, 0x08255fd8, 0x0825d288, 0x082603a0,
0x082867b0, 0x082954dc — §2); **compiled-sibcall** for the
three compiled-form records (0x081dc1c0, 0x0826c8e8,
0x082d09dc — §4.1–§4.3); **formed-state artefact for none**;
**baseline staleness by source change for none**. The
defects were present in the sources (and, for the sibcall
three, in the compiled forms those sources produce under
the standing recipes) when the baselines were recorded.
What changed between the baseline runs and P1-J4 is the
runner, not the sources: every one of the twelve baselines
is an fw-opt-route standing (fw_opt_driver_rs.py, Tasks
IR3–IR8 / IV / IV2 / IV4 / IV5 / MS2 / MS-D / NE-T3,
2026-12-28/29) measured under the pre-repair runner, which
abstracted tail arrivals; under the repaired runner (Task
OS tail-exec, formed-state modelling) all twelve fail
exactly where the asm leg says they should.

## §8 — Per-record verdicts

Exit form is the stock exit; callees/pools are distinct counts
checked against both sources (all matched except as noted in
§2, §3 and §5). Blob exit is the compiled blob's exit form
(fn_diff compile path), C and Rust columns separately;
"sibcall" entries are the hand-verified exits of §4–§5.

| # | Record | Span B | Exit form (stock) | Callees | Pools | C | Rust | Blob exit (C) | Blob exit (Rust) |
|---|--------|-------:|-------------------|--------:|------:|---|------|---------------|---------------|
| 1 | 0x0823d668 | 66 | pop {r4, r5, r6, pc} | 2 | 4 | CLEAN | CLEAN | BL + return | BL + return |
| 2 | 0x0825a02c | 202 | pop {r4, r5, r6, r7, pc} | 3 | 1 | CLEAN | CLEAN | BL + return | BL + return |
| 3 | 0x082afc58 | 112 | pop {r4, pc} | 6 | 10 | CLEAN | CLEAN | BL + return | BL + return |
| 4 | 0x081cc874 | 88 | pop.w {r3, r4, r5, r6, r7, r8, sb, pc} | 0 | 5 | CLEAN | CLEAN | BL + return | BL + return |
| 5 | 0x08290f52 | 50 | pop {r4, pc} | 0 | 0 | CLEAN | CLEAN | BL + return | BL + return |
| 6 | 0x081d4440 | 126 | pop {r4, r5, pc}; tail b.w #0x81dd85c; tail b.w #0x81d40b0 | 7 | 8 | FINDING | FINDING | **sibcall** `b.w 0x830a300` + `b.w 0x81d40b0` | **sibcall** `b.w 0x830a300` + `b.w 0x81d40b0` |
| 7 | 0x082d09dc | 100 | pop {r4, r5, r6, pc} | 4 | 8 | CLEAN | CLEAN | **sibcall** `b.w 0x81fd344` | **sibcall** `b.w 0x81fd344` |
| 8 | 0x08210a60 | 74 | pop {r3, r4, r5, pc} | 2 | 3 | CLEAN | CLEAN | BL + return | BL + return |
| 9 | 0x08361334 | 148 | pop {r4, r5, r6, r7, pc} | 4 | 3 | CLEAN | CLEAN | BL + return | BL + return |
| 10 | 0x08236fe4 | 262 | pop.w {r4, r5, r6, r7, r8, pc} | 5 | 11 | CLEAN | CLEAN | BL + return | BL + return |
| 11 | 0x082221b4 | 96 | pop {r4, r5, r6, r7, pc} | 3 | 3 | CLEAN | CLEAN | BL + return | BL + return |
| 12 | 0x0828bf00 | 110 | pop.w {r4, r5, r6, r7, r8, sb, sl, pc} | 3 | 2 | CLEAN | CLEAN | BL + return | BL + return |
| 13 | 0x081dc1c0 | 86 | pop {r4, pc} | 3 | 3 | CLEAN | CLEAN | **sibcall** `b.w 0x8309260` | **sibcall** `b.w 0x8309260` |
| 14 | 0x081dece0 | 138 | pop {r3, r4, r5, pc} | 6 | 1 | CLEAN | CLEAN | BL + return | BL + return |
| 15 | 0x08214188 | 68 | pop {r3, r4, r5, pc} | 4 | 2 | CLEAN | CLEAN | BL + return | BL + return |
| 16 | 0x081dc5ec | 66 | pop {r4, r5, pc} | 3 | 3 | CLEAN | CLEAN | BL + return | BL + return |
| 17 | 0x082d2da8 | 90 | pop {r3, r4, r5, pc} | 3 | 4 | CLEAN | CLEAN | BL + return | BL + return |
| 18 | 0x081d6a90 | 118 | tail b.w #0x81d6a4c | 27 | 0 | FINDING | FINDING | **sibcall** `b.w 0x81d5eb8` | **sibcall** `b.w 0x81d5eb8` |
| 19 | 0x082954dc | 66 | tail b.w #0x82832ec | 5 | 3 | FINDING | FINDING | **sibcall** `b.w 0x81fc310` | **sibcall** `b.w 0x81fc310` |
| 20 | 0x0826c8e8 | 100 | pop {r4, pc} | 5 | 5 | CLEAN | CLEAN | **sibcall** `b.w 0x82832ec` | **sibcall** `b.w 0x82832ec` |
| 21 | 0x082030dc | 154 | pop {r4, r5, r6, r7, pc} | 3 | 9 | CLEAN | CLEAN | BL + return | BL + return |
| 22 | 0x082de898 | 314 | tail b.w #0x82665c0 | 6 | 4 | FINDING | FINDING | BL + return | BL + return |
| 23 | 0x082075e8 | 72 | pop {r4, r5, r6, r7, pc} | 4 | 3 | CLEAN | CLEAN | **sibcall** `b.w 0x8206ed8` | BL + return |
| 24 | 0x08361ab4 | 152 | bx lr | 3 | 1 | CLEAN | CLEAN | BL + return | BL + return |
| 25 | 0x082a6a94 | 70 | pop {r3, r4, r5, pc} | 3 | 1 | CLEAN | CLEAN | BL + return | BL + return |
| 26 | 0x0828be3c | 68 | pop {r3, r4, r5, pc} | 3 | 5 | CLEAN | CLEAN | BL + return | BL + return |
| 27 | 0x0825319c | 58 | pop {r4, r5, r6, pc} | 4 | 3 | CLEAN | CLEAN | BL + return | BL + return |
| 28 | 0x0828dad4 | 94 | pop {r4, r5, pc} | 6 | 4 | CLEAN | CLEAN | BL + return | BL + return |
| 29 | 0x0823ee18 | 74 | pop {r4, r5, pc} | 4 | 2 | CLEAN | CLEAN | BL + return | BL + return |
| 30 | 0x082454dc | 108 | pop {r3, r4, r5, r6, r7, pc}; tail b.w #0x82454c8 | 1 | 1 | CLEAN | CLEAN | **sibcall** `b.w 0x82454c8` (stock form) | **sibcall** `b.w 0x82454c8` (stock form) |
| 31 | 0x0825d288 | 68 | pop {r4, pc}; tail b.w #0x8244074 | 4 | 3 | FINDING | FINDING | BL + return | BL + return |
| 32 | 0x0829f4e8 | 90 | pop {r4, r5, r6, pc} | 4 | 5 | CLEAN | CLEAN | BL + return | BL + return |
| 33 | 0x08257594 | 70 | pop {r4, r5, r6, r7, pc} | 3 | 3 | CLEAN | CLEAN | BL + return | BL + return |
| 34 | 0x081f470c | 66 | pop {r4, r5, r6, pc} | 4 | 2 | CLEAN | CLEAN | BL + return | BL + return |
| 35 | 0x08254a44 | 46 | pop {r3, r4, r5, pc} | 4 | 2 | CLEAN | CLEAN | BL + return | BL + return |
| 36 | 0x082c2154 | 188 | pop.w {r4, r5, r6, r7, r8, pc} | 6 | 7 | CLEAN | CLEAN | BL + return | BL + return |
| 37 | 0x08288a30 | 204 | pop {r4, r5, r6, pc} | 13 | 15 | CLEAN | CLEAN | BL + return | BL + return |
| 38 | 0x0822ba44 | 82 | tail b.w #0x822b738 | 4 | 3 | FINDING | FINDING | BL + return | BL + return |
| 39 | 0x082d4cc8 | 74 | pop {r3, r4, r5, pc} | 1 | 1 | CLEAN | CLEAN | BL + return | BL + return |
| 40 | 0x082a5498 | 114 | pop {r3, r4, r5, pc} | 7 | 14 | CLEAN | CLEAN | BL + return | BL + return |
| 41 | 0x082603a0 | 72 | tail b.w #0x81fa474 | 5 | 7 | FINDING | FINDING | BL + return | BL + return |
| 42 | 0x0820f2dc | 78 | pop {r4, pc} | 2 | 7 | CLEAN | CLEAN | BL + return | BL + return |
| 43 | 0x0821480c | 50 | pop {r3, pc} | 1 | 3 | CLEAN | CLEAN | BL + return | BL + return |
| 44 | 0x0836173c | 82 | pop {r4, pc} | 0 | 0 | FINDING | FINDING | BL + return | BL + return |
| 45 | 0x082867b0 | 98 | tail b.w #0x8286768 | 4 | 6 | FINDING | FINDING | BL + return | BL + return |
| 46 | 0x0828f28c | 60 | pop {r4, r5, pc} | 2 | 2 | CLEAN | CLEAN | BL + return | BL + return |
| 47 | 0x0828e3dc | 64 | pop {r4, r5, pc} | 3 | 3 | CLEAN | CLEAN | BL + return | BL + return |
| 48 | 0x08353534 | 140 | pop.w {r4, r5, r6, r7, r8, pc} | 3 | 4 | CLEAN | CLEAN | BL + return | BL + return |
| 49 | 0x0827cbd8 | 72 | pop {r3, r4, r5, pc} | 4 | 3 | CLEAN | CLEAN | BL + return | BL + return |
| 50 | 0x0820e3c4 | 84 | pop {r4, r5, pc} | 2 | 7 | CLEAN | CLEAN | BL + return | BL + return |
| 51 | 0x082155ec | 56 | pop {r4, r5, pc} | 3 | 4 | CLEAN | CLEAN | BL + return | BL + return |
| 52 | 0x08204fc4 | 144 | tail b.w #0x8309260; tail b.w #0x81fa474 | 7 | 14 | FINDING | FINDING | **sibcall** `b.w 0x8309260` (stock form) | **sibcall** `b.w 0x8309260` |
| 53 | 0x08255fd8 | 78 | pop {r4, r5, r6, pc}; tail b.w #0x8255ca0; tail b.w #0x8256e10 | 3 | 2 | FINDING | FINDING | BL + return | BL + return |
| 54 | 0x081d11ec | 54 | pop {r4, r5, r6, pc} | 2 | 0 | CLEAN | CLEAN | BL + return | BL + return |
| 55 | 0x081e6378 | 80 | pop {r4, r5, r6, pc} | 2 | 7 | CLEAN | CLEAN | BL + return | BL + return |
| 56 | 0x082edba0 | 200 | pop {r3, r4, r5, r6, r7, pc} | 4 | 0 | CLEAN | CLEAN | BL + return | BL + return |
| 57 | 0x08226340 | 62 | pop {r4, pc} | 3 | 2 | CLEAN | CLEAN | BL + return | BL + return |
| 58 | 0x08296b54 | 74 | pop {r4, r5, r6, pc} | 3 | 4 | CLEAN | CLEAN | BL + return | BL + return |
| 59 | 0x08202eb8 | 56 | pop {r4, pc} | 3 | 4 | FINDING | FINDING | BL + return | BL + return |
| 60 | 0x0829f638 | 64 | pop {r3, r4, r5, pc} | 3 | 5 | CLEAN | CLEAN | BL + return | BL + return |

Counts: source verdicts — C: 48 CLEAN, 12 FINDING (0x081d6a90,
0x08202eb8, 0x08204fc4, 0x0822ba44, 0x08255fd8, 0x0825d288,
0x082603a0, 0x082867b0, 0x082954dc, 0x081d4440, 0x082de898,
0x0836173c) of 60; Rust: 48 CLEAN, 12 FINDING (the same twelve
records) of 60. Blob leg: 9 records carry a hand-verified
sibcall exit in at least one blob — 4 defect records
(0x081dc1c0, 0x0826c8e8, 0x082d09dc in both blobs;
0x082075e8 in the C blob only), 3 riding on source-convicted
records (0x081d6a90, 0x082954dc, 0x081d4440), 2 non-defect
records (0x082454dc both blobs, stock form; 0x08204fc4 C
blob, stock form on its early exit — the same record's Rust
final-exit sibcall is a shadow of its §2.3 source defect).
The remaining 51 records' blobs exit BL + return in both
sources on every path the sweep could verify. One dispatch
table exists in the shard (0x082c2154 TBB), CLEAN in both
sources; three register-indirect calls exist (0x081cc874,
0x082030dc ×2), CLEAN in both; one register-indirect tail
call exists (0x08202eb8), a FINDING in both. Every direct
callee and every literal-pool constant matched in both
sources in all 60 records, except as noted in §2, §3 and §5
(the compare leg's five `miss_pool` flags resolve as: two
TBB/log-tag artefacts — 0x082c2154, 0x082030dc — and three
tail/stack arguments of dropped calls — 0x08204fc4,
0x082603a0 ×2, plus 0x082954dc's Rust `miss_pool
0x1424193c`, the +8 store's base address, which the port
carries as the named constant AWS_STATE_BASE and the regex
did not credit).

Scratch (extraction scripts, checklist JSON, blob-exit JSON,
per-record stock and C/Rust blob listings, joint-detail log,
git-leg log): `decomp/cwork/oz/asm-audit-p1k4-scratch/`
(uncommitted working files).

## Verdict summary

| Population | Records | C | Rust |
|------------|--------:|---|------|
| P1-J4 gate-PASS | 44 | CLEAN ×43; FINDING ×1 (0x082de898, latent memset tail — §2.11) | CLEAN ×43; FINDING ×1 (same record) |
| P1-J4 gate-FAIL | 16 | FINDING ×11 (0x081d6a90, 0x08202eb8, 0x08204fc4, 0x0822ba44, 0x08255fd8, 0x0825d288, 0x082603a0, 0x082867b0, 0x082954dc, 0x081d4440, 0x0836173c); blob-sibcall defect ×4 (0x081dc1c0, 0x0826c8e8, 0x082d09dc — all also Rust; 0x082075e8 C only); CLEAN ×1 (0x08353534 testability) | FINDING ×11 (same records); blob-sibcall defect ×3 (0x081dc1c0, 0x0826c8e8, 0x082d09dc); CLEAN ×2 (0x082075e8, 0x08353534) |

Records clean in both sources at source level: 48 of 60.
Findings by source: C 12, Rust 12 (the same twelve records,
§2–§3), plus compiled-form defects invisible at source
level: 0x081dc1c0, 0x0826c8e8, 0x082d09dc in both blobs and
0x082075e8 in the C blob only (§4), and three dropped
stack-passed arguments on otherwise-clean or
compiled-convicted records (§5 note 3). All 16 gate FAILs
addressed (§6), exactly: 10 shared tail-drop defects (the
9 joint records of §2.1–§2.9 plus the reclassified
0x081d4440, §2.10), 1 shared counter-provenance defect
(0x0836173c, §3), 4 compiled-sibcall defects (0x081dc1c0,
0x0826c8e8, 0x082d09dc in both blobs; 0x082075e8 in the C
blob only, §4) and 1 testability collapse confirmed with
no defect (0x08353534) — 15 genuine defects and 1
testability record. One additional genuine defect sits
on the PASS side (0x082de898, §2.11). The twelve
baseline-regression records are a defect class, not
baseline staleness (§7).

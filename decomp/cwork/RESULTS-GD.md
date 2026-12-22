# RESULTS-GD — Task GD: the fragment-parent divergence cluster, convicted

Date: 2026-12-22. Tree: fork-rewrite main @ 3482c0ac. Scope:
S865 only. Population: the 46 records Task GC left as
unconvicted formed-input divergences among the 59 census
parents of FW's 74 fragments (adjudication-gc.json,
population B). Payload: `decomp/cwork/adjudication-gd.json`
(100 rows). GD does not touch the ledgers; the parent
integrates.

**Headline: the cluster is one convicted shape plus one
individual diagnosis. 45 of the 46 parents are the Task FW
fragment exit-state shape one level up — the "parents" are
themselves mid-function slices, not function entries. The
46th (0x08286b30) is a candidate-placement clobber of a
near callee entry. The release route the brief named —
convert the containing units — was walked and adjudicated
in full: of 45 walked units exactly one promotes
(0x08311728, span 188 B), releasing its 9 swallowed census
rows, among them 2 of the 46 parents and 2 of the 74
fragments. Net GD yield: 1 promotion + 9 unit verdicts;
the remaining rows stay with per-record or per-shape
diagnoses. No record leaves as bare "divergence".**

## §1 The conviction (45 records)

Method (the FW/FY pattern): smallest records first, the
GC-named failing formed case reproduced at its true seed
index (the FY §5 rule — case indices seed the harness RAM
windows; five records first read as "original malformed"
at seed 0 and reproduced correctly at their true indices
1000+i / 7000+ti), full exit-state diff (all compared
registers r0 + r4–r11, SP, non-stack memory windows),
static scan for a restoring return.

Result (`tools/gd_classify.py` → `gd-classify.json`): for
all 45, on the named case —

- the register diffs are **confined to callee-saved
  registers r4–r7**, and the candidate's exit value is in
  every differing register the entry value (0 under the
  formed chain's base regs): the compiled candidate
  restores its callee-saved registers at its epilogue, the
  original slice leaves the values it loaded/computed;
- **SP is exactly equal and non-stack memory writes are
  identical** on both sides;
- the span **contains no restoring return** (no
  `pop {…,pc}`, no `bx lr`).

That is FW's shape 4 verbatim (FW RESULTS §1.4), measured
at the parent level. The compare-environment family was
checked first, as the brief directed: GC's formed run
already carried the full fix set (FW build fixes,
FRAME_RELATIVIZE, ENTRY_APSR=0, joint steering —
`gc_config` in every GC formed entry), and GD's diagnostic
runs used the identical configuration, so no named
compare-environment shape was left unapplied by the
unit-probe path. The shape is a span property, not a
compare defect: a standalone candidate cannot express a
slice's callee-saved exit writes, and no harness model
change is taken (FW's reasoning stands).

Specimen (smallest first): 0x0830c474 (12 B at its GC
adjudicated span; its FW fragment 0x0830c47c sits at +8,
inside the span). Case all-zero: orig exit r4 =
0x6372536b (the value its `ldr r4,[r5,#0x74]` loaded),
cand exit r4 = 0 (entry, restored); SP and memory equal;
the span's six instructions contain no return — execution
falls out of the span into the continuation that owns the
frame. Adjacent slices share exit values (0x08310872 /
0x083108ce produce byte-identical diff sets; 0x0832a7aa /
0x0832a7be likewise), as expected for rows tiled over one
body.

## §2 The release route, walked in full (45 units)

Per the brief, releasing a parent means converting its
containing unit. GD iterated GC's own parent search
(`tools/gd_units.py` → `gd-units.json`): treat the
parent's span as the fragment and walk up — GC adjudicated
spans first, then the nearest 3 preceding census rows
within 8,192 B under the GC span ladder — until no
preceding row's reachable set covers the chain top.

The walk's structural finding: in this region the census
rows are spaced 6–24 B apart and the containment relation
is degenerate — 19 of 45 chains only stopped at the walk's
8-climb cap, each "container" being the immediately
preceding row, the span end never moving. The region does
not resolve into a function hierarchy under the
reachable-set method at any level tried.

Every walked unit was then adjudicated with the formed
chain at its walked span (`tools/gd_run.py` →
`gd-run.json`; fp_probe render + `gc_formed`
adjudicate_sized, GC fix set, GC formed bar):

| unit outcome | n |
|---|---|
| PROMOTE | 1 — 0x08311728+188 (55 comparable, coverage 1/1, zero failures) |
| stay — first formed case fails with a callee-saved diff (the §1 shape at unit granularity) | 32 |
| no-candidate (generator refusal at the unit span) | 9 |
| stay — no comparable case (original malformed on every formed case at the unit span) | 3 |

The one promotion is real and releases real rows: the
unit [0x08311728, +188) swallows 10 census rows — the head
itself, parents 0x083117ae and 0x0831175e, fragments
0x083117c6 and 0x08311766, and rows 0x08311732, 0x0831173a,
0x0831174c, 0x08311792, 0x083117a4. The head's row is the
payload's PROMOTE (staged source
`decomp/src/app/0831/app_fn_08311728.c`, GD proof header);
the other 9 carry GC-form unit verdicts (their bytes
convert with the unit; band-X dissolution records).

For the other 44 parents the walked unit did not promote,
so parent and fragment child both stay: the parent with
the §1 conviction, the child with FW's diagnosis standing
and GD's parent-level evidence appended in its verdict.

## §3 The 46th record — 0x08286b30, individually diagnosed

Not the §1 shape: it passes its 77 base formed cases
(comparable 77, coverage 31/70 at GC) and diverges only on
steering case `steer-scalar(1, 4)=0`, where the candidate
faults UC_ERR_INSN_INVALID. Traced (`tools/gd_diag.py` +
`fw_trace`): the candidate dies at PC 0x08286f48 executing
pool bytes. The original at 0x08286cf6 calls 0x08286f48 —
a genuine function entry in the image (`push.w {r0, r1,
r4–r9, sl, lr}` prologue), 0x418 B past this record's
entry and 0xd0 B past its 840 B census span. The compiled
candidate blob is longer than 0x418 B, so placed at the
real VMA it overwrites the callee's entry with its own
literal pool, and its `bl` to the VMA-bound `ext_08286f48`
lands in that pool. This is the candidate-placement
clobber family FY diagnosed on 0x081cd740 (candidate
length overwrites adjacent image content the execution
depends on) — here the clobbered content is a callee
entry rather than an inline table. Not a render defect,
not a compare-environment shape; no fix is taken (a
shorter candidate is a build property, not a proof). Its
fragment 0x08286c2c — FW's own proof record for the
fragment shape — stays with it.

## §4 The flagged pair — 0x0831828a / 0x0831800e

Per the brief: the dissolution of
[0x08313424, 0x083394e0) stands; GD un-dissolves nothing
and records evidence only. GC's wide search found exactly
one reachable-set parent for fragment 0x0831828a:
0x0831800e at an adjudicated span of 1,194 B, with the
generator producing no candidate. GD retried the
generator at that span (`gd-wide-retry.json`): fp_probe
reports "no candidate generated (both backends
unsupported)" — the refusal reproduces exactly, so no
unit adjudication is possible. Both rows carry GD
verdicts recording this; the region question is the
parent agent's call, as flagged. (Nine of the §1 parents
also lie inside the dissolved range; their verdicts carry
the same evidence-only note.)

## §5 Regression / shared machinery

GD changed no shared machinery: the three FW build hooks
and the FY/FZ compare hooks were only *enabled*, in the
exact configuration GC used; the one code change GD made
to a diagnostic path (gd_diag's seed-index handling) is
in GD's own new tool. No promoted record's verdict is
affected, and no sweep was required — there is no shared
code path whose behaviour GD altered. The FY seed-index
subtlety bit GD once during minimisation and is recorded
in §1 so the next tranche does not re-pay it.

## §6 Payload accounting

`adjudication-gd.json`: 100 rows — 1 PROMOTE
(0x08311728); 9 unit verdicts (the promoted unit's
swallowed rows: parents 0x083117ae + 0x0831175e,
fragments 0x083117c6 + 0x08311766, and rows 0x08311732,
0x0831173a, 0x0831174c, 0x08311792, 0x083117a4); 90
stays — 43 fragment-exit-state parents, 1 individually
diagnosed parent (0x08286b30), 44 fragment children
(the 46 parents' children minus the 2 carried as unit
rows), and the flagged pair 0x0831828a + 0x0831800e.
Gate (b) re-derives the row set independently from
adjudication-gc.json + the ledger and agrees exactly.

Programme position on the parent's integration: +1
C-semantic promotion and +9 unit (dissolution) rows
against the 11,278-row active census.

## §gates — Ship-It gates (`tools/gd_gates.py` → `gd-gates-out.json`), all PASS

- (a) **Header-vs-raw — PASS.** The 1 promotion checked
  (new mechanism — the iterated-walk unit): the staged
  header's comparable-case count (55) and block coverage
  (1/1) match `gd-run.json`'s raw adjudication entry; the
  payload `formed` block equals the raw entry; the raw
  entry meets the promotion bar. 0 problems. (The gate's
  first run flagged the coverage line — a regex defect in
  the gate tool against the comment-wrapped header line,
  the FY §5 pattern; the header was verified correct by
  direct read, the regex fixed, re-run green.)
- (b) **Counts re-derived — PASS.** Payload row set
  re-derived independently (46 parents + their children +
  the promoted unit's swallowed rows + the flagged pair)
  = 100 rows = the payload's 100; promotions re-derived
  = 1; unit rows = the 9 swallowed non-head rows; gd-run
  covers every gd-units unit. Exact agreement.
- (c) **Staged-source syntax — PASS.** The 1 staged
  source passes `arm-none-eabi-gcc -fsyntax-only`.
- (d) **Name-scrub — PASS.** 15 GD product files
  (payload, classify/units/run/wide-retry/gates JSON, the
  six gd tools, RESULTS-GD, the staged source) — the
  maintainer's personal name occurs 0 times.
- (e) **Segment confinement — PASS, with the integration
  caveat named.** `build_segment.py --model 865
  --baseline custom` returns rc=0 with
  `confinement_pass: true`, `diff_bytes_total` 8012 (the
  standing custom-baseline diff). The build's promoted
  set is ledger-driven and GD does not touch the
  ledgers, so the staged source is inert for the build
  until the parent integrates adjudication-gd.json; the
  post-integration rebuild is the parent's check.

Skipped, per ponytail: no byte-granularity or
exit-state-forgiveness extension of the compare (the §1
shape is a span property; forgiving callee-saved exit
diffs would weaken every proof in the programme for
these rows); no candidate-length workaround for §3; no
re-litigation of the dissolved region (§4).

# RESULTS-NU — benchmark snapshot 5: the consolidated
numbers pack

Task NU, 2026-12-29 (night run, under the maintainer's
blanket authorization of 2026-12-29 22:49: "I authorize
everything, there are no execution risks at all").
As-of origin/main `e76a4acb3` (see §7 for the late
fold-in check).

**Every number in this report is an EMULATOR number on
the MZ basis** (RESULTS-MZ §1, which applies verbatim):
executed-instruction counts from the ae2run counting
route over each record's proof corpus; seconds are
instructions × CPI 1.0 ÷ 208 MHz — a **lower-bound
ESTIMATE** at a stated clock (DVFS point unknown);
CPI cancels in every ratio, so ratios and percentage
differences are exact in instruction space. Hardware
wall-clock remains UNMEASURED — nothing has been
flashed. Instruction counts are not hardware cycles.

Artefact: `decomp/cwork/nb-benchmarks-snapshot5.csv` —
566 rows, one per Rust port in the pool: address,
C instructions, Rust instructions, ratio, C time est.,
Rust time est., delta seconds, delta %, config, basis
(per row: fresh NU count, or the landed row it reuses
with the identity evidence).

## §1 Headline — the whole port pool, in seconds

| pool (566 records) | instructions | time (est.) |
|---|---|---|
| C total | 90,010,807 | **0.43274 s** (432.74 ms) |
| Rust total | 42,472,775 | **0.20420 s** (204.20 ms) |
| Difference | −47,538,032 | **−0.22855 s (−228.55 ms, −52.81%)** |
| Corpus ratio RS/C | **0.4719** | median record 1.0122 |

Plain reading: across one full pass over every ported
record's proof corpus, the Rust ports execute about
**half** the instructions of the C candidates — an
estimated **0.229 s less** modelled core time per pass
at 208 MHz. The **median** individual record is
1.0122× — essentially even (1.2% more instructions).
Both halves are the answer; §2 says why they differ so
much, and it is the same lesson as snapshots 3–4 plus
one new class.

## §2 Where the win sits — the three classes

The pool total is dominated by two special classes.
Split out, with the ordinary remainder shown honestly
(the classes overlap by 2 records — 0x08228ea0 and
0x082f7d78 are both frame-zero family members and
audio records — so the record counts sum to 568 over
566 records):

| class | n | C time (est.) | Rust time (est.) | Δ | ratio | median |
|---|---|---|---|---|---|---|
| Frame-zero family | 73 | 0.15019 s | 0.10058 s | −0.04961 s (−33.03%) | 0.6697 | — |
| Audio set | 86 | 0.16582 s | 0.00471 s | −0.16110 s (−97.16%) | 0.0284 | 0.0034 |
| Ordinary remainder | 409 | 0.12113 s | 0.10185 s | −0.01928 s (−15.92%) | 0.8408 | 1.0884 |

- **Frame-zero family** (membership fixed from MJ's
  own rows, band [0.66, 0.76]; MJ sums re-asserted
  exactly in §6): C candidates that zero a stack frame
  the Rust ports never materialise. Ratio **0.6697**,
  essentially the family's standing 0.6698 — three
  members' counts moved slightly under NU's fresh
  measurement (RS −3,123 in aggregate).
- **Audio set**: the −97% is **not** a like-for-like
  speed claim. NC3-A's caveat stands verbatim: 75 of
  the 81 NC2-era C candidates are gen_band simulation
  renders that zero a literal 2048-byte frame
  byte-by-byte per call (~6,150–6,180 insns/case) — a
  property of the C sim render, not of stock code.
  On the 6 hand-written C sources of that set the
  ratio is 1.0768 (NC3-A §2). Snapshot 5 adds
  0x082d5550, measured fresh here for the first time
  on this basis: C 1,267,930 insns over 103 cases
  (≈12,310/case against a 26-byte stock function —
  the count is dominated by the corpus's buffer
  sizes) → RS 1,648, ratio 0.0013.
- **Ordinary remainder** (409 records, neither
  class): ratio 0.8408 in aggregate, but the median
  record is **1.0884 — about 9% slower in Rust**.
  The aggregate beats the median because a few large
  records rewritten since MJ (0x08202fd0 at 0.2363,
  0x0824b828 at 0.2459, both fresh-measured here)
  outweigh many small records paying the
  frame-pointer tax. This is the honest "typical
  port" line: **the typical ordinary port costs
  ~9% more instructions; the class total is 16%
  less because of a minority of big wins.**

## §3 The placed set — what actually shipped in v5

On its own JV2 basis (unchanged; every placed source
identity-verified against the JV2 generation tree by
NK's audit and re-verified per row in NU's):

| placed-149 spans | instructions | time (est.) |
|---|---|---|
| C total | 6,902,102 | **0.03318 s** (33.18 ms) |
| Rust total | 5,386,130 | **0.02589 s** (25.89 ms) |
| Difference | −1,515,972 | **−0.00729 s (−7.29 ms, −21.96%)** |
| Corpus ratio RS/C | **0.7804** | median 1.0673 (JV2) |

The 150th placed record, the contained alternate
0x08294ecc, carries no span; on the MZ basis it
measures C 1,459 → RS 2,185 (ratio 1.4976).

**Boot task (the shipped package's figure, JV2 §4 /
Task NS, labelled as such):** stock boot 24,002,595
insns; the Rust-bearing v5 boot 24,002,669 insns —
**+74 instructions, +1 cycle = 4.8 ns** in the
identical 0.24038 s modelled window at 208 MHz,
same end PC, sole fault stock's own. The Rust build
costs the boot nothing measurable.

One basis note, stated plainly: snapshot 4's pool row
for 0x08210a60 carried the NB-S3 optimisation count
(RS 2,944). NK has since reverted that record's
source to the JV2 shipped content, so snapshot 5's
pool row is the MZ JV2-basis count (RS 4,827,
ratio 1.8516) — the count of the source that stands
on main today and of the bytes that shipped. The
NB-S3 keep is measured-but-unshipped and rides the
JV3 republish decision (RESULTS-NK).

## §4 Audio subset (86 records)

Snapshot 5's audio rows reproduce NC3-A's printed
sums for its 85 records **exactly** (asserted in the
builder: C 33,221,849 / RS 978,794, ratio 0.0295,
0.15972 s → 0.00471 s). With 0x082d5550 folded in
(fresh count, §2): **86 records, C 34,489,779
(0.16582 s) → RS 980,442 (0.00471 s), −0.16110 s
(−97.16%), ratio 0.0284, median 0.0034** — subject
in full to the sim-render caveat of §2. Class
subtotals for the 85 are NC3-A's (RESULTS-NC3A §2);
snapshot 5 does not restate them.

## §5 Outliers and extremes (snapshot-5 rows)

Counts: ratio ≥ 1.5 — **23 records**; ratio ≥ 2.0 —
**5**; ratio ≤ 0.5 — **76** (71 of them the audio
sim-render class and its kin).

Top-20 fastest (lowest ratio) — all in the
sim-render / frame classes; the shape is §2's, not
per-record optimisation claims:

| record | C insns | RS insns | ratio | Δ |
|---|---|---|---|---|
| 0x08309870 | 215,425 | 105 | 0.0005 | −99.95% |
| 0x0828b2fc | 486,245 | 395 | 0.0008 | −99.92% |
| 0x0828d720 | 486,245 | 395 | 0.0008 | −99.92% |
| 0x0822a578 | 215,495 | 210 | 0.0010 | −99.90% |
| 0x08265370 | 215,530 | 210 | 0.0010 | −99.90% |
| 0x0826537c | 215,460 | 210 | 0.0010 | −99.90% |
| 0x0828e358 | 215,460 | 210 | 0.0010 | −99.90% |
| 0x0828f16c | 215,530 | 210 | 0.0010 | −99.90% |
| 0x082d5550 | 1,267,930 | 1,648 | 0.0013 | −99.87% |
| 0x082d5528 | 1,268,033 | 1,751 | 0.0014 | −99.86% |
| 0x081d014c | 215,530 | 315 | 0.0015 | −99.85% |
| 0x081d053c | 215,611 | 329 | 0.0015 | −99.85% |
| 0x0825d514 | 634,274 | 927 | 0.0015 | −99.85% |
| 0x0828f5a4 | 172,536 | 252 | 0.0015 | −99.85% |
| 0x081cffcc | 634,686 | 1,030 | 0.0016 | −99.84% |
| 0x081e4fa0 | 641,056 | 1,040 | 0.0016 | −99.84% |
| 0x08228f20 | 215,635 | 350 | 0.0016 | −99.84% |
| 0x08225fa0 | 752,058 | 1,282 | 0.0017 | −99.83% |
| 0x0828e2a0 | 505,380 | 838 | 0.0017 | −99.83% |
| 0x08228f34 | 277,197 | 489 | 0.0018 | −99.82% |

Top-20 slowest (highest ratio) — the frame-pointer
tax on small leaf records, the standing class C of
MZ §3; 0x08295d64 enters the list on its first
count here:

| record | C insns | RS insns | ratio | Δ |
|---|---|---|---|---|
| 0x081d7d6e | 103 | 309 | 3.0000 | +200.00% |
| 0x081d1738 | 38 | 114 | 3.0000 | +200.00% |
| 0x082131d4 | 1,697 | 4,252 | 2.5056 | +150.56% |
| 0x08294d14 | 158 | 395 | 2.5000 | +150.00% |
| 0x0828ca60 | 110 | 275 | 2.5000 | +150.00% |
| 0x08210a60 | 2,607 | 4,827 | 1.8516 | +85.16% |
| 0x0833e464 | 260 | 476 | 1.8308 | +83.08% |
| 0x08266534 | 828 | 1,421 | 1.7162 | +71.62% |
| 0x081df6e0 | 1,050 | 1,765 | 1.6810 | +68.10% |
| 0x082c7ce8 | 948 | 1,580 | 1.6667 | +66.67% |
| 0x081d4768 | 952 | 1,579 | 1.6586 | +65.86% |
| 0x082de19c | 476 | 789 | 1.6576 | +65.76% |
| 0x081e9ff8 | 1,042 | 1,674 | 1.6065 | +60.65% |
| 0x081e4da8 | 1,362 | 2,185 | 1.6043 | +60.43% |
| 0x0821480c | 1,937 | 3,086 | 1.5932 | +59.32% |
| 0x08361c0c | 1,044 | 1,624 | 1.5556 | +55.56% |
| 0x082b54c4 | 868 | 1,344 | 1.5484 | +54.84% |
| 0x08233944 | 1,125 | 1,736 | 1.5431 | +54.31% |
| 0x08204fc4 | 1,867 | 2,855 | 1.5292 | +52.92% |
| 0x08295d64 | 2,908 | 4,424 | 1.5213 | +52.13% |

The three NE-T3 handover keeps, counted here for
the first time: 0x0827cbd8 ratio 1.2170,
0x082954dc 1.2257, 0x08295d64 1.5213 — all in the
ordinary frame-tax band; no surprises.

## §6 Method and proof

**Pool derivation (re-derived, not assumed).** The
ledger at HEAD names 565 records whose standing
source is a Rust port; plus 0x081e672c (NB-S2's
port; its ledger source still names the C file) =
**566 records**. Reconciliation against the brief's
expectation (~562, NC's closing figure): NC counted
on the MZ-480 basis and excluded both 0x081e672c
and NE-T3's three handover keeps, which landed as
ledger rows outside snapshot 4's 481. The full
arithmetic: MZ 480 + NB-S2 1 + NC audio 81 + NE-T3
3 + NC3-5550 1 = **566**.

**Reuse discipline.** A landed row (snapshot 4 /
NC3-A / MZ) is reused only where NU's identity audit
(`decomp/cwork/nu/identity.json`) verified the
record's C-candidate and Rust-port sources
**byte-identical** (git blob ids) between the row's
basis commit and HEAD — the basis RS path taken from
the basis commit's own ledger/payloads, so the
naming migration's renames are handled. 548 records
passed; 0x081e672c passed by direct blob comparison
against its NB-S2 landing commit `1d6e0067`;
0x08210a60 is the special row of §3.

**Fresh measurement.** 25 records were counted fresh
in this run (`decomp/cwork/tools/nu_run.py`, the
mj/nc3a machinery unchanged) on the in-worktree
x86-64-v2 ae2run build — binary md5 `51ad2e04…`,
**bit-identical to the daemon NC3-A/NC3-OPT
measured with**:

- the 13 records whose sources drifted from their
  landed rows' basis (post-MJ rewrites) — new counts
  in snapshot 5; the shared-481 subset's RS total
  moves by −19,882 insns net against snapshot 4,
  the big movers being 0x0824b828 (RS 19,570 →
  3,090) and 0x08202fd0 (5,465 → 1,656), plus
  0x08210a60's +1,883 from the NK revert;
- the 4 records with no landed row (NE-T3 ×3,
  0x082d5550) — first MZ-basis counts;
- an 8-record stratified **control sample** spanning
  every basis class (MJ, JV2-placed-via-MJ, NB-S3,
  NC3-A; a frame-zero member; both 3.0000 and
  0.0027 outliers): **8/8 reproduced their landed
  rows digit-exact** (asserted in the builder
  before any reuse was trusted).

**Sum-check.** Every aggregate in §§1–4 was
re-derived from the written CSV by the builder's
second pass (`decomp/cwork/tools/nu_build_csv.py`),
which also asserts: the control reproductions
(8/8), the placed-149 JV2 sums (C 6,902,102 /
RS 5,386,130), the NC3-A 85-record sums
(C 33,221,849 / RS 978,794), and the frame-zero
family's MJ-basis sums (73 records, C 31,239,325 /
RS 20,922,779). Generator verdict: **all hard
checks passed**.

## §7 Late fold-in

Tasks NT (custom-code ports) and NV (porting +
optimisation) were still running when this snapshot
closed; neither had landed a port on origin/main as
of the as-of commit `e76a4acb3` (the ledger pool
was re-derived at that head: 565 + 1, unchanged —
the only landings since the worktree base were the
NS/NW audit and manifest-text commits, which touch
no port). When NT/NV land, their RESULTS carry
their own MZ-format rows and the pool figure moves
from 566; snapshot 5 stands as the consolidated
pack for everything landed by tonight.

Skipped, per ponytail: no re-measurement of the 548
identity-verified rows (the 8/8 digit-exact control
sample across every basis class is the evidence the
reuse is sound; a full 566-record recount would
have taken hours of contended box time to re-prove
landed numbers); no per-record cycle corpus (MZ §1:
not obtainable from the existing route, none
invented).

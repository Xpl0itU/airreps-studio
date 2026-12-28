# RESULTS-LE — daemon-route sweep of the boot track's class-A standings

Task LE generalises KV's daemon driver to LD's class-A
population and runs all **45 of 45** class-A records through
the ae2run daemon route only: the 45 post-LC C-semantic boot
standings whose governing proofs reached full coverage on the
seeded differential alone (34 A-seeded + 11 A-leaf;
`decomp/cwork/ld/ld-census.json`). LD's recommendation is
executed as adopted: class A swept now, the class-B bridge
deferred, class C left on the probe permanently.

**Headline: 44 of 45 stand on the daemon route (proof-refresh
rows in the payload), 0 of 45 are convicted, and 1 of 45
(0x0800a400) is construction-limited — the daemon job cannot
adjudicate it, for a reason measured below, so its standing
is kept untouched and it carries no payload row.** The boot
headline after integration of this payload (together with
LC's pending demotion of 0x08004a00) is unchanged by LE:
**134 in C of 154 (9 C-byte + 125 C-semantic), 20 asm.**

Neither ledger was touched.

## Route and discipline

KV's construction, generalised (`decomp/cwork/le/
le_readjudicate.py`; unit-extent follow-up
`le_units.py`): original bytes from the sanctioned
`decomp/build/bootregion/probe-baseline.bin`
(`bootregion_build.py --verify` re-run this task: PASS,
byte-identical to the corrected re-capture); the standing
candidate's shipped source (the ledger's recorded
`c_conversion.source`) compiled exactly as
bootregion_probe.py compiles it (gcc13@-Os, VMA-linked at
the real address); callees from the ledger's `calls` set
(the tranche manifests' callee set); `returns_value` from
the governing tranche's manifest where one exists (four HN
records run with `returns_value` false, 0x08006834 with the
CN manifest's true over the CE-era soft-float manifest's
false), else the probe's own default true. The verdict
engine is the ae2run daemon only
(`ae2run_client.semantic_check_vma_rs`, default daemon
mode — the run's recorded env has AE2RUN_GROUND_TRUTH and
AE2RUN_CHAIN both unset), 128 seeded cases per record, KV's
case count. bootregion_probe.py is used solely as a
compiler driver; no Python differential adjudicated
anything.

Route controls ran first, before any population verdict was
read (KV discipline), and both reproduced KV exactly:

- 0x08005dc6 (clean control): daemon **PASS**, 128 cases.
- 0x08004a00 (negative control, KV's convicted caveat row,
  not in the LE population): daemon **FAIL**, case 0: r0
  differs (orig r0=0x20007FEC cand r0=0x20007BD4) — the
  era's recorded delta 0x418, reproduced digit for digit.

Classification rule, stated once and applied uniformly:
a daemon PASS at the record's faithful construction is a
stand (proof-refresh row); a daemon FAIL at a faithful
construction is a conviction (demotion row); a shortfall
attributable to the construction itself — a corpus or
placement limit of the route, not a candidate divergence —
is neither: the standing is kept, no payload row is
written, and the reason is recorded here. Two construction
questions arose and are settled in §2 and §3.

## §1 Per-row outcomes (denominator 45 throughout)

| address | LD class | by | construction | daemon result | outcome |
|---|---|---|---|---|---|
| 0x0800304e | A-seeded | Task HO | census-span | PASS (117 cmp / 11 skip) | stands (refresh) |
| 0x08003110 | A-seeded | Task HN | census-span | PASS (128 cmp / 0 skip) | stands (refresh) |
| 0x08003174 | A-leaf | Task BY | census-span | PASS (127 cmp / 1 skip) | stands (refresh) |
| 0x080031a0 | A-seeded | Task HO | extent | PASS (128 cmp / 0 skip); first sweep FAIL | stands (refresh) |
| 0x080031fc | A-seeded | Task HN | census-span | PASS (21 cmp / 107 skip) | stands (refresh) |
| 0x08003230 | A-seeded | Task HN | census-span | PASS (128 cmp / 0 skip) | stands (refresh) |
| 0x080032d4 | A-leaf | Task BY | census-span | PASS (50 cmp / 78 skip) | stands (refresh) |
| 0x08003f3e | A-leaf | Task BY | census-span | PASS (128 cmp / 0 skip) | stands (refresh) |
| 0x08003ff4 | A-seeded | Task HN | census-span | PASS (128 cmp / 0 skip) | stands (refresh) |
| 0x0800402c | A-seeded | Task HO | census-span | PASS (128 cmp / 0 skip) | stands (refresh) |
| 0x080040a4 | A-seeded | Task CE | census-span | PASS (128 cmp / 0 skip) | stands (refresh) |
| 0x08004104 | A-seeded | Task CE | census-span | PASS (128 cmp / 0 skip) | stands (refresh) |
| 0x08004ea0 | A-seeded | Task HO | census-span | PASS (128 cmp / 0 skip) | stands (refresh) |
| 0x08005dc6 | A-seeded | Task CN | census-span | PASS (128 cmp / 0 skip) | stands (refresh) |
| 0x08005e48 | A-leaf | Task BY | census-span | PASS (128 cmp / 0 skip) | stands (refresh) |
| 0x080067e0 | A-seeded | Task HO | extent | PASS (128 cmp / 0 skip); first sweep PASS | stands (refresh) |
| 0x08006834 | A-seeded | Task CN | census-span | PASS (128 cmp / 0 skip) | stands (refresh) |
| 0x080068b0 | A-seeded | Task HP | census-span | PASS (128 cmp / 0 skip) | stands (refresh) |
| 0x080084f0 | A-seeded | Task HN | census-span | PASS (128 cmp / 0 skip) | stands (refresh) |
| 0x08008524 | A-leaf | Task BY | census-span | PASS (128 cmp / 0 skip) | stands (refresh) |
| 0x0800854c | A-seeded | Task CE | census-span | PASS (128 cmp / 0 skip) | stands (refresh) |
| 0x08008658 | A-seeded | Task CE | census-span | PASS (128 cmp / 0 skip) | stands (refresh) |
| 0x08008880 | A-seeded | Task HO | census-span | PASS (128 cmp / 0 skip) | stands (refresh) |
| 0x08008938 | A-leaf | Task BY | census-span | PASS (128 cmp / 0 skip) | stands (refresh) |
| 0x08008960 | A-leaf | Task BY | census-span | PASS (128 cmp / 0 skip) | stands (refresh) |
| 0x08008970 | A-seeded | Task CN | census-span | PASS (128 cmp / 0 skip) | stands (refresh) |
| 0x08008b00 | A-leaf | Task BY | census-span | PASS (109 cmp / 19 skip) | stands (refresh) |
| 0x08008b1c | A-seeded | Task HO | extent | PASS (53 cmp / 75 skip); first sweep FAIL | stands (refresh) |
| 0x08008b28 | A-seeded | Task HN | census-span | PASS (70 cmp / 58 skip) | stands (refresh) |
| 0x08008b48 | A-seeded | Task HN | census-span | PASS (128 cmp / 0 skip) | stands (refresh) |
| 0x0800a360 | A-seeded | Task HN | census-span | PASS (55 cmp / 73 skip) | stands (refresh) |
| 0x0800a3d0 | A-seeded | Task HO | extent | PASS (128 cmp / 0 skip); first sweep PASS | stands (refresh) |
| 0x0800a400 | A-seeded | Task HO | extent | FAIL (case 0: r0 differs (orig r0=0x00000010 cand r0=0x0000F167)); first sweep FAIL | construction-limited — kept, no payload row |
| 0x0800a4fa | A-seeded | Task CN | census-span | PASS (128 cmp / 0 skip) | stands (refresh) |
| 0x0800a5c4 | A-leaf | Task BY | census-span | PASS (128 cmp / 0 skip) | stands (refresh) |
| 0x0800a644 | A-leaf | Task CE | census-span | PASS (128 cmp / 0 skip) | stands (refresh) |
| 0x0800a874 | A-seeded | Task CE | census-span | PASS (128 cmp / 0 skip) | stands (refresh) |
| 0x0800b634 | A-seeded | Task HN | census-span | PASS (128 cmp / 0 skip) | stands (refresh) |
| 0x0800b650 | A-seeded | Task CE | census-span | PASS (128 cmp / 0 skip) | stands (refresh) |
| 0x0800b684 | A-seeded | Task HO | extent | PASS (128 cmp / 0 skip); first sweep FAIL | stands (refresh) |
| 0x0800b686 | A-seeded | Task HO | extent | PASS (128 cmp / 0 skip); first sweep PASS | stands (refresh) |
| 0x0800b7c8 | A-seeded | Task CE | census-span | PASS (128 cmp / 0 skip) | stands (refresh) |
| 0x0800b818 | A-leaf | Task BY | census-span | PASS (128 cmp / 0 skip) | stands (refresh) |
| 0x0800bab4 | A-seeded | Task CE | census-span | PASS (64 cmp / 64 skip) | stands (refresh) |
| 0x0800c0e0 | A-seeded | Task CE | census-span | PASS (128 cmp / 0 skip) | stands (refresh) |

Tally over the class-A denominator of 45: **stands 44,
convicted-FAIL 0, construction-limited 1.** Skipped cases
are the daemon's own model behaviour (a case that faults
on a seeded pointer is skipped, identically for both
sides); the thinnest PASSes are 0x080031fc (21 compared of
128), 0x080032d4 (50), 0x08008b1c (53 at extent) and
0x0800a360 (55) — their refresh rows carry the daemon's
figures verbatim, so what the daemon did and did not
exercise is on the record rather than smoothed over. As
LD stated of the census, an A-sweep PASS re-verifies
agreement under the daemon's generator and memory model;
it is not coverage-identical to the probe's proof, and no
refresh row claims otherwise.

## §2 The shared-body unit records (7 of 45)

Seven class-A records are entries of Task HO shared-body
units, whose candidate source converts a whole parent
extent as one unit while the ledger census size is only
the entry spacing: 0x080031a0 (16 of 92 B), 0x080067e0
(84 of 208 B), 0x08008b1c (12 of 28 B), 0x0800a3d0
(48 of 60 B), 0x0800a400 (12 of 60 B), 0x0800b684
(2 of 56 B), 0x0800b686 (54 of 56 B). The first sweep ran
KV's construction literally (orig truncated to the census
size) and returned FAIL for 0x080031a0, 0x08008b1c,
0x0800a400 and 0x0800b684: a truncated original executes
zero-fill past its span while the candidate executes its
full body, so those FAILs measure the construction, not
the candidates — the same corpus-artefact shape KQ named
for coverage shortfalls, here in span form. The faithful
construction is the era proof's own: orig over the unit
extent (stated in each unit source's header), entered at
the record's address, callees unioned over the unit's
entries (`le_units.py`). At extent, six of the seven PASS
(0x080031a0, 0x080067e0, 0x08008b1c, 0x0800a3d0,
0x0800b684, 0x0800b686) and their refresh rows record
both constructions and both verdicts. The seventh is §3.

## §3 0x0800a400 — construction-limited, not convicted

0x0800a400 FAILs identically under both constructions
(case 0: r0 differs, orig r0=0x00000010 cand
r0=0x0000F167), and the reason is in the original bytes
themselves (capstone disassembly of the sanctioned
baseline, this task): the entry is three instructions —
`ldr.w r3, [r0, #0xb0]`; `ldrb r1, [r3, #1]`; `b.w
0x0800a3d0` — an unconditional branch to the unit head,
which lies *below* the entry. The daemon job places its
span at the entry address and cannot present the head's
bytes at 0x0800a3d0 while entering at 0x0800a400 (LD
part 2, bridge item 5: interior entries are exactly the
missing job field), so the original side executes
out-of-span content at the head while the candidate side
executes its compiled shared body. The divergence is
fully explained by the placement limit; no daemon
construction available today adjudicates this record.
Under the uniform rule its standing is kept, it carries
no payload row (a refresh would claim a daemon PASS that
did not happen; a demotion would claim a conviction the
evidence does not support), and it joins the class-C
interior entries in substance: daemon-adjudicable only if
the deferred bridge ever grows entry≠span-start jobs.

## §4 Run notes

The sweep ran under heavy box contention. The ae2run
daemon died mid-job on three driver attempts (memory
exhaustion among parallel tranches); the client refused
every killed run (no verdict was taken from any of them —
the Task GV fail-closed behaviour working as designed),
and the checkpointed drivers resumed to completion:
controls + 45 of 45 population records, then 7 of 7 unit
re-runs. Run artefacts: `decomp/cwork/le/le-daemon-out
.json` (controls + first sweep, with per-record source /
orig / cand SHA-256 and build config, JR-style
provenance), `le-units-out.json` (extent re-runs),
`le_readjudicate.py`, `le_units.py`, run logs.

## §gates

- Name scrub over all LE files (le_readjudicate.py,
  le_units.py, le-daemon-out.json, le-units-out.json,
  adjudication-le.json, this file): 0 matches (pattern
  from ~/workspace/.scrub-name, read by grep -f, never
  printed).
- Ledgers untouched: `git status` on
  decomp/ledger-bootregion.json and decomp/ledger.json
  clean for this task's hand — LE wrote only
  decomp/cwork/le/*, decomp/cwork/adjudication-le.json
  and this file. (Build artefacts under
  decomp/build/bootregion-probe are the probe's own
  outputs.)
- Boot build unaffected: `bootregion_build.py --verify`
  PASS this run (byte-identical to the corrected
  re-capture, 0x14000 bytes).
- Sanctioned-input evidence: original bytes read only
  from probe-baseline.bin via the sanctioned boot tools'
  own artefacts; the boot region was never read by any
  other route.
- Daemon-mode evidence: le-daemon-out.json and
  le-units-out.json record AE2RUN_GROUND_TRUTH and
  AE2RUN_CHAIN both unset for every run; the only engine
  that returned a verdict is the ae2run daemon.
- Counts re-derived from raw outputs: population 45
  (34 A-seeded + 11 A-leaf, from ld-census.json);
  controls 2 (1 PASS as expected, 1 FAIL as expected);
  first sweep 41 PASS / 4 FAIL; unit re-runs 7
  (6 PASS / 1 FAIL); final outcomes over 45: stands 44,
  convicted 0, construction-limited 1 (0x0800a400).
  Payload rows: 44, matching the stands tally.
  Headline arithmetic: LE changes no standing, so the
  post-integration boot headline stands as LC left it —
  135 − 1 (0x08004a00) = 134 in C of 154 (9 C-byte +
  125 C-semantic), asm 19 + 1 = 20.

# RESULTS-HB — HA phase 2: depth-2 callee-store chasing + the provenance pool

Task HB (maintainer's decision, 2026-12-26): build
depth-2 callee-store chasing first, then run the
1,026-record provenance pool. Discipline: ponytail
ultra, superpowers checking (gates in §5), caveman
ultra reporting. Daemon rules per RESULTS-GV:
adjudication on the ae2run daemon via ae2run_host
only; the Python chain is gate ground-truth only.
Nothing here includes the maintainer's personal name.

Census frame: S865 **7,191 in C of 11,229 active
census (64.0%)** at HB start (the 3 GD-unit
dissolutions landed after HA). HB's payload carries
11 PROMOTE verdicts, one of which (0x0820cd7c)
restates HA's pilot promotion; **net new promotions
10 → 7,201 in C of 11,229 (64.1%)** on integration,
subject to the parent's record-diff recount.

## 1. Stage 1 — depth-2 callee-store chasing

Built in `tools/ha_produce.py` (the production
analysis only; `ft_formed.py` untouched):

- `_track_block` — an offset-exact tracker over one
  basic block: per register, the exact offset from
  the buffer base, or void. Only mov and
  add/sub-immediate chains propagate; any other
  writer (loads, calls, pops, mvn, shifted movs)
  voids the register.
- `_forward_of(fn, argk)` — meet-over-paths over the
  callee's block graph: a forwarding site
  (site, target, reg, delta) is reported only when
  EVERY path from the callee's entry to the site
  agrees on the pointer's offset. A register carried
  around a loop or merged from disagreeing paths is
  void. This replaces a first linear version, which
  address-order artefacts (an exit-path pop sitting
  between a save and a use) silently voided — the
  CFG form is the sound one.
- `_deep_store_obs` — the chase: from the depth-1
  callee's argument, follow evidenced forwards to
  the function whose own stream stores through the
  pointer at the needed offset (the same linear
  `track` store vocabulary as depth 1).

Guard set — mirrors depth 1 exactly, no more, no
less: (a) every hop is a real bl/blx with a
path-exact offset; (b) the final store is evidenced
in the writer's stream; (c) the depth-1 guards hold
unchanged (the target-side call dominates every
load of the slot; frame guard; pop pairing).
Depth 1 does not require the callee's store to
dominate the callee's returns, so depth 2 does not
require the forwarding call to dominate the
depth-1 callee's returns either: production claims
a realisable post-call content, as at depth 1.

**Depth 3 fell out and is built**: where the
depth-2 function forwards again through a direct
call, the same chase recurses one more hop —
identical guards per hop, the full chain named in
the path string, a fourth hop not built. Chains
ending in indirect dispatch (a tail call through a
loaded pointer, e.g. 0x081cf5a8's `bx ip`) still
refuse: no static hop can evidence them.

**Per-pop-site entry forms: NOT built.** They do
not share stage-1 machinery — they are a sweep-side
change (per-site tagging in ft_formed's provenance
sweep plus per-site pairing in _pop_pairing), while
stage 1 is production-side. Recorded as still
unbuilt, per the brief's no-gold-plating rule.

### 1.1 What the pilot sample taught (before the pool)

The extended analyse() produces ZERO new
productions on HA's 100-record pilot sample, and
the reasons are evidenced per chain, not assumed:
the sample's flagship chain (0x081d59cc) runs
target → helper → arg-permuting forwarder
(0x081cf610) → dispatcher (0x081cf5a8) that
tail-calls through a struct-loaded pointer — the
writer is behind an indirect call. Other sample
chains end in stores through computed bases
(`str r3, [r4]`, r4 arg-derived: outside `track`'s
plain-arg store vocabulary, a depth-1 limitation
too) or in writeback range loops. The machinery is
correct on the sample; the sample's chains simply
do not terminate in plain-arg fixed-offset stores.
The pool (§3) is where the chase was measured.

### 1.2 Regression gate (stage 1)

- HA-on re-run of the 100 pilot records with the
  extended analysis (`hb-regression-on.json`):
  **100/100 records identical verdict + coverage
  vs the HA pilot** — the 0x0820cd7c promotion
  stands (C-semantic, 6/6), uncovered blocks
  808 = 808, zero new FAILs, zero regressions.
- HA-off re-run (`hb-regression-off.json`):
  **100/100 identical** verdict + coverage +
  comparable vs `ha-pilot-off.json`. ft_formed.py
  is untouched by HB, so the flag-off path is
  structurally unchanged; the run proves it.
- One pre-existing discrepancy, not an HB effect:
  the pilot raw's production table for 0x082d71fc
  was recorded by a pre-fix iteration of analyse()
  (it lists the record as its own caller; the
  committed analysis excludes self-callers).
  Pristine HEAD analyse() reproduces the HB table
  for this record exactly (verified by git stash
  during stage 1); its verdict (FAIL, 53/98) and
  coverage are identical in pilot and HB runs.

## 2. Stage 2 — the pool

Population (`tools/hb_population.py`, RESULTS-HA
§7's rule): every record whose GU formed raw
carries a provenance-family joint diagnosis
(no-operand, rhs, unknown-field, arr,
*-unmodelled) → **1,026 records**, all in
population-gu. Verdict split by source raw: GU
raws give 1,025 coverage-partial + 1 FAIL; §7's
"1,023 + 3" additionally counted GW's later
re-runs of 0x082cce0c and 0x08358220 as FAIL. The
record set is identical either way.

Run: `tools/hb_run.py`, GU configuration + HA_EXT
+ the HB production analysis, daemon-adjudicated,
checkpointed per record (`hb-pool-raw.json`).
Wall time ~2 h 50 min including two records over
7 min (0x08284d60 class).

## 3. Pool outcome

| transition (GU → HB) | records |
|---|---:|
| coverage-partial → coverage-partial | 1,011 |
| coverage-partial → C-semantic | 11 |
| coverage-partial → FAIL | 3 |
| FAIL → FAIL | 1 |

- **Promotions: 11 verdicts, 10 net-new**
  (0x0820cd7c restates HA's pilot promotion):
  0x081e5378, 0x081f84f0, 0x081f8a20, 0x0820cd7c,
  0x08212aac, 0x082130b0, 0x0821ee64, 0x08275308,
  0x0828776c, 0x082aa340, 0x082d5578 — all
  C-semantic at full coverage.
- **Uncovered blocks: 8,636 → 8,471 (−165,
  −1.9%)** across the pool.
- **3 new FAILs** — §4.
- Zero ERROR records; zero verdict regressions
  among stays (every other record's coverage is
  unchanged or better vs GU — the transitions
  table is the whole story: the only
  coverage-partial records that changed class are
  the 11 promotions and the 3 FAILs).

### 3.1 Yield split by provenance sub-class

Productions present in pool tables (locations):
entry 5,277 · stack-arg 1,331 · depth-1 23 ·
depth-2 5 · depth-3 4.

Drawn in passing cases, and block gains attributed
per drawn class (a record's gain is attributed to
each production class its passing cases drew;
classes are disjoint in practice here — the column
sums to the pool total):

| class | records drawing | blocks gained | promotions resting on it |
|---|---:|---:|---:|
| transport / none drawn | — | 113 | 6 |
| entry | 93 | 35 | 5 |
| depth-2 | 1 (0x081d8dd8, +13) | 13 | 0 |
| depth-1 (callee store) | 1 | 3 | 0 |
| stack-arg | 3 | 1 | 0 |
| depth-3 | 0 | 0 | 0 |

Reading: the pool's yield is again carried by
transport forms (the pilot's shape) and by entry
production. The depth-2/3 chase produced real,
verified chains — 9 productions over 6 records —
and exactly one record (0x081d8dd8) drew one into
passing cases, gaining 13 blocks. No promotion
rests on a callee-store production of any depth.
The callee-written stack-buffer family is real but
thin at every depth the static evidence reaches:
most chains terminate in indirect dispatch,
computed-base stores, or range loops (§1.1), and
the refusals below are the soundness rule's
accounting of that.

Refused, still (HB joint_diag, blocks):
stackin-unproduced 632 · entry-unproduced 1,026 ·
no-operand (other provenance deaths) 2,329 ·
rhs 358 · callret-pointer-arith 114 ·
pand-unmodelled 142 · the *-unmodelled family
~290 · unknown-field 51 · arr 14. The successor
ceilings are unchanged in kind from HA §5.2:
path-condition (satisfied-but-not-entered),
two-input provenance, and environment reads.

## 4. The 3 new FAILs — productions verified

0x08223954, 0x0824cec0, 0x0824f230 were
coverage-partial under GU and FAIL under HB, each
on a joint case drawing a produced stack location
(stack-arg for the first, depth-1 callee stores
for the other two). No depth-2/3 production is
involved in any of them. Gate (a) re-verified
every deciding production with a fresh analyse():
all are image-evidenced depth-1 facts (caller
stores to the outgoing slot before the call;
callee stores through the buffer argument; the
call dominates the slot's loads). The divergences
are therefore honest: on states the image can
actually produce, the original and the candidate
disagree. Whether each is a candidate defect or a
coupled-value artefact (the drawn slot value is
independent of the execution state that determines
the true stored value — the class GX convicted
elsewhere) is bug-hunt work, not HB's; the records
stay asm with the FAIL diagnosis recorded. No
promotion rests on any of these productions.

## 5. §gates (Ship-It) — `tools/hb_gates.py`, all PASS

- (a) Headers vs raw: all 1,026 payload entries
  re-derived from `hb-pool-raw.json` (verdict,
  comparable, blocks covered/total) — match.
  All 11 promotions: mechanism classes recomputed
  from the raw cases match the payload
  ha_mechanism and the staged headers. Every
  depth-2/3 promotion (there are none — no
  promotion drew a deep production) — vacuous;
  instead, **all 9 depth-2/3 production paths
  across 6 records re-verified hop by hop from
  the image**: each path regenerates verbatim
  under a fresh analyse(), each forwarding call
  is a member of _forward_of's path-exact set,
  and the final store is present in the writer's
  raw disassembly through the claimed register at
  the claimed displacement (the checker's first
  run missed conditional writeback stores —
  `strbne r2, [r0], #1` — in 0x082665ee; the
  stores are there, six of them, and the checker
  now strips condition suffixes). The 3 new
  FAILs' deciding productions re-verified the
  same way (§4).
- (b) Counts re-derived from the raw files by
  hb_gates.py: transitions, uncovered totals,
  per-class production/usage counts — match §3.
- (c) All 11 staged sources compile under the
  chain configuration (arm gcc13 -Os, ghidra_types
  preinclude, chain BUILD flags).
- (d) Name scrub: payload, RESULTS-HB, the HB
  tools, ha_produce.py and the staged sources —
  0 hits.
- (e) Confinement with sources staged:
  `build_segment.py --model 865 --baseline custom`
  → `confinement_pass: true`. (The parent's
  post-merge rebuild remains the integration
  check, as in every tranche.)

Stage-1 regression evidence is §1.2 (separate
gate, run before the pool): HA-on 100/100
identical to the pilot, HA-off 100/100 identical
to the pilot baseline.

## 6. What HB leaves

- Depth-2/3 chasing is built, gated, and measured:
  its pool yield is 9 productions, 13 blocks, 0
  promotions. The wall's callee-written family is
  not a depth problem any more — it is a
  termination problem (indirect dispatch,
  computed-base stores, range loops), and those
  are different mechanisms, named here, unbuilt.
- Named unbuilt refinements, updated: per-pop-site
  entry forms (sweep-side; §1); store-base
  tracking in the writer vocabulary (would lift
  the plain-arg restriction on `track` stores at
  every depth); range-write production for
  writeback loops.
- The 3 new FAILs (§4) join GX's 53 undecidable
  divergences as the bug hunt's starting list.

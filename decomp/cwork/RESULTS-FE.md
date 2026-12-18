# Task FE — closing out the S865 999

Date: 2026-12-18. Tools: `verify_ej.py` / `verify_dz.py` in
place (one registry added, §1.4); no new runner. The ledger
was not touched; verdicts are in `adjudication-fe.json`.

## 1. Part 1 — 0x08248a44: case 39 is an impossible-input case

The record (span 956, 69 blocks) is a table-report walk:
an entry gate `(ext_081fdb00(a0) & 0xbf) == 0`, then a walk
writing N records of 11 bytes from `sp+0x54`, where N is the
count byte of a RAM table. The output buffer is memset for
exactly 4 records (`0x2c` bytes); the saved registers sit at
`sp+0x84` and the saved LR at `sp+0xA4` — in the original,
residue past the frame, unreachable to the walk (Task ES).
Generic cases 37/38 (seeded counts 36/62) are explained by
the saved-slot model. Case 39 was the ceiling: the walk
reaches the candidate's own saved-LR slot, the candidate
never returns, and no compare-layer model covers a
non-returning run. The open question was whether case 39's
input is caller-possible. It is not, on three independent
grounds, all measured fresh from the stock image:

### 1.1 The callers

Exactly four call sites exist in the image (the census
caller inversion agrees): 0x08248e0c (a0=0, a1=0,
tail-branch), 0x08248e14 (a0=0, a1=1), 0x08248e78 (a0=0,
a1 in {0,1}), 0x08248ec0 (a0=0, a1=0). **All pass a0=0.**
Case 39 has a0=2, so it is caller-impossible on its own;
a0 feeds only the entry gate.

### 1.2 The count bound: N <= 4 by construction

The count byte lives at 0x142347f1. `ext_08221600`, which
the generic corpus models as returning a possibly-NULL
pointer, is a literal-load getter (`ldr r0,[pc,#0];
bx lr`) returning the constant 0x142347f1 — the corpus's
P=0 is impossible on its own. Every writer of the count
byte in the image (complete enumeration: all literal
references to 0x142347f1 sit in the 0x08221xxx table
module; the neighbouring pointer 0x142347ec's writers
store at +0 only, a different state byte):

- 0x08221790 — init writes 0.
- 0x082213c8 — the add-entry path refuses count > 3
  (`cmp r5,#3; bls`) before incrementing: **count <= 4
  invariant**.
- 0x08221280 — delete/compact only shrinks.
- 0x08221608 — rebuild sets count := the number of
  flag-1 entries in a received message.

The message is bounded by construction: its sole
constructor 0x08221300 builds a 0x36-byte message (magic
0x39, subtype 0x0d) and memcpies **exactly 0x21 = 33
bytes** (count + 4 records) from the table; the receive
dispatcher 0x0821ee64 (subtype 0x0d) is the rebuild's
sole caller. At most 4 flag positions exist in any
receivable message. N=200 — and the whole overrun region
N>=5 — is unreachable through the image's own call graph.

### 1.3 The fault set is exactly the impossible region

Seeded counts for the all-zero callee-model block
(method validated against ES's measured case 37):
case 37 -> 36, case 38 -> 62, case 39 -> 200. A per-case
fault probe over both generic corpora shows every fault
is the identical signature ("candidate fault: Invalid
instruction where original completed"), every one in a
P=0 callee-model block, and **every faulting case's
seeded count is >= 102** (gen 45 cases, gen2 18 cases);
surviving cases top out at 97 — the candidate's compiled
frame reaches its saved-LR slot only past ~100x11 B of
walk writes. The fault set and the caller-impossible set
coincide.

### 1.4 The exclusion mechanism

`verify_dz.py` gains a `GEN_DROP` registry in the
established registry style: per-record generic-corpus
case exclusions, droppable ONLY with caller evidence on
record; dropped indices are reported as `dropped_cases`
in the run output. `verify_ej.py` declares this record's
set (gen 45 + gen2 18 indices) in a Task FE section with
the §1.1–1.3 evidence in the comment. Sibling cases with
seeded counts 5..97 still compare under the saved-slot
model and stay in the corpus — only the uncomparable
fault set is dropped.

### 1.5 Re-run and verdict

Baseline reproduced first (std PASS, gen fails at case
39, blocks 34/69). With the exclusion: **std PASS (127
cases), gen 52 compared, gen2 76 compared, zero
failures.** Block coverage remains **34/69**: the 35
uncovered blocks are the post-walk arms, which need
formed count-2/3/4 tables (and a formed callback table
for the `blx r1` loop at 0x08248cb2) that no generic
corpus builds.

**Verdict: stays asm (coverage-partial), final.** The
case-39 ceiling is closed as an impossible-input case
with caller evidence; the record leaves the pending
column. It is convertible-in-principle (§2, class iii):
closing it is a bounded formed-table steering campaign,
not a harness-limit stay.

## 2. Part 2 — the closing enumeration of the 999

Population: ledger records with tier
`byte-identical-recompiled` (exactly 999) and
`c_conversion.form == 'asm'`. At FE start the ledger as
written holds **178**, not FD's 177 — reconciled in
§2.1. Every record is classified below into exactly one
class from its ledger reason (the evidence pointer);
the machine-readable lists are in
`adjudication-fe.json`.

### 2.1 The one-field ledger inconsistency

0x082016fc: form reads `asm`; its reason (Task EX)
states the Task EW C-semantic promotion was re-verified
and stands; `adjudication-ex.json` carries verdict
"stays C-semantic … full chain zero failures, 85/85";
the staged source `src/unassigned/func_082016fc__082016fc.c`
is present. The record is in C in fact; only the form
field is wrong. FE does not touch the ledger — the
parent merge fix is one field (form -> C-semantic, EX
reason unchanged), and it reconciles FD's 822/177 with
the as-written 821/178 exactly.

### 2.2 Class (i) — justified stays by design: 4

- **Non-returning fatal paths (2):** 0x08267dd4,
  0x08267e20 — by construction: the error path posts a
  record to 0xFFFFFFF1 and spins forever (`b .`); the
  differential requires a return, so no comparable case
  exists. (The EX-era catalogue said 3; the current
  ledger holds 2 — the third is no longer an asm record.)
- **FP-protocol signature (1):** 0x08305330 — stays asm:
  no byte-identical build (Task DM listing
  classification).
- **Throughput stay (1):** 0x0827a380 — proven
  equivalent on its bespoke corpus (5/5, full coverage
  6/6); the standard/generic corpora are environmentally
  infeasible for it (Task DR).
- The catalogue's **async poll loop** is no longer in
  this population: 0x081e1200 is C-semantic in the
  current ledger (promoted after EW).

### 2.3 Class (ii) — fragment rows, no C-convertible extent: 52

- **(ii-a) Proven no-extent by EW's fresh decodes
  (38):** the brief's "38" verifies exact
  against the ledger (reason: "no C-convertible extent
  exists"). Staggered suffix rows in data fields,
  data-pattern boundaries, mid-body/veneer tails inside
  byte-identical assembly clusters; the rows are not
  function entries.
  0x081cad0c, 0x08306678, 0x08306788, 0x0830ac14, 0x0830acfa,
  0x0830ad1a, 0x0830c498, 0x0830c4a0, 0x0830c4ae, 0x0830e48c,
  0x0830e848, 0x0830e856, 0x0830f6f0, 0x0830f7a4, 0x083101f6,
  0x083117ec, 0x083175be, 0x083179e6, 0x08320bae, 0x08322304,
  0x08322306, 0x083241f8, 0x0832925a, 0x0832c318, 0x0832cf10,
  0x0832e538, 0x0832f6c0, 0x08330a98, 0x08340384, 0x08340850,
  0x08341b74, 0x08341e0e, 0x08341e10, 0x08341e12, 0x08341e14,
  0x08341e16, 0x083421e4, 0x083421fc
- **(ii-b) Descent-dead fragments (8):** the
  enclosing scanned unit's span contains data bytes;
  gen_band descent dies at the identical address Task
  DQ recorded, so neither unit nor row has a coherent
  extent ("no coherent unit extent exists").
  0x08315c2e, 0x08319d32, 0x0831a2be, 0x0831c2c4, 0x0831f040,
  0x0832121a, 0x08333834, 0x083411fe
- **(ii-c) Unit fragments (4):** rows whose extent
  is an enclosing unit row outside the 999; they follow
  their units. 0x082505ac (unit 0x082504f4, std
  INCONCLUSIVE), 0x08261b1c (unit 0x08261abc,
  INCONCLUSIVE, zero comparable cases), 0x08318558
  (unit 0x0831841a, INCONCLUSIVE). 0x0825262c's reason
  is stale: its unit 0x08252600 was promoted by Task EX
  (out-of-census, 158/158), so the row is a shared tail
  inside a converted unit's span — no standalone extent
  either way.
  0x082505ac, 0x0825262c, 0x08261b1c, 0x08318558
- **(ii-d) Mid-body pair (2):** 0x082184f8,
  0x08218500 — one shredded unit inside
  cluster_08218000.S; the fresh run FAILs on r7 (live
  caller state) at std and generic case 0, proving the
  bytes are mid-body code, not an ABI entry.

Fragment family total: 52 — matches RESULTS-EW §6's
"52 fragment stays" exactly. The older catalogue phrase
"caller-frame fragments x10" does not map onto any
current sub-count; the four sub-classes above are the
ledger's own reasons, and they supersede it.

### 2.4 Class (iii) — convertible-in-principle, coverage-partial: 64

Records with a standing candidate and zero-failure
chains whose uncovered blocks need per-record bespoke
steering — the hand-steering grind, each with its
best-known coverage figure in its ledger reason. This
class includes 0x08248a44 (§1: 34/69, ceiling now the
formed-table campaign) and 0x0820cdbc (123/232; its EX
reason text says "outside the 999 census subset" but
its tier places the row inside the 999 — a wording
leftover, flagged here; the classification follows the
tier). Nothing in this class is blocked by a harness
limit; each closes with its own formed corpus.
  0x081d8f20, 0x081dadb4, 0x081dce68, 0x081e87d8, 0x081f1460,
  0x081fdd20, 0x081fde74, 0x08201284, 0x0820a0f4, 0x0820cdbc,
  0x08210bcc, 0x08213c24, 0x082208f4, 0x08224b48, 0x08228fa4,
  0x0823e0a8, 0x08245c34, 0x08246728, 0x08248a44, 0x0824c12c,
  0x0824d5d4, 0x082681ec, 0x082686a4, 0x0826c668, 0x082745ac,
  0x08274788, 0x0827590c, 0x0827ad60, 0x0827f500, 0x08280480,
  0x08289b0c, 0x0828fb28, 0x08290670, 0x08295158, 0x08295798,
  0x0829c930, 0x0829efb8, 0x0829faa4, 0x082a386c, 0x082a3b30,
  0x082aa388, 0x082c1210, 0x082c5dec, 0x082c61cc, 0x082ca640,
  0x082cfd14, 0x082d3ab0, 0x082dad6c, 0x082e61a4, 0x082e7a30,
  0x082eedec, 0x082ef4a4, 0x082f539c, 0x082f94c0, 0x083011c0,
  0x0830603e, 0x08348554, 0x0834f230, 0x0834fb00, 0x08350bb4,
  0x08350ed4, 0x083540dc, 0x0835c668, 0x083653f0

### 2.5 Class (iv) — the stale-verdict and model-limited tail: 57

- **(iv-a) Generator-support stays (19):** CQ-era
  `gen_band produced no candidate` (sim backend shapes:
  udf arity, operand kind, mov into sp, vcvt, ldmdb,
  uxtab, smlawb, vmov). Never adjudicated on the
  current chain; the DP-era generator postdates the
  verdicts.
  0x081caea8, 0x081e6ec0, 0x082022bc, 0x082429cc, 0x08243740,
  0x08246a90, 0x08260fd8, 0x0829dd78, 0x082dfdf4, 0x082e31bc,
  0x082e6b84, 0x082e6e60, 0x082f2d80, 0x082ff52c, 0x08300e80,
  0x08302c6c, 0x08305838, 0x08344e98, 0x0834af24
- **(iv-b) Band-era FAIL verdicts (22):** CQ-era
  "steered differential FAIL" records never re-run on
  the current chain. The chain has since convicted
  multiple band-era artefacts (EQ's miner finding, ES's
  two harness convictions, EX's CQ-translation fix), so
  these FAILs are stale until re-run; none is evidence
  against its candidate today.
  0x081dd0dc, 0x081ddda8, 0x081fff24, 0x0821ac20, 0x0823be6c,
  0x082411a4, 0x08266c34, 0x0826e2f8, 0x0829aa14, 0x082dbc14,
  0x082ddc10, 0x082e1c4c, 0x082e2d50, 0x082e752c, 0x082ecf3c,
  0x082eddb8, 0x082ee690, 0x082f0978, 0x082f2278, 0x082f3308,
  0x082f359c, 0x08301ef8
- **(iv-c) Micro/inconclusive leftovers (12):**
  DM-era listing-classified micro-rows (4–12 B,
  extended differential INCONCLUSIVE with zero
  comparable cases), plus 0x081f99ae (0 comparable
  cases) and 0x08302f88 (band-era FAIL resting on a
  recorded "worker error" — no verdict value at all
  until re-run).
  0x081f99ae, 0x08217088, 0x082336dc, 0x08258f30, 0x082c076a,
  0x082c0baa, 0x08302f88, 0x08318dcc, 0x08334fea, 0x08342928,
  0x08347d26, 0x08362888
- **(iv-d) Model-limited inconclusive (4):**
  0x0826e178, 0x08279c4c, 0x0827a318 (the original does
  not return under seeded-garbage state — unbounded
  accumulate/list-walk/scan loops; they return on real
  state, unlike §2.2's fatal pair) and 0x0827cd28
  (candidate non-return at case 58). Each names the
  model it waits for (realistic buffer/length state) in
  its reason.

### 2.6 Outside the 999 — the boundary

- 38 records carry `c_conversion` outside the tier: 30
  unit-row C-semantic, 5 out-of-census C-semantic, and
  3 unit-row asm (0x082504f4, 0x08261abc, 0x0831841a —
  the §2.3 ii-c units; the fourth unit, 0x08252600, is
  out-of-census C-semantic).
- 10,613 census records carry no `c_conversion` entry.
  The boot-region remainder, the 7 hook-containing
  functions and the Task U holds live in this
  population as held populations (RESULTS-FD §5),
  outside the 999 by construction — the 999 was always
  the recompiled-census subset, never the whole census.

## 3. Final — the port-closing statement

Final accounting of the 999, on parent merge of
`adjudication-fe.json` (including the §2.1 one-field
fix):

- **822 in C (286 C-byte + 536 C-semantic) / 177 asm /
  0 unattempted.** As written today the ledger shows
  821/178 solely because of the 0x082016fc form field.
- Of the 177 asm: **4 justified stays by design**
  (§2.2), **52 fragment rows with no C-convertible
  extent** (§2.3 — a property of the census shredding,
  not unconverted code), **64 coverage-partial
  convertible records** (§2.4), and **57 stale-verdict /
  model-limited records** (§2.5: 19 + 22 + 12 + 4).
  Every asm record carries a final classification with
  its ledger reason as the evidence pointer; the
  pending column is empty. No proven-dead blocks
  remain in the asm population.
- 0x08248a44, the last record carrying a named
  unresolved ceiling, is resolved: the ceiling was an
  impossible input, proven by caller evidence (§1).

**What stands before the S865 cleanup phase: nothing
in the conversion programme.** The per-model gate
(2026-12-16) starts cleanup as the port closes; the
port's adjudication queue is now empty — every record
is converted, a classified stay, or an enumerated
future-work item. The §2.4/§2.5 tail (121 records) is
future conversion work for a resumed tranche, each
item already scoped by its ledger reason; it does not
gate cleanup, whose scope is the converted tree
(fn_XXXX renaming, real Makefile and project structure,
the (S) stem-swipe field-label rename), all
differential-checked. The held populations outside the
999 (§2.6) are likewise not cleanup gates; they were
never in the port's population.

## 4. Files

- `decomp/cwork/adjudication-fe.json` — the 0x08248a44
  verdict with caller evidence, the 0x082016fc
  inconsistency entry, and the Part 2 enumeration
  (per-class record lists).
- `decomp/cwork/tools/verify_dz.py` — the GEN_DROP
  registry (mechanism; §1.4).
- `decomp/cwork/tools/verify_ej.py` — the Task FE
  GEN_DROP declaration for 0x08248a44 with the caller
  evidence in the comment.
- No source staged: Part 1 does not promote.
- Both deliverables mirrored to the work tree's
  `decomp/cwork/`.

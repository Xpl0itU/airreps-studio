# RESULTS-IH — the unprototyped ()-declaration class (named by Task IG)

Census, fix and re-adjudication of the defect family IG
named in its §1/§2: shipped candidate sources carrying
`uint32_t ext_XXXX();` declarations — declared, but with no
prototype. Under gcc13's default dialect `()` means
"arguments unspecified" (K&R semantics: the call is compiled
with no argument checking and no conversion contract); under
gcc15's default dialect (C23) `()` means `(void)`, so every
call with arguments is a hard error and the file does not
compile at all. Same latent-defect family as IG's implicit
declarations, one step milder: the name is declared, the
signature is not.

**Outcome: the class has exactly 3 declarations in 2
records (0x08285538, 0x082b2a48), all three prototyped from
their callees' definitions. Both corrections are
candidate-neutral — the corrected candidates' `.text` is
byte-identical to the shipped candidates' under gcc13@-Os —
and both standings are re-earned identically under
gcc13@-Os and gcc15@-Os. No record's figures drop; no
config changes; no keeps.** Payload:
`adjudication-ih.json` (2 entries, both PROMOTE
restatements of records already in C; census unchanged at
7,238 in C of 11,228 active).

## §1 Flagged first: the one declared-type change, and the empty FP class

Per the brief, material prototype semantics are reported
here, at the top, not buried.

- **No record in this class has a floating-point argument
  anywhere near the fix.** None of the three callees takes
  or returns an FP type in any definition of record, none
  of the call sites passes an FP value, and both callers
  are soft-float integer/pointer code. The brief's known
  risk class (an FP argument moving from a core register
  under K&R to an FP register under a prototype) is
  **empty in this census** — stated as a census result,
  not an assumption.
- **One corrected declaration changes a declared type:
  `ext_082d18d0`'s return.** The unprototyped declaration
  said `uint32_t ext_082d18d0();`; the callee's only
  definition of record — its Ghidra decompiled definition,
  `void fn_082d18d0(int param_1, int param_2, int *param_3)`
  (`cwork/fv/ghidra/fn_082d18d0__082d18d0.c`, whose body
  writes `*param_3` and `param_3[1]`) — returns void. The
  fix takes the definition's signature verbatim, so the
  declaration now returns void. The caller discards the
  return value, and the candidate-neutrality proof in §3
  (byte-identical `.text`) shows nothing at the call
  changed: the same words are materialised in r0/r1/r2,
  the same call is emitted, no result is consumed either
  way. This is a declaration correction toward the
  definition, flagged here because the declared type
  moved — not a call-semantics change.
- The other two prototypes keep the declared return type
  (`uint32_t`, matching both shipped definitions) and add
  only the parameter list.

## §2 Census — method and counts

Method (`tools/ih_census.py`, raw: `ih-census.json`).
Scope: every `.c` file under `decomp/src` **excluding
`src/reference/**`** (raw Ghidra reference is not candidate
material — IG's boundary), 11,244 files, plus a pattern
pass over the tree's 6 `.h` files. Four passes, run over
the whole scope:

| pass | flags beyond the chain CPU flags | diagnostic |
|---|---|---|
| gcc13-strict | `-Werror=strict-prototypes` | `function declaration isn't a prototype`, at the declaration line |
| gcc15-strict | `-std=gnu17 -Werror=strict-prototypes` | same diagnostic in the newer front end |
| gcc15-c23 | (default dialect, gnu23) | `too many arguments to function 'NAME'` at call sites, with a `declared here` note at the declaration |
| pattern | regex over `.c`/`.h` for `... name();` declarations | catches callees never called with arguments (invisible to the C23 probe) and headers (never compiled standalone) |

Results — all four passes agree exactly:

- **In class: 3 (file, callee) pairs in 2 files.**
  `app_fn_08285538.c` → `ext_082853bc`;
  `app_fn_082b2a48.c` → `ext_082d189e`, `ext_082d18d0`.
  Pattern set = probe set; pattern-only and probe-only
  sets are both empty.
- gcc13-strict and gcc15-strict each report exactly those
  3 declaration hits and **zero** non-declaration strict
  hits (no `()` *definitions* are flagged anywhere in the
  shipped tree — the class is declarations only).
- gcc15-c23 reports 4 call-site errors (two in each
  caller), each with its `declared here` note on one of
  the 3 declarations — corroborating that every in-class
  declaration is also called with arguments, so nothing
  hides in the pattern pass's blind spot either.
- IG's adjacent fix in 0x082197b8 (`ext_08267e20`, given a
  3-argument prototype by IG) is confirmed prototyped in
  the current tree and does not recur.

## §3 Fixes — prototype derivations and re-adjudication

Derivation rule applied per declaration: the prototype
carries the arguments the call actually passes, typed as
the callee definition's corresponding leading parameters,
verified against the definition of record — the same
derivation IG used for `ext_08267e20` (whose callee's
shipped definition takes the chain's universal 4-word
entry bank `fn_08267e20(uint32_t a0..a3)` while IG's
accepted prototype carries the call's 3 arguments: the
bank parameters of a gen_band entry render are the chain's
entry convention, not evidence that a given call passes
four values; the proven caller sources show what each call
passes). Argument casts are added only where the Ghidra
int/pointer mixing requires them for a prototyped
declaration (IG's precedent). No entry symbol moves.

**0x08285538** (`src/app/0828/app_fn_08285538.c`, FV
C-semantic; standing: semantic PASS gcc13@-Os 32 cases +
extended PASS 128 cases, coverage 7/7):

- `uint32_t ext_082853bc();` →
  `uint32_t ext_082853bc(uint32_t);`
  Definition of record: `uint32_t fn_082853bc(uint32_t a0,
  uint32_t a1, uint32_t a2, uint32_t a3)` in
  `src/app/0828/app_fn_082853bc.c` (Ghidra's own signature
  for the callee, `(undefined4 ×4) -> undefined2`, agrees
  on the word bank; its ledger `calls` list confirms
  0x082853bc is this record's one call target). The call
  passes one argument — a pointer (`param_1 + 7`,
  `param_1 + 5`) — into the definition's leading word
  parameter; both call sites gain the cast
  `(uint32_t)(uintptr_t)(...)` the int/pointer mixing
  requires.
- Candidate-neutral under gcc13@-Os: corrected `.text`
  44 B, sha256 `70da4299b708af43…`, **byte-identical** to
  the shipped candidate's (raw: `ih-bytecmp.json`, via
  `tools/ih_bytecmp.py` under the chain's standalone
  compile recipe). The shipped source does not compile
  under gcc15 at all (both calls error in C23 mode).

**0x082b2a48** (`src/app/082b/app_fn_082b2a48.c`, FV
C-semantic; standing: semantic PASS gcc13@-Os 32 cases +
extended PASS 128 cases, coverage 3/3):

- `uint32_t ext_082d189e();` →
  `uint32_t ext_082d189e(uint32_t, uint32_t);`
  Definition of record: `uint32_t fn_082d189e(uint32_t a0,
  uint32_t a1, uint32_t a2, uint32_t a3)` in
  `src/app/082d/app_fn_082d189e.c`. The call passes two
  integer constants (`0xff, 5`) — the definition's first
  two word parameters; no casts needed. (Ghidra's callee
  signature called the return void; the shipped,
  FX-proven definition returns `uint32_t` and this caller
  consumes the value — the shipped definition governs.)
- `uint32_t ext_082d18d0();` →
  `void ext_082d18d0(int, int, int *);`
  The callee has **no shipped source** (ledger: asm stay
  since FV, both candidate sources compile-failed), so
  the definition of record is its Ghidra decompiled
  definition, quoted in §1, whose parameter types the
  prototype takes verbatim. The call's third argument —
  `iVar1 + 0x7f0`, an address — gains the cast
  `(int *)(...)`; the first two arguments are word values
  matching `int` width-for-width. Return-type change
  flagged in §1.
- Candidate-neutral under gcc13@-Os: corrected `.text`
  52 B, sha256 `1476d0c45b39aa2a…`, **byte-identical** to
  the shipped candidate's. Shipped source uncompilable
  under gcc15 (both calls error in C23 mode).

**Re-adjudication.** fw-opt itself refuses both records
before any compile: its entry finder recognises only the
gen_band entry shape (`uint32_t <name>(uint32_t a0…`),
and both records have Ghidra-style entries
(`char * fn_08285538(char *)`,
`undefined4 fn_082b2a48(void)`) — the IB §6
non-standard-entry class, the same refusal IG recorded
for 0x082197b8 (abort tables:
`fw-opt-ih-08285538-gcc13-Os-table.json`,
`fw-opt-ih-082b2a48-gcc13-Os-table.json`, both
`complete: false` with the finder error; segment baseline
in both runs confinement PASS, sha 3996c307…). The
re-adjudication therefore ran through `fw_opt_driver.py`
directly — the daemon-backed driver fw-opt itself wraps,
per IG §1's route — with the record's size and entry
symbol given explicitly. All execution on the ae2run
daemon through the chain's default wiring.

| record | source | build | verdict | comparable | failures | blocks | cand B |
|---|---|---|---|---|---|---|---|
| 0x08285538 | shipped | gcc13@-Os | C-semantic | 32 | 0 | 7/7 | 44 |
| 0x08285538 | corrected | gcc13@-Os | C-semantic | 32 | 0 | 7/7 | 44 |
| 0x08285538 | corrected | gcc15@-Os | C-semantic | 32 | 0 | 7/7 | 44 |
| 0x08285538 | shipped | gcc15@-Os | — (driver raises: candidate compile error, the C23 defect) | | | | |
| 0x082b2a48 | shipped | gcc13@-Os | C-semantic | 45 | 0 | 3/3 | 52 |
| 0x082b2a48 | corrected | gcc13@-Os | C-semantic | 45 | 0 | 3/3 | 52 |
| 0x082b2a48 | corrected | gcc15@-Os | C-semantic | 45 | 0 | 3/3 | 52 |
| 0x082b2a48 | shipped | gcc15@-Os | — (driver raises: candidate compile error, the C23 defect) | | | | |

Raw: `ih-{85538,2a48}-{shipped,corrected}-{gcc13,gcc15}.json`.

Reading of the figures: both standings are re-earned
under both compilers with the corrected sources. For
0x08285538 the formed recipe's figures coincide with the
FV standing's own (32 comparable, 7/7). For 0x082b2a48
the formed recipe measures 45 comparable where FV's
ladder used 32 + 128 cases — a different case corpus, so
the standing-level comparison is verdict + coverage
(C-semantic, 3/3, 0 failures: agreement), and the
fix-level comparison — shipped vs corrected within the
one recipe — is exact on every field. That is the
programme's settled treatment for recipe-relative
measurements (IE §3, IF §2, IG §1), and here it is
backstopped by the object-level proof: with the
candidates byte-identical under the standing compiler,
no verdict produced by any sound recipe can differ
between the shipped and corrected sources; the gcc15
legs additionally prove the corrected sources adjudicate
cleanly under the compiler the shipped sources cannot
survive.

## §4 Gates (Ship-It)

Re-derived by `tools/ih_gates.py` from the raw artefacts:

- (a) Figures vs raw output: every figure in §3
  re-derived from the six driver JSONs and
  `ih-bytecmp.json` — shipped == corrected on every
  compared field per record, corrected gcc13 == gcc15,
  byte-identity flags true, shipped-gcc15 compile errors
  present — PASS.
- (b) Counts re-derived: census 3 in-class pairs / 2
  files / pattern set == probe set / scope 11,244 + 6;
  payload = exactly the 2 affected records; ledger in-C
  count unchanged at 7,238 — PASS.
- (c) Staged sources syntax-checked as a set: both
  staged files byte-identical (cmp) to the variants the
  driver measured, and clean under gcc13
  `-Werror=strict-prototypes`, gcc15 `-std=gnu17
  -Werror=strict-prototypes`, and gcc15 default (C23)
  — PASS.
- (d) Name scrub: 0 matches for the maintainer's
  personal name across the IH artefacts and staged
  sources — PASS.
- (e) Confinement with the corrected sources staged:
  `build_segment.py --model 865 --baseline custom`
  reports `confinement_pass: true`; built sha256 equals
  the standing build of record (3996c307…) — as expected,
  since both corrections are byte-neutral at the compiled
  level and neither record's bytes move.

Skipped, per ponytail: any fix to the same `();` pattern
inside `decomp/cwork/fv/**` (the FV source-of-record
Ghidra renders carry unprototyped declarations of their
own — e.g. `fn_082853bc__082853bc.c` declares three) —
they are historical proof-record material, not shipped
candidates, no chain compiles them, and editing them
would falsify the record of what FV proved; named here
as a known remainder outside this tranche's scope, the
same disposition IG gave the reference tree. Also
skipped: re-adjudication of the callee records
(0x082853bc, 0x082d189e) — their standings rest on their
own definitions, which this task does not touch — and
any attempt to convert 0x082d18d0 (an asm stay whose
candidates failed to compile at FV for reasons outside
this class). Risk the reader must know: both callers'
standings now rest partly on driver-direct formed
measurements because fw-opt's entry finder cannot see
Ghidra-style entries (IB §6); if the programme ever
re-bases standings onto the fw-opt recipe wholesale,
these two records join IG's 0x082197b8 class of records
whose harness route is the driver, not the fw-opt front
end.

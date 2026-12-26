# RESULTS-HA — multi-function formed model (pilot)

Task HA (maintainer's decision, 2026-12-26): build the
multi-function formed model for the no-operand provenance
wall (GU §item-2, GW §5: 5,673 uncovered blocks over the
coverage-partial pool whose covering value has no
provenance in the function's own instruction stream).

Discipline: ponytail ultra (build only what the census
proves frequent), superpowers checking (gates below),
caveman ultra reporting. Daemon rules per RESULTS-GV:
adjudication runs on the ae2run daemon via ae2run_host
only; the Python chain is gate ground-truth only.
Nothing here includes the maintainer's personal name.

## 1. Pilot sample (stated before running)

Population: census records whose GU formed-chain raw
(`gu-formed-raw-0.json` + `gu-formed-raw-1.json`) carries
at least one joint_diag entry containing "(no-operand)":
**903 records**. Sample: address-sorted, every 10th
record (91) plus indices 1, 11, …, 81 (9) = **100
records**. The pilot runs these 100 records HA-off
(GU configuration: GI_EXT on, M1 off, JOINT_MAX_DEPTH 12,
JOINT_BUDGET 48) as the baseline, then HA-on.

**KILL CRITERION (stated before the pilot run):** if the
pilot produces **fewer than 5 promotions of the 100**
records **AND** no coverage-gain trend (total uncovered
blocks across the sample does not fall by at least 2%),
STOP: no phase 2, and this file becomes the negative
write-up. A well-proven wall is a deliverable;
speculative machinery is not.

## 2. Death census (ha_classify.py, over the sample)

`ha_classify.py` reproduces each sample record's
no-operand blocks (gi_classify statics), finds the
governing site's None-provenance operand register, and
walks its last-writer chain to the boundary where the
sweep's provenance died. 227 blocks classified over 80
of the 100 records (15 records' GU diagnoses did not
reproduce under the classifier's statics and 5 errored
in diagnosis — those records are still in the pilot run;
the census describes the 227 reproduced blocks):

| blocks | class | meaning |
|---:|---|---|
| 38 | STACK-IN | value loaded from a stack slot no in-span store wrote: an incoming stack argument (caller-produced) |
| 42 | STACK-RESTORE family | value is (or is loaded through) a register restored by pop/ldm: the entry value the caller left in that callee-saved register. One member is the terminal-pop shape: a `pop {…, pc}` on an exit path poisons the linear sweep for the following block, whose real-path value is the restored entry value — the runner arbitrates |
| 35 | ALU-DROP | last writer is an op whose operands are all modelled but whose result the sweep drops — 28 `subs`, 7 `adds`: affine arithmetic on sites-mode scalar forms (rld / nld / callret) |
| 43 | VIA-ALU family | death sits in an operand of an ALU writer, or in a pointer transported through one; largest sub-class: `subs` on a STACK-RESTORE value (14) |
| 6 | ENTRY-REG | compared register is live-in (r4–r12), no writer in span |
| 3 | ENTRY-PTR | value loaded through a live-in register pointer |
| 8 | CALLRET-LOAD | load through a callee-returned pointer transported by `add #imm` (the sweep drops the pointer arithmetic, so the rld form never fires) |
| 3 | CALLRET-DIRECT | callee return transported by `subs` |
| 28 | env-base reads | loads through constant bases outside RAM/flash (0xA2/0xB0/0xE0 peripheral regions, the 0x1424xxxx shared window): environment state, not caller production — out of scope, stays |
| 6 | FLASH-FIXED | value fixed by the image itself (flash table data): decidable, not steerable — stays |
| 6 | INDEX-ALU-DROP | table index computed by a two-input op (`muls`, reg-reg `adds`): not invertible — stays |
| 5 | LOAD-VIA-CLOBBER | base pointer's register clobbered by an intervening call: the value is a callee leftover with no declared model — stays |
| 3 | DEPTH3 | arg-struct depth-3 load (the brief's structure-built class): 3 blocks only — deferred, census-proven small |
| 1 | MODELLED-NLD | nld value through a register-register `orr` (two-input op) — stays |

**Reading of the census.** The wall's centre of mass is
not exotic structure-building. It is (a) caller-produced
state arriving through the stack and the callee-saved
registers (80 blocks), and (b) provenance that exists
in-stream but is dropped by narrow vocabulary gaps
(78 blocks): affine add/sub on sites-mode scalar forms,
and the same transport applied to the stack/entry
values. The brief's named sub-classes map as:
caller-passed = STACK-IN + STACK-RESTORE family +
ENTRY-REG + ENTRY-PTR (89 blocks); callee-written =
CALLRET-LOAD + CALLRET-DIRECT (11); structure-built =
DEPTH3 (3); global-loaded = the env-base reads
(28, refused: environment, not production).

## 3. The model (what the pilot builds)

All mechanisms live in `tools/ft_formed.py` behind a new
default-off flag **HA_EXT** (sites-mode only, like
GI_EXT's forms; HA-off behaviour is byte-identical — §6
A/B). The sweep proposes locations; a per-record
**production analysis** (`tools/ha_produce.py`) disposes:
a location is materialised only when the analysis names
an actual producing path in the image. Module-level
`ft.HA_ENTRY` carries the per-record production table;
empty (the default) means nothing entry/stack is
produced, so HA-on with no production table is inert.

Provenance forms added (sites sweep):

- `("entry", reg)` — r4–r12 initialised live-in at sweep
  start; pop/ldm-restored registers take this form
  instead of None (the restored value IS the entry value
  when the pairing check in §4 passes).
- `("eld", reg, off, w, sgn)` — load through an entry
  register used as a pointer (in `_gi_mem_hook`).
- `("stackin", eoff, w, sgn)` — load from an sp slot the
  sweep never saw stored; `eoff` is the ENTRY-relative
  offset (`disp + sp_delta`, sp_delta tracked linearly
  through push/pop/sub-sp/add-sp in the sites sweep).
- `("cretd", tgt, site, delta)` — a callee-returned
  pointer transported by add/sub #imm; loads through it
  become ordinary `rld` at `delta + disp` in the hook.
- `("derived", sites-form, ±imm)` — add/sub #imm on any
  raw sites scalar form (rld, nld, callret, entry, eld,
  stackin, transforms); `_pv` passes it raw (HA-gated)
  and `_operand_form` maps it to the existing
  `('X', inner_loc, 'add', delta)` transform location,
  which the GI solver already inverts.

Locations added:

- `('E', reg)` — the entry value of callee-saved
  register `reg`; materialised as the case's initial
  register value (both sides run with identical entry
  registers; the candidate's own prologue/epilogue
  push/pop machinery carries the value exactly as the
  original's does).
- `('EP', reg, off, w, sgn)` — a field of the object an
  entry register points at; materialised as a formed
  buffer in scratch whose address is placed in the
  register, with the field seeded by poke.
- `('S', eoff, w, sgn)` — the incoming stack argument at
  entry-sp + eoff; materialised as a poke at
  `0x20008000 + eoff` (the runner's entry SP is
  VMA_STACK + 0x8000; joint cases never run with
  sp_shift, so the address is exact), applied to both
  sides like every poke.

Deferred on census evidence (named, not built): DEPTH3
('N' depth-3 arg nesting, 4 blocks), GLOBAL-NEST (1),
rld+ / CALLRET-NEST (0 blocks in sample), steered-index
table form (INDEX classes are two-input or environment
shapes in this sample), declared-callee execution for
CLOBBER (5).

## 4. Production analysis (ha_produce.py) — the soundness gate

SOUNDNESS RULE (the brief's, absolute): a value with no
producing path in the image is not formed. For each
pilot record, `ha_produce.analyse(addr, size, img)`
computes `HA_ENTRY` from the image alone:

- **Callers** of the target = union of the ledger
  `calls` inversion and the extent-oracle `ext_calls`
  inversion, each verified by an actual bl/blx to the
  target inside the caller's extent (oracle span, else
  ledger size). No verified caller → no entry/stack
  production at all (the record can still promote on
  transport forms alone).
- **Entry registers**: for each caller and call site, a
  light linear provenance tracker over the caller's
  extent (reduced algebra: arg/fld/gld/const/callret/
  nld/entry + mov/add-imm propagation) values the
  register at the call. Depth-1 production kinds:
  `const v` (the register holds the same constant at
  every verified call site), `constset {…}` (a small set
  of constants), `free(path)` (at some call site the
  register holds a value derived from the caller's own
  environment — its argument, a field, a global, a
  callee return, or its own entry register — i.e. a real
  value the caller's path produces; the formed case
  draws it and the header names the path), `ptr(path)`
  (same, and the producing form is pointer-carrying, so
  `('EP', …)` fields may be formed). A register produced
  at no call site is absent from HA_ENTRY:
  `_operand_form` then reports it unproduced and no case
  is drawn on it.
- **Entry-pointer const case**: if the register's
  production is a single constant address A, an
  `("eld", reg, off, …)` operand is not an `('EP', …)`
  location: A in flash → the fixed image value at A+off;
  A in RAM → the ordinary `('g', A+off)` global location.
- **Stack arguments**: per record, the frame guard —
  every sp-modifying instruction before a stackin load
  must lie in the prologue (the maximal prefix with no
  conditional branch and no branch target beyond the
  entry), so the linear sp_delta the sweep used is the
  path-true delta. A stackin offset is produced when at
  least one verified caller stores to `[sp, #eoff]`
  after its own prologue and before the call (the
  AAPCS outgoing-argument area); the stored value's
  caller-side provenance gives const / free as above.
  Offsets no caller stores to are absent (the slot is
  not an argument; it is frame residue and is not
  formed).
- **Pop pairing** (for STACK-RESTORE entry claims): the
  slot-writer simulation over the target's own stream —
  a pop/ldm-restored register counts as entry-produced
  only when the slot it restores from was last written
  by the prologue push of that same register (or by a
  store of a value whose own provenance is the entry
  register). Otherwise the register is absent from
  HA_ENTRY even though the sweep proposes it.

Every promotion whose deciding case uses an HA location
states its producing path in the adjudication payload
(`ha_path` per record: caller, call site, producing
form). §6 gate (a) re-verifies every one.

## 5. Pilot run

(populated after the run: baseline vs HA-on per record,
promotions, coverage delta, sub-class movement, the
kill-criterion verdict.)

## 6. §gates (Ship-It)

(populated at completion: (a) headers vs raw ≥10% + every
HA-mechanism promotion with its producing path
re-verified; (b) counts re-derived; (c) staged sources
syntax-checked; (d) name-scrub; (e) confinement with
sources staged; plus the A/B sweep: previously-green
verdicts re-run with HA_EXT off must be identical.)

## 7. Phase 2

(populated only if the pilot earns it: population count
derived from GU's diagnosis, run results, payload.)

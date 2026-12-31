# RESULTS-OZ-P1I — Task OZ Phase 1-I: evidence packs for two bookkeeping-blocked records

Date: 2026-12-31. Worktree `oz-wt`, branch `oz-expansion`.
Payloads (proposed, NOT integrated — no ledger or census edits made):
`decomp/cwork/oz/p1i/adjudication-p1i-081ec024.json`,
`decomp/cwork/oz/p1i/adjudication-p1i-081d7d6e.json`.
Evidence runs: `p1i/run1-standing.json`, `p1i/run2-recipe.json`,
`p1i/run3-standing-plain.json`, `p1i/regate-recipe-plain.json`;
instrumented gate + derive-comparison scripts in `p1i/scratch/`.
All runs on the production ae2run daemon (md5
3244bc5e4d067de62ddc5fd1552c4347, the OJ pin admitted in OZ P1-A);
no fallback taken.

---

## Record 1 — 0x081ec024: stale baseline re-derived; 35 → 29, case-set change

### (a) Three independent fresh runs, standing + recipe — tallies agree

| run | route | comparable | failures | blocks | verdict | cand blob |
|---|---|---|---|---|---|---|
| 1 | instrumented relocated gate, standing build | 29 | 0 | 8/8 | C-semantic | — |
| 2 | instrumented relocated gate, NY recipe rs=json c=o2 | 29 | 0 | 8/8 | C-semantic | — |
| 3 | plain `oa_gate_driver.py`, standing, cave 0x08341f16 | 29 | 0 | 8/8 | C-semantic | 64 B |
| (P1-A/B) | relocated + in-place, standing + recipe | 29 | 0 | 8/8 | C-semantic | 58 B recipe |

The instrumented runs dump `adjudicate_sized`'s full case list:
**29 cases formed, 29 pass, 0 skip, 0 nonreturn, 0 fail** — and the
case lists are identical across standing and recipe builds. The 29:
6 profiles (all-zero, all-one, count2, count4, count8, field-index)
+ null-first-ptr + string + scalar sweeps arg1/arg2/arg3 × 7 values
{0,1,2,3,5,8,16} = 21.

### Where the 6 missing cases go — case-set change in `derive`, proven

Not a formed-state shortfall (every formed case passes; the formed
image is not short) and not a skip class (0 skips in the runner's own
output). The case generator's input — the derived struct — changed:

| derive | args | fields | case arithmetic |
|---|---|---|---|
| IR6 era (`ft_formed.py` @ git de55ff473, run side by side) | `{}` | `{}` | arg0–arg3 all swept: 6 + 1 (string) + 4×7 = **35**, no null-first-ptr |
| current chain | `{0: extent 36}` | `{(0,+32): pointer+scalar}` | arg0 is a pointer arg, leaves the sweep (−7); null-first-ptr added (+1): 35 − 7 + 1 = **29** |

The change between the two is Task KZ's branch-join provenance
reconciliation inside `derive` (integrated 2026-12-28,
commit 84f65bb84, after IR6's run): the pre-KZ linear sweep lost
arg0's provenance at the walk-loop join and derived nothing; the
reconciled sweep recovers the `[r0, #0x20]` node-field access.
`gi_formed.py`'s case formation itself is unchanged across the same
range (diff = name-registry symbol resolution only). The 35-case
baseline therefore measured a weaker analysis, not more behaviour:
6 of its cases were scalar sweeps of a pointer argument, replaced
under the current chain by the null-first-ptr case and the field's
own steering surface. No divergent or failing case exists in any
geometry (P1-A/B: fn_diff IDENTICAL, joint_fail a+b = 0).

### (b) Proposed adjudication payload

`p1i/adjudication-p1i-081ec024.json` — standard
`adjudication-of.json` shape (`{addr: {by, date, form, proof,
source}}`), restating the standing at **29 comparable, 0 failures,
blocks 8/8, C-semantic** with the derivation above attached in the
proof text. Ready for a parent-run integration step; nothing was
integrated here.

### (c) Placement status if the payload is accepted + conditional re-gate

Conditional re-gate, run after the re-derived baseline, plain
`oa_gate_driver.py` with the NY recipe env at the record's pack
cave **0x08341f16** (`p1i/regate-recipe-plain.json`):

```json
{"address": "0x081ec024", "cave": "0x08341f16", "verdict": "C-semantic", "formed_verdict": "C-semantic", "byte_identical": false, "comparable": 29, "failures": 0, "fail_detail": null, "blocks_total": 8, "blocks_covered": 8, "cand_blob_bytes": 58, "orig_bytes": 42}
```

Against the restated baseline: 29 ≥ 29, failures 0, blocks 8/8,
tier equal — **exact-hold PASS (conditional on payload
acceptance)**, with P1-A/B's fn_diff IDENTICAL / joint_fail 0
already on file. If the payload is accepted, the record's
bookkeeping block clears and it joins the relocation-route cleared
set as placeable at cave 0x08341f16. If it is not accepted, the
record stays blocked on the stale 35 and no gate run can certify
it — the shortfall is in the baseline, not the port.

---

## Record 2 — 0x081d7d6e: census artefact; dissolve into parent 0x081d7ba0

### (a) Byte-level census correction proposal

True extent: **4 B** at 0x081d7d6e — `0323 movs r3, #3` /
`17e7 b 0x081d7ba2` (verified from the image this run, matching
ASM-AUDIT-P1 §10).

The parent it tails into: **0x081d7ba0** — census row 1864 B
[0x081d7ba0, 0x081d82e8), evidence pointer_target, ledger form
`asm` (unconverted). The parent's own entry is the r3 = 0 member
of the same stub family (`movs r3, #0` at 0x081d7ba0, falling
through into the shared body at 0x081d7ba2).

What the 1402 B span [0x081d7d6e, 0x081d82e8) actually contains,
mapped to owning census rows:

| sub-region | bytes | owner |
|---|---|---|
| 0x081d7d6e–0x081d7d72 | 4 | this record (the stub itself) |
| 0x081d7d72–0x081d7d76 | 4 | sibling stub 0x081d7d72 (own census row, r3 = 4) |
| 0x081d7d76–0x081d82e8 | 1394 | parent 0x081d7ba0's body — incl. dispatch code at 0x081d7dc8–0x081d7dd8 (`cmp r3, #4` / `bhi`, `adr r2, #4`, `ldr.w pc, [r2, r3, lsl #2]`) and the table below |

No other census row starts inside the span. The artefact's
signature: all five sweep rows in [0x081d7ba0, 0x081d82e8) — the
parent plus stubs 0x081d7d66 / 0x081d7d6a / 0x081d7d6e / 0x081d7d72
(sizes 1864 / 1410 / 1406 / 1402 / 1398) — share the **same nominal
end 0x081d82e8 and identical call sets**; each stub row's "size" is
just the distance from its entry to the parent body's end.

Dispatch table ownership: the 5-word table at
**0x081d7dd8–0x081d7dec** (`0x081d7ba1, 0x081d7d67, 0x081d7d6b,
0x081d7d6f, 0x081d7d73` — thumb addresses of the r3 = 0..4 stub
entries) is **parent-owned data** inside the parent record's span,
immediately followed by parent code at 0x081d7dec. It is not part
of any stub record.

### (b) Correct shape for a 4 B stub record — precedents, and the verdict

Precedents found in the ledger:

1. **Dissolution (Task GT class, 422 records)** — form
   `dissolved — not a function (unit member)`, maintainer decision
   2026-12-25: rows lying inside another unit's span are dissolved
   into it. E.g. 0x081d0f3c (2 B, inside the unit headed by
   0x081d0f22) and 0x081d0eee (inside 0x081d0eea's unit).
2. **Kept tiny records** — 435 ledger records have size 4 (383
   C-semantic): small size alone does not dissolve a record. Those
   are genuine entries (call_target evidence, own return
   behaviour) — unlike this stub, whose only census evidence is
   pointer_target, caller_count is 0, and whose exit is a branch
   into a mid-body address.
3. **Kept tail-exit records (Task OC/OF shape)** — a dropped exit
   tail call is restored in the C twin "as a call carrying the
   register state stock holds at the exit branch". That shape
   requires the tail target to be a callable entry. Here the
   target 0x081d7ba2 is mid-parent-body and the stub's behaviour
   depends on the caller's r4 (consumed by the shared body), so no
   standalone C or Rust function can express it.

**Recommendation: dissolve, do not re-shape.** The current sources
(C twin `cwork/ij/variants/0x081d7d6e.c` and Rust
`src/rust/return_first_arg_2__081d7d6e.rs`, both `return a0`) render
none of the stub's behaviour — no r3 = 3, no tail branch — and no
correct standalone replacement exists; re-shaping them would
manufacture a function the stock image does not contain. The stub
is one dispatch arm of the parent and belongs to the parent's
record. (The GT precedent dissolved rows whose head was already
promoted; here the parent is still `asm` — dissolution is still
the right bookkeeping, and the parent's future conversion inherits
the stub as an internal arm. This difference is stated, not
hidden.)

### (c) Proposed payload + gate consequences

`p1i/adjudication-p1i-081d7d6e.json` — standard shape
(`{addr: {by, date, form, reason}}`, the GT dissolved-entry form),
plus an additive `census_correction` block (size 1402 → 4, span
map, parent unchanged) for the census side of the same
integration step.

Gate consequences if accepted:

- The record leaves the standalone placeable pool; its IR7
  C-semantic standing and the `return a0` sources are withdrawn.
  Nothing gateable is lost: P1-A/B could form **0 comparable**
  cases against the artefactual span (gate `no-comparable`,
  fn_diff UNTESTABLE, 0/1 blocks) — the record was never
  certifiable in this shape.
- The stub's behaviour becomes gateable only as part of the
  parent 0x081d7ba0 (1864 B) when the parent is converted: the
  formed gate on the parent covers the r3 = 3 dispatch arm as
  internal flow. That is the sole route; there is no relocated or
  in-place route for a 4 B mid-body stub.
- Follow-up named, out of scope: sibling stubs 0x081d7d66 /
  0x081d7d6a / 0x081d7d72 carry the same artefactual spans (1410 /
  1406 / 1398 B) and the same defect class in their standings
  (HM-era C-semantic; their register-machine C twins set r3 and
  `return r0`, likewise dropping the tail branch). They need the
  same correction, as their own payload.

Skipped: no ledger/census edits (payload-only task); no sibling
payloads (out of scope, named above). Risk: the 0x081ec024
restated baseline certifies against the current derive — a future
derive change that recovers more fields could move the case count
again, in either direction; the payload's proof text pins the
derivation so that move is detectable.

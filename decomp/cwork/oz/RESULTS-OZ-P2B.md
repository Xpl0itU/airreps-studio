# RESULTS-OZ-P2B — Task OZ Phase 2-B: fix the six RAM-class convictions from Phase 2-A

Date: 2026-12-31. Worktree `oz-wt`, branch `oz-expansion`.
Tooling consumed as-is from OY (no rebuild, no fork):
`oy-wt/decomp/cwork/oy/ram_gate.py` + `ram_model.py`
(fn_diff corpora a+b under the RAM overlay, production Blood
daemon pin md5 `3244bc5e4d067de62ddc5fd1552c4347`, oz-wt's own
copy, md5 re-verified this run). Evidence:
`decomp/cwork/oz/p2b/` (`gate-*.json/.log` per record,
`directed-*.log`, `asm-dis.txt`, `directed.py`). Ledger
untouched. Nothing flashed, nothing published.

## Fix provenance

All six records' fixes already existed, proven by OY-B, and
had been landed on the PC branch (`pc-landing`, also on
origin/main) as three commits: `ae695fc15` (082827a8),
`ca3d5be25` (082d901c), `0c99689b5` (082deafc, 082dec90,
0833b188, 08309870). Landing here = checkout of exactly those
commits' files for these records, after verifying (a) each PC
commit's parent text is byte-identical to oz-wt's standing
source for every touched file, and (b) the four newly created
C sources are byte-identical to OY-B's `raw/fixed-src/`
texts. Landed as commit `f4b3c9865`. One correction on top
(082827a8, §3) as commit `3a6760b1e`.

Exact-hold note: block-6 records carry no `pack_fragment`
cave in the measured worklist, so the relocated oa_gate leg
does not exist for them (same as in P2-A); the exact-hold leg
here is the RAM-model fn_diff gate holding the OY-B fixed
tallies exactly — comparable count unchanged from the fixed
leg OY-B measured, divergent and joint_fail driven to 0.

## 1. Results table

Tally per corpus: comparable / divergent / joint_fail.
"Pre" = P2-A standing-sources RAM-model run (`p2a/`).
"Post" = this run, landed fixes (`p2b/gate-*-model.json`).

| Record | Pre (a · b) | Post (a · b) | fn_diff | Directed | Asm audit | Disposition |
|---|---|---|---|---|---|---|
| 0x082827a8 | 20: (7/0/6 · 13/0/12) | 20: (7/0/0 · 13/0/0) | IDENTICAL | tail PASS 1/1 discriminating case; conditional-call leg non-discriminating (§3) | CLEAN after correction (§3) | **FIXED with named residue** — comparable stays 20/215: the remaining cases are both-leg stock skips driven by the seeded data word at ptr−4 (memcpy length source), not RAM code (OY-B/P2-A finding, unchanged) |
| 0x082d901c | DIVERGENT 92 (29 div · 63 div) | 92: (29/0/0 · 63/0/0) | IDENTICAL | PASS 1/1 C+Rust (tail 0x08309650 capture) | CLEAN | **FIXED** |
| 0x082deafc | DIVERGENT 84 (29 div · 55 div) | 84: (29/0/0 · 55/0/0) | IDENTICAL | PASS 1/1 C+Rust (tail 0x08309200 capture) | CLEAN | **FIXED** |
| 0x082dec90 | 84: (29/0/29 · 55/0/55) | 84: (29/0/0 · 55/0/0) | IDENTICAL | PASS 1/1 C+Rust (tail 0x08309200 capture) | CLEAN | **FIXED** |
| 0x0833b188 | 97: (35/0/34 · 62/0/61) | 97: (35/0/0 · 62/0/0) | IDENTICAL | PASS 1/1 C+Rust (tail 0x0833fef0 capture) | CLEAN | **FIXED** |
| 0x08309870 | 97: (35/0/35 · 62/0/62) | 97: (35/0/0 · 62/0/0) | IDENTICAL | PASS 2/2 C+Rust (veneer transfer capture at 0x14201e24) | CLEAN | **FIXED** — not pulled: OC's disposition for this record was superseded by OY-B's new faithful form (C+Rust transfer to `ext_14201e24`), which is what PC landed and what is re-proven here; no standing pull leg applies to the new form |

Every post tally reproduces OY-B's same-daemon fixed-leg
tally for the corresponding record exactly.

## 2. Per record

### 0x082d901c — PORT defect, landed-from-PC (Rust only)
Root cause: the Rust port returned the result of
`ext_081fd344(1, 0x060CDA66, 3, w & 0xFFFF)` directly; stock
takes that value v and tail-branches to thunk 0x08309650
(v, 0x060CDA66, 3, w & 0xFFFF) (`asm-dis.txt`: `bl
0x81fd344` at 0x082d903a, `b.w 0x8309650` at 0x082d9044).
The oz-wt C twin already carried the fix (P2-A: C pass /
Rust fail). Minimized repro (P2-A): corpus-a `all-zero` —
C leg pass, Rust leg fail "r0 differs"; post-fix the same
gate is IDENTICAL 92, joint 0. Fix: Rust tail call to
`ext_08309650`, PC commit `ca3d5be25`.

### 0x082deafc — PORT defect, landed-from-PC (Rust only)
Same shape: Rust returned a0 after the `ext_082dea28` call;
stock then sets r0=a0, r1=0 and tail-branches to thunk
0x08309200 (a0, 0, 0x04025B98, slot) (`b.w 0x8309200` at
0x082deb22). C twin already fixed in oz-wt. Minimized repro
(P2-A): corpus-a `all-zero`, C pass / Rust fail "r0
differs"; post IDENTICAL 84, joint 0. PC commit `0c99689b5`.

### 0x082dec90 — twin defect, landed-from-PC (C + Rust)
Root cause: both twins returned a0 after the two halfword
stores, dropping stock's tail branch to thunk 0x08309200
(a0, 0, dst, h2) (`b.w 0x8309200` at 0x082decb4, r3 = the
second halfword loaded at 0x082decaa). C fix also hoists h2
so it survives as the tail's r3. Post IDENTICAL 84, joint 0
(pre: joint_fail = comparable on every case). PC commit
`0c99689b5`.

### 0x0833b188 — twin defect, landed-from-PC (C + Rust)
Root cause (two parts, OC P1D F13a/F13b): stock loads its
incoming stack arg5 halfword (`ldrh.w r6, [sp, #0x28]` at
0x0833b190) and forwards it as the fifth argument to
0x0833a40c; the twins called it with four arguments. Stock
then tail-branches to thunk 0x0833fef0 with v1 =
0x0833a504's result (`b.w 0x833fef0` at 0x0833b1b4); the
twins returned v1 directly. Fix: five-argument signature,
`(uint16_t)a4` forwarding, tail `ext_0833fef0(v1, a1, a2,
a3)`. Post IDENTICAL 97, joint 0 (pre: joint 95/97). PC
commit `0c99689b5`.

### 0x08309870 — twin defect, landed-from-PC (C + Rust, OY-B new form)
Root cause: the record is the 10-byte ccni_send veneer
(`push {r0}; ldr r0, [pc,#8] = 0x14201E25; mov ip, r0;
pop {r0}; bx ip`) — it transfers all four arguments
unchanged to the RAM-resident ccni_send at 0x14201E24 and
returns its result. Both twins rendered it as "return a0".
Fix (new in OY-B; OC never wrote it, and its earlier
pull-shaped disposition does not apply to this form):
`return ext_14201e24(r0, r1, r2, r3)` in both twins. Post
IDENTICAL 97, joint 0 (pre: joint_fail = comparable).
Directed leg stubs the RAM target itself (poke wins over
the overlay) and captures the transferred registers: PASS
2/2 both twins. PC commit `0c99689b5`.

## 3. 0x082827a8 — landed-from-PC + one correction (new)

Root cause of the standing conviction: both twins returned
`ptr + len`; stock ends with an unconditional tail branch
to 0x08283798 (ptr+len, a2, a3, reloaded masked limit)
(`b.w 0x8283798` at 0x082827fe). OC's fix restored that
tail — and the RAM gate re-proves it here: IDENTICAL 20,
joint 0 (pre: joint 18/20), directed tail case PASS.

Correction found by this run's asm re-audit (P1-B method,
checklist item (a)/(e)): OC's fix text also *dropped* the
conditional diagnostic call stock makes just before the
tail — `bl 0x81fc7fc` at 0x082827ee with (0, 0x060DF461 +
0x45, 0x060DF461, 0x29A), taken when sum >= masked limit
(`blo` skip at 0x082827e0) — which the pre-OC twins had.
The call is invisible to the fn_diff gate (declared callee,
abstracted identically for both legs: the gate tally is
IDENTICAL 20/0/0 with and without it — both runs are in
`p2b/`, suffix `-ocfix` for the OC text). The directed
capture-stub leg also does not discriminate it: with stubs
on both conditional callees the case passes with the OC
text and with the corrected text alike
(`directed-082827a8-fconly-ocfix.log` /
`directed-082827a8-fconly-postfix.log`), and the
all-stub / tail-only variants of the both-calls-fire case
fail identically for both texts (real-body side effects of
the conditional callees on the stock side vs the candidate
side's callee abstraction — a harness artefact, bisected in
the run notes, not a candidate divergence). The deciding
leg is the asm audit: the call is unambiguously in the
stock span, so it is restored in both twins exactly as in
the pre-OC text (commit `3a6760b1e`), and the corrected
sources are CLEAN against the full checklist (exits, callee
set, pool constants 0x0830F7AC / 0x06029882 / 0x060DF461
read from the literal pool at 0x08282804–0x0828280c).
Named missing leg: a runner whose write comparison reports
per-address diffs through abstracted callees would be
needed to gate-prove this one call; no such leg exists in
the chain today.

Disposition: FIXED with the §1 residue (comparable 20/215,
seeded-data skips), on asm-audit + fn_diff + directed-tail
evidence, with the one named ungated call above.

## 4. Asm re-audit (P1-B method, all six)

Full-span Capstone sweeps at census spans from the stock
.10 image (`p2b/asm-dis.txt`: 90/44/42/40/48/10 B, each
swept complete), literal-pool words read out and matched
against source constants (0x08282804–c, 0x082d9048/c,
0x082deb28, 0x082decb8, 0x0830987c = 0x14201E25). Checklist
per record: every exit (return vs tail + target), TBB/TBH
(none in any span), register-indirect branches (one: the
08309870 veneer's `bx ip`, provenance = pool word, modelled
as the direct tail transfer), pool loads/constants, direct
callee set. Verdict: CLEAN for both sources of all six
records, with the single 082827a8 finding of §3 (against
OC's fix text, corrected here). 082dec90's Rust word store
for the two halfwords stands under the MS-G note (slot
4-aligned by construction, every byte this function's to
write); the C twin keeps the two halfword stores as in asm.

## 5. Summary

- 5 FIXED outright (082d901c, 082deafc, 082dec90,
  0833b188, 08309870), 1 FIXED with named residue
  (082827a8: comparable 20/215 seeded-data residue + the
  one asm-audited, gate-blind conditional call, restored).
- 0 pulled. 08309870 explicitly not pulled: the faithful
  OY-B form exists and is proven; no standing pull leg
  applies to it.
- Fixes: 5 records landed-from-PC/OC unchanged; 1 record
  landed + a one-call correction (§3), minimized repro =
  the asm span itself plus the gate-blindness pair of runs
  in `p2b/`.
- Commits on oz-expansion: `f4b3c9865` (landing),
  `3a6760b1e` (082827a8 correction), this report + `p2b/`
  evidence. Ledger untouched. Nothing flashed, nothing
  published.

Token-savers: rtk 14 calls, ctx 0 calls

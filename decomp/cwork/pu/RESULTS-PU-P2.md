# RESULTS-PU-P2 — Phase 2 synthesis: Q1, Q2, item 3

Answer first: Phase 2 is COMPLETE. Both boot questions are
adjudicated (b) — candidate trajectory defects, emulator
and boot-region model exonerated on both, with named
records and instruction-level divergence points. Item 3
(tail-target callee declaration) is proven verdict-neutral
and landed on origin/main @ 19162d99c. Record 0x081cc2ac
does not meet the landing standard on the formed evidence
(divergent 0, joint_fail 233/233 — §3); its routes are
named. Nothing was flashed or published; no candidate
bytes, ledger entries, or PR files were changed by this
phase.

Shards: RESULTS-PU-P2-W1.md (Q1), RESULTS-PU-P2-W2.md
(Q2), RESULTS-PU-P2-W3.md (item 3). Artefacts:
decomp/cwork/pu/p2-q1/, p2-q2/, p2-i3/.

## 1. Q1 — v7 A/B mapped-boot BusFault: candidate defect

Verdict (b). Placed in-span record 0x081CEE8C (census span
24 B, placed form writes 28 B) overwrites the entire 4 B
prologue of 0x081CEEA4, the flash-geometry register-range
function — the PH guard-gap class with a named victim. In
v7 that function decodes as return-0, so its table-build
store never happens (stock: wrapper 0x081CEF04 stores
0x1000 to 0x1420963C at cycle 6,956,270, entry 0 =
(0x1000, 2048); v7: store count 0, entry 0 stays (0,0)).
Index query 0x08309160 returns −1 on the empty table; the
byte-identical stock RAM walker 0x14200CB8 walks to RAM2's
end: BusFault {cycle 27,825,526, exc 5, addr 0x142C0000,
pc 0x14200CDC}. Model gap excluded with evidence:
0x142C0000 is exactly the first byte past the modelled
RAM2 window, 0x25D00 past the highest documented used
extent; stock never reads there; the stock probe re-run
reproduced the pinned assert endpoint {37,198,443, exc 6,
0xFFFFFFF1, 0x08267E62} exactly. No model change. Same
verdict covers v7 B. For the rebuild: record 0x081CEE8C,
victim 0x081CEEA4; fix route is fit/relocate + the PH
guard union (already landed).

## 2. Q2 — v8 mapped-boot UsageFault: candidate defect

Verdict (b). Record 0x081CF064 (4 B) was placed in v8 as a
TRUNCATE in-span placement. Stock's 4 bytes are a single
`bl 0x081CEF64` — the census record is a tail call, not a
function body (its C twin models a full function); v8's
bytes are the Rust port's first 4 B (push {r7,lr}; mov
r7,sp): the call is skipped, the pushed frame never
popped, caller 0x081CF1F4 returns with SP 8 bytes low
(0x0402FF68 vs stock 0x0402FF70); its pop {r3,r4,r5,pc}
at 0x081CF212 loads the caller's saved r4 (= 8) as PC;
execution NOP-slides 0x8→0x23E through the registry and
falls off its end into erased 0x240, executing
0xFFFFFFFF → UsageFault {cycle 6,929,369, exc 6, 0x240},
reproduced field-identical to Phase 1. Divergence point:
v8 insn 3,389,023 at 0x081CF064. The transfer is a
fall-through after a corrupted return, NOT a computed or
vectored jump. Boot-region model hypothesis tested and
excluded: the erased extent is capture-backed, uniformly
0xFF, byte-identical to the source-built bootregion.bin
(sha256 f0860892…). No model change. In v7 the same
record was placed RELOCATED, which is why v7 does not
fault here. For the rebuild: record 0x081CF064; TRUNCATE
in-span placement of a tail-call record is the defect
class.

Consequence of §§1–2: the re-pinned boot leg's candidate
blockers are candidate-side fixes, not model work. v7/v8
still do not meet the re-pinned profile — now with the
mechanisms named, which is what the leg owed.

## 3. Item 3 — tail-target callee declaration: landed

Full record in RESULTS-PU-P2-W3.md. Summary:

- The change (ft_formed.py +68/−8): _callees_for now
  unions B-immediate tail-exit targets with BL/BLX
  callees. BX/fallthrough stay undeclared.
- Verdict-delta control (15 records, full BEFORE/AFTER):
  13 IDENTICAL exact-matching; the one delta
  (0x08309870, corpus-b comparable 53 → 62) adjudicated
  out-of-class with a proven mechanism (its declaration
  is [] on both sides; run-context-unstable comparability
  around a RAM-resident veneer target; the
  verdict-relevant 4 divergent corpus-a cases stable in
  every run); 0x081cc2ac UNTESTABLE via fn_diff on both
  sides.
- Admission (resume leg 1): the control runs stand on
  PQ's fresh admission of the outgoing binary's exact md5
  (HOST_OFF direct invocation; not covered by any
  resolver admission in-process, and not covered by PZ's
  later admission of the new binary). The new production
  binary (md5 04d1e0385d22b83848f9284b2d49307e) was
  confirmed admitted under the current hostsig
  45258db9ba7a15ef (PZ's cached admission served by the
  standing wrapper, ADMIT_OK True); the re-gate below ran
  under that cover.
- 0x081cc2ac formed re-gate + discriminating matrix:
  headline IDENTICAL in all four Rust-daemon cells
  (production/outgoing binary × item-3/pre-change
  declaration), every cell field-identical: comparable
  233 (a 103, b 130), divergent 0, joint_fail 233, all
  rows (fail, fail) "r0 differs" vs stock. Attribution:
  NEITHER binary nor declaration nor their interaction —
  PH's near-clean profile (235 comparable, 1 joint_fail)
  was an artefact of the retired daemon port's tail
  abstraction and does not reproduce on any Rust-daemon
  build; that cell is unrecoverable and is named, not
  chased.
- Dispositions: item 3 LANDED on origin/main @ 19162d99c
  (blob verified by content). 0x081cc2ac does NOT meet
  the landing standard (joint_fail 233/233; the standard
  requires 0): faithful and divergent-clean, but not
  confirmable against stock by the formed model as
  constituted under faithful tail execution. Remaining
  routes: the OA relocation gate, or a formed-model
  repair of the tail-target environment (future
  backlog). This is the full outcome PR needs to rule.

## 4. Phase state

Phase 2 closes here. Backlog items 4+ were not started in
this task, per charter; the parent re-charters from this
synthesis. Standing facts in STATE-PU.md carry forward
unchanged (fault PC 0x081E5A82; the mapped boot pin; the
TB-cache binding rule; engine versions).

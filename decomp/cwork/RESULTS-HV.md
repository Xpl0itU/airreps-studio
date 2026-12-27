# RESULTS — Task HV + HV2 (boot-region tranche 10, tail sweep)

Boot track: **135 in C of 154** (9 C-byte + 126 C-semantic), 19 asm.
Was 118 of 154 at the HU close. Seventeen promotions land here
(fifteen by the standard gate, two dead-arm landings, one assembled
proof); seven rows re-classed with current evidence. Every promotion
was re-probed from its shipped source in `decomp/src/boot/` during
integration. Machine record: `decomp/cwork/results-bootregion-hv.json`.

## Promotions

| Row | Old blocker | Mechanism applied | Outcome |
|---|---|---|---|
| 0x0800b8d4 | Original never returns: GPT counter poll | MMIO advance model (0xA2130218, HU's advance form) | PASS 104 cases, 6/6 |
| 0x08008a28 | Blocked preset entry (SP-convention gate) | Dual-slot stack-argument steering (caller slots poked at both the original's real-stack address and the candidate's _frame address) | PASS 112 cases, 17/17 |
| 0x08004fe8 | INCONCLUSIVE 21/23, two blocks disputed | Directed case for the drained-count path; sole remainder proven unreachable | Dead-arm landing: agrees 108 cases, 22/23 + 0x80050c8 unreachable. Corrects HO's record (0x0800508c IS reachable and is now covered; 0x80050c8 is the unreachable one) |
| 0x080053bc | Coverage-partial multi-routine extent | Directed-case family | PASS 42 cases, 33/33 |
| 0x08005780 | Coverage-partial 33/43 | Entry-invariant proof for the one remainder | Dead-arm landing: agrees 123 cases, 42/43 + 0x80058aa unreachable ([sp+8] stored 0, no in-body writer before the read) |
| 0x08005658 | Coverage-partial 15/27 | Directed-case family | PASS 109 cases, 27/27 |
| 0x08005564 | Coverage-partial 5/20 | Directed-case family | PASS 108 cases, 20/20 |
| 0x08004a9c | HV's directed family FAILed its first case (writes differ on page 0x30000000) | Root cause two layers: HV's pokes were 8 bytes low (candidate _frame at entry_sp−2088, not −2096), and pokes cannot survive at all — the slots lie inside the candidate's zeroed _frame, so the run wipes them. Fix: plant the sub-reader outputs by callee-write steering through their own pointer arguments, plus an ff-filled chunk-row case for the 0x8004bc8 arm | PASS 115 cases, 39/39 |
| 0x080032fc | Coverage-partial 58/89 (arithmetic-coder body) | Planted-struct directed family (`_32_case`): coder state, input and tables in stub scratch; seeded struct shift bytes measured for the phase-feed arms; one index-controlled chain case covers the last two blocks | PASS 118 cases, 89/89 |
| 0x08005984 | Coverage-partial 22/72 (session command handler) | Parser + TLV-walker family (`_59_case`), fields planted through the parser callee's own arguments; handler occurrences are absolute (a call consumes an occurrence and shifts later walker pairs) | PASS 143 cases, 72/72. Extent note: census size 868 includes a literal pool + data table past the true code end 0x08005c5c |
| 0x0800c140 | Census row a 16-byte fragment at 25/52 | Directed cases at the true extent [0x0800c140, 0x0800c398); entry memset modelled by planting its zero fill through arg0 | Assembled proof: standard gate FAILs on exactly one word (the ring-enqueue store writes the function's own stack-descriptor address — frame-layout-dependent); custom differential proves registers identical on all 9 cases, one differing word per case at the ring slot, descriptor bytes byte-identical at both addresses. Coverage 51/52 + 0x800c272 dead-arm-proven. Ledger size corrected 16 → 0x258 |
| 0x08004d80 | Zero-comparable lookup wrapper | Found-entry pointer planted through the lookup callee's arg1; miss case hangs on both sides, contributes its block via the hit set | PASS 3/3 |
| 0x08004d98 | Zero-comparable lookup wrapper | Same family as 0x08004d80 | PASS 3/3 |
| 0x08008564 | Stack-byte steering (single-slot failed) | Dual-slot steering: dispatch byte (a caller stack arg) poked at both the original's stack address and the candidate's _frame slot. Note: the true shared-body span is [0x08008564, 0x08008630); the census size covers the head fragment only — a candidate generated at the census extent truncates mid-body and FAILs | PASS 109 cases, 9/9 |
| 0x08004c54 | Zero-comparable wrapper | Callee-write steering through 0x08004a9c's buffer argument | PASS 109 cases, 6/6 |
| 0x0800b16c | Magic-gated: seeded inputs hang in the entry assert, 2 comparable | Field-varied family over the valid-object space; 0x0800aff8 retry steered per occurrence | PASS 5/5 |
| 0x0800b1ac | Magic-gated: 16/33, 2 comparable | Field-varied family (arg1 class nibble, 0x08003fc4 returns, [obj+0xba], globals flag byte, 0x0800aff8 busy occurrence); hit-set cases for the 0x0800b7b8 flag loop and the assert hang | PASS 33/33, 6 comparable |

## Re-classed (stay asm)

| Row | Finding |
|---|---|
| 0x08003720 | Re-classed at 90/91 (was 74/91): seed-variant cases + formed config-struct family. Sole remainder 0x8003e28 — phase-2 exit on coder low == 0xFFFFFFFF exactly; not hit in ~7,000 completing formed runs, not provably unreachable |
| 0x08004ce0 | Traced: on a lookup miss the original reads the entry values of r8/sb (written only on a hit); the render zero-initialises them, so seeded cases exit via the stale range on the original while the candidate scans the huge seeded count into the cap (case 2: original completes in 41 instructions). Directed rounds alone PASS 16/16; the seeded family cannot present identical entry state to both sides — entry-register observability |
| 0x0800a40c | Traced: the final copy's count is a caller stack halfword the render models at _frame+1024, which sits on a different seeded page than the original's slot (0x20007be0 vs 0x20008000), so seeded cases present different counts. Directed rounds alone PASS 11/11 with dual-slot pokes; same observability ceiling |
| 0x08003000 | Reset/startup: generator refuses `ldr sp, [pc]` by design (verified fresh: "Unsupported: load into r13"); non-returning by construction |
| 0x08003044 | 4-byte self-call hang loop; non-returning by construction |
| 0x0800b5e8 | MMIO_POLL_MODELS examined and NOT extended: four polls on 0xA0070000 include a wait-for-bit-SET, which neither the settle nor the advance form expresses; a set-after-N-reads form has no corpus evidence (unlike HU's documented self-clearing triggers and counters). Stays behind peripheral model 7 |
| 0x0800b358 | Directed scans (~2,000 orig-only runs over the valid-object space) raise the union from HO's 6/46 to 31/46; the remaining 15 blocks sit in two clusters (the 0x800b478 flag-byte phase behind the mid-body walk state; the arg3==0 second-phase iteration region). Needs a formed mid-body state model beyond this tranche |

## Gates (§11)

- HP regression set (`decomp/cwork/boot-hp/regress.py`, verbatim): 3110 PASS,
  a360 PASS, 5e64 PASS, 48c0 PASS, 65f4 PASS; 60dc agrees on 174 cases at
  6/12 — its standing union-coverage shape (head 5e64 PASSes in the same
  run); no verdict flipped.
- Shipped-source re-probes: 0x080068e0 agrees on 212 cases, 65/72 —
  exactly HR's recorded figures (the 0x8006b62 tail is the documented
  supplementary zero-pointer run); 0x0800bb28 PASS (128 cases);
  0x0800c008 PASS (72 cases).
- `bootregion_build.py --verify`: PASS (byte-identical to the corrected
  re-capture and to the reconstruction, 0x14000 bytes).
- Emulator bootregion tests: 3/3.
- Name scrub over all tranche files: 0 matches.
- Ledger record-diff vs the pre-tranche ledger: exactly the 24 adjudicated
  rows changed, `c_conversion` only, plus 0x0800c140's size correction.

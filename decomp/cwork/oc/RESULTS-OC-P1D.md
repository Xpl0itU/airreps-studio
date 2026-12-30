# RESULTS-OC-P1D — Task OC phase 1, batch D: 17 NX-convicted records

Branch `oc-p1d` from `origin/oc-fix` (264e47f35). Outcome:
**12 FIXED, 5 PULLED.** Every fix was made in the C twin first
and mirrored in the Rust port, then re-gated under the Phase-0
fixed runner. No ledger, NY recipe or JV3 files touched.

## Gate setup and sanity control

Daemon built in-worktree: `decomp/tools/ae2run/build.sh --v2`;
binary `decomp/tools/ae2run/target-v2/release/ae2run`,
md5 `32ef6f1f67b95a773cbee8759916a6a1`, hostsig
`ce3fd0536697590d` — byte-identical to the Phase-0 pinned
binary. Every gate run below ran with that binary as
`AE2RUN_BIN` and the decomp-tools venv python.

Sanity control before any gating:

```
fn_diff_test.py 0x0834615c --corpora a
0x0834615c IDENTICAL [a:35]
```

Exactly the required control. Gate artefacts:
`decomp/cwork/oc/p1d-*.json` (fn_diff `--out` files; the
two baseline runs quoted for pulled records are named in
their rows). fn_diff does not expose per-block counts; its
formed numbers are cases / comparable / divergent /
joint_fail per corpus per record, quoted in full below —
block coverage is the chain gate's artefact, not fn_diff's,
and is not fabricated here.

Skip accounting (applies to the FIXED rows with comparable
< cases): the missing cases are stock-leg faults inside
tail-executed flash callees under formed entry state — the
Phase-0 specified skip path. The stock leg is the same run
for both candidate legs, so the skips are identical for the
C and RS legs by construction; no candidate-leg nonreturn
or fault occurs in any FIXED row (divergent 0, joint_fail 0
everywhere).

## Ledger

| Address | NX finding | Fix (C twin first, Rust mirrored) | Re-gate evidence (corpora a+b) | Verdict |
|---|---|---|---|---|
| 0x082eb4f2 | R3 F11: both paths tail-call 0x082EB490(a0, a1, new_word28, a3) at 0x082EB510; port returned a0 after the stores | Both paths now store, then `return ext_082eb490(a0, a1, n28, a3)` with the path's stored word28 | IDENTICAL; a: 56 cases / 0 comparable, b: 24 comparable, divergent 0, joint_fail 0. Corpus-a 0-comparable is pre-existing: the unfixed record under the same pinned daemon is UNTESTABLE [a:0] — stock's tail-executed 0x082EB490 (a self-looping normaliser) faults under every corpus-a formed state, both legs, before and after the fix | FIXED (skip account named at left) |
| 0x082eb60e | R3 F9: >8 path only — after the normal call to 0x082EB4F2, stock masks a1 to the low sh bits and tail-calls 0x082EB59E(a0, masked, sh, …) at 0x082EB64C; port returned the 0x082EB4F2 result | >8 path keeps the 0x082EB4F2 call, then `return ext_082eb59e(a0, masked, sh, shifted_count_plus_1)`; mask uses register-shift semantics (shift byte ≥ 32 leaves a1 unmasked). r3 at the tail is the callee's leftover in stock; carried as the pre-call shifted-count+1, the last value the record itself placed there | IDENTICAL; a: 25 comparable, b: 38, divergent 0, joint_fail 0 | FIXED |
| 0x082ec204 | R3 F10: every exit converges on 0x082EC280 and tail-calls 0x082EB51C(a0, r4_out, r4_out + r2_out, 15) at 0x082EC28A; port returned a0 on all paths | All three exits now return `ext_082eb51c(...)` with the per-path r4/r2 read off the disassembly: null path (0, a2); loop-exit (((sgn−1)&(q+1))+a2_run, that + q+1); normal path (computed r4, r4 + clamped (0x8000−r4 → 1 if nonzero)), the a1 store still preceding the call on the normal path | IDENTICAL; a: 7 comparable, b: 15, divergent 0, joint_fail 0 (remaining cases are the named stock-leg tail-chain skip class: 0x082EB51C tail-calls 0x082EB490 onward) | FIXED |
| 0x082f3108 | R3 F24 + brief special: the GAINS+0x50 (g20) output pair at dest+0x10/+0x14 is never written on either path; the other 10 output words verified equal | Added the pair per the instruction-level account, verified against fresh disassembly: accumulate path SMLAW at 0x082F31B6/0x082F31BC (`dest+0x10/+0x14 += mulhi(d1+d2+d3, hi/lo(g20))`), plain path SMULW stores at 0x082F3218/0x082F321C; g20 = word at GAINS+0x50, sumd = d1+d2+d3 (already computed, previously unused) | IDENTICAL; a: 55/55 comparable, b: 128/130, divergent 0, joint_fail 0 | FIXED |
| 0x08308ad0 | R3 F12 + brief special: mid-body copy call dropped on the grow path — stock calls thunk 0x08309DE0 → RAM 0x04000379 (new+size, new, size) at 0x08308B36 between the realloc call and the descriptor stores | Restored as a normal mid-body call `ext_08309de0(n + sz, n, sz, tgt)` at the same point (r3 at the call site is the inline target, carried as the 4th argument) | IDENTICAL; a: 37/37 comparable, b: 67/68, divergent 0, joint_fail 0 | FIXED |
| 0x0833f324 | R3 F14 + brief special: two of three exits converge on the BASEPRI clear (`msr basepri, r3`, r3=0, at 0x0833F386); the in-range exit then tail-calls 0x0833BC24(contents of 0x04024644, STATE_B before zeroing, 0x04024648 before increment, 0) at 0x0833F390 instead of returning the measuring callee's result; also the omitted BASEPRI clear on the not-in-range exit (it returns 0 directly after the shared clear — disassembly: the f394 arm jumps into the shared zeroing/clear sequence and the `cbz r4` at 0x0833F38A returns, r4 being the zero decremented counter) | In-range: capture STATE_B and the wrap counter before the stores, zero the state words, clear BASEPRI, `return ext_0833bc24(v44, sb, cnt_old, 0)`. Not-in-range: zeroing (already present) + BASEPRI clear + return 0. BASEPRI in C: `msr basepri, %0` inline asm with 0; in Rust: `core::arch::asm!("msr basepri, {0}", in(reg) zero)` — no neighbouring port carries an MSR pattern (searched), so this is the first, kept to one instruction mirroring the C twin | IDENTICAL; a: 66/67 comparable, b: 62/62, divergent 0, joint_fail 0 | FIXED |
| 0x0833fa28 | R3 F15: (a) both exits tail-call 0x0833BCE4 at 0x0833FA50; port returned without calling it. (b) stock loads s0 from the float cell at 0x14206DA0 (`vldr s0, [r3]` at 0x0833FA40) before calling 0x0833F950, which multiplies s0; the port never set s0 | (a) Gate-zero exit: `return ext_0833bce4(a0, 0, 1, 0x1422F668)` (the exact register state at 0x0833FA4C). Gate-nonzero exit: call 0x0833F950, then `return ext_0833bce4(result, 1, 1, 0x14206DA0)` (r1–r3 after the call are the callee's leftovers in stock; carried as their pre-call values). (b) `ext_0833f950` now takes a fifth `float`/`f32` argument loaded from the cell — hard-float ABI puts it in s0 (the C chain rewrites to `-mfloat-abi=hard`, ft_formed; the RS driver selects the eabihf target when the source uses f32) | IDENTICAL; a: 35/35 comparable, b: 62/62, divergent 0, joint_fail 0 | FIXED |
| 0x08357fac | R3 F16: the converged exit tail-calls 0x08363D10(state, r5_computed, …) at 0x0835800E; the port computed r5 and threw it away, returning state. R3 F25 + brief special: on the gate-clear path stock's 4th argument to 0x0835E6C4 is gate_byte << 31, provably 0; the port passed the raw byte | F25: 4th argument is now the constant 0. F16: the side value is kept (renamed from the discarded binding) and the exit is `return ext_08363d10(a2, r5v, 1, h8b)` — r3 at the tail is the params halfword at +8 loaded at 0x08358000; r2 is the log callee 0x08366168's leftover in stock, carried as its pre-call value 1 | IDENTICAL; a: 22/22 comparable, b: 62/63, divergent 0, joint_fail 0 | FIXED |
| 0x0835be7c | R3 F17: tail-calls thunk 0x08366578 → 0x082665C0(base+0x1AD, 0, 0x28, halfword) at 0x0835BEA4; port returned base+0x1AD | The copied halfword (from 0xB0010000+264, already loaded for the store) is captured and the function ends `return ext_08366578(b + 0x1AD, 0, 0x28, hw)`; thunk target verified from its literal: 0x082665C1 (flash) | IDENTICAL; a: 35/35 comparable, b: 62/62, divergent 0, joint_fail 0 | FIXED |
| 0x08361df4 | R3 F19: success path tail-calls 0x0835EE90(p, 7, length_halfword, …) at 0x08361E14; null path tail-calls thunk 0x08366848 → logger 0x08267DD4(0x0832E881, 0x0833158E, 0x86B, …) at 0x08361E24, while C and Rust returned the logger's first argument 0x0832E881 as the value | Success: `return ext_0835ee90(p, 7, n, a3)`. Null: `return ext_08366848(0x0832E881, 0x0833158E, 0x86B, a3)` (literals read from the record's own literal pool; r3 at both tails is the 0x0836240C callee's leftover in stock, carried as a3, its pre-call value) | IDENTICAL; a: 103/104 comparable, b: 130/130, divergent 0, joint_fail 0 | FIXED |
| 0x0836248c | R3 F20: tail-calls 0x0835EE90(a0, 7, copied_byte, end_ptr) at 0x083624B0; port returned a0 | Ends `return ext_0835ee90(a0, 7, b, end)` with b the byte copied to end−3 and end the buffer end pointer (r3 at the tail) | IDENTICAL; a: 28/28 comparable, b: 54/62, divergent 0, joint_fail 0 | FIXED |
| 0x083652c8 | R3 F22 + brief special: entry guards inverted (stock exits when mode bits 0x20/0x80 are CLEAR — `lsls`/`bpl` at 0x083652D0/0x083652D6; the port returned when SET). R3 F23: the 0x08364E74 call at 0x083652F4 receives r2 = x (word at obj+0xB8, loaded at 0x083652DC, never rewritten); the port passed x − y | Guards inverted in both twins (`return` when a bit is clear; body only with both set); call's 3rd argument is now x | IDENTICAL; a: 35/35 comparable, b: 62/62, divergent 0, joint_fail 0. Directed guard-bit cases (corpus-a per-leg dump, both legs): `all-zero` (mode byte 0x00 — both bits clear, immediate exit) PASS, `all-one` (mode byte 0xFF — both bits set, full body incl. the corrected call) PASS; full per-leg tallies C 35 pass / 0 fail / 0 skip, R 35 pass / 0 fail / 0 skip | FIXED |
| 0x082deafc | R3 F7: tail-calls thunk 0x08309200 → RAM 0x0401F3D9(a0, 0, 0x04025B98, slot) at 0x082DEB22; port returned a0 | Fix was written (both twins end `return ext_08309200(a0, 0, 0x04025B98, slot)`; compiled C and RS candidates verified by disassembly to emit the genuine sibcall `pop {…}; b.w 0x08309200` with exactly stock's registers) and then reverted | With the fix: DIVERGENT [a:48 b:12] — corpus a: C leg 48 divergent cases, every one `c_status: skip` (stock-side fault executing the seeded RAM at 0x0401F3D9: UC_ERR_INSN_INVALID / UC_ERR_EXCEPTION) against `r_status: pass`; joint_fail 0. Baseline (unfixed): IDENTICAL headline with joint_fail a:29 / b:12 — the same seeded-RAM execution already decided 41 cases. The callee body is RAM-resident firmware, absent from the flash image; the runner executes pseudo-random seeded RAM for it, and whether it faults or what it writes is a property of the seed and of each leg's separately steered case set, not of the record. No candidate expression can be gated to IDENTICAL against it | PULLED — edits reverted; mechanism at left |
| 0x082dec90 | R3 F8: tail-calls the same thunk 0x08309200 → RAM 0x0401F3D9(a0, 0, slot_base, second_halfword) at 0x082DECB4; port returned a0 | Fix written (`return ext_08309200(a0, 0, dst, h2)`) and reverted | With the fix: DIVERGENT [a:48 b:0] — corpus a again 48 C-leg stock-side seeded-RAM skips vs RS passes, corpus b comparable 0. Identical mechanism to 0x082deafc (same RAM callee) | PULLED — edits reverted; mechanism at left |
| 0x08309870 | R4 F11 + brief special: the record is a RAM veneer (`push {r0}; ldr r0,[pc,#8]; mov ip,r0; pop {r0}; bx ip`, literal 0x14201E25) transferring all four arguments unchanged to the RAM-resident ccni_send at 0x14201E25; the port returns a0. It is also the ext_08309870 send callee for other ports in the v6 candidate | No edits made | Baseline under the pinned daemon: DIVERGENT [a:35 b:59] — corpus a 4 divergent cases (C-leg fault skips), corpus b 5 joint_fail. A faithful port would have to perform the send through the veneer into RAM-resident code that is not in the flash image; the runner can only execute seeded RAM there (the faults and joint fails at left are that execution deciding cases), so the send cannot be expressed and gated faithfully. Per the brief's instruction: not faked | PULLED — never edited; mechanism at left |
| 0x0833b188 | R3 F13: (a) stack-argument forwarder — stock loads its incoming arg5 halfword (`ldrh r6, [sp, #0x28]` at 0x0833B190) and stores it at [sp] for 0x0833A40C, which stores it to 0xA0070014; the port passed no stack argument. (b) stock then tail-calls thunk 0x0833FEF0 → RAM 0x040006D1(v1, …) at 0x0833B1B4; the port returned v1 | Fix was written (entry takes a 5th parameter; `ext_0833a40c(a0, a1, a2, a3, (uint16_t)a4)`; exit `return ext_0833fef0(v1, a1, a2, a3)`) and then reverted | With the fix: corpus b IDENTICAL [b:62/62, divergent 0, joint_fail 0] — the arg5 forwarding and the tail both verify there. Corpus a: DIVERGENT, 30 cases, every one C-leg `skip` (stock-side seeded-RAM fault at 0x040006D1) vs RS `pass` — the same RAM-veneer mechanism as 0x082deafc, and the same divergent count as the unfixed baseline [a:35 b:62, 30 divergent]. The record cannot reach IDENTICAL on corpora a+b under this runner | PULLED — edits reverted; mechanism at left (the corpus-b evidence shows the F13a fix itself is sound; the blocker is the F13b RAM tail) |
| 0x08361c0c | R3 F18: tail-calls 0x0835EE90 at 0x08361C54 (registers from fresh disassembly: r0=base, r1=7, r2=the last copied byte at src+11, r3=dst=base+12 — NX's "(a0, 7, [a0+0xC], block_ptr)" names the same registers from the caller's side); port returned base | Fix was written (`return ext_0835ee90(base, 7, last, dst)`) and then reverted | UNTESTABLE [a:0 b:0] with the fix — and identically UNTESTABLE [a:0 b:0] at baseline under the pinned daemon (both runs quoted in `p1d-0x08361c0c.json` and the baseline re-run): stock's tail-executed 0x0835EE90 chain faults under every formed case for this record (its dst/base come from the globals block, so the callee's onward walk leaves the formed windows), giving comparable 0 on both corpora regardless of the candidate. Comparable 0 = not fixed under the brief | PULLED — edits reverted; blocker evidence at left |

## Files changed (FIXED records only)

Per record, the C twin under `decomp/cwork/lz/csrc/`
(the recovered source of record fn_diff gates) and the
Rust port under `decomp/src/rust/`:

- 0x082eb4f2, 0x082eb60e, 0x082ec204, 0x082f3108,
  0x08308ad0, 0x0833f324, 0x0833fa28, 0x08357fac,
  0x0835be7c, 0x08361df4, 0x0836248c, 0x083652c8.

Pulled records carry no source changes on this branch
(edits reverted and verified: the regenerated C caches and
the checked-out Rust ports contain no trace of the fixes).

## Notes

- Two tail arguments in this batch are callee leftovers in
  stock that no source language can name exactly
  (0x082eb60e's r3, 0x08357fac's r2, 0x08361df4's r3,
  0x0833fa28's post-call r1–r3). Each is carried as the
  last value the record itself placed in that register
  before the call, and each record gates IDENTICAL with
  0 failures — the callees' models do not consume the
  difference. Named here so the approximation is visible,
  not silent.
- The RAM-callee class (0x082deafc, 0x082dec90,
  0x0833b188's tail, 0x08309870) is one mechanism, stated
  once per record above: until the runner can model
  RAM-resident callees from a real RAM dump, records whose
  exit tail lands in RAM cannot be re-gated to IDENTICAL,
  however faithful the transcription. The transcriptions
  themselves were verified at the compiled-candidate
  level (sibcall form, exact registers) before reverting.

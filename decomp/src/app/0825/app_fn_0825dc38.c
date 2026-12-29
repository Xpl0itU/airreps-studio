/*
 * app_fn_0825dc38 -- S865 stock function at 0x0825DC38.
 *
 * C conversion (Task NC1B, 2026-12-29) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (ae2_probe VMA runner via the wired ae2run daemon,
 * formed-input cases, fresh Task NC1B run, 2026-12-29):
 * 35 formed cases completed on the original and
 * compared identical on the candidate, zero failures. Block
 * coverage 1/1 (full).
 * Formed-input generation (tools/ft_formed.py +
 * tools/gi_formed.py, Task GU configuration: frame
 * relativization, joint steering depth 12 / budget 48, GI
 * extensions, firmware build fixes).
 * Joint steering drew 0 case(s); steering drew 0 case(s).
 * Candidate: cwork/fp-band1/sim/fn_0825dc38__0825dc38.c (gen_band sim backend),
 * build gcc13@-Os; source of record
 * for the proof is cwork/cwork/fp-band1/sim/fn_0825dc38__0825dc38.c.
 * Note: the Task GC candidate-nontermination does not
 * reproduce on the current chain; the candidate returns
 * on every comparable case (RESULTS-NC1B).
 */
/*
 * fn_0825dc38 — S865 CM4 image, flash 0x0825DC38, 30 bytes.
 * GENERATED candidate (tools/gen_band.py, sim backend) from
 * the original:
 *   0x0825dc38  push {r3, lr}
 *   0x0825dc3a  bl #0x8225ed0
 *   0x0825dc3e  vldr s15, [pc, #0x18]
 *   0x0825dc42  vldr s14, [pc, #0x18]
 *   0x0825dc46  ldr r3, [pc, #0x18]
 *   0x0825dc48  cmp r0, #0
 *   0x0825dc4a  it ne
 *   0x0825dc4c  vmov.f32 s15, s14
 *   0x0825dc50  vstr s15, [r3]
 *   0x0825dc54  pop {r3, pc}
 * Proof decides: this file converts nothing until the ae2_probe
 * ladder records C-byte or C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08225ed0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_0825dc38(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    uint32_t r4 = 0;
    uint32_t r5 = 0;
    uint32_t r6 = 0;
    uint32_t r7 = 0;
    uint32_t r8 = 0;
    uint32_t r9 = 0;
    uint32_t r10 = 0;
    uint32_t r11 = 0;
    uint32_t r12 = 0;
    uint32_t s14 = 0;
    uint32_t s15 = 0;
    uint32_t lr_ = 0, _res = 0;
    uintptr_t _ea = 0; (void)_ea;
    int fN = 0, fZ = 0, fC = 0, fV = 0;
    int fpN = 0, fpZ = 0, fpC = 0, fpV = 0;
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + 1024; _p++) *_p = 0;
    (void)_frame; (void)lr_;
    goto L0825dc38;
L0825dc38:
    *(uint32_t *)(_frame + 1016) = r3;
    *(uint32_t *)(_frame + 1020) = lr_;
    r0 = ext_08225ed0(r0, r1, r2, r3);
    s15 = 0x41B7FFFFu;
    s14 = 0xC1B7FFFFu;
    r3 = 0x1423B388u;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        s15 = s14;
    }
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3)) = s15;
    r3 = *(uint32_t *)(_frame + 1016);
    return r0;
    return r0;
}

/*
 * app_fn_0820cbac -- S865 stock function at 0x0820CBAC.
 *
 * C conversion (Task GT, 2026-12-25) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (ae2_probe ladder + verify_band coverage adjudication,
 * fresh Task GT run, 2026-12-25): semantic PASS
 * (gcc13@-Os, 32 seeded cases, probe) and
 * extended differential PASS (128 seeded cases); block
 * coverage 1/1 (full).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_0820cbac__0820cbac.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0820dd10(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820dfd4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820e214(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820e248(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820e730(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08218630(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0821e6a8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_0820cbac(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    uint32_t lr_ = 0, _res = 0;
    uintptr_t _ea = 0; (void)_ea;
    int fN = 0, fZ = 0, fC = 0, fV = 0;
    int fpN = 0, fpZ = 0, fpC = 0, fpV = 0;
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + 1024; _p++) *_p = 0;
    (void)_frame; (void)lr_;
    goto L0820cbac;
L0820cbac:
    *(uint32_t *)(_frame + 1016) = r4;
    *(uint32_t *)(_frame + 1020) = lr_;
    r1 = 0x06071441u;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = r0;
    r0 = 0x08339484u;
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = ext_0820e248(r0, r1, r2, r3);
    r0 = ext_0820e214(r0, r1, r2, r3);
    r0 = ext_0820dd10(r0, r1, r2, r3);
    r0 = ext_0821e6a8(r0, r1, r2, r3);
    r0 = r4;
    r0 = ext_0820dfd4(r0, r1, r2, r3);
    r0 = ext_0820e730(r0, r1, r2, r3);
    r0 = ext_08218630(r0, r1, r2, r3);
    r4 = *(uint32_t *)(_frame + 1016);
    lr_ = *(uint32_t *)(_frame + 1020);
    return r0;
    return r0;
}

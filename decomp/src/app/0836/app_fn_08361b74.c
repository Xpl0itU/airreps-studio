/*
 * app_fn_08361b74 -- S865 stock function at 0x08361B74.
 *
 * C conversion (Task GC, 2026-12-22) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (ae2_probe ladder + verify_band coverage adjudication,
 * fresh Task GC run, 2026-12-22): semantic PASS
 * (gcc13@-Os, 32 seeded cases, probe) and
 * extended differential PASS (128 seeded cases); block
 * coverage 1/1 (full).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_08361b74__08361b74.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_08361b74(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08361b74;
L08361b74:
    *(uint32_t *)(_frame + 1016) = r4;
    *(uint32_t *)(_frame + 1020) = r5;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0));
    r4 = 0x04025B98u;
    r3 = r3 + r0;
    r5 = 0x000001B4u;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + -2));
    r2 = r5 * r2 + r4;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 1412));
    r4 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 76));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 4)) = (uint32_t)r4;
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2 + 72));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 8)) = (uint16_t)r2;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 1)) = (uint8_t)r1;
    r4 = *(uint32_t *)(_frame + 1016);
    r5 = *(uint32_t *)(_frame + 1020);
    return r0;
    return r0;
}

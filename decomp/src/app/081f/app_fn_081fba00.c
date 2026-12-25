/*
 * app_fn_081fba00 -- S865 stock function at 0x081FBA00.
 *
 * C conversion (Task GJ, 2026-12-23) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (ae2_probe ladder + verify_band coverage adjudication,
 * fresh Task GJ run, 2026-12-23): semantic PASS
 * (gcc13@-Os, 32 seeded cases, probe) and
 * extended differential PASS (128 seeded cases); block
 * coverage 1/1 (full).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_081fba00__081fba00.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fb374(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fb402(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fb43a(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fb462(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fb482(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_081fba00(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L081fba00;
L081fba00:
    *(uint32_t *)(_frame + 992) = r4;
    *(uint32_t *)(_frame + 996) = r5;
    *(uint32_t *)(_frame + 1000) = r6;
    *(uint32_t *)(_frame + 1004) = r7;
    *(uint32_t *)(_frame + 1008) = r8;
    *(uint32_t *)(_frame + 1012) = r9;
    *(uint32_t *)(_frame + 1016) = r10;
    *(uint32_t *)(_frame + 1020) = lr_;
    r6 = r2;
    r8 = *(volatile uint32_t *)((_frame + 1024));
    r4 = r8;
    r9 = r3;
    r5 = (uint32_t)(int32_t)(*(volatile int8_t *)(((uint8_t *)(uintptr_t)r4)));
    r4 += 4;
    *(volatile uint32_t *)((_frame + 888)) = (uint32_t)r5;
    r7 = r0;
    r10 = r1;
    r3 = r4;
    r2 = r0;
    r1 = r6;
    r0 = (uint32_t)(uintptr_t)(_frame + 888) + 0x00000008u;
    r0 = ext_081fb43a(r0, r1, r2, r3);
    r1 = (uint32_t)(uintptr_t)(_frame + 888) + 0x00000008u;
    r2 = r8;
    r0 = r1;
    r0 = ext_081fb482(r0, r1, r2, r3);
    r3 = r8;
    r2 = (uint32_t)(uintptr_t)(_frame + 888) + 0x00000008u;
    r1 = r7;
    r0 = r7;
    r0 = ext_081fb462(r0, r1, r2, r3);
    r3 = r8;
    r2 = (uint32_t)(uintptr_t)(_frame + 888) + 0x00000008u;
    r1 = r6;
    r0 = r6;
    r0 = ext_081fb462(r0, r1, r2, r3);
    r3 = r4;
    r2 = r10;
    r1 = r9;
    r0 = (uint32_t)(uintptr_t)(_frame + 888) + 0x00000008u;
    *(volatile uint32_t *)((_frame + 888)) = (uint32_t)r5;
    r0 = ext_081fb402(r0, r1, r2, r3);
    r3 = r4;
    r2 = r10;
    r1 = r9;
    r0 = r9;
    *(volatile uint32_t *)((_frame + 888)) = (uint32_t)r5;
    r0 = ext_081fb43a(r0, r1, r2, r3);
    r3 = r4;
    r2 = r7;
    r1 = r6;
    r0 = (uint32_t)(uintptr_t)(_frame + 888) + 0x00000028u;
    *(volatile uint32_t *)((_frame + 888)) = (uint32_t)r5;
    r0 = ext_081fb43a(r0, r1, r2, r3);
    r3 = r8;
    r2 = (uint32_t)(uintptr_t)(_frame + 888) + 0x00000028u;
    r1 = r10;
    r0 = r10;
    r0 = ext_081fb462(r0, r1, r2, r3);
    r3 = r4;
    r2 = r6;
    r1 = r7;
    r0 = (uint32_t)(uintptr_t)(_frame + 888) + 0x00000028u;
    *(volatile uint32_t *)((_frame + 888)) = (uint32_t)r5;
    r0 = ext_081fb402(r0, r1, r2, r3);
    r2 = r8;
    r1 = r9;
    r0 = r6;
    r0 = ext_081fb482(r0, r1, r2, r3);
    r3 = r4;
    r2 = (uint32_t)(uintptr_t)(_frame + 888) + 0x00000028u;
    r1 = r6;
    r0 = r6;
    *(volatile uint32_t *)((_frame + 888)) = (uint32_t)r5;
    r0 = ext_081fb43a(r0, r1, r2, r3);
    r3 = r4;
    r2 = r6;
    r1 = r7;
    r0 = (uint32_t)(uintptr_t)(_frame + 888) + 0x00000048u;
    *(volatile uint32_t *)((_frame + 888)) = (uint32_t)r5;
    r0 = ext_081fb43a(r0, r1, r2, r3);
    r3 = r8;
    r2 = (uint32_t)(uintptr_t)(_frame + 888) + 0x00000048u;
    r1 = r9;
    r0 = r9;
    r0 = ext_081fb462(r0, r1, r2, r3);
    r3 = r4;
    r2 = r10;
    r1 = r9;
    r0 = r9;
    *(volatile uint32_t *)((_frame + 888)) = (uint32_t)r5;
    r0 = ext_081fb43a(r0, r1, r2, r3);
    r2 = r8;
    r1 = (uint32_t)(uintptr_t)(_frame + 888) + 0x00000008u;
    r0 = (uint32_t)(uintptr_t)(_frame + 888) + 0x00000048u;
    r0 = ext_081fb482(r0, r1, r2, r3);
    r1 = (uint32_t)(uintptr_t)(_frame + 888) + 0x00000048u;
    r3 = r4;
    r2 = (uint32_t)(uintptr_t)(_frame + 888) + 0x00000028u;
    r0 = r1;
    *(volatile uint32_t *)((_frame + 888)) = (uint32_t)r5;
    r0 = ext_081fb43a(r0, r1, r2, r3);
    r3 = r4;
    r2 = r7;
    r1 = (uint32_t)(uintptr_t)(_frame + 888) + 0x00000048u;
    r0 = (uint32_t)(uintptr_t)(_frame + 888) + 0x00000028u;
    *(volatile uint32_t *)((_frame + 888)) = (uint32_t)r5;
    r0 = ext_081fb43a(r0, r1, r2, r3);
    r1 = (uint32_t)(uintptr_t)(_frame + 888) + 0x00000028u;
    r3 = r8;
    r2 = (uint32_t)(uintptr_t)(_frame + 888) + 0x00000008u;
    r0 = r1;
    r0 = ext_081fb462(r0, r1, r2, r3);
    r3 = r4;
    r2 = r10;
    r1 = (uint32_t)(uintptr_t)(_frame + 888) + 0x00000028u;
    r0 = r10;
    *(volatile uint32_t *)((_frame + 888)) = (uint32_t)r5;
    r0 = ext_081fb43a(r0, r1, r2, r3);
    r2 = r5;
    r1 = (uint32_t)(uintptr_t)(_frame + 888) + 0x00000048u;
    r0 = r7;
    r0 = ext_081fb374(r0, r1, r2, r3);
    r4 = *(uint32_t *)(_frame + 992);
    r5 = *(uint32_t *)(_frame + 996);
    r6 = *(uint32_t *)(_frame + 1000);
    r7 = *(uint32_t *)(_frame + 1004);
    r8 = *(uint32_t *)(_frame + 1008);
    r9 = *(uint32_t *)(_frame + 1012);
    r10 = *(uint32_t *)(_frame + 1016);
    return r0;
    return r0;
}

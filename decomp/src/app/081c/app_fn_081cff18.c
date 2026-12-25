/*
 * app_fn_081cff18 -- S865 stock function at 0x081CFF18.
 *
 * C conversion (Task GJ, 2026-12-23) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (ae2_probe ladder + verify_band coverage adjudication,
 * fresh Task GJ run, 2026-12-23): semantic PASS
 * (gcc13@-Os, 32 seeded cases, probe) and
 * extended differential PASS (128 seeded cases); block
 * coverage 4/4 (full).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_081cff18__081cff18.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_081cff18(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L081cff18;
L081cff18:
    *(uint32_t *)(_frame + 1012) = r4;
    *(uint32_t *)(_frame + 1016) = r5;
    *(uint32_t *)(_frame + 1020) = lr_;
    r2 = 0x14209784u;
    r4 = 0xA2090000u;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2));
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2)) = (uint8_t)r1;
    r5 = r0;
    *(volatile uint32_t *)((_frame + 992)) = (uint32_t)r3;
    r1 = 0x0600314Eu;
    r3 = r0;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x08339318u;
    r0 = ext_08309260(r0, r1, r2, r3);
    if (r5 != 0) goto L081cff76;
L081cff38:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 8));
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 20));
    r5 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 132));
    *(volatile uint32_t *)((_frame + 992)) = r2;
    *(volatile uint32_t *)((uint8_t *)((_frame + 992)) + 4) = r1;
    *(volatile uint32_t *)((_frame + 1000)) = r0;
    *(volatile uint32_t *)((uint8_t *)((_frame + 1000)) + 4) = r5;
    r1 = 0x0600317Eu;
    r0 = 0x08339318u;
    r2 = 0x00000005u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 24));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 28));
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 32));
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 36));
    r4 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 40));
    *(volatile uint32_t *)((_frame + 1000)) = r0;
    *(volatile uint32_t *)((uint8_t *)((_frame + 1000)) + 4) = r4;
    *(volatile uint32_t *)((_frame + 992)) = r2;
    *(volatile uint32_t *)((uint8_t *)((_frame + 992)) + 4) = r1;
    r1 = 0x060031D8u;
    r2 = 0x00000005u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L081cff6c:
    r0 = 0x08339318u;
    r0 = ext_08309260(r0, r1, r2, r3);
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    return r0;
L081cff76:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 48));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 52));
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 56));
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 68));
    r5 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 132));
    *(volatile uint32_t *)((_frame + 992)) = r2;
    *(volatile uint32_t *)((uint8_t *)((_frame + 992)) + 4) = r1;
    *(volatile uint32_t *)((_frame + 1000)) = r0;
    *(volatile uint32_t *)((uint8_t *)((_frame + 1000)) + 4) = r5;
    r1 = 0x0600322Du;
    r0 = 0x08339318u;
    r2 = 0x00000005u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 72));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 76));
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 80));
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 84));
    r4 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 88));
    *(volatile uint32_t *)((_frame + 992)) = r2;
    *(volatile uint32_t *)((uint8_t *)((_frame + 992)) + 4) = r1;
    *(volatile uint32_t *)((_frame + 1000)) = r0;
    *(volatile uint32_t *)((uint8_t *)((_frame + 1000)) + 4) = r4;
    r1 = 0x06003287u;
    r2 = 0x00000005u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L081cff6c;
    return r0;
}

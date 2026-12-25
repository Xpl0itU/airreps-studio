/*
 * app_fn_0829d53c -- S865 stock function at 0x0829D53C.
 *
 * C conversion (Task GJ, 2026-12-23) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (ae2_probe ladder + verify_band coverage adjudication,
 * fresh Task GJ run, 2026-12-23): semantic PASS
 * (gcc13@-Os, 32 seeded cases, probe) and
 * extended differential PASS (128 seeded cases); block
 * coverage 5/5 (full).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_0829d53c__0829d53c.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fd344(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082665c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08267dd4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0829b5b2(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0829b5ce(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d11a0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_0829d53c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0829d53c;
L0829d53c:
    *(uint32_t *)(_frame + 976) = r0;
    *(uint32_t *)(_frame + 980) = r1;
    *(uint32_t *)(_frame + 984) = r2;
    *(uint32_t *)(_frame + 988) = r4;
    *(uint32_t *)(_frame + 992) = r5;
    *(uint32_t *)(_frame + 996) = r6;
    *(uint32_t *)(_frame + 1000) = r7;
    *(uint32_t *)(_frame + 1004) = r8;
    *(uint32_t *)(_frame + 1008) = r9;
    *(uint32_t *)(_frame + 1012) = r10;
    *(uint32_t *)(_frame + 1016) = r11;
    *(uint32_t *)(_frame + 1020) = lr_;
    r5 = r0;
    r6 = r1;
    r8 = r2;
    r7 = r3;
    *(volatile uint32_t *)((_frame + 976)) = (uint32_t)r3;
    r1 = 0x060C34B0u;
    r3 = r2;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fd344(r0, r1, r2, r3);
    if (r5 != 0) goto L0829d564;
L0829d558:
    r1 = 0x0832E99Eu;
    r0 = 0x0832E881u;
    r2 = 0x0A16u;
    r0 = ext_08267dd4(r0, r1, r2, r3);
L0829d564:
    r2 = 0x00000005u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000002u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r6;
    r0 = ext_0829b5b2(r0, r1, r2, r3);
    r4 = r0;
    if (r0 == 0) goto L0829d5c2;
L0829d572:
    r2 = r0;
    r1 = 0x00000002u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r6;
    r5 = r5 + r7;
    r0 = ext_0829b5ce(r0, r1, r2, r3);
    r9 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4));
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 112));
    r6 = r4 + r9;
    r11 = r1;
    r10 = (r1 >> 1) & 0x00000001u;
    r5 = (r1 >> 2) & 0x00000001u;
    r2 = 0x00000005u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r6;
    r0 = ext_082665c0(r0, r1, r2, r3);
    _res = (r11 & 0x00000001u);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = 0x00000010u;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + r9)) = (uint8_t)r3;
    r0 = r4;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 2)) = (uint8_t)r8;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 1)) = (uint8_t)r7;
    /* itt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 3)) = (uint8_t)r10;
    }
    if (!fZ) {
        *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 4)) = (uint8_t)r5;
    }
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082d11a0(r0, r1, r2, r3);
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0829d5c2:
    r4 = *(uint32_t *)(_frame + 988);
    r5 = *(uint32_t *)(_frame + 992);
    r6 = *(uint32_t *)(_frame + 996);
    r7 = *(uint32_t *)(_frame + 1000);
    r8 = *(uint32_t *)(_frame + 1004);
    r9 = *(uint32_t *)(_frame + 1008);
    r10 = *(uint32_t *)(_frame + 1012);
    r11 = *(uint32_t *)(_frame + 1016);
    return r0;
    return r0;
}

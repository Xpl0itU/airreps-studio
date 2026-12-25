/*
 * app_fn_08204fc4 -- S865 stock function at 0x08204FC4.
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
 * cwork/fp-band1/sim/fn_08204fc4__08204fc4.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fd440(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08203ef0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082041ac(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08204cf8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08204ea8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820c1fc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_08204fc4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08204fc4;
L08204fc4:
    *(uint32_t *)(_frame + 1008) = r3;
    *(uint32_t *)(_frame + 1012) = r4;
    *(uint32_t *)(_frame + 1016) = r5;
    *(uint32_t *)(_frame + 1020) = lr_;
    r3 = 0x14232515u;
    r4 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3));
    if (r4 == 0) goto L08204fda;
L08204fcc:
    r3 = *(uint32_t *)(_frame + 1008);
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    lr_ = *(uint32_t *)(_frame + 1020);
    r1 = 0x06064F43u;
    r0 = 0x08338C6Cu;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    return ext_08309260(r0, r1, r2, r3);
L08204fda:
    r5 = 0x00000001u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3)) = (uint8_t)r5;
    r0 = ext_082041ac(r0, r1, r2, r3);
    r0 = ext_08203ef0(r0, r1, r2, r3);
    r1 = 0x06064F8Fu;
    r0 = 0x08338C6Cu;
    r2 = r4;
    r0 = ext_08309260(r0, r1, r2, r3);
    r2 = 0x0000000Fu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r4;
    r0 = 0x1423251Cu;
    r0 = ext_0820c1fc(r0, r1, r2, r3);
    r2 = 0x0000000Fu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r4;
    r0 = 0x1423252Bu;
    r0 = ext_0820c1fc(r0, r1, r2, r3);
    r2 = 0x0000000Fu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r4;
    r0 = 0x1423253Au;
    r0 = ext_0820c1fc(r0, r1, r2, r3);
    r2 = 0x0000000Fu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r4;
    r0 = 0x14232549u;
    r0 = ext_0820c1fc(r0, r1, r2, r3);
    r2 = 0x08205369u;
    r1 = r4;
    r0 = 0x00000009u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fd440(r0, r1, r2, r3);
    r2 = 0x08203E6Du;
    r1 = r4;
    r0 = 0x00000007u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fd440(r0, r1, r2, r3);
    r2 = 0x0820548Du;
    r1 = 0x00000210u;
    r0 = r4;
    r0 = ext_081fd440(r0, r1, r2, r3);
    r3 = 0x14232560u;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3));
    if (r2 != 0) goto L08205048;
L0820503e:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3)) = (uint8_t)r5;
    r0 = ext_08204ea8(r0, r1, r2, r3);
    r0 = ext_08204cf8(r0, r1, r2, r3);
L08205048:
    r3 = *(uint32_t *)(_frame + 1008);
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    lr_ = *(uint32_t *)(_frame + 1020);
    r1 = 0x14207088u;
    r0 = 0x00000013u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    return r0;
    return r0;
}

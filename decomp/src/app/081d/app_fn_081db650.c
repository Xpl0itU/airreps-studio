/*
 * app_fn_081db650 -- S865 stock function at 0x081DB650.
 *
 * C conversion (Task GJ, 2026-12-23) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (ae2_probe ladder + verify_band coverage adjudication,
 * fresh Task GJ run, 2026-12-23): semantic PASS
 * (gcc13@-Os, 32 seeded cases, probe) and
 * extended differential PASS (128 seeded cases); block
 * coverage 8/8 (full).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_081db650__081db650.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081dacac(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081db874(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081db890(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081db8ac(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081db8cc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081db9f0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081dba0c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081dba48(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081dbbe4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309280(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_081db650(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L081db650;
L081db650:
    *(uint32_t *)(_frame + 1000) = r3;
    *(uint32_t *)(_frame + 1004) = r4;
    *(uint32_t *)(_frame + 1008) = r5;
    *(uint32_t *)(_frame + 1012) = r6;
    *(uint32_t *)(_frame + 1016) = r7;
    *(uint32_t *)(_frame + 1020) = lr_;
    r6 = 0x1420A6B4u;
    r1 = 0x0600EC96u;
    r3 = r0;
    r4 = r0;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x08338DBCu;
    r0 = ext_08309260(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081db732;
L081db668:
    r7 = 0x14206D88u;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7));
    r5 = 0x00000000u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3)) = (uint32_t)r5;
    if (r4 != 0) goto L081db69e;
L081db672:
    r0 = r4;
    r0 = ext_081dbbe4(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7));
    r2 = 0x00010002u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 112)) = (uint32_t)r2;
    r1 = r4;
    r0 = r4;
    r0 = ext_081db890(r0, r1, r2, r3);
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 4));
    r0 = ext_081dba0c(r0, r1, r2, r3);
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081db874(r0, r1, r2, r3);
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081dba48(r0, r1, r2, r3);
    r0 = r4;
L081db69c:
    r3 = *(uint32_t *)(_frame + 1000);
    r4 = *(uint32_t *)(_frame + 1004);
    r5 = *(uint32_t *)(_frame + 1008);
    r6 = *(uint32_t *)(_frame + 1012);
    r7 = *(uint32_t *)(_frame + 1016);
    return r0;
L081db69e:
    { int64_t _d = (int64_t)(r4) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000001u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081db72e;
L081db6a2:
    r0 = r4;
    r0 = ext_081dbbe4(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7));
    r2 = 0x00010013u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 112)) = (uint32_t)r2;
    r1 = r5;
    r0 = r4;
    r0 = ext_081db9f0(r0, r1, r2, r3);
    r0 = r5;
    r0 = ext_081db874(r0, r1, r2, r3);
    r0 = r5;
    r0 = ext_081dba48(r0, r1, r2, r3);
    r1 = 0x00000003u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r5;
    r0 = ext_081db890(r0, r1, r2, r3);
    r1 = r5;
    r0 = r4;
    r0 = ext_081dba0c(r0, r1, r2, r3);
    r1 = 0x00000005u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r5;
    r0 = ext_081db8ac(r0, r1, r2, r3);
    r1 = 0x00000005u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r5;
    r0 = ext_081db8cc(r0, r1, r2, r3);
    r1 = r4;
    r0 = r4;
    r0 = ext_081dba0c(r0, r1, r2, r3);
    r0 = r4;
    r0 = ext_081db874(r0, r1, r2, r3);
    r0 = r4;
    r0 = ext_081dba48(r0, r1, r2, r3);
    r0 = 0x000000C8u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309280(r0, r1, r2, r3);
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 16));
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 20));
    { int64_t _d = (int64_t)(r1) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000003u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    r1 = r1 & 0xFFu;
    r0 = r5;
    r0 = ext_081dacac(r0, r1, r2, r3);
    r1 = r5;
    r0 = r4;
    r0 = ext_081dba0c(r0, r1, r2, r3);
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 16));
    { int64_t _d = (int64_t)(r1) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000003u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    r1 = r1 & 0xFFu;
    r0 = r5;
    r0 = ext_081db8ac(r0, r1, r2, r3);
    r1 = r4;
    r0 = r4;
    r0 = ext_081dba0c(r0, r1, r2, r3);
    r1 = r4;
    r0 = r4;
    r0 = ext_081db9f0(r0, r1, r2, r3);
L081db72e:
    r0 = r5;
    goto L081db69c;
L081db732:
    r0 = ~0x00000003u;
    goto L081db69c;
    return r0;
}

/*
 * app_fn_0823cce8 -- S865 stock function at 0x0823CCE8.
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
 * cwork/fp-band1/sim/fn_0823cce8__0823cce8.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081d0efe(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081d0f02(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081e0f0c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0823cc20(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309850(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_0823cce8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0823cce8;
L0823cce8:
    *(uint32_t *)(_frame + 1000) = r0;
    *(uint32_t *)(_frame + 1004) = r1;
    *(uint32_t *)(_frame + 1008) = r2;
    *(uint32_t *)(_frame + 1012) = r3;
    *(uint32_t *)(_frame + 1016) = r4;
    *(uint32_t *)(_frame + 1020) = lr_;
    r3 = 0x14239D1Cu;
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 35));
    { int64_t _d = (int64_t)(r0) - (0x00000005u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000005u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0823cd08;
L0823ccf4:
    { int64_t _d = (int64_t)(r0) - (0x00000014u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000014u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0823cd12;
L0823ccf8:
    { int64_t _d = (int64_t)(r0) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000003u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0823cd5a;
L0823ccfc:
    r1 = 0x00000005u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0823ccfe:
    lr_ = *(volatile uint32_t *)((_frame + 1020));
    return r0;
L0823cd08:
    r2 = 0x00000007u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 32)) = (uint8_t)r2;
    r1 = 0x00000014u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0823ccfe;
L0823cd12:
    r2 = 0x00000015u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 35)) = (uint8_t)r2;
    r0 = 0x14239E44u;
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 1000)) = (uint32_t)r3;
    r2 = r3;
    r1 = 0x00000008u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0));
    r0 = ext_08309850(r0, r1, r2, r3);
    r3 = 0x14239D18u;
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3));
    r0 = ext_081e0f0c(r0, r1, r2, r3);
    r1 = 0x0609D4FCu;
    r3 = r0;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x08339238u;
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = ext_081d0f02(r0, r1, r2, r3);
    *(volatile uint32_t *)((_frame + 1012)) = (uint32_t)r0;
    r0 = ext_081d0efe(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)((_frame + 1012));
    r2 = r0;
    r0 = 0x00000008u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0823cc20(r0, r1, r2, r3);
    lr_ = *(volatile uint32_t *)((_frame + 1020));
    return r0;
L0823cd5a:
    r3 = r0;
    r1 = 0x0609D53Bu;
    r0 = 0x08339238u;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    lr_ = *(volatile uint32_t *)((_frame + 1020));
    return ext_08309260(r0, r1, r2, r3);
    return r0;
}

/*
 * app_fn_08206dcc -- S865 stock function at 0x08206DCC.
 *
 * C conversion (Task GJ, 2026-12-23) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (ae2_probe ladder + verify_band coverage adjudication,
 * fresh Task GJ run, 2026-12-23): semantic PASS
 * (gcc13@-Os, 32 seeded cases, probe) and
 * extended differential PASS (128 seeded cases); block
 * coverage 12/12 (full).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_08206dcc__08206dcc.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0820c1e6(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_08206dcc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08206dcc;
L08206dcc:
    *(uint32_t *)(_frame + 988) = r4;
    *(uint32_t *)(_frame + 992) = r5;
    *(uint32_t *)(_frame + 996) = r6;
    *(uint32_t *)(_frame + 1000) = r7;
    *(uint32_t *)(_frame + 1004) = r8;
    *(uint32_t *)(_frame + 1008) = r9;
    *(uint32_t *)(_frame + 1012) = r10;
    *(uint32_t *)(_frame + 1016) = r11;
    *(uint32_t *)(_frame + 1020) = lr_;
    r5 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 4));
    r4 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0));
    r7 = r1;
    { int64_t _d = (int64_t)(r5) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000000u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08206e4a;
L08206ddc:
    r9 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 1));
    { int64_t _d = (int64_t)(r9) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r9) ^ (0x00000002u)) & ((r9) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r10 = 0x00000012u;
    }
    if (!fZ) {
        r10 = 0x00000004u;
    }
L08206dee:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 25));
    *(volatile uint32_t *)((_frame + 972)) = (uint32_t)r3;
    { int64_t _d = (int64_t)(r4) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000002u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 26));
    r4 = (uint32_t)(r10 == 0 ? 0 : ((int32_t)r4 == (-2147483647 - 1) && (int32_t)r10 == -1) ? (-2147483647 - 1) : (int32_t)r4 / (int32_t)r10);
    r4 = r4 & 0xFFu;
    r1 = 0x060683D0u;
    *(volatile uint32_t *)((_frame + 968)) = (uint32_t)r3;
    r2 = 0x00000003u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r4;
    r0 = 0x08338CC0u;
    r0 = ext_08309260(r0, r1, r2, r3);
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 25));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 26));
    { uint64_t _s = (uint64_t)(r2) + (r4);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r2) ^ _res) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    { int64_t _d = (int64_t)(r3) - (r1);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r1)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fN == fV)) goto L08206e24;
L08206e14:
    { int64_t _d = (int64_t)(r3) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r2)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r4 = r3 & 0xFFu;
    r1 = 0x0606844Bu;
    r0 = 0x08338CC0u;
    r3 = r4;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
L08206e24:
    { uint64_t _s = (uint64_t)(r5) + (0x00000002u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000002u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    r8 = 0x00000000u;
L08206e2a:
    r2 = r8 & 0xFFu;
    { int64_t _d = (int64_t)(r4) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (r2)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 25));
    if ((fC && !fZ)) goto L08206e52;
L08206e34:
    r3 = r3 + r4;
    r1 = 0x060684B8u;
    r0 = 0x08338CC0u;
    r3 = r3 & 0xFFu;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 25)) = (uint8_t)r3;
    r4 = *(uint32_t *)(_frame + 988);
    r5 = *(uint32_t *)(_frame + 992);
    r6 = *(uint32_t *)(_frame + 996);
    r7 = *(uint32_t *)(_frame + 1000);
    r8 = *(uint32_t *)(_frame + 1004);
    r9 = *(uint32_t *)(_frame + 1008);
    r10 = *(uint32_t *)(_frame + 1012);
    r11 = *(uint32_t *)(_frame + 1016);
    lr_ = *(uint32_t *)(_frame + 1020);
    return ext_08309260(r0, r1, r2, r3);
L08206e4a:
    r9 = r5;
    r10 = 0x00000004u;
    goto L08206dee;
L08206e52:
    r6 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 28));
    r3 = r3 + r8;
    r2 = 0x00000018u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = r2 * r3 + r6;
    { int64_t _d = (int64_t)(r9) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r9) ^ (0x00000002u)) & ((r9) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r5 + 0x00000002u;
    r11 = r6 + 0x00000008u;
    *(volatile uint32_t *)((_frame + 980)) = (uint32_t)r3;
    if (!fZ) goto L08206e8e;
L08206e6c:
    r2 = r9;
    r1 = r5;
    r0 = r6;
    r0 = ext_0820c1e6(r0, r1, r2, r3);
    r2 = 0x00000003u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 4)) = (uint8_t)r2;
    r2 = 0x00000010u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L08206e7c:
    r3 = *(volatile uint32_t *)((_frame + 980));
    r0 = r11;
    r1 = r3;
    r0 = ext_0820c1e6(r0, r1, r2, r3);
    r8 = r8 + 0x00000001u;
    r5 = r5 + r10;
    goto L08206e2a;
L08206e8e:
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r5;
    r0 = r6;
    r0 = ext_0820c1e6(r0, r1, r2, r3);
    r3 = 0x00000001u;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 4)) = (uint8_t)r3;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08206e7c;
    return r0;
}

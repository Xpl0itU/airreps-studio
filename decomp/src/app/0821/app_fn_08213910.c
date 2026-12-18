/*
 * app_fn_08213910 -- S865 stock function at 0x08213910 (ledger extent 328 bytes).
 *
 * C conversion (Task DQ, 2026-12-15) -- promoted to C-semantic under
 * the no-assembly rule. Acceptance is behavioural equivalence on the
 * emulator differential runner, NOT byte identity.
 * Proof (verify_dq.py, 2026-12-15): standard 128-case seeded differential PASS (earlier tranches) at span 328; generic directed corpora 244 compared, zero failures; bespoke corpus (30 cases: a sweep of all 24 TBB indices (a0 = index - pool base, entry table zeroed), the gate-1 equality value, an out-of-range index, a1 == 0, and body cases with entry 0 / entry 1 live and ext_08295e70 returning an object and 0) zero failures; block coverage 30/30.
 * Callees are external symbols (ext_*), resolved by the link map.
 */

#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fdaf8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fdb00(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820c974(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820e486(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820e48e(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820e492(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820e4aa(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820e4ae(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820e4b2(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082142ac(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082665c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08267e20(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08295e70(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t app_fn_08213910(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + sizeof(_frame); _p++) *_p = 0;
    (void)_frame; (void)lr_;
    goto L08213910;
L08213910:
    *(uint32_t *)(_frame + 988) = r4;
    *(uint32_t *)(_frame + 992) = r5;
    *(uint32_t *)(_frame + 996) = r6;
    *(uint32_t *)(_frame + 1000) = r7;
    *(uint32_t *)(_frame + 1004) = r8;
    *(uint32_t *)(_frame + 1008) = r9;
    *(uint32_t *)(_frame + 1012) = r10;
    *(uint32_t *)(_frame + 1016) = r11;
    *(uint32_t *)(_frame + 1020) = lr_;
    r6 = r0;
    r7 = r1;
    r0 = ext_081fdb00(r0, r1, r2, r3);
    r3 = 0xF8110000u;
    { int64_t _d = (int64_t)(r6) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (r3)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = r0;
    if (!fZ) goto L08213934;
L08213926:
    r0 = ext_082142ac(r0, r1, r2, r3);
    r0 = 0x14233018u;
    r2 = 0x00000090u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0820e48e(r0, r1, r2, r3);
L08213934:
    { int64_t _d = (int64_t)(r4) - (0x00000020u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000020u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082139f2;
L08213938:
    r2 = 0xF8120000u;
    r3 = (r6 & ~0x00000FF0u);
    r3 = (r3 & ~0x0000000Fu);
    { int64_t _d = (int64_t)(r3) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r2)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082139f2;
L08213946:
    { int64_t _d = (int64_t)(r7) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000000u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08213a12;
L0821394a:
    r3 = 0x07EDFFFAu;
    r3 = r3 + r6;
    { int64_t _d = (int64_t)(r3) - (0x00000017u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000017u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L08213a0e;
L08213952:
    switch (r3) {
    case 0: goto L082139fa;
    case 1: goto L082139fa;
    case 2: goto L08213a0e;
    case 3: goto L08213a0e;
    case 4: goto L0821396e;
    case 5: goto L08213a0e;
    case 6: goto L0821396e;
    case 7: goto L08213a0e;
    case 8: goto L08213a0e;
    case 9: goto L08213a0e;
    case 10: goto L0821396e;
    case 11: goto L082139fe;
    case 12: goto L08213a06;
    case 13: goto L0821396e;
    case 14: goto L08213a0e;
    case 15: goto L08213a0e;
    case 16: goto L08213a0e;
    case 17: goto L08213a0e;
    case 18: goto L08213a0e;
    case 19: goto L08213a0e;
    case 20: goto L0821396e;
    case 21: goto L0821396e;
    case 22: goto L0821396e;
    case 23: goto L08213a02;
    default: return r0; }
L0821396e:
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L08213970:
    r4 = r0 & 0xFFu;
L08213972:
    r3 = r4 + 0x0000000Cu;
    r0 = r3;
    *(volatile uint32_t *)((_frame + 956)) = (uint32_t)r3;
    r0 = ext_0820e492(r0, r1, r2, r3);
    r1 = 0x0607690Du;
    *(volatile uint32_t *)((_frame + 944)) = (uint32_t)r0;
    r5 = r0;
    r3 = r6;
    r0 = 0x08339484u;
    r9 = 0x14233018u;
    r11 = 0x0607695Fu;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r8 = 0x00000000u;
L0821399a:
    { int64_t _d = (int64_t)(r8) - (0x00000006u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (0x00000006u)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082139ea;
L082139a0:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r9 + 8));
    if (r0 == 0) goto L08213a16;
L082139a6:
    r0 = ext_08295e70(r0, r1, r2, r3);
    r10 = r0;
    if (r0 != 0) goto L082139ba;
L082139ae:
    r0 = 0x060769A9u;
    r2 = 0x01F9u;
    r1 = r11;
    r0 = ext_08267e20(r0, r1, r2, r3);
L082139ba:
    r0 = ext_081fdaf8(r0, r1, r2, r3);
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r0;
    r0 = r10;
    r0 = ext_0820e4ae(r0, r1, r2, r3);
    if (r0 == 0) goto L08213a16;
L082139ca:
    r2 = 0x14233018u;
    r1 = 0x060769AEu;
    r0 = 0x08339484u;
    r3 = 0x00000018u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r8 = r3 * r8 + r2;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8 + 8));
    *(volatile uint32_t *)((_frame + 944)) = (uint32_t)r3;
    r3 = r8;
    r0 = ext_08309260(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r8) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (0x00000000u)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08213a20;
L082139ea:
    if (r5 == 0) goto L082139f2;
L082139ec:
    r0 = r5;
    r0 = ext_0820e486(r0, r1, r2, r3);
L082139f2:
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = *(uint32_t *)(_frame + 988);
    r5 = *(uint32_t *)(_frame + 992);
    r6 = *(uint32_t *)(_frame + 996);
    r7 = *(uint32_t *)(_frame + 1000);
    r8 = *(uint32_t *)(_frame + 1004);
    r9 = *(uint32_t *)(_frame + 1008);
    r10 = *(uint32_t *)(_frame + 1012);
    r11 = *(uint32_t *)(_frame + 1016);
    return r0;
L082139fa:
    r0 = 0x00000006u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08213970;
L082139fe:
    r0 = 0x00000007u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08213970;
L08213a02:
    r0 = 0x0000000Cu;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08213970;
L08213a06:
    r0 = r7;
    r0 = ext_0820e4b2(r0, r1, r2, r3);
    goto L08213970;
L08213a0e:
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08213970;
L08213a12:
    r4 = r7;
    goto L08213972;
L08213a16:
    r8 = r8 + 0x00000001u;
    r9 = r9 + 0x00000018u;
    goto L0821399a;
L08213a20:
    { int64_t _d = (int64_t)(r5) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000000u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082139f2;
L08213a24:
    r2 = 0x00000014u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 944) + r2;
    r0 = ext_082665c0(r0, r1, r2, r3);
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 4)) = (uint32_t)r6;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5)) = (uint8_t)r3;
    if (r4 == 0) goto L08213a44;
L08213a38:
    r2 = r4;
    r1 = r7;
    r0 = r5 + 0x00000008u;
    r0 = ext_0820e4aa(r0, r1, r2, r3);
L08213a44:
    r3 = 0x00000032u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)((_frame + 964)) = (uint8_t)r3;
    r0 = (uint32_t)(uintptr_t)(_frame + 944) + 0x00000014u;
    r3 = *(volatile uint32_t *)((_frame + 956));
    *(volatile uint32_t *)((_frame + 980)) = (uint32_t)r5;
    *(volatile uint32_t *)((_frame + 972)) = (uint32_t)r3;
    r0 = ext_0820c974(r0, r1, r2, r3);
    goto L082139ea;
    return r0;
}

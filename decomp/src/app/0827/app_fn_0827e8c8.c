/*
 * app_fn_0827e8c8 -- S865 stock function at 0x0827e8c8 (ledger extent 330 bytes).
 *
 * C conversion (Task DW, 2026-12-15) -- promoted to C-semantic under
 * the no-assembly rule. Acceptance is behavioural equivalence on the
 * emulator differential runner, NOT byte identity.
 * Proof (verify_dw.py, 2026-12-15): span 330; standard seeded differential PASS (128 seeded cases); generic directed corpora 148/96 compared, zero failures; bespoke corpus 10 cases zero failures (type/object dispatch cases; the final block 0x0827e9e0 steered by poking byte[a1+1] = 5 in the type-9 case with object byte +0x74 == 0); block coverage 31/31.
 * Callees are external symbols (ext_*), resolved by the link map.
 */

#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc2e4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fc7fc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fd730(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fd750(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fd9f8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08283798(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t app_fn_0827e8c8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0827e8c8;
L0827e8c8:
    *(uint32_t *)(_frame + 1000) = r4;
    *(uint32_t *)(_frame + 1004) = r5;
    *(uint32_t *)(_frame + 1008) = r6;
    *(uint32_t *)(_frame + 1012) = r7;
    *(uint32_t *)(_frame + 1016) = r8;
    *(uint32_t *)(_frame + 1020) = lr_;
    r8 = 0x14241518u;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = r0;
    r4 = r1;
    r0 = 0x0830F840u;
    r1 = 0x06038A6Eu;
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    r6 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8 + 52));
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6 + 4));
    r0 = ext_081fd750(r0, r1, r2, r3);
    r5 = r0;
    if (r0 != 0) goto L0827e91a;
L0827e8ec:
    r0 = ext_081fd730(r0, r1, r2, r3);
    r5 = r0;
    if (r0 != 0) goto L0827e91a;
L0827e8f4:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8 + 44));
    if (r3 != 0) goto L0827e906;
L0827e8fa:
    r2 = 0x060DBFD4u;
    r3 = 0x00000071u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r2 + 0x00000044u;
    r0 = ext_081fc7fc(r0, r1, r2, r3);
L0827e906:
    r5 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8 + 44));
    if (r5 != 0) goto L0827e91a;
L0827e90c:
    r2 = 0x060DC031u;
    r3 = 0x00000076u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r2 + 0x00000044u;
    r0 = r5;
    r0 = ext_081fc7fc(r0, r1, r2, r3);
L0827e91a:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8 + 52));
    if (r0 != 0) goto L0827e92c;
L0827e920:
    r2 = 0x060DC07Fu;
    r3 = 0x00000077u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r2 + 0x00000044u;
    r0 = ext_081fc7fc(r0, r1, r2, r3);
L0827e92c:
    if (r4 != 0) goto L0827e93c;
L0827e92e:
    r2 = 0x060DC0E8u;
    r3 = 0x00000078u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r2 + 0x00000044u;
    r0 = r4;
    r0 = ext_081fc7fc(r0, r1, r2, r3);
L0827e93c:
    r3 = 0x18000006u;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4)) = (uint8_t)r7;
    { int64_t _d = (int64_t)(r7) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (r3)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0827e95c;
L0827e944:
    r2 = 0x00000010u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r5;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 8));
    r0 = ext_08283798(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 8));
    r2 = 0x00000010u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0827e952:
    { uint64_t _s = (uint64_t)(r4) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r4 = *(uint32_t *)(_frame + 1000);
    r5 = *(uint32_t *)(_frame + 1004);
    r6 = *(uint32_t *)(_frame + 1008);
    r7 = *(uint32_t *)(_frame + 1012);
    r8 = *(uint32_t *)(_frame + 1016);
    lr_ = *(uint32_t *)(_frame + 1020);
    return ext_08283798(r0, r1, r2, r3);
L0827e95c:
    r3 = 0x18000007u;
    { int64_t _d = (int64_t)(r7) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (r3)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0827e978;
L0827e962:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 8));
    r2 = 0x0000000Au;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r5 + 0x00000010u;
    { uint64_t _s = (uint64_t)(r0) + (0x00000010u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000010u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r0 = ext_08283798(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 8));
    r2 = 0x0000000Au;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { uint64_t _s = (uint64_t)(r1) + (0x00000010u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r1) ^ _res) & ((0x00000010u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    goto L0827e952;
L0827e978:
    r3 = 0x18000008u;
    { int64_t _d = (int64_t)(r7) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (r3)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0827e994;
L0827e97e:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 8));
    r2 = 0x00000010u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r5 + 0x0000001Au;
    { uint64_t _s = (uint64_t)(r0) + (0x0000001Au);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x0000001Au) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r0 = ext_08283798(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 8));
    r2 = 0x00000010u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { uint64_t _s = (uint64_t)(r1) + (0x0000001Au);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r1) ^ _res) & ((0x0000001Au) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    goto L0827e952;
L0827e994:
    r3 = 0x18000009u;
    { int64_t _d = (int64_t)(r7) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (r3)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0827e9e4;
L0827e99a:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 116));
    if (r3 == 0) goto L0827e9cc;
L0827e9a0:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + 32));
    { int64_t _d = (int64_t)(r3) - (0x00000004u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000004u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = r4 + 0x00000002u;
    if (!fZ) goto L0827e9c6;
L0827e9ac:
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6 + 4));
    r0 = ext_081fd9f8(r0, r1, r2, r3);
    if (r0 == 0) goto L0827e9c6;
L0827e9b4:
    r1 = 0x14241539u;
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0827e9b8:
    r0 = r5;
    r0 = ext_08283798(r0, r1, r2, r3);
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0827e9c0:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1)) = (uint8_t)r3;
L0827e9c2:
    r4 = *(uint32_t *)(_frame + 1000);
    r5 = *(uint32_t *)(_frame + 1004);
    r6 = *(uint32_t *)(_frame + 1008);
    r7 = *(uint32_t *)(_frame + 1012);
    r8 = *(uint32_t *)(_frame + 1016);
    return r0;
L0827e9c6:
    r1 = 0x1424152Cu;
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0827e9b8;
L0827e9cc:
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8 + 52));
    r2 = 0x00000007u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { uint64_t _s = (uint64_t)(r1) + (0x0000001Bu);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r1) ^ _res) & ((0x0000001Bu) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    { uint64_t _s = (uint64_t)(r4) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r0 = ext_08283798(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L0827e9c2;
L0827e9e0:
    { int64_t _d = (int64_t)(r3) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000002u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    goto L0827e9c0;
L0827e9e4:
    r3 = 0x1800000Au;
    { int64_t _d = (int64_t)(r7) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (r3)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0827ea00;
L0827e9ea:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 8));
    r2 = 0x00000010u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r5 + 0x0000002Au;
    { uint64_t _s = (uint64_t)(r0) + (0x0000002Au);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x0000002Au) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r0 = ext_08283798(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 8));
    r2 = 0x00000010u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { uint64_t _s = (uint64_t)(r1) + (0x0000002Au);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r1) ^ _res) & ((0x0000002Au) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    goto L0827e952;
L0827ea00:
    r2 = 0x060DC133u;
    r4 = *(uint32_t *)(_frame + 1000);
    r5 = *(uint32_t *)(_frame + 1004);
    r6 = *(uint32_t *)(_frame + 1008);
    r7 = *(uint32_t *)(_frame + 1012);
    r8 = *(uint32_t *)(_frame + 1016);
    lr_ = *(uint32_t *)(_frame + 1020);
    r3 = 0x000000A8u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r2 + 0x00000044u;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    return ext_081fc7fc(r0, r1, r2, r3);
    return r0;
}

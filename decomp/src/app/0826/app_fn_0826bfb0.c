/*
 * app_fn_0826bfb0 -- S865 stock function at 0x0826bfb0 (ledger extent 660 bytes).
 *
 * C conversion (Task EG, 2026-12-16) -- promoted to C-semantic under
 * the no-assembly rule. Acceptance is behavioural equivalence on the
 * emulator differential runner, NOT byte identity.
 * Proof (verify_eg.py, 2026-12-16): span 660; standard seeded differential PASS; generic directed corpora 148+96 compared, zero failures; bespoke corpus 19 cases, zero failures; block coverage 58/58. The bespoke corpus is 14 steering-synthesis cases reaching 14 of the 24 blocks the base ladder missed, plus 5 hand-built cases closing the remaining 10, all behind the r8 != 0 fork at 0x0826c024 (r8 = entry r2; every synthesis case had r2 = 0): the product-table case (entry object halfword formed to 0x2027, present in the flash table at 0x0832c008; 0x8282c98 nonzero) opens 0x0826c046/05e; the fallback chain (0x8282c98 zero, 0x8282a20 nonzero, 0x8281af0 formed, 0x8282cb4 returning the compared literal 0x03fffff2) opens 0x0826c102/116/126/130; the counter case (object halfword 0x0c3f, counter at 0x142413fc formed to 99) opens 0x0826c14a/15e; the two r6 == 0x0406 cases open 0x0826c18c and 0x0826c1fe.
 * Callees are external symbols (ext_*), resolved by the link map.
 */

#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc2e4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fc310(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fc33c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fc368(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fc7fc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0826bad0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0826bba8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0826de28(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082819e8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08281a4c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08281af0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08281ea4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082822e4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082824b0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08282a20(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08282c98(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08282cb4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08282d90(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08283370(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08283798(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08296634(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08296644(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0829688c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082968cc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08296a50(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08297288(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t app_fn_0826bfb0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    for (volatile uint8_t *_p = _frame; _p < _frame + 1024; _p++) *_p = 0;
    (void)_frame; (void)lr_;
    goto L0826bfb0;
L0826bfb0:
    *(uint32_t *)(_frame + 976) = r0;
    *(uint32_t *)(_frame + 980) = r1;
    *(uint32_t *)(_frame + 984) = r2;
    *(uint32_t *)(_frame + 988) = r3;
    *(uint32_t *)(_frame + 992) = r4;
    *(uint32_t *)(_frame + 996) = r5;
    *(uint32_t *)(_frame + 1000) = r6;
    *(uint32_t *)(_frame + 1004) = r7;
    *(uint32_t *)(_frame + 1008) = r8;
    *(uint32_t *)(_frame + 1012) = r9;
    *(uint32_t *)(_frame + 1016) = r10;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = r0;
    r9 = r1;
    r8 = r2;
    r1 = 0x060427FBu;
    r0 = 0x0830F7B1u;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    if (r4 != 0) goto L0826bfd6;
L0826bfc6:
    r2 = 0x060D404Eu;
    r3 = 0x04FAu;
    r1 = r2 + 0x00000046u;
    r0 = r4;
    r0 = ext_081fc7fc(r0, r1, r2, r3);
L0826bfd6:
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4));
    if (r0 != 0) goto L0826bfe8;
L0826bfda:
    r2 = 0x060D4098u;
    r3 = 0x04FBu;
    r1 = r2 + 0x00000046u;
    r0 = ext_081fc7fc(r0, r1, r2, r3);
L0826bfe8:
    r3 = 0x1424142Cu;
    r6 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    { int64_t _d = (int64_t)(r3) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000003u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0826c00e;
L0826bff2:
    r2 = (r9 & 0xFF000000u);
    { int64_t _d = (int64_t)(r2) - (0xEE000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0xEE000000u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0826bffa:
    if (fZ) goto L0826c01e;
L0826bffc:
    *(volatile uint32_t *)((_frame + 976)) = (uint32_t)r3;
    r1 = 0x060427B6u;
    r0 = 0x0830F7B1u;
    r3 = r6;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc33c(r0, r1, r2, r3);
L0826c00a:
    r0 = 0x03FFFFF1u;
    goto L0826c098;
L0826c00e:
    { int64_t _d = (int64_t)(r3) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000002u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0826c01a;
L0826c012:
    r2 = 0x0C03u;
    { int64_t _d = (int64_t)(r6) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (r2)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0826bffa;
L0826c01a:
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0826bffc;
L0826c01e:
    r7 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 2));
    r10 = (r6 | 0x0C000000u);
    { int64_t _d = (int64_t)(r8) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (0x00000000u)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0826c0a8;
L0826c02a:
    r0 = r10;
    r0 = ext_08282c98(r0, r1, r2, r3);
    if (r0 == 0) goto L0826c09e;
L0826c032:
    r2 = 0x0832C008u;
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0826c036:
    { int64_t _d = (int64_t)(r3) - (0x00000016u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000016u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0826c00a;
L0826c03a:
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2));
    r2 += 2;
    { int64_t _d = (int64_t)(r6) - (r1);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (r1)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0826c046;
L0826c042:
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    goto L0826c036;
L0826c046:
    r2 = 0x0832BD71u;
    r3 = 0x00000510u;
    r1 = r7 + 0x0000000Fu;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082822e4(r0, r1, r2, r3);
    r5 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0826c234;
L0826c05e:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4));
    r1 = 0x06040E2Eu;
    r0 = 0x0830F7B1u;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    r2 = 0x00000003u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r4;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 4)) = (uint32_t)r9;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 8)) = (uint32_t)r8;
    r0 = r5 + 0x0000000Cu;
    r0 = ext_08283798(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 3));
    r2 = r7;
    r0 = r5 + 0x0000000Fu;
    r0 = ext_08283798(r0, r1, r2, r3);
    r0 = 0x14241401u;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r5;
    r0 = ext_08281ea4(r0, r1, r2, r3);
    r0 = 0x03FFFFF9u;
L0826c098:
    r4 = *(uint32_t *)(_frame + 992);
    r5 = *(uint32_t *)(_frame + 996);
    r6 = *(uint32_t *)(_frame + 1000);
    r7 = *(uint32_t *)(_frame + 1004);
    r8 = *(uint32_t *)(_frame + 1008);
    r9 = *(uint32_t *)(_frame + 1012);
    r10 = *(uint32_t *)(_frame + 1016);
    return r0;
L0826c09e:
    r0 = ext_08282a20(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0826c234;
L0826c0a8:
    { uint64_t _s = (uint64_t)(r7) + (0x00000004u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r7) ^ _res) & ((0x00000004u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08281af0(r0, r1, r2, r3);
    r5 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0826c234;
L0826c0b8:
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0)) = (uint8_t)r3;
    r0 += 1;
    r2 = 0x00000003u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r4;
    r0 = ext_08283798(r0, r1, r2, r3);
    r2 = r7;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 3));
    { uint64_t _s = (uint64_t)(r5) + (0x00000004u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000004u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r0 = ext_08283798(r0, r1, r2, r3);
    r0 = ext_08296644(r0, r1, r2, r3);
    r7 = r5 - 0x00000013u;
    if (r0 == 0) goto L0826c0f4;
L0826c0dc:
    r1 = r5;
    r0 = r6;
    r0 = ext_0826de28(r0, r1, r2, r3);
    if (r0 != 0) goto L0826c0fc;
L0826c0e6:
    r2 = 0x0832BD71u;
    r3 = 0x0534u;
    r1 = r7;
    r0 = ext_082824b0(r0, r1, r2, r3);
    goto L0826c00a;
L0826c0f4:
    r0 = ext_08296634(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0826c0dc;
L0826c0fc:
    { int64_t _d = (int64_t)(r8) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (0x00000000u)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0826c138;
L0826c102:
    r3 = r8;
    r2 = 0x00001F40u;
    r1 = r9;
    r0 = r10;
    r0 = ext_08282cb4(r0, r1, r2, r3);
    r3 = 0x03FFFFF2u;
    { int64_t _d = (int64_t)(r0) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (r3)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0826c126;
L0826c116:
    r2 = 0x060D40ECu;
    r3 = 0x053Cu;
    r1 = r2 + 0x00000046u;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc7fc(r0, r1, r2, r3);
L0826c126:
    r1 = r5;
    r0 = r6;
    r0 = ext_0826de28(r0, r1, r2, r3);
    if (r0 == 0) goto L0826c138;
L0826c130:
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r10;
    r0 = ext_08282d90(r0, r1, r2, r3);
L0826c138:
    r0 = ext_08297288(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0826c1e2;
L0826c140:
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4));
    r3 = 0x0C3Fu;
    { int64_t _d = (int64_t)(r2) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r3)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0826c1c4;
L0826c14a:
    r8 = 0x142413FCu;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r8));
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r3 = r3 & 0xFFFFu;
    { int64_t _d = (int64_t)(r3) - (0x00000064u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000064u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r8)) = (uint16_t)r3;
    if (!fZ) goto L0826c170;
L0826c15e:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 3));
    r1 = r5;
    { uint64_t _s = (uint64_t)(r2) + (0x00000004u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r2) ^ _res) & ((0x00000004u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc368(r0, r1, r2, r3);
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r8)) = (uint16_t)r3;
L0826c170:
    r0 = r6;
    r0 = ext_08281a4c(r0, r1, r2, r3);
    if (r0 == 0) goto L0826c1d2;
L0826c178:
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4));
    r0 = ext_082819e8(r0, r1, r2, r3);
    if (r0 == 0) goto L0826c1d2;
L0826c180:
    r3 = 0x0406u;
    { int64_t _d = (int64_t)(r6) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (r3)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r0 + 0x00000004u;
    if (!fZ) goto L0826c19a;
L0826c18c:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 3));
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 2));
    { int64_t _d = (int64_t)(r2) - (0x000000F4u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x000000F4u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* itt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r2 = 0x00000013u;
    }
    if (fZ) {
        *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 2)) = (uint8_t)r2;
    }
L0826c19a:
    *(volatile uint32_t *)((_frame + 988)) = (uint32_t)r0;
    r0 = ext_0829688c(r0, r1, r2, r3);
    r0 = *(volatile uint32_t *)((_frame + 988));
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r7;
L0826c1a6:
    r0 = ext_08281ea4(r0, r1, r2, r3);
    r0 = ext_082968cc(r0, r1, r2, r3);
L0826c1ae:
    r0 = ext_08297288(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0826c22e;
L0826c1b6:
    r0 = ext_0826bba8(r0, r1, r2, r3);
    if (r0 == 0) goto L0826c222;
L0826c1bc:
    r0 = ext_0826bad0(r0, r1, r2, r3);
L0826c1c0:
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0826c098;
L0826c1c4:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 3));
    r1 = r5;
    { uint64_t _s = (uint64_t)(r2) + (0x00000004u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r2) ^ _res) & ((0x00000004u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc368(r0, r1, r2, r3);
    goto L0826c170;
L0826c1d2:
    r0 = ext_0829688c(r0, r1, r2, r3);
    r3 = 0x14241898u;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r7;
    { uint64_t _s = (uint64_t)(r0) + (0x00000004u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000004u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    goto L0826c1a6;
L0826c1e2:
    r0 = r6;
    r0 = ext_08281a4c(r0, r1, r2, r3);
    if (r0 == 0) goto L0826c216;
L0826c1ea:
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4));
    r0 = ext_082819e8(r0, r1, r2, r3);
    if (r0 == 0) goto L0826c216;
L0826c1f2:
    r3 = 0x0406u;
    { int64_t _d = (int64_t)(r6) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (r3)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r0 + 0x00000004u;
    if (!fZ) goto L0826c20c;
L0826c1fe:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 3));
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 2));
    { int64_t _d = (int64_t)(r2) - (0x000000F4u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x000000F4u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* itt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r2 = 0x00000013u;
    }
    if (fZ) {
        *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 2)) = (uint8_t)r2;
    }
L0826c20c:
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r7;
L0826c210:
    r0 = ext_08281ea4(r0, r1, r2, r3);
    goto L0826c1ae;
L0826c216:
    r3 = 0x14241898u;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r7;
    { uint64_t _s = (uint64_t)(r0) + (0x00000004u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000004u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    goto L0826c210;
L0826c222:
    r3 = 0x14241898u;
    r0 = 0x00000002u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    r0 = ext_08296a50(r0, r1, r2, r3);
    goto L0826c1c0;
L0826c22e:
    r0 = ext_08283370(r0, r1, r2, r3);
    goto L0826c1c0;
L0826c234:
    r0 = 0x0830F7B1u;
    r1 = 0x0604276Eu;
    r3 = r6;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc310(r0, r1, r2, r3);
    r0 = 0x03FFFFF2u;
    goto L0826c098;
    return r0;
}

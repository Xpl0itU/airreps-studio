/*
 * app_fn_082d447c -- S865 stock function at 0x082d447c (ledger extent 1018 bytes).
 *
 * C conversion (Task DR, 2026-12-15) -- promoted to C-semantic under
 * the no-assembly rule. Acceptance is behavioural equivalence on the
 * emulator differential runner, NOT byte identity.
 * Proof (verify_dr.py, 2026-12-15): unit adjudicated whole at span 1018 (unit start 0x082d447c): standard 128-case seeded differential PASS, generic directed corpora 244 compared zero failures, bespoke corpus zero failures (the self-relative message dispatch (byte at a0+hw[a0]+4: <=7 and 0x16..0x3f exit, 8..21 TBH, 0x40/0x41/0x87 deep path) incl. the two blocks behind the persistent-global gate byte at 0x14242dcc+0x81, whose seeded value is 1 for the bespoke case seeds used; 38 bespoke cases); block coverage 44/44.
 * Callees are external symbols (ext_*), resolved by the link map.
 */

#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fd28a(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fd344(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08267dd4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0829b564(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082abc2c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d068c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d06d8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d0ab0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d0d90(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d17e0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d2fdc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309150(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309de0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t app_fn_082d447c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082d447c;
L082d447c:
    *(uint32_t *)(_frame + 988) = r4;
    *(uint32_t *)(_frame + 992) = r5;
    *(uint32_t *)(_frame + 996) = r6;
    *(uint32_t *)(_frame + 1000) = r7;
    *(uint32_t *)(_frame + 1004) = r8;
    *(uint32_t *)(_frame + 1008) = r9;
    *(uint32_t *)(_frame + 1012) = r10;
    *(uint32_t *)(_frame + 1016) = r11;
    *(uint32_t *)(_frame + 1020) = lr_;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0));
    r3 = r3 + r0;
    r5 = r0;
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + -3));
    r0 = ext_082d0ab0(r0, r1, r2, r3);
    r8 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5));
    r8 = r8 + r5;
    r6 = r0;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + 4));
    { int64_t _d = (int64_t)(r3) - (0x00000015u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000015u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L082d44ca;
L082d44a0:
    { int64_t _d = (int64_t)(r3) - (0x00000007u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000007u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L082d44d2;
L082d44a4:
    { int64_t _d = (int64_t)(r3) - (0x00000008u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000008u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    { int64_t _d = (int64_t)(r3) - (0x0000000Du);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x0000000Du)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L082d44d2;
L082d44aa:
    switch (r3) {
    case 0: goto L082d47ba;
    case 1: goto L082d44d2;
    case 2: goto L082d44d2;
    case 3: goto L082d44d2;
    case 4: goto L082d44d2;
    case 5: goto L082d44d2;
    case 6: goto L082d44d2;
    case 7: goto L082d44d2;
    case 8: goto L082d4528;
    case 9: goto L082d475c;
    case 10: goto L082d44d2;
    case 11: goto L082d44d2;
    case 12: goto L082d4678;
    case 13: goto L082d475c;
    default: return r0; }
L082d44ca:
    { int64_t _d = (int64_t)(r3) - (0x00000041u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000041u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L082d44d6;
L082d44ce:
    { int64_t _d = (int64_t)(r3) - (0x0000003Fu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x0000003Fu)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L082d44da;
L082d44d2:
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082d4670;
L082d44d6:
    { int64_t _d = (int64_t)(r3) - (0x00000087u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000087u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082d44d2;
L082d44da:
    r4 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 593));
    { int64_t _d = (int64_t)(r4) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000000u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082d4870;
L082d44e4:
    r1 = 0x060CB717u;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r4;
    r0 = ext_081fd344(r0, r1, r2, r3);
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5));
    r3 = r3 + r5;
    r1 = r6 + 0x000002B0u;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 4));
    { int64_t _d = (int64_t)(r3) - (0x00000040u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000040u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082d4800;
L082d44fe:
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 980)) = (uint32_t)r1;
    r0 = ext_081fd28a(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)((_frame + 980));
    r0 = 0x0000004Au;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082d2fdc(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082d47ee;
L082d4514:
    r2 = r5;
    r1 = 0x0000004Au;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r6;
    r0 = ext_082d0d90(r0, r1, r2, r3);
    r3 = 0x14242DCCu;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 86)) = (uint8_t)r2;
    goto L082d44d2;
L082d4528:
    r9 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 684));
    { int64_t _d = (int64_t)(r9) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r9) ^ (0x00000000u)) & ((r9) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082d453a;
L082d4532:
    r1 = 0x060CB52Bu;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082d4536:
    r0 = r2;
    goto L082d4570;
L082d453a:
    r10 = 0x14242DCCu;
    r4 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r10 + 129));
    { int64_t _d = (int64_t)(r4) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000001u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082d4564;
L082d4546:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r10 + 56));
    r2 = 0x00000013u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 4));
    r1 = r9;
    r0 = ext_0829b564(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082d4670;
L082d455a:
    r1 = 0x060CB586u;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r10 + 129)) = (uint8_t)r9;
    r2 = r9;
    goto L082d4536;
L082d4564:
    r0 = ext_082d068c(r0, r1, r2, r3);
    r7 = r0;
    if (r0 != 0) goto L082d457c;
L082d456c:
    r1 = 0x060CB5E6u;
    r2 = r0;
L082d4570:
    r0 = ext_081fd344(r0, r1, r2, r3);
L082d4574:
    r0 = r5;
    r0 = ext_08309150(r0, r1, r2, r3);
    goto L082d44d2;
L082d457c:
    r11 = 0x14244B64u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 4)) = (uint32_t)r6;
    r4 = 0x00000003u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0)) = (uint8_t)r4;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r11 + 322));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 684)) = (uint32_t)r0;
    *(volatile uint32_t *)((_frame + 968)) = (uint32_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r8 + 25));
    r1 = 0x060CB61Fu;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r9;
    r0 = ext_081fd344(r0, r1, r2, r3);
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r8 + 25));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r11 + 322)) = (uint8_t)r3;
    r1 = r4;
    r0 = r7;
    r0 = ext_082d17e0(r0, r1, r2, r3);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 8)) = (uint32_t)r0;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r10 + 54)) = (uint16_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 8));
    if (r3 != 0) goto L082d45c6;
L082d45ba:
    r1 = 0x08330DC0u;
    r0 = 0x0832E881u;
    r2 = 0x0141u;
    r0 = ext_08267dd4(r0, r1, r2, r3);
L082d45c6:
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 49)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + 20));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 24)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + 12));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 14)) = (uint8_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8 + 8));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 28)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + 21));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 12)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + 13));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 17)) = (uint8_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r8 + 18));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r7 + 22)) = (uint16_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + 17));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 19)) = (uint8_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r8 + 15));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r7 + 20)) = (uint16_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + 14));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 18)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + 22));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 13)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + 23));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 15)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + 24));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 16)) = (uint8_t)r3;
    r8 = r5;
    r3 = 0x000000FFu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 52)) = (uint8_t)r3;
    r3 = 0x0000000Cu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r8)) = (uint16_t)r3;
    r8 += 12;
    r3 = 0x0000002Cu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 12)) = (uint8_t)r3;
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = 0x00000011u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + 1)) = (uint8_t)r3;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + 2)) = (uint8_t)r4;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 8));
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r8 + 3)) = (uint16_t)r3;
    { uint64_t _s = (uint64_t)(r6) + (r2);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r6) ^ _res) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    r0 = r5 + 0x00000011u;
    r0 = ext_08309de0(r0, r1, r2, r3);
    r3 = 0x00000002u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + 11)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 14));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + 12)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 17));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + 13)) = (uint8_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r7 + 22));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r8 + 14)) = (uint16_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r7 + 20));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r8 + 16)) = (uint16_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 24));
L082d4666:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + 18)) = (uint8_t)r3;
    r0 = r5;
    r0 = ext_082abc2c(r0, r1, r2, r3);
L082d4670:
    r0 = r4;
    r4 = *(uint32_t *)(_frame + 988);
    r5 = *(uint32_t *)(_frame + 992);
    r6 = *(uint32_t *)(_frame + 996);
    r7 = *(uint32_t *)(_frame + 1000);
    r8 = *(uint32_t *)(_frame + 1004);
    r9 = *(uint32_t *)(_frame + 1008);
    r10 = *(uint32_t *)(_frame + 1012);
    r11 = *(uint32_t *)(_frame + 1016);
    return r0;
L082d4678:
    r10 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 684));
    { int64_t _d = (int64_t)(r10) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r10) ^ (0x00000000u)) & ((r10) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082d44d2;
L082d4684:
    r0 = ext_082d068c(r0, r1, r2, r3);
    r7 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082d44d2;
L082d4690:
    r4 = 0x00000002u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r9 = 0x14244B64u;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0)) = (uint8_t)r4;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 4)) = (uint32_t)r6;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r9 + 322));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 684)) = (uint32_t)r0;
    *(volatile uint32_t *)((_frame + 968)) = (uint32_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r8 + 18));
    r1 = 0x060CB658u;
    r2 = r4;
    r0 = r10;
    r0 = ext_081fd344(r0, r1, r2, r3);
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r8 + 18));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r9 + 322)) = (uint8_t)r3;
    r1 = r4;
    r0 = r7;
    r0 = ext_082d17e0(r0, r1, r2, r3);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 8)) = (uint32_t)r0;
    if (r0 != 0) goto L082d46d2;
L082d46c6:
    r1 = 0x08330DC0u;
    r0 = 0x0832E881u;
    r2 = 0x017Fu;
    r0 = ext_08267dd4(r0, r1, r2, r3);
L082d46d2:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 8));
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3));
    r3 = 0x14242DCCu;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 54)) = (uint16_t)r2;
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 49)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + 8));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 13)) = (uint8_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8 + 11));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 20)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + 9));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 16)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + 10));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 17)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + 15));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 12)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + 16));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 14)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + 17));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 15)) = (uint8_t)r3;
    r8 = r5;
    r3 = 0x000000FFu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 52)) = (uint8_t)r3;
    r3 = 0x0000000Cu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r8)) = (uint16_t)r3;
    r8 += 12;
    r3 = 0x0000002Cu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 12)) = (uint8_t)r3;
    r3 = 0x00000011u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + 1)) = (uint8_t)r3;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + 2)) = (uint8_t)r4;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 8));
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r8 + 3)) = (uint16_t)r3;
    { uint64_t _s = (uint64_t)(r6) + (r2);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r6) ^ _res) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    r0 = r5 + 0x00000011u;
    r0 = ext_08309de0(r0, r1, r2, r3);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + 11)) = (uint8_t)r4;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + 12)) = (uint8_t)r4;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + 13)) = (uint8_t)r4;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + 14)) = (uint8_t)r4;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + 15)) = (uint8_t)r4;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + 16)) = (uint8_t)r4;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + 17)) = (uint8_t)r4;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 17));
    goto L082d4666;
L082d475c:
    r4 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 684));
    if (r4 == 0) goto L082d47a8;
L082d4762:
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x060CB690u;
    r0 = r2;
    r0 = ext_081fd344(r0, r1, r2, r3);
    r3 = r5;
    r2 = 0x0000000Cu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3)) = (uint16_t)r2;
    r3 += 12;
    r2 = 0x00000005u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 12)) = (uint8_t)r2;
    r7 = 0x00000000u;
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x00000004u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 1)) = (uint8_t)r2;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 2)) = (uint8_t)r7;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 8));
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 3)) = (uint16_t)r2;
    r2 = 0x00000013u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 5)) = (uint8_t)r2;
    r0 = r5;
    r0 = ext_082abc2c(r0, r1, r2, r3);
    r0 = r4;
    r0 = ext_082d06d8(r0, r1, r2, r3);
    r3 = 0x142423F3u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 684)) = (uint32_t)r7;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3)) = (uint8_t)r7;
    r3 = 0x14208ADCu;
    r2 = 0x000000FFu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3)) = (uint8_t)r2;
    goto L082d44d2;
L082d47a8:
    r0 = r5;
    r0 = ext_08309150(r0, r1, r2, r3);
    r1 = 0x08330DD4u;
    r2 = r4;
    r0 = r4;
    r0 = ext_081fd344(r0, r1, r2, r3);
    goto L082d4670;
L082d47ba:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 593));
    r1 = 0x060CB6D7u;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fd344(r0, r1, r2, r3);
    r4 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 593));
    { int64_t _d = (int64_t)(r4) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000000u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082d4574;
L082d47d2:
    r1 = r6 + 0x000002B0u;
    r0 = 0x0000004Au;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082d2fdc(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082d4574;
L082d47e2:
    r2 = r5;
    r1 = r4;
    r0 = r6;
    r0 = ext_082d0d90(r0, r1, r2, r3);
    goto L082d4670;
L082d47ee:
    r0 = r4;
    r1 = 0x060CB758u;
    r2 = r4;
    r0 = ext_081fd344(r0, r1, r2, r3);
    r0 = r5;
    r0 = ext_08309150(r0, r1, r2, r3);
    goto L082d4670;
L082d4800:
    r0 = 0x0000004Au;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082d2fdc(r0, r1, r2, r3);
    r3 = 0x14242DCCu;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 86));
    r0 = (r0 | r3);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    _res = (r0 & 0x000000FFu);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082d4870;
L082d4814:
    if (r3 == 0) goto L082d4820;
L082d4816:
    r1 = 0x060CB7C5u;
    r2 = r4;
    r0 = r4;
    r0 = ext_081fd344(r0, r1, r2, r3);
L082d4820:
    r2 = r5;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r6;
    r0 = ext_082d0d90(r0, r1, r2, r3);
    goto L082d44d2;
L082d4870:
    r1 = 0x0605D86Du;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082d4536;
    return r0;
}

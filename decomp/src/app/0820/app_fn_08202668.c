/*
 * app_fn_08202668 -- S865 stock function at 0x08202668 (ledger extent 578 bytes).
 *
 * C conversion (Task DW, 2026-12-15) -- promoted to C-semantic under
 * the no-assembly rule. Acceptance is behavioural equivalence on the
 * emulator differential runner, NOT byte identity.
 * Proof (verify_dw.py, 2026-12-15): span 578; standard seeded differential PASS (128 seeded cases); generic directed corpora 148/96 compared, zero failures; no bespoke corpus needed: full block coverage from the generic corpora alone; block coverage 30/30.
 * Callees are external symbols (ext_*), resolved by the link map.
 */

#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fe89c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081febf4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fec5c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fed7c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081ff2dc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081ff8f0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820c1e6(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820c1fc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0821e998(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082219dc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08221a10(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08221a30(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08221b50(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08267e20(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082752d4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t app_fn_08202668(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    int _itfN = 0, _itfZ = 0, _itfC = 0, _itfV = 0;
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + sizeof(_frame); _p++) *_p = 0;
    (void)_frame; (void)lr_;
    goto L08202668;
L08202668:
    *(uint32_t *)(_frame + 988) = r4;
    *(uint32_t *)(_frame + 992) = r5;
    *(uint32_t *)(_frame + 996) = r6;
    *(uint32_t *)(_frame + 1000) = r7;
    *(uint32_t *)(_frame + 1004) = r8;
    *(uint32_t *)(_frame + 1008) = r9;
    *(uint32_t *)(_frame + 1012) = r10;
    *(uint32_t *)(_frame + 1016) = r11;
    *(uint32_t *)(_frame + 1020) = lr_;
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = r0;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (uint32_t)(uintptr_t)(_frame + 936) + 0x00000014u;
    r0 = 0x00000100u;
    *(volatile uint32_t *)((_frame + 956)) = (uint32_t)r3;
    *(volatile uint16_t *)((_frame + 960)) = (uint16_t)r3;
    r0 = ext_081ff2dc(r0, r1, r2, r3);
    if (r0 != 0) goto L08202692;
L08202686:
    r1 = 0x06061D8Cu;
    r2 = 0x0000007Bu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r1 + 0x0000005Bu;
    r0 = ext_08267e20(r0, r1, r2, r3);
L08202692:
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 964)) = (uint32_t)r3;
    *(volatile uint16_t *)((_frame + 968)) = (uint16_t)r3;
    r0 = ext_08221a30(r0, r1, r2, r3);
    r1 = (uint32_t)(uintptr_t)(_frame + 936) + 0x00000014u;
    r8 = r0;
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fed7c(r0, r1, r2, r3);
    r5 = r0;
    r0 = ext_0821e998(r0, r1, r2, r3);
    r1 = r0;
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fed7c(r0, r1, r2, r3);
    r7 = r0;
    if (r4 == 0) goto L082026c4;
L082026ba:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    { int64_t _d = (int64_t)(r3) - (0x00000040u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000040u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082026d0;
L082026c0:
    { int64_t _d = (int64_t)(r3) - (0x00000020u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000020u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082026d0;
L082026c4:
    r1 = 0x06061E17u;
    r2 = 0x00000081u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r1 + 0x0000005Bu;
    r0 = ext_08267e20(r0, r1, r2, r3);
L082026d0:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 17));
    *(volatile uint32_t *)((_frame + 944)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 16));
    *(volatile uint32_t *)((_frame + 940)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4));
    r1 = 0x06061ED1u;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    *(volatile uint32_t *)((_frame + 936)) = (uint32_t)r3;
    r0 = 0x08338C50u;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    r2 = 0x00000004u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    if (r5 == 0) goto L082026ee;
L082026ec:
    if (r7 != 0) goto L082026fa;
L082026ee:
    r1 = 0x06061F34u;
    r2 = 0x00000084u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r1 + 0x0000005Bu;
    r0 = ext_08267e20(r0, r1, r2, r3);
L082026fa:
    r0 = ext_0821e998(r0, r1, r2, r3);
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r0;
    r0 = (uint32_t)(uintptr_t)(_frame + 936) + 0x0000001Cu;
    r0 = ext_0820c1e6(r0, r1, r2, r3);
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 19)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    { int64_t _d = (int64_t)(r3) - (0x00000040u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000040u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082027b8;
L08202712:
    r6 = 0x00000000u;
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (uint32_t)(uintptr_t)(_frame + 936) + 0x0000001Cu;
    r0 = r5 + 0x0000000Cu;
    r0 = ext_0820c1e6(r0, r1, r2, r3);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 44)) = r6;
    *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r5 + 44)) + 4) = r6;
    r3 = 0x00000100u;
    r11 = 0x14231F4Cu;
    r10 = 0x14231F50u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 32)) = (uint32_t)r3;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 19)) = (uint8_t)r6;
    r3 = 0x00000034u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L08202736:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r11));
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2));
    { int64_t _d = (int64_t)(r2) - (r6);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r6)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L0820277c;
L08202740:
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r8;
    r0 = r7 + 0x0000000Cu;
    r0 = ext_0820c1e6(r0, r1, r2, r3);
    r0 = r8;
    r0 = ext_082219dc(r0, r1, r2, r3);
    r0 = (uint32_t)(uintptr_t)(_frame + 936) + 0x0000001Cu;
    r0 = ext_08221a10(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    { int64_t _d = (int64_t)(r3) - (0x00000040u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000040u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    _itfN = fN; _itfZ = fZ; _itfC = fC; _itfV = fV;
    if (_itfZ) {
        r0 = 0x00000020u;
    }
    if (!_itfZ) {
        r0 = 0x00000040u;
    }
    r0 = ext_08221b50(r0, r1, r2, r3);
    r9 = 0x00000001u;
L0820276a:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4));
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 17));
    r2 = r9;
    r0 = ext_081fe89c(r0, r1, r2, r3);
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
L0820277c:
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r10));
    r9 = r3 * r6;
    r9 = r9 + 0x000000ACu;
    r1 = r1 + r9;
    { int64_t _d = (int64_t)(r1) - (r7);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (r7)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082027b4;
L0820278e:
    { int64_t _d = (int64_t)(r1) - (r5);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (r5)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082027b4;
L08202792:
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fec5c(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r10));
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r1 + r9;
    r0 = ext_081fec5c(r0, r1, r2, r3);
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r10));
    r2 = 0x00000034u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r0 + r9;
    r0 = ext_0820c1fc(r0, r1, r2, r3);
    r3 = 0x00000034u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082027b4:
    { uint64_t _s = (uint64_t)(r6) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r6) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
    goto L08202736;
L082027b8:
    r6 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 12));
    if (r6 != 0) goto L082027c8;
L082027bc:
    r1 = 0x06061FE5u;
    r2 = 0x0000009Fu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r1 + 0x0000005Bu;
    r0 = ext_08267e20(r0, r1, r2, r3);
L082027c8:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 17));
    r9 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 4));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08202862;
L082027d2:
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4));
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r5 + 0x0000000Cu;
    r0 = ext_0820c1e6(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 32)) = (uint32_t)r3;
    r3 = 0x0105u;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 18)) = (uint16_t)r3;
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r8;
    r0 = r7 + 0x0000000Cu;
    r0 = ext_0820c1e6(r0, r1, r2, r3);
    r0 = r8;
    r0 = ext_082219dc(r0, r1, r2, r3);
    r0 = (uint32_t)(uintptr_t)(_frame + 936) + 0x0000001Cu;
    r0 = ext_08221a10(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    { int64_t _d = (int64_t)(r3) - (0x00000040u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000040u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    _itfN = fN; _itfZ = fZ; _itfC = fC; _itfV = fV;
    if (_itfZ) {
        r0 = 0x00000020u;
    }
    if (!_itfZ) {
        r0 = 0x00000040u;
    }
    r0 = ext_08221b50(r0, r1, r2, r3);
L0820280e:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 16));
    if (r3 == 0) goto L08202832;
L08202812:
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r6 + 0x00000008u;
    r0 = (uint32_t)(uintptr_t)(_frame + 936) + 0x00000024u;
    r0 = ext_0820c1e6(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 16));
    r0 = 0x08338C50u;
    r1 = 0x0606207Au;
    *(volatile uint32_t *)((_frame + 980)) = (uint32_t)r3;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = (uint32_t)(uintptr_t)(_frame + 936) + 0x00000024u;
    r0 = ext_081ff8f0(r0, r1, r2, r3);
L08202832:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 28));
    if (r3 == 0) goto L08202856;
L08202836:
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r6 + 0x00000014u;
    r0 = (uint32_t)(uintptr_t)(_frame + 936) + 0x00000024u;
    r0 = ext_0820c1e6(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 28));
    r0 = 0x08338C50u;
    r1 = 0x0606207Au;
    *(volatile uint32_t *)((_frame + 980)) = (uint32_t)r3;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = (uint32_t)(uintptr_t)(_frame + 936) + 0x00000024u;
    r0 = ext_081ff8f0(r0, r1, r2, r3);
L08202856:
    r2 = 0x00000020u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x14232004u;
    r0 = ext_0820c1fc(r0, r1, r2, r3);
    goto L0820276a;
L08202862:
    r1 = (uint32_t)(uintptr_t)(_frame + 936) + 0x00000024u;
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 972)) = (uint32_t)r3;
    *(volatile uint16_t *)((_frame + 976)) = (uint16_t)r3;
    r0 = ext_081fed7c(r0, r1, r2, r3);
    r5 = r0;
    if (r0 != 0) goto L08202880;
L08202874:
    r1 = 0x060620E3u;
    r2 = 0x000000AFu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r1 + 0x0000005Bu;
    r0 = ext_08267e20(r0, r1, r2, r3);
L08202880:
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4));
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r5 + 0x0000000Cu;
    r0 = ext_0820c1e6(r0, r1, r2, r3);
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4));
    r0 = ext_082752d4(r0, r1, r2, r3);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 8)) = (uint32_t)r0;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 32)) = (uint32_t)r3;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = 0x0105u;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 18)) = (uint16_t)r3;
    r1 = r5;
    r0 = r2;
    r0 = ext_081febf4(r0, r1, r2, r3);
    goto L0820280e;
    return r0;
}

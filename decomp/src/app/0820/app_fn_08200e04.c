/*
 * app_fn_08200e04 -- S865 stock function at 0x08200e04 (ledger extent 576 bytes).
 *
 * C conversion (Task DY, 2026-12-15) -- promoted to C-semantic under
 * the no-assembly rule. Acceptance is behavioural equivalence on the
 * emulator differential runner, NOT byte identity.
 * Proof (verify_dy.py, 2026-12-15): span 576; standard seeded differential PASS (109 cases, 19 skipped where the original does not complete at the standard cap; the generic corpora are reduced for the same reason: 129+83 compared, zero failures); bespoke corpus 3 hand-steered cases zero failures (the r7 == 0 path through 0x08200eca into the counted loop at 0x08200f32, gated on the ext_0822002c result being exactly 2 so block 0x08200e4c does not clobber the compared byte, and the byte[P2] < r4 path to 0x0820103c; P1/P2 are the globals at 0x14231f4c/0x14231f50, poked to scratch); block coverage 36/36.
 * Callees are external symbols (ext_*), resolved by the link map.
 */

#include <stdint.h>
#include <stddef.h>

uint32_t ext_081ff2dc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081ff3cc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081ff6d4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081ff740(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081ff830(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081ff8f0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820c1e6(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820c214(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0821e998(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0821f59c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0822002c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08221b84(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t app_fn_08200e04(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    uint32_t s16 = 0;
    uint32_t s17 = 0;
    uint32_t lr_ = 0, _res = 0;
    uintptr_t _ea = 0; (void)_ea;
    int fN = 0, fZ = 0, fC = 0, fV = 0;
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + sizeof(_frame); _p++) *_p = 0;
    (void)_frame; (void)lr_;
    goto L08200e04;
L08200e04:
    *(uint32_t *)(_frame + 988) = r4;
    *(uint32_t *)(_frame + 992) = r5;
    *(uint32_t *)(_frame + 996) = r6;
    *(uint32_t *)(_frame + 1000) = r7;
    *(uint32_t *)(_frame + 1004) = r8;
    *(uint32_t *)(_frame + 1008) = r9;
    *(uint32_t *)(_frame + 1012) = r10;
    *(uint32_t *)(_frame + 1016) = r11;
    *(uint32_t *)(_frame + 1020) = lr_;
    *(uint32_t *)(_frame + 980) = s16;
    *(uint32_t *)(_frame + 984) = s17;
    r10 = r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1));
    r5 = 0x14231F4Cu;
    *(volatile uint32_t *)((_frame + 924)) = r2;
    *(volatile uint32_t *)((uint8_t *)((_frame + 924)) + 4) = r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3));
    *(volatile uint32_t *)((_frame + 920)) = (uint32_t)r3;
    r4 = r0;
    r3 = r0;
    r8 = r1;
    r0 = 0x08338C50u;
    r1 = 0x06060FA8u;
    r7 = r2;
    r2 = 0x00000004u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3));
    { int64_t _d = (int64_t)(r3) - (r4);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r4)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fC) goto L08201040;
L08200e3a:
    r0 = 0x00000002u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0822002c(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000002u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = 0x14231F50u;
    *(volatile uint32_t *)((_frame + 940)) = (uint32_t)r0;
    r9 = 0x00000000u;
    if (fZ) goto L08200e52;
L08200e4c:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3)) = (uint8_t)r4;
    goto L08200ebe;
L08200e52:
    r0 = ext_0821e998(r0, r1, r2, r3);
    *(volatile uint32_t *)((_frame + 964)) = r9;
    *(volatile uint32_t *)((uint8_t *)((_frame + 964)) + 4) = r9;
    s16 = r0;
    *(volatile uint32_t *)((_frame + 972)) = (uint32_t)r9;
    *(volatile uint32_t *)((_frame + 948)) = (uint32_t)r9;
    *(volatile uint16_t *)((_frame + 952)) = (uint16_t)r9;
    r0 = ext_08221b84(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000020u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000020u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r11 = r0;
    if (fZ) goto L08200e4c;
L08200e74:
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1));
    { int64_t _d = (int64_t)(r0) - (r4);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (r4)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L08200fc4;
L08200e7e:
    r2 = r9;
    r1 = r9;
    r0 = 0xFFFFFFFFu;
    r0 = ext_081ff740(r0, r1, r2, r3);
    r2 = r9;
    r10 = r0;
    r1 = r9;
    r0 = ~0x00000100u;
    r0 = ext_081ff2dc(r0, r1, r2, r3);
    r3 = r11 - 0x00000040u;
    { int64_t _d = (int64_t)(0x00000000u) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((0x00000000u) ^ (r3)) & ((0x00000000u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r11 = _res;
    { uint64_t _s = (uint64_t)(r11) + (r3) + fC;
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r11) ^ _res) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r11 = _res;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 1));
    r3 = r3 + r11;
    r10 = r10 + r3;
    r0 = r0 + r10;
    { int64_t _d = (int64_t)(r0) - (r4);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (r4)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L08200eca;
L08200eb2:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3)) = (uint8_t)r4;
    r0 = 0x000000FFu;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081ff830(r0, r1, r2, r3);
L08200ebe:
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L08200ec0:
    s16 = *(uint32_t *)(_frame + 980);
    s17 = *(uint32_t *)(_frame + 984);
    r4 = *(uint32_t *)(_frame + 988);
    r5 = *(uint32_t *)(_frame + 992);
    r6 = *(uint32_t *)(_frame + 996);
    r7 = *(uint32_t *)(_frame + 1000);
    r8 = *(uint32_t *)(_frame + 1004);
    r9 = *(uint32_t *)(_frame + 1008);
    r10 = *(uint32_t *)(_frame + 1012);
    r11 = *(uint32_t *)(_frame + 1016);
    return r0;
L08200eca:
    r2 = r9;
    r1 = r9;
    r0 = 0xFFFFFFFFu;
    r0 = ext_081ff740(r0, r1, r2, r3);
    r2 = r9;
    r10 = r0;
    r1 = r9;
    r0 = ~0x00000100u;
    r0 = ext_081ff2dc(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 1));
    { int64_t _d = (int64_t)(r3) - (r4);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r4)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r3 = r3 + r11;
    r10 = r10 + r3;
    r3 = r10 + r0;
    *(volatile uint32_t *)((_frame + 936)) = (uint32_t)r3;
    { int64_t _d = (int64_t)(r7) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000000u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08200fbc;
L08200ef8:
    r2 = r7;
    r1 = (uint32_t)(uintptr_t)(_frame + 920) + 0x0000001Cu;
    r0 = ~0x00000100u;
    r0 = ext_081ff740(r0, r1, r2, r3);
    if (r0 == 0) goto L08200f3a;
L08200f06:
    r0 = (uint32_t)(uintptr_t)(_frame + 920) + 0x0000001Cu;
    r0 = ext_081ff6d4(r0, r1, r2, r3);
    r9 = *(volatile uint32_t *)((_frame + 940));
L08200f10:
    r7 = 0xFFFFFFFFu;
    goto L08200f32;
L08200f16:
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0821f59c(r0, r1, r2, r3);
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r0;
    r0 = (uint32_t)(uintptr_t)(_frame + 920) + 0x0000002Cu;
    r0 = ext_0820c1e6(r0, r1, r2, r3);
    r0 = (uint32_t)(uintptr_t)(_frame + 920) + 0x0000002Cu;
    *(volatile uint32_t *)((_frame + 972)) = (uint32_t)r7;
    r0 = ext_081ff3cc(r0, r1, r2, r3);
    r9 = r9 + 0x00000001u;
L08200f32:
    r3 = *(volatile uint32_t *)((_frame + 936));
    { int64_t _d = (int64_t)(r9) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r9) ^ (r3)) & ((r9) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L08200f16;
L08200f38:
    goto L08200eb2;
L08200f3a:
    r9 = 0x00000001u;
    goto L08200f10;
L08200f40:
    r3 = 0x00000034u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r3 * r10;
    { uint64_t _s = (uint64_t)(r1) + (r3);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r1) ^ _res) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 190));
    { int64_t _d = (int64_t)(r2) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000002u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L08200f9c;
L08200f50:
    r5 = r3 + 0x000000B8u;
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r1 + r5;
    r0 = r8;
    r0 = ext_0820c214(r0, r1, r2, r3);
    if (r0 == 0) goto L08200f9c;
L08200f60:
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    r0 = s16;
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r1 + r5;
    r0 = ext_0820c214(r0, r1, r2, r3);
    if (r0 == 0) goto L08200f9c;
L08200f70:
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    r2 = 0xFFFFFFFFu;
    *(volatile uint32_t *)((_frame + 972)) = (uint32_t)r2;
    r1 = r1 + r5;
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 920) + 0x0000002Cu;
    r0 = ext_0820c1e6(r0, r1, r2, r3);
    r1 = 0x06061023u;
    r0 = 0x08338C50u;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = (uint32_t)(uintptr_t)(_frame + 920) + 0x0000002Cu;
    r0 = ext_081ff3cc(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)((_frame + 936));
    r11 = r11 + 0x00000001u;
    { int64_t _d = (int64_t)(r3) - (r11);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r11)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08200fa8;
L08200f9c:
    r10 = r10 + 0x00000001u;
L08200fa0:
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1));
    { int64_t _d = (int64_t)(r3) - (r10);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r10)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L08200f40;
L08200fa8:
    r9 = r9 + 0x00000001u;
    r8 = r8 + 0x00000006u;
L08200fb0:
    { int64_t _d = (int64_t)(r9) - (r7);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r9) ^ (r7)) & ((r9) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L08200eb2;
L08200fb6:
    r10 = 0x00000000u;
    goto L08200fa0;
L08200fbc:
    r9 = 0x00000001u;
    r11 = r9;
    goto L08200fb0;
L08200fc4:
    if (fC) goto L08200ebe;
L08200fc8:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1)) = (uint8_t)r4;
    r0 = 0x000000FFu;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081ff830(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r10) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r10) ^ (0x00000000u)) & ((r10) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08200ebe;
L08200fda:
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (uint32_t)(uintptr_t)(_frame + 920) + 0x00000024u;
    r0 = ~0x00000100u;
    r0 = ext_081ff2dc(r0, r1, r2, r3);
    r4 = 0x00000001u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L08200fe8:
    { int64_t _d = (int64_t)(r4) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000003u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08200ebe;
L08200fee:
    r0 = r4;
    r0 = ext_0821f59c(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08200ebe;
L08200ffa:
    r0 = r4;
    r0 = ext_0821f59c(r0, r1, r2, r3);
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r0;
    r0 = (uint32_t)(uintptr_t)(_frame + 920) + 0x00000024u;
    r0 = ext_0820c214(r0, r1, r2, r3);
    if (r0 == 0) goto L0820103c;
L0820100c:
    r0 = r4;
    r0 = ext_0821f59c(r0, r1, r2, r3);
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r0;
    r0 = (uint32_t)(uintptr_t)(_frame + 920) + 0x0000002Cu;
    r0 = ext_0820c1e6(r0, r1, r2, r3);
    r3 = 0x14231F4Cu;
    r1 = 0x0606107Bu;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    r0 = 0x08338C50u;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 8));
    r3 = (r3 & ~0x00000100u);
    *(volatile uint32_t *)((_frame + 972)) = (uint32_t)r3;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = *(volatile uint32_t *)((_frame + 956));
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = (uint32_t)(uintptr_t)(_frame + 920) + 0x0000002Cu;
    r0 = ext_081ff8f0(r0, r1, r2, r3);
    goto L08200ebe;
L0820103c:
    { uint64_t _s = (uint64_t)(r4) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    goto L08200fe8;
L08201040:
    r0 = 0x03FFFFF1u;
    goto L08200ec0;
    return r0;
}

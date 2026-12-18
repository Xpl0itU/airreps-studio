/*
 * app_fn_081ce0e0 -- S865 stock function at 0x081ce0e0 (ledger extent 574 bytes).
 *
 * C conversion (Task DW, 2026-12-15) -- promoted to C-semantic under
 * the no-assembly rule. Acceptance is behavioural equivalence on the
 * emulator differential runner, NOT byte identity.
 * Proof (verify_dw.py, 2026-12-15): span 574; standard seeded differential PASS (82 seeded cases, 46 skipped where the original itself does not complete at the standard cap); generic directed corpora 97/41 compared, zero failures; bespoke corpus 26 cases zero failures (24 seed-mined cases carried from Task DR plus 2 Task DW poke cases steering the last two blocks: 0x081ce140 (byte at 0xa2040000 equal to the ubfx of the word at 0xa2040200) and 0x081ce282 (counter byte at 0x14209490 == 0x13 with the loop counter zero at 0x081ce264)); block coverage 27/27.
 * Callees are external symbols (ext_*), resolved by the link map.
 */

#include <stdint.h>
#include <stddef.h>

uint32_t ext_081cd214(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081cd780(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081cd7f0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08267e20(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08308fc0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309e10(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0830a320(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t app_fn_081ce0e0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L081ce0e0;
L081ce0e0:
    *(uint32_t *)(_frame + 996) = r4;
    *(uint32_t *)(_frame + 1000) = r5;
    *(uint32_t *)(_frame + 1004) = r6;
    *(uint32_t *)(_frame + 1008) = r7;
    *(uint32_t *)(_frame + 1012) = r8;
    *(uint32_t *)(_frame + 1016) = r9;
    *(uint32_t *)(_frame + 1020) = lr_;
    r3 = 0x142094AAu;
    r5 = 0x1420947Eu;
    r6 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3));
    r4 = 0x14209488u;
    r8 = r3;
    { int64_t _d = (int64_t)(r6) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000000u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081ce2c0;
L081ce0f6:
    r3 = 0x1420947Du;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3));
    if (r2 != 0) goto L081ce12e;
L081ce0fc:
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3)) = (uint8_t)r1;
    r3 = 0x14209484u;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    *(volatile uint32_t *)((_frame + 980)) = (uint32_t)r3;
    r3 = 0x14209494u;
    r1 = 0x06002452u;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    *(volatile uint32_t *)((_frame + 976)) = (uint32_t)r3;
    r3 = 0x14209480u;
    r0 = 0x08339318u;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    *(volatile uint32_t *)((_frame + 972)) = (uint32_t)r3;
    r3 = 0x14209478u;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    *(volatile uint32_t *)((_frame + 968)) = (uint32_t)r3;
    r3 = 0x14209498u;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    *(volatile uint32_t *)((_frame + 960)) = r2;
    *(volatile uint32_t *)((uint8_t *)((_frame + 960)) + 4) = r3;
    r2 = 0x00000007u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5));
    r0 = ext_08309260(r0, r1, r2, r3);
L081ce12e:
    r2 = 0xA2040000u;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5));
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 512));
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4));
    r1 = (r1 >> 24) & 0x0000003Fu;
    { int64_t _d = (int64_t)(r1) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (r3)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081ce14c;
L081ce140:
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 512));
    r1 = (r1 >> 16) & 0x0000001Fu;
    { int64_t _d = (int64_t)(r1) - (r0);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (r0)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081ce16c;
L081ce14c:
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 512));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 512));
    r1 = (r1 >> 24) & 0x0000003Fu;
    r2 = (r2 >> 16) & 0x0000001Fu;
    *(volatile uint32_t *)((_frame + 964)) = r0;
    *(volatile uint32_t *)((uint8_t *)((_frame + 964)) + 4) = r2;
    *(volatile uint32_t *)((_frame + 960)) = (uint32_t)r1;
    r0 = 0x08339318u;
    r1 = 0x060024CFu;
    r2 = 0x00000004u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309e10(r0, r1, r2, r3);
L081ce16c:
    r7 = 0x0600251Cu;
    r6 = 0x08339318u;
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r8 = r7 + 0x00000048u;
L081ce176:
    { int64_t _d = (int64_t)(r4) - (0x0000000Au);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x0000000Au)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L081ce192;
L081ce17a:
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r7;
    r0 = r6;
    r3 = r4;
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = 0x06002596u;
    r2 = 0x0ACCu;
    r1 = r8;
    r0 = ext_08267e20(r0, r1, r2, r3);
L081ce192:
    r5 = 0xA2040000u;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 512));
    r2 = (r2 & 0x00000001u);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081ce1f4;
L081ce19e:
    r3 = 0x14209498u;
    r9 = 0x14209480u;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    r1 = 0x0000000Fu;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0830a320(r0, r1, r2, r3);
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r9));
    { int64_t _d = (int64_t)(r2) - (r0);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r0)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r0;
    if ((!fC || fZ)) goto L081ce224;
L081ce1b8:
    *(volatile uint32_t *)((_frame + 988)) = (uint32_t)r0;
    r0 = ext_081cd7f0(r0, r1, r2, r3);
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081cd780(r0, r1, r2, r3);
    r0 = 0x00000014u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08308fc0(r0, r1, r2, r3);
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 512));
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 512));
    r3 = *(volatile uint32_t *)((_frame + 988));
    r2 = (r2 >> 24) & 0x0000003Fu;
    r1 = (r1 >> 16) & 0x0000001Fu;
    *(volatile uint32_t *)((_frame + 964)) = r2;
    *(volatile uint32_t *)((uint8_t *)((_frame + 964)) + 4) = r1;
    r1 = 0x060025DCu;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r9));
    *(volatile uint32_t *)((_frame + 960)) = (uint32_t)r2;
    r2 = 0x00000004u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L081ce1ea:
    r0 = r6;
    r0 = ext_08309260(r0, r1, r2, r3);
    { uint64_t _s = (uint64_t)(r4) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    goto L081ce176;
L081ce1f4:
    r1 = 0x06002598u;
    r0 = 0x08339318u;
    r0 = ext_08309e10(r0, r1, r2, r3);
L081ce1fc:
    { int64_t _d = (int64_t)(r4) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000000u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081ce2a6;
L081ce200:
    r2 = 0xA2040000u;
    r1 = 0x06002730u;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 512));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 512));
    r0 = 0x08339318u;
    r3 = (r3 >> 24) & 0x0000003Fu;
    r2 = (r2 >> 16) & 0x0000001Fu;
    *(volatile uint32_t *)((_frame + 960)) = r3;
    *(volatile uint32_t *)((uint8_t *)((_frame + 960)) + 4) = r2;
    r3 = r4;
    r2 = 0x00000003u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    goto L081ce2a6;
L081ce224:
    r9 = 0x14209484u;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r9));
    { int64_t _d = (int64_t)(r0) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (r2)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L081ce264;
L081ce230:
    *(volatile uint32_t *)((_frame + 988)) = (uint32_t)r0;
    r0 = ext_081cd7f0(r0, r1, r2, r3);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081cd780(r0, r1, r2, r3);
    r0 = 0x00000014u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08308fc0(r0, r1, r2, r3);
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 512));
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 512));
    r3 = *(volatile uint32_t *)((_frame + 988));
    r2 = (r2 >> 24) & 0x0000003Fu;
    r1 = (r1 >> 16) & 0x0000001Fu;
    *(volatile uint32_t *)((_frame + 964)) = r2;
    *(volatile uint32_t *)((uint8_t *)((_frame + 964)) + 4) = r1;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r9));
    *(volatile uint32_t *)((_frame + 960)) = (uint32_t)r2;
    r1 = 0x0600263Bu;
    r2 = 0x00000004u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L081ce1ea;
L081ce264:
    r1 = 0x14209490u;
    if (r4 == 0) goto L081ce278;
L081ce268:
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1)) = (uint8_t)r2;
    r0 = 0x08339318u;
    r1 = 0x0600269Au;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    goto L081ce1fc;
L081ce278:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1));
    { uint64_t _s = (uint64_t)(r2) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r2) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    r2 = r2 & 0xFFu;
    { int64_t _d = (int64_t)(r2) - (0x00000014u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000014u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081ce2bc;
L081ce282:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1)) = (uint8_t)r4;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 512));
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 512));
    r0 = 0x08339318u;
    r2 = (r2 >> 24) & 0x0000003Fu;
    r1 = (r1 >> 16) & 0x0000001Fu;
    *(volatile uint32_t *)((_frame + 960)) = r2;
    *(volatile uint32_t *)((uint8_t *)((_frame + 960)) + 4) = r1;
    r1 = 0x060026D9u;
    r2 = 0x00000003u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = ext_081cd7f0(r0, r1, r2, r3);
L081ce2a6:
    r0 = 0x1420948Cu;
    r2 = 0x081CD7EDu;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0));
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x0BB8u;
    r4 = *(uint32_t *)(_frame + 996);
    r5 = *(uint32_t *)(_frame + 1000);
    r6 = *(uint32_t *)(_frame + 1004);
    r7 = *(uint32_t *)(_frame + 1008);
    r8 = *(uint32_t *)(_frame + 1012);
    r9 = *(uint32_t *)(_frame + 1016);
    lr_ = *(uint32_t *)(_frame + 1020);
    return r0;
L081ce2bc:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1)) = (uint8_t)r2;
    goto L081ce2a6;
L081ce2c0:
    r7 = 0x14209498u;
    r0 = 0x1420948Cu;
    r3 = 0x00000186u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7)) = (uint32_t)r3;
    r3 = 0x14209494u;
    r2 = 0x1770u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3)) = (uint32_t)r2;
    r3 = 0x14209484u;
    r2 = 0x1781u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3)) = (uint32_t)r2;
    r3 = 0x14209480u;
    r2 = 0x175Fu;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3)) = (uint32_t)r2;
    r0 = ext_081cd214(r0, r1, r2, r3);
    if (r0 == 0) goto L081ce2f2;
L081ce2e8:
    r1 = 0x0600277Eu;
    r0 = 0x08339318u;
    r2 = r6;
    r0 = ext_08309260(r0, r1, r2, r3);
L081ce2f2:
    r2 = 0xA2040000u;
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8)) = (uint8_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 512));
    r3 = (r3 >> 24) & 0x0000003Fu;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5)) = (uint8_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 512));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7));
    r3 = (r3 >> 16) & 0x0000001Fu;
    r1 = 0x0000000Fu;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4)) = (uint8_t)r3;
    r0 = ext_0830a320(r0, r1, r2, r3);
    r3 = 0x14209478u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3)) = (uint32_t)r0;
    goto L081ce2a6;
    return r0;
}

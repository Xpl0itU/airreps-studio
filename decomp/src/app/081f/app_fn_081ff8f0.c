/*
 * app_fn_081ff8f0 -- S865 stock function at 0x081ff8f0 (ledger extent 378 bytes).
 *
 * C conversion (Task DQ, 2026-12-15) -- promoted to C-semantic under
 * the no-assembly rule. Acceptance is behavioural equivalence on the
 * emulator differential runner, NOT byte identity.
 * Proof (verify_dq.py, 2026-12-15): standard 128-case seeded differential PASS (earlier tranches) at span 378; generic directed corpora 244 compared, zero failures; bespoke corpus (3 cases: ext_0822002c returning 1 (the <= 1 exit) and 2 with ext_08221b84 returning a value with no 0x30 bits, the two ext_081fed7c calls steered (0,0) and (0, object) with the object's +0x18/+0x20 fields all-ones so the final mask expression yields 0) zero failures; block coverage 26/26.
 * Callees are external symbols (ext_*), resolved by the link map.
 */

#include <stdint.h>
#include <stddef.h>

uint32_t ext_081febb0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081febf4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fed7c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081ff7fc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082011d4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820c1e6(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820c1fc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820c214(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820c25e(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820c262(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0821e998(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0822002c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08221b84(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);

static int _shc;
static inline uint32_t sh_lsl(uint32_t v, uint32_t n)
{   n &= 0xFFu;
    if (n == 0) { _shc = -1; return v; }
    if (n < 32) { _shc = (int)((v >> (32 - n)) & 1u); return v << n; }
    if (n == 32) { _shc = (int)(v & 1u); return 0; }
    _shc = 0; return 0; }
static inline uint32_t sh_lsr(uint32_t v, uint32_t n)
{   n &= 0xFFu;
    if (n == 0) { _shc = -1; return v; }
    if (n < 32) { _shc = (int)((v >> (n - 1)) & 1u); return v >> n; }
    if (n == 32) { _shc = (int)((v >> 31) & 1u); return 0; }
    _shc = 0; return 0; }
static inline uint32_t sh_asr(uint32_t v, uint32_t n)
{   n &= 0xFFu;
    if (n == 0) { _shc = -1; return (uint32_t)(int32_t)v; }
    if (n < 32) { _shc = (int)(((int32_t)v >> (n - 1)) & 1); return (uint32_t)((int32_t)v >> n); }
    _shc = (int)((v >> 31) & 1u); return (uint32_t)((int32_t)v >> 31); }
static inline uint32_t sh_ror(uint32_t v, uint32_t n)
{   uint32_t m;
    n &= 0xFFu;
    if (n == 0) { _shc = -1; return v; }
    m = n & 31u;
    if (m == 0) { _shc = (int)((v >> 31) & 1u); return v; }
    v = (v >> m) | (v << (32 - m)); _shc = (int)((v >> 31) & 1u); return v; }
uint32_t app_fn_081ff8f0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L081ff8f0;
L081ff8f0:
    *(uint32_t *)(_frame + 1000) = r4;
    *(uint32_t *)(_frame + 1004) = r5;
    *(uint32_t *)(_frame + 1008) = r6;
    *(uint32_t *)(_frame + 1012) = r7;
    *(uint32_t *)(_frame + 1016) = r8;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 984)) = (uint32_t)r4;
    *(volatile uint16_t *)((_frame + 988)) = (uint16_t)r4;
    r6 = r0;
    if (r0 != 0) goto L081ff914;
L081ff902:
    r1 = 0x060600C2u;
    r2 = r0;
L081ff906:
    r0 = 0x08338C50u;
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = 0xF8200002u;
L081ff90e:
    r4 = *(uint32_t *)(_frame + 1000);
    r5 = *(uint32_t *)(_frame + 1004);
    r6 = *(uint32_t *)(_frame + 1008);
    r7 = *(uint32_t *)(_frame + 1012);
    r8 = *(uint32_t *)(_frame + 1016);
    return r0;
L081ff914:
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r0;
    r0 = (uint32_t)(uintptr_t)(_frame + 960) + 0x00000018u;
    r0 = ext_0820c214(r0, r1, r2, r3);
    r2 = r0;
    if (r0 != 0) goto L081ff926;
L081ff922:
    r1 = 0x060600FCu;
    goto L081ff906;
L081ff926:
    r0 = 0x00000002u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0822002c(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000001u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L081ff93e;
L081ff930:
    r0 = 0x08338C50u;
    r1 = 0x06060139u;
    r2 = r4;
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = 0xF8200000u;
    goto L081ff90e;
L081ff93e:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 8));
    if (r2 != 0) goto L081ff946;
L081ff942:
    r1 = 0x0606017Bu;
    goto L081ff906;
L081ff946:
    *(volatile uint32_t *)((_frame + 980)) = (uint32_t)r2;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6));
    *(volatile uint32_t *)((_frame + 976)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 1));
    *(volatile uint32_t *)((_frame + 972)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 2));
    *(volatile uint32_t *)((_frame + 968)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 3));
    *(volatile uint32_t *)((_frame + 964)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 4));
    *(volatile uint32_t *)((_frame + 960)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 5));
    r1 = 0x060601B7u;
    r0 = 0x08338C50u;
    r2 = 0x00000007u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = ext_0820c25e(r0, r1, r2, r3);
    r0 = ext_08221b84(r0, r1, r2, r3);
    _res = (r0 & 0x00000030u);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081ff990;
L081ff976:
    r0 = ext_0821e998(r0, r1, r2, r3);
    r1 = r0;
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fed7c(r0, r1, r2, r3);
    if (r0 == 0) goto L081ff990;
L081ff984:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 18));
    { int64_t _d = (int64_t)(r3) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000003u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L081ff990;
L081ff98a:
    r0 = ext_0820c262(r0, r1, r2, r3);
    goto L081ffa2e;
L081ff990:
    r1 = r6;
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fed7c(r0, r1, r2, r3);
    r5 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 8));
    r4 = r0;
    if (r0 != 0) goto L081ff9da;
L081ff99e:
    *(volatile uint32_t *)((_frame + 992)) = (uint32_t)r0;
    *(volatile uint16_t *)((_frame + 996)) = (uint16_t)r0;
    r7 = r0;
    r1 = (uint32_t)(uintptr_t)(_frame + 960) + 0x00000020u;
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fed7c(r0, r1, r2, r3);
    r4 = r0;
    if (r0 != 0) goto L081ff9c4;
L081ff9b2:
    r0 = ext_0820c262(r0, r1, r2, r3);
    r0 = 0x08338C50u;
    r1 = 0x06060224u;
    r2 = r4;
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = 0xF8200007u;
    goto L081ff90e;
L081ff9c4:
    r2 = 0x00000034u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r7;
    r0 = ext_0820c1fc(r0, r1, r2, r3);
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r6;
    r0 = r4 + 0x0000000Cu;
    r0 = ext_0820c1e6(r0, r1, r2, r3);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 18)) = (uint8_t)r7;
L081ff9da:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 36));
    r3 = sh_lsl(r3, 0x0000001Cu);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L081ff9f4;
L081ff9e2:
    r0 = ext_0820c262(r0, r1, r2, r3);
    r0 = 0x08338C50u;
    r1 = 0x06060263u;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = 0xF820000Au;
    goto L081ff90e;
L081ff9f4:
    r0 = r4;
    r0 = ext_081febb0(r0, r1, r2, r3);
    r0 = 0xF8210003u;
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r4 + 0x0000000Cu;
    r0 = ext_081ff7fc(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 24));
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 32));
    r0 = (r0 | r3);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (r5 & ~r0);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 28));
    r5 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 8));
    r5 = (r5 & r3);
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = (r5 | r0);
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081ffa32;
L081ffa1a:
    r0 = ext_0820c262(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 32));
    *(volatile uint32_t *)((_frame + 960)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 24));
    r1 = 0x060602ABu;
    r0 = 0x08338C50u;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
L081ffa2e:
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L081ff90e;
L081ffa32:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 44));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 48));
    r0 = (r0 | r5);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 44)) = (uint32_t)r0;
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 18));
    r3 = (r3 & ~r5);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 48)) = (uint32_t)r3;
    if (r0 != 0) goto L081ffa4e;
L081ffa44:
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 18)) = (uint8_t)r2;
    r1 = r4;
    r0 = ext_081febf4(r0, r1, r2, r3);
L081ffa4e:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 8));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 40));
    r3 = (r3 | r2);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 40)) = (uint32_t)r3;
    r0 = r4;
    r0 = ext_081febb0(r0, r1, r2, r3);
    r2 = 0x08200391u;
    r0 = 0x88040001u;
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082011d4(r0, r1, r2, r3);
    goto L081ff98a;
    return r0;
}

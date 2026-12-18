/*
 * lc_fn_082df6c8 -- S865 stock function at 0x082df6c8 (ledger extent 664 bytes).
 *
 * C conversion (Task EE, 2026-12-15) -- promoted to C-semantic under
 * the no-assembly rule. Acceptance is behavioural equivalence on the
 * emulator differential runner, NOT byte identity.
 * Proof (verify_ee.py, 2026-12-15): span 664; standard seeded
 * differential PASS (128 cases); generic directed corpora 148+96
 * compared, zero failures; bespoke corpus 3 hand-built steering
 * cases, zero failures; block coverage 44/44. The bespoke cases
 * steer the two table walks (entry tables and the object at
 * word[state+0x22C] reached through the function's own literal
 * slots, poked to harness scratch): two first-table mismatches
 * drive the cleanup chain (f7a2/f7b6/f7de/f7e4/f7f6), a clean
 * first table plus a flagged second-table entry drives the tail
 * chain (f870/f882) into the release sequence (f8d4/f900), gated
 * on the flag byte being 0. DZ base ladder had 35/44.
 * Callees are external symbols (ext_*), resolved by the link map.
 */

#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fd344(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d5cdc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d5d0c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082dabb8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309150(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309170(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309530(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309de0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0830a070(uint32_t, uint32_t, uint32_t, uint32_t);

static int _shc;
static inline __attribute__((always_inline)) uint32_t sh_lsl(uint32_t v, uint32_t n)
{   n &= 0xFFu;
    if (n == 0) { _shc = -1; return v; }
    if (n < 32) { _shc = (int)((v >> (32 - n)) & 1u); return v << n; }
    if (n == 32) { _shc = (int)(v & 1u); return 0; }
    _shc = 0; return 0; }
static inline __attribute__((always_inline)) uint32_t sh_lsr(uint32_t v, uint32_t n)
{   n &= 0xFFu;
    if (n == 0) { _shc = -1; return v; }
    if (n < 32) { _shc = (int)((v >> (n - 1)) & 1u); return v >> n; }
    if (n == 32) { _shc = (int)((v >> 31) & 1u); return 0; }
    _shc = 0; return 0; }
static inline __attribute__((always_inline)) uint32_t sh_asr(uint32_t v, uint32_t n)
{   n &= 0xFFu;
    if (n == 0) { _shc = -1; return (uint32_t)(int32_t)v; }
    if (n < 32) { _shc = (int)(((int32_t)v >> (n - 1)) & 1); return (uint32_t)((int32_t)v >> n); }
    _shc = (int)((v >> 31) & 1u); return (uint32_t)((int32_t)v >> 31); }
static inline __attribute__((always_inline)) uint32_t sh_rrx(uint32_t v, uint32_t c)
{   _shc = (int)(v & 1u); return (c << 31) | (v >> 1); }
static inline __attribute__((always_inline)) uint32_t sh_ror(uint32_t v, uint32_t n)
{   uint32_t m;
    n &= 0xFFu;
    if (n == 0) { _shc = -1; return v; }
    m = n & 31u;
    if (m == 0) { _shc = (int)((v >> 31) & 1u); return v; }
    v = (v >> m) | (v << (32 - m)); _shc = (int)((v >> 31) & 1u); return v; }
uint32_t lc_fn_082df6c8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082df6c8;
L082df6c8:
    *(uint32_t *)(_frame + 988) = r4;
    *(uint32_t *)(_frame + 992) = r5;
    *(uint32_t *)(_frame + 996) = r6;
    *(uint32_t *)(_frame + 1000) = r7;
    *(uint32_t *)(_frame + 1004) = r8;
    *(uint32_t *)(_frame + 1008) = r9;
    *(uint32_t *)(_frame + 1012) = r10;
    *(uint32_t *)(_frame + 1016) = r11;
    *(uint32_t *)(_frame + 1020) = lr_;
    r6 = 0x04025B98u;
    r5 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0));
    r3 = 0x14208B84u;
    r9 = 0x0402864Cu;
    r4 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 556));
    r11 = 0x00000000u;
    r2 = 0xFFFFFFFFu;
    r5 = r5 + r0;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3)) = (uint32_t)r2;
    r10 = r9 - 0x00000450u;
    r8 = r11;
    r7 = r11;
L082df6f0:
    { int64_t _d = (int64_t)(r10) - (r9);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r10) ^ (r9)) & ((r10) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082df772;
L082df6f4:
    r9 = 0x04025B98u;
    r11 = 0x14245DACu;
    r10 = 0x00000000u;
L082df700:
    { int64_t _d = (int64_t)(r10) - (0x00000005u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r10) ^ (0x00000005u)) & ((r10) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082df846;
L082df708:
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082df70a:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 663));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082df8b0;
L082df714:
    r0 = ext_082d5d0c(r0, r1, r2, r3);
    r1 = 0x00000002u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082df71a:
    r0 = r4;
    r0 = ext_082dabb8(r0, r1, r2, r3);
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    r0 = ext_08309150(r0, r1, r2, r3);
L082df726:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 284));
    if (r3 == 0) goto L082df754;
L082df72c:
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x060D0F22u;
    r0 = r2;
    r0 = ext_081fd344(r0, r1, r2, r3);
    r2 = 0x14242F4Cu;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 284));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2)) = (uint32_t)r3;
    r0 = ext_0830a070(r0, r1, r2, r3);
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 284));
    r0 = ext_08309150(r0, r1, r2, r3);
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 284)) = (uint32_t)r3;
L082df754:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 312));
    if (r0 == 0) goto L082df76c;
L082df75a:
    r0 = ext_0830a070(r0, r1, r2, r3);
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 312));
    r0 = ext_08309150(r0, r1, r2, r3);
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 312)) = (uint32_t)r3;
L082df76c:
    r4 = *(uint32_t *)(_frame + 988);
    r5 = *(uint32_t *)(_frame + 992);
    r6 = *(uint32_t *)(_frame + 996);
    r7 = *(uint32_t *)(_frame + 1000);
    r8 = *(uint32_t *)(_frame + 1004);
    r9 = *(uint32_t *)(_frame + 1008);
    r10 = *(uint32_t *)(_frame + 1012);
    r11 = *(uint32_t *)(_frame + 1016);
    return r0;
L082df772:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r10 + 9));
    { int64_t _d = (int64_t)(r2) - (0x00000008u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000008u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082df77e;
L082df77a:
    { int64_t _d = (int64_t)(r2) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000001u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082df83a;
L082df77e:
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r10 + 8));
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 14));
    { int64_t _d = (int64_t)(r2) - (r0);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r0)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082df83a;
L082df788:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 15));
    { int64_t _d = (int64_t)(r2) - (r0);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r0)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082df83a;
L082df78e:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 16));
    { int64_t _d = (int64_t)(r2) - (r0);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r0)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082df83a;
L082df794:
    r1 = r11 + 0x00000001u;
    r11 = r1 & 0xFFu;
    { int64_t _d = (int64_t)(r11) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r11) ^ (0x00000001u)) & ((r11) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L082df806;
L082df7a2:
    r1 = 0x00000002u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r4;
    r0 = ext_082dabb8(r0, r1, r2, r3);
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    r0 = ext_08309150(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 284));
    if (r3 == 0) goto L082df7de;
L082df7b6:
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x060D0DD6u;
    r0 = r2;
    r0 = ext_081fd344(r0, r1, r2, r3);
    r2 = 0x14242F4Cu;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 284));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2)) = (uint32_t)r3;
    r0 = ext_0830a070(r0, r1, r2, r3);
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 284));
    r0 = ext_08309150(r0, r1, r2, r3);
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 284)) = (uint32_t)r3;
L082df7de:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 312));
    if (r0 == 0) goto L082df7f6;
L082df7e4:
    r0 = ext_0830a070(r0, r1, r2, r3);
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 312));
    r0 = ext_08309150(r0, r1, r2, r3);
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 312)) = (uint32_t)r3;
L082df7f6:
    r1 = 0x060D0E27u;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000001u;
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
    lr_ = *(uint32_t *)(_frame + 1020);
    return ext_081fd344(r0, r1, r2, r3);
L082df806:
    r7 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r10 + 183));
    r3 = 0x14245D34u;
    r0 = r0 + sh_lsl(r0, 1u);
    r7 = r7 ? (uint32_t)__builtin_clz(r7) : 32u;
    r0 = r3 + sh_lsl(r0, 2u);
    r7 = sh_lsr(r7, 0x00000005u);
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r0 = ext_08309530(r0, r1, r2, r3);
    if (r0 != 0) goto L082df840;
L082df820:
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r10 + 8));
    r3 = 0x14245DACu;
    r0 = r0 + sh_lsl(r0, 1u);
    r0 = r3 + sh_lsl(r0, 2u);
    r0 = ext_08309530(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r8 = 0x00000001u;
    }
L082df83a:
    r10 = r10 + 0x00000170u;
    goto L082df6f0;
L082df840:
    r8 = 0x00000001u;
    goto L082df83a;
L082df846:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r9 + 1403));
    _res = (r2 & 0x00000005u);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082df896;
L082df850:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r9 + 1652));
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r9 + 1400));
    if (r2 == 0) goto L082df870;
L082df85a:
    r2 = 0x000001B4u;
    r3 = r2 * r10 + r6;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 1400));
    { int64_t _d = (int64_t)(r2) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r3)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082df8a0;
L082df86c:
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082df70a;
L082df870:
    r3 = 0x14245D34u;
    r0 = r0 + sh_lsl(r0, 1u);
    r0 = r3 + sh_lsl(r0, 2u);
    r0 = ext_08309530(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082df85a;
L082df882:
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r9 + 1400));
    r0 = r0 + sh_lsl(r0, 1u);
    r0 = r11 + sh_lsl(r0, 2u);
    r0 = ext_08309530(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082df85a;
L082df896:
    r10 = r10 + 0x00000001u;
    r9 = r9 + 0x000001B4u;
    goto L082df700;
L082df8a0:
    r3 = 0x100Eu;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + r3));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082df86c;
L082df8aa:
    r0 = ext_082d5cdc(r0, r1, r2, r3);
    goto L082df86c;
L082df8b0:
    r3 = 0x14246011u;
    r7 = (r7 | r8);
    r8 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3));
    r7 = (r8 | r7);
    r2 = (r2 | r7);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = (r2 & 0x000000FFu);
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082df8ca;
L082df8c6:
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082df71a;
L082df8ca:
    r0 = ext_082d5d0c(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 284));
    if (r3 == 0) goto L082df8fa;
L082df8d4:
    r1 = 0x060D0E7Cu;
    r2 = r7;
    r0 = r7;
    r0 = ext_081fd344(r0, r1, r2, r3);
    r2 = 0x14242F4Cu;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 284));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2)) = (uint32_t)r3;
    r0 = ext_0830a070(r0, r1, r2, r3);
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 284));
    r0 = ext_08309150(r0, r1, r2, r3);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 284)) = (uint32_t)r7;
L082df8fa:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 312));
    if (r3 == 0) goto L082df934;
L082df900:
    r1 = 0x14246012u;
    *(volatile uint32_t *)((_frame + 980)) = (uint32_t)r3;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1));
    r0 = r3;
    { int64_t _d = (int64_t)(r2) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000001u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1)) = (uint8_t)r2;
    r0 = ext_08309170(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)((_frame + 980));
    r1 = 0x060D0ECEu;
    *(volatile uint32_t *)((_frame + 968)) = (uint32_t)r0;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fd344(r0, r1, r2, r3);
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 312));
    r0 = ext_0830a070(r0, r1, r2, r3);
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 312));
    r0 = ext_08309150(r0, r1, r2, r3);
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 312)) = (uint32_t)r3;
L082df934:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 760)) = (uint32_t)r3;
    r0 = 0x04025E9Du;
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r5 + 0x00000008u;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 772)) = (uint8_t)r3;
    r0 = ext_08309de0(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 14));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 793)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 15));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 794)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 16));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 795)) = (uint8_t)r3;
    goto L082df726;
    return r0;
}

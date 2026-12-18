/*
 * app_fn_08202988 -- S865 stock function at 0x08202988 (ledger extent 666 bytes).
 *
 * C conversion (Task EE, 2026-12-15) -- promoted to C-semantic under
 * the no-assembly rule. Acceptance is behavioural equivalence on the
 * emulator differential runner, NOT byte identity.
 * Proof (verify_ee.py, 2026-12-15): span 666; standard seeded
 * differential PASS (128 cases); generic directed corpora 148+96
 * compared, zero failures; bespoke corpus 6 hand-built steering
 * cases, zero failures; block coverage 44/44. Every gate in this
 * function is a callee return value; the bespoke cases model the
 * callees per call, in call order (the feature-init chain:
 * 0x81ff2dc mode query returning 3 vs other, 0x82753e4 /
 * 0x82754a0 / 0x8248e14 / 0x81feca4 / 0x81ff740 / 0x81fa5c8 /
 * 0x8221b84 outcomes), plus the mode argument (a2 == 1 vs a2 == 2
 * arms) and the flag byte / pointer variable behind the function's
 * own literal slots. DZ base ladder had 31/44.
 * Callees are external symbols (ext_*), resolved by the link map.
 */

#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fa5c8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fa67c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fe83c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081feca4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fed7c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081ff084(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081ff2dc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081ff3cc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081ff6d4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081ff740(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081ff7fc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081ff8f0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820c1e6(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820c1fc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0821f59c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08221b84(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08221b9c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08248e14(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082753e4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082754a0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t app_fn_08202988(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08202988;
L08202988:
    *(uint32_t *)(_frame + 1000) = r4;
    *(uint32_t *)(_frame + 1004) = r5;
    *(uint32_t *)(_frame + 1008) = r6;
    *(uint32_t *)(_frame + 1012) = r7;
    *(uint32_t *)(_frame + 1016) = r8;
    *(uint32_t *)(_frame + 1020) = lr_;
    *(volatile uint32_t *)((_frame + 960)) = r2;
    *(volatile uint32_t *)((uint8_t *)((_frame + 960)) + 4) = r3;
    r0 = 0x08338C50u;
    r6 = r2;
    r5 = r3;
    r2 = 0x00000003u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r1;
    r1 = 0x06062261u;
    r0 = ext_08309260(r0, r1, r2, r3);
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (uint32_t)(uintptr_t)(_frame + 960) + 0x00000014u;
    r0 = 0x00000100u;
    r0 = ext_081ff2dc(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08202ad2;
L082029b4:
    r1 = (uint32_t)(uintptr_t)(_frame + 960) + 0x00000014u;
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fed7c(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r6) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000001u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = r0;
    if (!fZ) goto L08202b76;
L082029c4:
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08202ac4;
L082029c8:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 20));
    r4 = 0x14232024u;
    if (r3 == 0) goto L082029e4;
L082029ce:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 8));
    r0 = ext_082753e4(r0, r1, r2, r3);
    r3 = 0x03FFFFF9u;
    { int64_t _d = (int64_t)(r0) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (r3)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082029dc;
L082029da:
    if (r0 != 0) goto L082029e4;
L082029dc:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4));
    r3 = (r3 | 0x00000004u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4)) = (uint8_t)r3;
L082029e4:
    r3 = 0x14231F50u;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    if (r3 == 0) goto L08202a00;
L082029ea:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 3));
    if (r3 == 0) goto L08202a00;
L082029ee:
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r1;
    r0 = ext_081ff084(r0, r1, r2, r3);
    if (r0 != 0) goto L08202a00;
L082029f8:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4));
    r3 = (r3 | 0x00000001u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4)) = (uint8_t)r3;
L08202a00:
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 8));
    *(volatile uint8_t *)((_frame + 976)) = (uint8_t)r3;
    r1 = (uint32_t)(uintptr_t)(_frame + 960) + 0x00000010u;
    r0 = ext_082754a0(r0, r1, r2, r3);
    if (r0 != 0) goto L08202a18;
L08202a10:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4));
    r3 = (r3 | 0x00000002u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4)) = (uint8_t)r3;
L08202a18:
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r2;
    r0 = ~0x00000100u;
    r0 = ext_081ff2dc(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000003u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08202ae4;
L08202a28:
    r1 = 0x060622C1u;
    r0 = 0x08338C50u;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = ext_08248e14(r0, r1, r2, r3);
    r1 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08202ad8;
L08202a3c:
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081feca4(r0, r1, r2, r3);
L08202a42:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 32));
    r3 = sh_lsl(r3, 0x00000017u);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L08202a60;
L08202a48:
    r1 = 0x06062310u;
    r0 = 0x08338C50u;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = 0x00000002u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0821f59c(r0, r1, r2, r3);
    r1 = r0;
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fed7c(r0, r1, r2, r3);
L08202a60:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 32));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 44));
    r7 = 0x14232004u;
    r3 = (r3 | r2);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 24));
    r3 = (r3 | r2);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r0 + 0x0000000Cu;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 16)) = (uint32_t)r3;
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r7 + 0x00000008u;
    *(volatile uint32_t *)((_frame + 972)) = (uint32_t)r1;
    r0 = ext_0820c1e6(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)((_frame + 972));
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 960) + 0x0000001Cu;
    r0 = ext_0820c1e6(r0, r1, r2, r3);
    r3 = 0xFFFFFFFFu;
    *(volatile uint32_t *)((_frame + 996)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4));
    r0 = 0x08338C50u;
    r1 = 0x06062373u;
    r3 = (r3 | 0x00000010u);
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4)) = (uint8_t)r3;
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = (uint32_t)(uintptr_t)(_frame + 960) + 0x0000001Cu;
    r0 = ext_081ff3cc(r0, r1, r2, r3);
L08202aa6:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4));
    if (r3 != 0) goto L08202ab8;
L08202aaa:
    r0 = ext_081fa5c8(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000001u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08202ab8;
L08202ab2:
    r0 = 0x00000002u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fa67c(r0, r1, r2, r3);
L08202ab8:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4));
    r1 = 0x06062438u;
    r0 = 0x08338C50u;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
L08202ac4:
    r0 = 0xF8210004u;
    r2 = 0x00000008u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (uint32_t)(uintptr_t)(_frame + 960) + 0x0000001Cu;
    *(volatile uint32_t *)((_frame + 988)) = r6;
    *(volatile uint32_t *)((uint8_t *)((_frame + 988)) + 4) = r5;
    r0 = ext_081ff7fc(r0, r1, r2, r3);
L08202ad2:
    r4 = *(uint32_t *)(_frame + 1000);
    r5 = *(uint32_t *)(_frame + 1004);
    r6 = *(uint32_t *)(_frame + 1008);
    r7 = *(uint32_t *)(_frame + 1012);
    r8 = *(uint32_t *)(_frame + 1016);
    return r0;
L08202ad8:
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fed7c(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08202a42;
L08202ae2:
    goto L08202a3c;
L08202ae4:
    r2 = 0x0830A5FCu;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2));
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 4));
    r3 = (uint32_t)(uintptr_t)(_frame + 960) + 0x0000001Cu;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)r3 + 0) = r0;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)r3 + 4) = r1;
    r3 += 8;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 8));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3)) = (uint32_t)r0;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (uint32_t)(uintptr_t)(_frame + 960) + 0x0000001Cu;
    r0 = ~0x00000100u;
    r0 = ext_081ff740(r0, r1, r2, r3);
    r8 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08202aa6;
L08202b04:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4));
    r7 = 0x14232004u;
    r1 = 0x060623D5u;
    r0 = 0x08338C50u;
    r3 = (r3 | 0x00000008u);
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4)) = (uint8_t)r3;
    r0 = ext_08309260(r0, r1, r2, r3);
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (uint32_t)(uintptr_t)(_frame + 960) + 0x0000001Cu;
    r0 = r7 + 0x00000008u;
    r0 = ext_0820c1e6(r0, r1, r2, r3);
    r1 = r7 + 0x00000008u;
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fed7c(r0, r1, r2, r3);
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 32));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 44));
    r3 = (r3 | r2);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 24));
    r3 = (r3 | r2);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 16)) = (uint32_t)r3;
    r0 = r7 + 0x00000008u;
    r0 = ext_081ff6d4(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r8) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (0x00000001u)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L08202aa6;
L08202b48:
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (uint32_t)(uintptr_t)(_frame + 960) + 0x00000022u;
    r0 = r7 + 0x00000014u;
    r0 = ext_0820c1e6(r0, r1, r2, r3);
    r1 = r7 + 0x00000014u;
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fed7c(r0, r1, r2, r3);
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 32));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 44));
    r3 = (r3 | r2);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 24));
    r3 = (r3 | r2);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 28)) = (uint32_t)r3;
    r0 = r7 + 0x00000014u;
    r0 = ext_081ff6d4(r0, r1, r2, r3);
    goto L08202aa6;
L08202b76:
    { int64_t _d = (int64_t)(r6) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000002u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08202ac4;
L08202b7a:
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08202ac4;
L08202b7e:
    if (r5 != 0) goto L08202bdc;
L08202b80:
    r0 = ext_08221b9c(r0, r1, r2, r3);
    r1 = 0x000000FFu;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r5;
    r0 = ext_081ff084(r0, r1, r2, r3);
L08202b8c:
    r0 = ext_08221b84(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000040u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000040u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08202bbe;
L08202b94:
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (uint32_t)(uintptr_t)(_frame + 960) + 0x00000010u;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 8));
    *(volatile uint8_t *)((_frame + 976)) = (uint8_t)r3;
    r0 = ext_082754a0(r0, r1, r2, r3);
    r1 = (uint32_t)(uintptr_t)(_frame + 960) + 0x00000010u;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 8));
    r0 = ext_082754a0(r0, r1, r2, r3);
    r1 = 0x0606256Au;
    r3 = r0;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x08338C50u;
    r0 = ext_08309260(r0, r1, r2, r3);
    r1 = 0x000000FFu;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r1;
    r0 = ext_081ff084(r0, r1, r2, r3);
L08202bbe:
    r3 = 0x14231F50u;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 2)) = (uint8_t)r1;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 12));
L08202bca:
    { int64_t _d = (int64_t)(r2) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000000u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08202ac4;
L08202bd0:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 2));
    { uint64_t _s = (uint64_t)(r1) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r1) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 2)) = (uint8_t)r1;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 4));
    goto L08202bca;
L08202bdc:
    r4 = 0x14232004u;
    r1 = 0x0606249Cu;
    r0 = 0x08338C50u;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = ext_081fe83c(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 16));
    if (r3 == 0) goto L08202c02;
L08202bf0:
    r0 = 0x08338C50u;
    r1 = 0x060624CEu;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = r4 + 0x00000008u;
    r0 = ext_081ff8f0(r0, r1, r2, r3);
L08202c02:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 28));
    if (r3 == 0) goto L08202c16;
L08202c06:
    r0 = 0x08338C50u;
    r1 = 0x0606251Cu;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = 0x14232018u;
    r0 = ext_081ff8f0(r0, r1, r2, r3);
L08202c16:
    r2 = 0x00000020u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x14232004u;
    r0 = ext_0820c1fc(r0, r1, r2, r3);
    goto L08202b8c;
    return r0;
}

/*
 * gap_le_conn_event__08272764 -- S865 stock function at 0x08272764 (ledger extent 298 bytes).
 *
 * C conversion (Task DQ, 2026-12-15) -- promoted to C-semantic under
 * the no-assembly rule. Acceptance is behavioural equivalence on the
 * emulator differential runner, NOT byte identity.
 * Proof (verify_dq.py, 2026-12-15): standard 128-case seeded differential PASS (earlier tranches) at span 298; generic directed corpora 244 compared, zero failures; bespoke corpus (1 cases: the a0==0 entry path where hw[a2+4] equals hw[a3+5] and both pool flag words (halfword at the 0x08272862 literal, word at the 0x0827286e literal) are nonzero) zero failures; block coverage 20/20.
 * Callees are external symbols (ext_*), resolved by the link map.
 */

#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc2e4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fc33c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fc7fc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08271d2c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08272104(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082817f4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08281984(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082824b0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08282cb4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08282d90(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08283798(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t gap_le_conn_event__08272764(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08272764;
L08272764:
    *(uint32_t *)(_frame + 996) = r4;
    *(uint32_t *)(_frame + 1000) = r5;
    *(uint32_t *)(_frame + 1004) = r6;
    *(uint32_t *)(_frame + 1008) = r7;
    *(uint32_t *)(_frame + 1012) = r8;
    *(uint32_t *)(_frame + 1016) = r9;
    *(uint32_t *)(_frame + 1020) = lr_;
    r5 = r2;
    r6 = r0;
    r8 = r1;
    r0 = 0x0830F803u;
    r7 = r3;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r1;
    r1 = 0x06049ECDu;
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    r4 = r5;
    if (r6 == 0) goto L082727bc;
L08272782:
    if (r5 != 0) goto L0827278e;
L08272784:
    r5 = 0x00000000u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L08272786:
    r0 = r5;
    r4 = *(uint32_t *)(_frame + 996);
    r5 = *(uint32_t *)(_frame + 1000);
    r6 = *(uint32_t *)(_frame + 1004);
    r7 = *(uint32_t *)(_frame + 1008);
    r8 = *(uint32_t *)(_frame + 1012);
    r9 = *(uint32_t *)(_frame + 1016);
    return r0;
L0827278e:
    r1 = 0x06049E7Eu;
    r0 = 0x0830F803u;
    r3 = r8;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc33c(r0, r1, r2, r3);
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    *(volatile uint16_t *)((_frame + 988)) = (uint16_t)r3;
    r0 = (uint32_t)(uintptr_t)(_frame + 976) + 0x0000000Cu;
    r3 = 0x00000013u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)((_frame + 990)) = (uint8_t)r3;
    r0 = ext_08271d2c(r0, r1, r2, r3);
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    r1 = 0x06049E0Cu;
    *(volatile uint32_t *)((_frame + 976)) = (uint32_t)r0;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x0830F803u;
    r0 = ext_081fc33c(r0, r1, r2, r3);
    goto L08272784;
L082727bc:
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r7 + 5));
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    { int64_t _d = (int64_t)(r3) - (r0);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r0)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08272862;
L082727c6:
    r1 = r6;
    r0 = ext_08281984(r0, r1, r2, r3);
    r3 = 0x08272765u;
    r4 = r0;
    r2 = 0x36B0u;
    r0 = 0x0C01043Eu;
    r1 = r5;
    r0 = ext_08282cb4(r0, r1, r2, r3);
L082727dc:
    r0 = 0x0C01043Eu;
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08282d90(r0, r1, r2, r3);
L082727e4:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 26));
    r3 = (r3 | 0x00000002u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 26)) = (uint8_t)r3;
    r3 = 0x0C01043Eu;
    r5 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 4));
    { int64_t _d = (int64_t)(r8) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (r3)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08272804;
L082727f4:
    r2 = 0x060D674Cu;
    r3 = 0x064Fu;
    r1 = r2 + 0x00000049u;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc7fc(r0, r1, r2, r3);
L08272804:
    { int64_t _d = (int64_t)(r5) - (0x0000003Eu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x0000003Eu)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08272784;
L08272808:
    r5 = 0x14241518u;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 304));
    if (r1 == 0) goto L08272822;
L08272810:
    r3 = 0x0656u;
    r2 = 0x0832C3B5u;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082824b0(r0, r1, r2, r3);
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 304)) = (uint32_t)r3;
L08272822:
    r2 = 0x00000008u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { uint64_t _s = (uint64_t)(r7) + (0x00000007u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r7) ^ _res) & ((0x00000007u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    r0 = r4 + 0x0000006Cu;
    r0 = ext_08283798(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 26));
    r3 = sh_lsl(r3, 0x0000001Fu);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L0827288a;
L08272834:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 104));
    if (r2 == 0) goto L0827288a;
L08272838:
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x1000000Au;
    r0 = ext_08272104(r0, r1, r2, r3);
    r2 = 0x0832C3B5u;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 104));
    r3 = 0x065Eu;
    r5 = r0;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082824b0(r0, r1, r2, r3);
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 119)) = (uint8_t)r3;
    r0 = r4;
    r0 = ext_082817f4(r0, r1, r2, r3);
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 104)) = (uint32_t)r3;
    goto L08272786;
L08272862:
    r9 = 0x14241434u;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r9));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082727e4;
L0827286e:
    r5 = 0x14241430u;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5));
    { int64_t _d = (int64_t)(r1) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000000u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082727e4;
L08272876:
    r3 = 0x08272765u;
    r0 = 0x0C01043Eu;
    r2 = 0x36B0u;
    r0 = ext_08282cb4(r0, r1, r2, r3);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r9)) = (uint16_t)r6;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5)) = (uint32_t)r6;
    goto L082727dc;
L0827288a:
    r5 = 0x03FFFFF1u;
    goto L08272786;
    return r0;
}

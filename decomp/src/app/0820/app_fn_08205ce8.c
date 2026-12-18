/*
 * app_fn_08205ce8 -- S865 stock function at 0x08205ce8 (ledger extent 558 bytes).
 *
 * C conversion (Task DR, 2026-12-15) -- promoted to C-semantic under
 * the no-assembly rule. Acceptance is behavioural equivalence on the
 * emulator differential runner, NOT byte identity.
 * Proof (verify_dr.py, 2026-12-15): span 558; standard 128-case seeded differential PASS; generic directed corpora 148/96 compared, zero failures; bespoke corpus (5 cases: head memcmp (ext_0820c214) modelled 0 for the 0x08205d30 block; the two table scans run out under a 17-nonzero-then-0 compare sequence for the 0x08205ec4 block) zero failures; block coverage 36/36.
 * Callees are external symbols (ext_*), resolved by the link map.
 */

#include <stdint.h>
#include <stddef.h>

uint32_t ext_081d7148(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081d717c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081d719c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08204370(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082045e0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08204654(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820474c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08204934(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08204a68(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08204f74(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820c1e6(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820c1fc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820c214(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820c25e(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820c262(uint32_t, uint32_t, uint32_t, uint32_t);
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
static inline uint32_t sh_rrx(uint32_t v, uint32_t c)
{   _shc = (int)(v & 1u); return (c << 31) | (v >> 1); }
static inline uint32_t sh_ror(uint32_t v, uint32_t n)
{   uint32_t m;
    n &= 0xFFu;
    if (n == 0) { _shc = -1; return v; }
    m = n & 31u;
    if (m == 0) { _shc = (int)((v >> 31) & 1u); return v; }
    v = (v >> m) | (v << (32 - m)); _shc = (int)((v >> 31) & 1u); return v; }
uint32_t app_fn_08205ce8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08205ce8;
L08205ce8:
    *(uint32_t *)(_frame + 988) = r4;
    *(uint32_t *)(_frame + 992) = r5;
    *(uint32_t *)(_frame + 996) = r6;
    *(uint32_t *)(_frame + 1000) = r7;
    *(uint32_t *)(_frame + 1004) = r8;
    *(uint32_t *)(_frame + 1008) = r9;
    *(uint32_t *)(_frame + 1012) = r10;
    *(uint32_t *)(_frame + 1016) = r11;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = r1;
    r7 = r0;
    r0 = ext_0820c25e(r0, r1, r2, r3);
    r2 = 0x00000010u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x000000FFu;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 952) + r2;
    *(volatile uint32_t *)((_frame + 968)) = r3;
    *(volatile uint32_t *)((uint8_t *)((_frame + 968)) + 4) = r3;
    *(volatile uint32_t *)((_frame + 976)) = r3;
    *(volatile uint32_t *)((uint8_t *)((_frame + 976)) + 4) = r3;
    r0 = ext_0820c1fc(r0, r1, r2, r3);
    r2 = 0x00000010u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (uint32_t)(uintptr_t)(_frame + 952) + r2;
    r0 = r4 + 0x00000054u;
    r0 = ext_0820c214(r0, r1, r2, r3);
    r2 = r0;
    if (r0 != 0) goto L08205d5e;
L08205d1e:
    r1 = 0x06066883u;
    *(volatile uint32_t *)((_frame + 956)) = (uint32_t)r0;
    r0 = 0x08338C6Cu;
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = ext_081d7148(r0, r1, r2, r3);
    r2 = *(volatile uint32_t *)((_frame + 956));
    if (r0 == 0) goto L08205d38;
L08205d30:
    r1 = 0x060668BBu;
    r0 = 0x08338C6Cu;
    r0 = ext_08309260(r0, r1, r2, r3);
L08205d38:
    r6 = 0x060668FAu;
    r8 = 0x08338C6Cu;
    r5 = 0x0000001Fu;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L08205d40:
    { int64_t _d = (int64_t)(r5) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000001u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    r5 = (r5 & 0x000000FFu);
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08205d74;
L08205d48:
    r8 = 0x06066938u;
    r9 = 0x08338C6Cu;
    r5 = r4;
    r6 = r4 + 0x00000010u;
L08205d56:
    { int64_t _d = (int64_t)(r5) - (r6);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (r6)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08205d8a;
L08205d5a:
    r0 = ext_081d717c(r0, r1, r2, r3);
L08205d5e:
    r3 = 0x14232515u;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3));
    if (r2 != 0) goto L08205db0;
L08205d64:
    r1 = 0x06066976u;
L08205d66:
    r0 = 0x08338C6Cu;
    r0 = ext_08309260(r0, r1, r2, r3);
L08205d6c:
    r0 = ext_0820c262(r0, r1, r2, r3);
    r0 = 0x03FFFFF1u;
    goto L08205e92;
L08205d74:
    r0 = (uint32_t)(uintptr_t)(_frame + 952) + 0x0000000Cu;
    r0 = ext_081d719c(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08205d40;
L08205d7e:
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r6;
    r0 = r8;
    r0 = ext_08309260(r0, r1, r2, r3);
    goto L08205d40;
L08205d8a:
    r0 = (uint32_t)(uintptr_t)(_frame + 952) + 0x0000000Cu;
    r0 = ext_081d719c(r0, r1, r2, r3);
    if (r0 == 0) goto L08205d9c;
L08205d92:
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r8;
    r0 = r9;
    r0 = ext_08309260(r0, r1, r2, r3);
L08205d9c:
    r3 = *(volatile uint32_t *)((_frame + 964));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 26)) = (uint8_t)r3;
    r2 = sh_lsr(r3, 0x00000008u);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 27)) = (uint8_t)r2;
    r2 = sh_lsr(r3, 0x00000010u);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r3 = sh_lsr(r3, 0x00000018u);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 28)) = (uint8_t)r2;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 29)) = (uint8_t)r3;
    { uint64_t _s = (uint64_t)(r5) + (0x00000004u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000004u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    goto L08205d56;
L08205db0:
    if (r4 == 0) goto L08205e12;
L08205db2:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 131));
    r3 = sh_lsl(r3, 0x0000001Au);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L08205e12;
L08205dba:
    r6 = 0x1423206Cu;
    r5 = 0x00000000u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r8 = r6;
    r10 = r7 + 0x00000001u;
    r11 = 0x00000094u;
L08205dc8:
    { int64_t _d = (int64_t)(r5) - (0x00000008u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000008u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08205e18;
L08205dcc:
    r3 = 0x0830FE9Eu;
    r6 = 0x00000000u;
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r11 = 0x00000094u;
L08205dd4:
    { int64_t _d = (int64_t)(r6) - (0x00000008u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000008u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08205eae;
L08205dd8:
    r1 = 0x06066AFAu;
    r0 = 0x08338C6Cu;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = ext_08204f74(r0, r1, r2, r3);
    r5 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08205e8c;
L08205dec:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0 + 140));
    r3 = (r3 | 0x00000003u);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0 + 140)) = (uint16_t)r3;
    r1 = r7;
    r2 = 0x00000007u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0820c1e6(r0, r1, r2, r3);
    r2 = 0x00000085u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r4;
    { uint64_t _s = (uint64_t)(r5) + (0x00000007u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000007u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r0 = ext_0820c1e6(r0, r1, r2, r3);
    r0 = r5;
    r0 = ext_08204654(r0, r1, r2, r3);
    goto L08205d6c;
L08205e12:
    r1 = 0x060669D5u;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08205d66;
L08205e18:
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { uint64_t _s = (uint64_t)(r6) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r6) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    r0 = r10;
    r9 = r11 * r5;
    r0 = ext_0820c214(r0, r1, r2, r3);
    if (r0 != 0) goto L08205e98;
L08205e28:
    r6 = r9 + 0x00000007u;
    r1 = 0x06066A37u;
    r0 = 0x08338C6Cu;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r5;
    r6 = r6 + r8;
    r0 = ext_08309260(r0, r1, r2, r3);
    r2 = 0x00000085u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r6;
    r0 = r4;
    r0 = ext_0820c214(r0, r1, r2, r3);
    if (r0 == 0) goto L08205e8c;
L08205e46:
    r0 = r8 + r9;
    r0 = ext_0820474c(r0, r1, r2, r3);
    r2 = 0x00000085u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r4;
    r0 = r6;
    r0 = ext_0820c1e6(r0, r1, r2, r3);
    r3 = 0x00000094u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r8 = r3 * r5 + r8;
    r0 = r5;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r8 + 140));
    r3 = (r3 | 0x00000003u);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r8 + 140)) = (uint16_t)r3;
    r0 = ext_08204a68(r0, r1, r2, r3);
    r0 = r5;
    r0 = ext_082045e0(r0, r1, r2, r3);
    r0 = ext_08204370(r0, r1, r2, r3);
    r0 = r5;
    r0 = ext_08204934(r0, r1, r2, r3);
    r1 = 0x06066A77u;
    r0 = 0x08338C6Cu;
    r3 = r5;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
L08205e8c:
    r0 = ext_0820c262(r0, r1, r2, r3);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L08205e92:
    r4 = *(uint32_t *)(_frame + 988);
    r5 = *(uint32_t *)(_frame + 992);
    r6 = *(uint32_t *)(_frame + 996);
    r7 = *(uint32_t *)(_frame + 1000);
    r8 = *(uint32_t *)(_frame + 1004);
    r9 = *(uint32_t *)(_frame + 1008);
    r10 = *(uint32_t *)(_frame + 1012);
    r11 = *(uint32_t *)(_frame + 1016);
    return r0;
L08205e98:
    r1 = r6 + 0x0000006Cu;
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r10;
    r0 = ext_0820c214(r0, r1, r2, r3);
    { uint64_t _s = (uint64_t)(r6) + (0x00000094u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r6) ^ _res) & ((0x00000094u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08205e28;
L08205eaa:
    { uint64_t _s = (uint64_t)(r5) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    goto L08205dc8;
L08205eae:
    r10 = r11 * r6;
    r9 = r8 + r10;
    r0 = r3;
    r2 = 0x00000007u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r9;
    r0 = ext_0820c214(r0, r1, r2, r3);
    r3 = 0x0830FE9Eu;
    if (r0 != 0) goto L08205f12;
L08205ec4:
    r3 = 0x000000FFu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r9 + 107)) = (uint8_t)r3;
    r1 = r7;
    r2 = 0x00000007u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r9;
    r0 = ext_0820c1e6(r0, r1, r2, r3);
    r0 = r10 + 0x00000007u;
    r1 = r4;
    r2 = 0x00000085u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r0 + r8;
    r0 = ext_0820c1e6(r0, r1, r2, r3);
    r1 = 0x06066ABAu;
    r0 = 0x08338C6Cu;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r6;
    r0 = ext_08309260(r0, r1, r2, r3);
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r9 + 140));
    r3 = (r3 | 0x00000003u);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r9 + 140)) = (uint16_t)r3;
    r0 = r6;
    r0 = ext_08204a68(r0, r1, r2, r3);
    r0 = r6;
    r0 = ext_082045e0(r0, r1, r2, r3);
    r0 = ext_08204370(r0, r1, r2, r3);
    r0 = r6;
    r0 = ext_08204934(r0, r1, r2, r3);
    goto L08205e8c;
L08205f12:
    { uint64_t _s = (uint64_t)(r6) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r6) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
    goto L08205dd4;
    return r0;
}

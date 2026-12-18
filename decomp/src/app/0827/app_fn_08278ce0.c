/*
 * app_fn_08278ce0 -- S865 stock function at 0x08278ce0 (ledger extent 712 bytes).
 *
 * C conversion (Task EI, 2026-12-16) -- promoted to C-semantic under
 * the no-assembly rule. Acceptance is behavioural equivalence on the
 * emulator differential runner, NOT byte identity.
 * Proof (verify_ei.py, 2026-12-16): span 712; standard seeded differential PASS (32 cases complete at the standard cap; the original is walk-shaped); generic directed corpora 77+34 compared, zero failures; bespoke corpus 9 cases, zero failures; block coverage 40/40. The bespoke corpus is the 8 steering-synthesis cases plus 1 hand-built case closing the last 2 blocks (0x08278f3e, 0x08278f82) via the entry-gate analysis named in Task EG: entry r0 != 0x40 takes the 0x08278dfe route with 0x82752bc modelled to return a fresh object; the loop-count cell and the 0x08278f2a comparison cell are the same word ([0x08278fb0] = 0x1424144c), poked to 1 for exactly one iteration; 0x8283808 modelled 0 takes 0x08278f82 (r7 becomes 1 == the cell), fp (the byte at entry r2) formed 0x10 <= 0x15 for the 0x08278eec branch, and the second 0x82752bc call modelled 0 falls through to 0x08278f3e.
 * Callees are external symbols (ext_*), resolved by the link map.
 */

#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc2e4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fc7fc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0826bd08(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082716fc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0827502c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082752bc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082757dc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08277480(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08277980(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08281a08(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08282b50(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08282cb4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08282d38(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08283798(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08283808(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0828380c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08295e68(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t app_fn_08278ce0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08278ce0;
L08278ce0:
    *(uint32_t *)(_frame + 988) = r4;
    *(uint32_t *)(_frame + 992) = r5;
    *(uint32_t *)(_frame + 996) = r6;
    *(uint32_t *)(_frame + 1000) = r7;
    *(uint32_t *)(_frame + 1004) = r8;
    *(uint32_t *)(_frame + 1008) = r9;
    *(uint32_t *)(_frame + 1012) = r10;
    *(uint32_t *)(_frame + 1016) = r11;
    *(uint32_t *)(_frame + 1020) = lr_;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1));
    *(volatile uint32_t *)((_frame + 972)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + 1));
    *(volatile uint32_t *)((_frame + 968)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + 2));
    *(volatile uint32_t *)((_frame + 964)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + 3));
    *(volatile uint32_t *)((_frame + 960)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + 4));
    *(volatile uint32_t *)((_frame + 956)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + 5));
    *(volatile uint32_t *)((_frame + 952)) = (uint32_t)r3;
    r6 = r0;
    r3 = r0;
    r4 = r1;
    r0 = 0x0830F803u;
    r1 = 0x06046950u;
    r5 = r2;
    r2 = 0x00000007u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    r0 = ext_082716fc(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r6) - (0x00000040u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000040u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08278dfe;
L08278d18:
    r0 = r4;
    r0 = ext_082752bc(r0, r1, r2, r3);
    r6 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08278db4;
L08278d24:
    r5 = 0x1424144Cu;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08278dba;
L08278d2c:
    r0 = ext_08295e68(r0, r1, r2, r3);
    r6 = r0;
    r0 = 0x1424152Cu;
    r0 = ext_082752bc(r0, r1, r2, r3);
    r7 = r0;
    if (r0 != 0) goto L08278d54;
L08278d3c:
    r2 = 0x060D8C8Bu;
    r3 = 0x00000186u;
L08278d42:
    r1 = r2 + 0x0000004Au;
    r0 = ext_081fc7fc(r0, r1, r2, r3);
    r6 = 0x03FFFFF1u;
L08278d4c:
    r0 = r6;
    r4 = *(uint32_t *)(_frame + 988);
    r5 = *(uint32_t *)(_frame + 992);
    r6 = *(uint32_t *)(_frame + 996);
    r7 = *(uint32_t *)(_frame + 1000);
    r8 = *(uint32_t *)(_frame + 1004);
    r9 = *(uint32_t *)(_frame + 1008);
    r10 = *(uint32_t *)(_frame + 1012);
    r11 = *(uint32_t *)(_frame + 1016);
    return r0;
L08278d54:
    if (r6 == 0) goto L08278d64;
L08278d56:
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r6;
    { uint64_t _s = (uint64_t)(r0) + (0x00000023u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000023u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r0 = ext_08283798(r0, r1, r2, r3);
    r3 = 0x00000031u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 24)) = (uint8_t)r3;
L08278d64:
    r0 = r4;
    r0 = ext_082752bc(r0, r1, r2, r3);
    r4 = r0;
    if (r0 != 0) goto L08278d76;
L08278d6e:
    r2 = 0x060D8CF2u;
    r3 = 0x0191u;
    goto L08278d42;
L08278d76:
    r3 = 0x142086B0u;
    r2 = 0x1388u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3)) = (uint32_t)r2;
    r3 = 0x0000A000u;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0 + 20)) = (uint16_t)r3;
    r3 = 0x01000000u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 28)) = (uint32_t)r3;
    r3 = 0x000000FFu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 34)) = (uint8_t)r3;
    r0 = 0x00000030u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08277480(r0, r1, r2, r3);
    r3 = 0x00000030u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 24)) = (uint8_t)r3;
    r1 = 0x1424152Cu;
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r4 + 0x00000023u;
    r0 = ext_08283798(r0, r1, r2, r3);
    r0 = r6;
    r0 = ext_08277980(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 4)) = (uint32_t)r3;
L08278db2:
    r6 = 0x00000000u;
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L08278db4:
    r0 = ext_082716fc(r0, r1, r2, r3);
    goto L08278d4c;
L08278dba:
    r0 = ext_082757dc(r0, r1, r2, r3);
    if (r0 == 0) goto L08278dce;
L08278dc0:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 8));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08278dce;
L08278dc6:
    r2 = 0x0000000Cu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0828380c(r0, r1, r2, r3);
L08278dce:
    r3 = 0x14241518u;
    r1 = r6;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 368));
    r0 = ext_08281a08(r0, r1, r2, r3);
    r1 = 0x00000002u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r6 + 0x00000008u;
    r0 = ext_0826bd08(r0, r1, r2, r3);
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6 + 22));
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (r0 | 0x10000000u);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6 + 20)) = (uint16_t)r4;
    r0 = (r0 | 0x000F0000u);
    r0 = ext_08282b50(r0, r1, r2, r3);
    r0 = r6;
    r0 = ext_0827502c(r0, r1, r2, r3);
    goto L08278db2;
L08278dfe:
    r7 = r5;
    r0 = r4;
    r11 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7));
    r7 += 1;
    r0 = ext_082752bc(r0, r1, r2, r3);
    r4 = r0;
    if (r0 != 0) goto L08278e20;
L08278e0e:
    r2 = 0x060D8D54u;
    r3 = 0x00000144u;
    r1 = r2 + 0x0000004Au;
    r0 = ext_081fc7fc(r0, r1, r2, r3);
    r6 = r4;
    goto L08278d4c;
L08278e20:
    r6 = r0;
    if (r7 != 0) goto L08278e34;
L08278e24:
    r2 = 0x060D8DE0u;
    r3 = 0x0149u;
    r1 = r2 + 0x0000004Au;
    r0 = r7;
    r0 = ext_081fc7fc(r0, r1, r2, r3);
L08278e34:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 1));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 20)) = (uint16_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 3));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 28)) = (uint16_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 5));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 30)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 6));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 34)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 17));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 31)) = (uint8_t)r3;
    r3 = 0x142086B0u;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 13));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3)) = (uint32_t)r2;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 18));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 66)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 19));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 32)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 20));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 110)) = (uint8_t)r3;
    r10 = r4 + 0x00000023u;
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { uint64_t _s = (uint64_t)(r5) + (0x00000007u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000007u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    r0 = r10;
    r0 = ext_08283798(r0, r1, r2, r3);
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 66));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 34));
    *(volatile uint32_t *)((_frame + 968)) = (uint32_t)r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 31));
    *(volatile uint32_t *)((_frame + 964)) = (uint32_t)r2;
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 20));
    *(volatile uint32_t *)((_frame + 960)) = (uint32_t)r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 30));
    *(volatile uint32_t *)((_frame + 956)) = (uint32_t)r2;
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 28));
    r1 = 0x06046B2Au;
    r0 = 0x0830F803u;
    *(volatile uint32_t *)((_frame + 952)) = (uint32_t)r2;
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    r0 = 0x00000040u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08277480(r0, r1, r2, r3);
    r7 = 0x00000000u;
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = 0x00000061u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r9 = 0x1424144Cu;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 24)) = (uint8_t)r3;
    r8 = r7;
L08278eac:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r9));
    { int64_t _d = (int64_t)(r8) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (r3)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fC) goto L08278f62;
L08278eb4:
    r9 = 0x100F0000u;
    r1 = 0x0827898Du;
    r0 = r9;
    r0 = ext_08282d38(r0, r1, r2, r3);
    r8 = r0;
    if (r0 == 0) goto L08278ee8;
L08278ec4:
    *(volatile uint32_t *)((_frame + 960)) = (uint32_t)r4;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 22));
    r1 = 0x060468CCu;
    r3 = (r3 | r9);
    *(volatile uint32_t *)((_frame + 956)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 8));
    *(volatile uint32_t *)((_frame + 952)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 4));
    r0 = 0x0830F803u;
    r2 = 0x00000004u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 22));
    r0 = (r0 | r9);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8 + 4)) = r0;
    *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r8 + 4)) + 4) = r4;
L08278ee8:
    { int64_t _d = (int64_t)(r11) - (0x00000015u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r11) ^ (0x00000015u)) & ((r11) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L08278f2a;
L08278eee:
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082757dc(r0, r1, r2, r3);
    r8 = r0;
    if (r0 != 0) goto L08278f06;
L08278ef8:
    r2 = 0x060D8E33u;
    r3 = 0x00000168u;
    r1 = r2 + 0x0000004Au;
    r0 = ext_081fc7fc(r0, r1, r2, r3);
L08278f06:
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8)) = (uint32_t)r4;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 21));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r8 + 4)) = (uint16_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 23));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + 6)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 24));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + 7)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 25));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + 8)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 26));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + 9)) = (uint8_t)r3;
L08278f2a:
    r3 = 0x1424144Cu;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    { int64_t _d = (int64_t)(r7) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (r3)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08278d4c;
L08278f34:
    r0 = 0x1424152Cu;
    r0 = ext_082752bc(r0, r1, r2, r3);
    r4 = r0;
    if (r0 != 0) goto L08278f98;
L08278f3e:
    r2 = 0x060D8EAFu;
    r3 = 0x000001B8u;
    r1 = r2 + 0x0000004Au;
    r0 = ext_081fc7fc(r0, r1, r2, r3);
L08278f4c:
    r0 = 0x14241460u;
    r0 = ext_08277980(r0, r1, r2, r3);
    r3 = 0x08274F8Du;
    r0 = 0x1000FFFFu;
    r2 = 0x1388u;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08282cb4(r0, r1, r2, r3);
    goto L08278db4;
L08278f62:
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r9 + 16));
    r3 = r8 << (0x00000003u & 0xFFu);
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r1 + sh_lsl(r8, 3u);
    r0 = r10;
    *(volatile uint32_t *)((_frame + 980)) = (uint32_t)r3;
    r0 = ext_08283808(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)((_frame + 980));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r9 + 16));
    r3 = r3 + r2;
    if (r0 != 0) goto L08278f8c;
L08278f82:
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 6));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 22)) = (uint16_t)r2;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 6)) = (uint16_t)r0;
L08278f88:
    { uint64_t _s = (uint64_t)(r7) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r7) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = _res;
    goto L08278f92;
L08278f8c:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 6));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08278f88;
L08278f92:
    r8 = r8 + 0x00000001u;
    goto L08278eac;
L08278f98:
    r1 = 0x14241460u;
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { uint64_t _s = (uint64_t)(r0) + (0x00000023u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000023u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r0 = ext_08283798(r0, r1, r2, r3);
    r3 = 0x00000041u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 24)) = (uint8_t)r3;
    goto L08278f4c;
    return r0;
}

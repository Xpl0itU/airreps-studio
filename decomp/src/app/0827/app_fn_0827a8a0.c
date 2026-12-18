/*
 * app_fn_0827a8a0 -- S865 stock function at 0x0827a8a0 (ledger extent 258 bytes).
 *
 * C conversion (Task DP, 2026-12-15) -- promoted to C-semantic under
 * the no-assembly rule. Acceptance is behavioural equivalence on the
 * emulator differential runner, NOT byte identity.
 * Proof (verify_dp.py, 2026-12-15): standard 128-case seeded differential PASS (Task DO); generic directed corpus re-run at a 300,000-instruction cap: 145 compared cases, zero failures; bespoke valid-object corpus (8 cases: type-4 byte dispatch incl. the callee-unlink paths, type-2 bit-1 scan, loop-B callee-compare exit) zero failures; block coverage 31/31. The bespoke corpus aliases the head struct onto its first node (node at head+4) so the modelled callee unlink writes, which can only target AAPCS argument registers, land on the head pointer the loop reloads. DO's reported candidate non-return was a harness artefact, root-caused in DP: the directed runner's 40,000-instruction cap sits just above the originals' cyclic-walk completion counts (36,520 and 39,159 instructions) while the sim-backend candidates need ~1.6x the instructions per walk iteration (57,976 and 59,658). At a 300,000 cap both candidates complete every case with identical results; no translation divergence exists. 
 * Callees are external symbols (ext_*), resolved by the link map.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc2e4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0827a170(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0827a87c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0827c2b0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0827c688(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0827c6e8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0827c750(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08281c04(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t app_fn_0827a8a0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0827a8a0;
L0827a8a0:
    *(uint32_t *)(_frame + 1004) = r4;
    *(uint32_t *)(_frame + 1008) = r5;
    *(uint32_t *)(_frame + 1012) = r6;
    *(uint32_t *)(_frame + 1016) = r7;
    *(uint32_t *)(_frame + 1020) = lr_;
    r5 = r0;
    *(volatile uint32_t *)((_frame + 988)) = (uint32_t)r1;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0 + 20));
    *(volatile uint32_t *)((_frame + 984)) = (uint32_t)r3;
    r6 = r1;
    r3 = r0;
    r1 = 0x0603FE0Au;
    r0 = 0x0830F7B7u;
    r2 = 0x00000003u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 20));
    { int64_t _d = (int64_t)(r3) - (0x00000004u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000004u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0827a90c;
L0827a8c0:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 60));
    if (r3 == 0) goto L0827a8cc;
L0827a8c4:
    r0 = r5 + 0x00000038u;
    r0 = ext_08281c04(r0, r1, r2, r3);
L0827a8cc:
    r0 = r5;
    r4 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    r0 = ext_0827a87c(r0, r1, r2, r3);
L0827a8d4:
    if (r4 != 0) goto L0827a8da;
L0827a8d6:
    r4 = *(uint32_t *)(_frame + 1004);
    r5 = *(uint32_t *)(_frame + 1008);
    r6 = *(uint32_t *)(_frame + 1012);
    r7 = *(uint32_t *)(_frame + 1016);
    return r0;
L0827a8da:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 30));
    { int64_t _d = (int64_t)(r3) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000003u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L0827a8ec;
L0827a8e0:
    r1 = r6;
    r0 = r4;
    r0 = ext_0827c750(r0, r1, r2, r3);
L0827a8e8:
    r4 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    goto L0827a8d4;
L0827a8ec:
    if (r3 != 0) goto L0827a902;
L0827a8ee:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 20));
    r7 = sh_lsl(r3, 0x0000001Fu);
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L0827a902;
L0827a8f4:
    r7 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4));
    r0 = r4;
    r1 = r6;
    r0 = ext_0827c688(r0, r1, r2, r3);
    r4 = r7;
    goto L0827a8d4;
L0827a902:
    r1 = r6;
    r0 = r4;
    r0 = ext_0827c6e8(r0, r1, r2, r3);
    goto L0827a8e8;
L0827a90c:
    { int64_t _d = (int64_t)(r3) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000002u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    if (fZ) goto L0827a954;
L0827a912:
    r6 = 0x03FFFFF2u;
L0827a914:
    { int64_t _d = (int64_t)(r4) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000000u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0827a8d6;
L0827a918:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 20));
    r7 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4));
    r2 = (r3 & 0x00000002u);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0827a95e;
L0827a922:
    r3 = (r3 & ~0x00000002u);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 20)) = (uint16_t)r3;
    r3 = (uint32_t)(int32_t)(*(volatile int16_t *)(((uint8_t *)(uintptr_t)r5 + 20)));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fN == fV)) goto L0827a93a;
L0827a930:
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000030u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0827a934:
    r0 = r4;
    r0 = ext_0827c2b0(r0, r1, r2, r3);
L0827a93a:
    r4 = r7;
    goto L0827a914;
L0827a93e:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 20));
    r0 = sh_lsl(r3, 0x0000001Eu);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L0827a95a;
L0827a944:
    r3 = (r3 & ~0x00000002u);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 20)) = (uint16_t)r3;
    r0 = r4;
    r1 = r6;
    r0 = ext_0827c6e8(r0, r1, r2, r3);
    r4 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 4));
L0827a954:
    { int64_t _d = (int64_t)(r4) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000000u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0827a93e;
L0827a958:
    goto L0827a8d6;
L0827a95a:
    r4 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4));
    goto L0827a954;
L0827a95e:
    r1 = sh_lsl(r3, 0x0000001Du);
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L0827a93a;
L0827a962:
    r3 = (r3 & ~0x00000004u);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 20)) = (uint16_t)r3;
    r0 = r4;
    *(volatile uint32_t *)((_frame + 996)) = (uint32_t)r2;
    r0 = ext_0827a170(r0, r1, r2, r3);
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 20));
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0 + 16));
    r2 = *(volatile uint32_t *)((_frame + 996));
    { int64_t _d = (int64_t)(r1) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (r3)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fC) goto L0827a97e;
L0827a97a:
    r1 = 0x00000034u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0827a934;
L0827a97e:
    r1 = 0x00000035u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r4;
    r0 = ext_0827c2b0(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (r6);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (r6)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0827a93a;
L0827a98a:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 20));
    r3 = (r3 | 0x00000002u);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 20)) = (uint16_t)r3;
    r3 = 0x0827C4D5u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 8)) = (uint32_t)r3;
    { uint64_t _s = (uint64_t)(r4) + (0x00000004u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000004u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r4 = *(uint32_t *)(_frame + 1004);
    r5 = *(uint32_t *)(_frame + 1008);
    r6 = *(uint32_t *)(_frame + 1012);
    r7 = *(uint32_t *)(_frame + 1016);
    lr_ = *(uint32_t *)(_frame + 1020);
    return r0;
    return r0;
}

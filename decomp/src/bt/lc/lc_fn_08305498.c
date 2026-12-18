/*
 * lc_fn_08305498 -- S865 stock function at 0x08305498 (ledger extent 520 bytes).
 *
 * C conversion (Task DR, 2026-12-15) -- promoted to C-semantic under
 * the no-assembly rule. Acceptance is behavioural equivalence on the
 * emulator differential runner, NOT byte identity.
 * Proof (verify_dr.py, 2026-12-15): span 520; standard 128-case seeded differential PASS; generic directed corpora 148/96 compared, zero failures; bespoke corpus (10 cases: calendar decomposition: state pointer poked through its pool global (0x14208d8c); the 64-bit bound compare at 0x08305528 steered by the hi/lo field split; the month-rollover cluster reached with the seconds field [a0+0x28] = 3600 driving the hour field negative, day counter 1, month indices 0/3 and a year sweep) zero failures; block coverage 45/45.
 * Callees are external symbols (ext_*), resolved by the link map.
 */

#include <stdint.h>
#include <stddef.h>

uint32_t ext_0830679c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083068ec(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083068f8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08306904(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083079d8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083079e0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083096b0(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t lc_fn_08305498(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08305498;
L08305498:
    *(uint32_t *)(_frame + 1008) = r3;
    *(uint32_t *)(_frame + 1012) = r4;
    *(uint32_t *)(_frame + 1016) = r5;
    *(uint32_t *)(_frame + 1020) = lr_;
    r3 = 0x14208D8Cu;
    r5 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 60));
    r4 = r0;
    if (r3 != 0) goto L083054ac;
L083054a4:
    r0 = 0x00000024u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_083096b0(r0, r1, r2, r3);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 60)) = (uint32_t)r0;
L083054ac:
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 60));
    r0 = r4;
    r3 = *(uint32_t *)(_frame + 1008);
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    lr_ = *(uint32_t *)(_frame + 1020);
    goto L083054bc;
L083054bc:
    *(uint32_t *)(_frame + 992) = r0;
    *(uint32_t *)(_frame + 996) = r1;
    *(uint32_t *)(_frame + 1000) = r4;
    *(uint32_t *)(_frame + 1004) = r5;
    *(uint32_t *)(_frame + 1008) = r6;
    *(uint32_t *)(_frame + 1012) = r7;
    *(uint32_t *)(_frame + 1016) = r8;
    *(uint32_t *)(_frame + 1020) = lr_;
    r7 = r0;
    *(volatile uint32_t *)((_frame + 996)) = (uint32_t)r1;
    r0 = ext_083079d8(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)((_frame + 996));
    r8 = r0;
    r0 = r7;
    r0 = ext_083079e0(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 20));
    r2 = sh_lsl(r3, 0x0000001Eu);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r4 = r0;
    r6 = r3 + 0x0000076Cu;
    if (!fZ) goto L083054ea;
L083054de:
    r2 = 0x00000064u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = (uint32_t)(r2 == 0 ? 0 : ((int32_t)r6 == (-2147483647 - 1) && (int32_t)r2 == -1) ? (-2147483647 - 1) : (int32_t)r6 / (int32_t)r2);
    r3 = r6 - r2 * r3;
    if (r3 != 0) goto L0830554a;
L083054ea:
    r3 = 0x00000190u;
    r5 = (uint32_t)(r3 == 0 ? 0 : ((int32_t)r6 == (-2147483647 - 1) && (int32_t)r3 == -1) ? (-2147483647 - 1) : (int32_t)r6 / (int32_t)r3);
    r5 = r6 - r3 * r5;
    r5 = r5 ? (uint32_t)__builtin_clz(r5) : 32u;
    r5 = sh_lsr(r5, 0x00000005u);
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
L083054fc:
    r3 = 0x08338664u;
    r2 = 0x00000030u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = r2 * r5 + r3;
    r0 = ext_083068ec(r0, r1, r2, r3);
    r0 = ext_08306904(r0, r1, r2, r3);
    r3 = 0x14247C2Cu;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    if (r3 == 0) goto L08305568;
L08305512:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8 + 4));
    { int64_t _d = (int64_t)(r3) - (r6);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r6)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0830554e;
L0830551a:
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8));
    r6 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7));
    r7 = *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r7)) + 4);
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8 + 32));
    r3 = *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r8 + 32)) + 4);
    if (r1 != 0) goto L0830555e;
L08305528:
    { int64_t _d = (int64_t)(r6) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (r2)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { int64_t _d = (int64_t)(r7) - (r3) - (1 - fC);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (r3)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    if ((fN == fV)) goto L08305578;
L08305530:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8 + 72));
    r3 = *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r8 + 72)) + 4);
    { int64_t _d = (int64_t)(r6) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (r2)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { int64_t _d = (int64_t)(r7) - (r3) - (1 - fC);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (r3)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    _itfN = fN; _itfZ = fZ; _itfC = fC; _itfV = fV;
    if ((_itfN != _itfV)) {
        r3 = 0x00000001u;
    }
    if ((_itfN == _itfV)) {
        r3 = 0x00000000u;
    }
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 32)) = (uint32_t)r3;
    if ((fN != fV)) goto L0830557c;
L08305544:
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8 + 40));
    goto L08305580;
L0830554a:
    r5 = 0x00000001u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L083054fc;
L0830554e:
    r0 = r6;
    r0 = ext_0830679c(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0830551a;
L08305558:
    r3 = 0xFFFFFFFFu;
    goto L08305568;
L0830555e:
    { int64_t _d = (int64_t)(r6) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (r2)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { int64_t _d = (int64_t)(r7) - (r3) - (1 - fC);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (r3)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    if ((fN == fV)) goto L0830556c;
L08305566:
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L08305568:
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 32)) = (uint32_t)r3;
    goto L08305544;
L0830556c:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8 + 72));
    r3 = *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r8 + 72)) + 4);
    { int64_t _d = (int64_t)(r6) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (r2)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { int64_t _d = (int64_t)(r7) - (r3) - (1 - fC);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (r3)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    if ((fN == fV)) goto L08305566;
L08305578:
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 32)) = (uint32_t)r3;
L0830557c:
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8 + 80));
L08305580:
    r3 = 0x00000E10u;
    r0 = 0x0000003Cu;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = (uint32_t)(r3 == 0 ? 0 : ((int32_t)r1 == (-2147483647 - 1) && (int32_t)r3 == -1) ? (-2147483647 - 1) : (int32_t)r1 / (int32_t)r3);
    r3 = r1 - r3 * r6;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    r2 = (uint32_t)(r0 == 0 ? 0 : ((int32_t)r3 == (-2147483647 - 1) && (int32_t)r0 == -1) ? (-2147483647 - 1) : (int32_t)r3 / (int32_t)r0);
    r0 = r3 - r0 * r2;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4));
    { int64_t _d = (int64_t)(r1) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (r2)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 8));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 4)) = (uint32_t)r1;
    { int64_t _d = (int64_t)(r3) - (r0);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r0)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    { int64_t _d = (int64_t)(r2) - (r6);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r6)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    { int64_t _d = (int64_t)(r3) - (0x0000003Bu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x0000003Bu)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4)) = (uint32_t)r3;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 8)) = (uint32_t)r2;
    if ((fZ || (fN != fV))) goto L08305618;
L083055ac:
    { uint64_t _s = (uint64_t)(r1) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r1) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 4)) = (uint32_t)r1;
    { int64_t _d = (int64_t)(r3) - (0x0000003Cu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x0000003Cu)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
L083055b2:
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4)) = (uint32_t)r3;
L083055b4:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    { int64_t _d = (int64_t)(r3) - (0x0000003Bu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x0000003Bu)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fZ || (fN != fV))) goto L08305624;
L083055ba:
    { uint64_t _s = (uint64_t)(r2) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r2) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 8)) = (uint32_t)r2;
    { int64_t _d = (int64_t)(r3) - (0x0000003Cu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x0000003Cu)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
L083055c0:
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 4)) = (uint32_t)r3;
L083055c2:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 8));
    { int64_t _d = (int64_t)(r3) - (0x00000017u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000017u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fZ || (fN != fV))) goto L08305630;
L083055c8:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 28));
    { uint64_t _s = (uint64_t)(r2) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r2) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 28)) = (uint32_t)r2;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 24));
    { uint64_t _s = (uint64_t)(r2) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r2) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    { int64_t _d = (int64_t)(r2) - (0x00000006u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000006u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    _itfN = fN; _itfZ = fZ; _itfC = fC; _itfV = fV;
    if ((!_itfZ && (_itfN == _itfV))) {
        r2 = 0x00000000u;
    }
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 24)) = (uint32_t)r2;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 12));
    { int64_t _d = (int64_t)(r3) - (0x00000018u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000018u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    { uint64_t _s = (uint64_t)(r2) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r2) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 8)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 16));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 12)) = (uint32_t)r2;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + (r3 << 2)));
    { int64_t _d = (int64_t)(r2) - (r1);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r1)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fZ || (fN != fV))) goto L0830560c;
L083055ee:
    { int64_t _d = (int64_t)(r3) - (0x0000000Bu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x0000000Bu)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = r2 - r1;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 12)) = (uint32_t)r2;
    r2 = r3 + 0x00000001u;
    _itfN = fN; _itfZ = fZ; _itfC = fC; _itfV = fV;
    if (_itfZ) {
        r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 20));
    }
    if (!_itfZ) {
        *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 16)) = (uint32_t)r2;
    }
    if (_itfZ) {
        r2 = 0x00000000u;
    }
    if (_itfZ) {
        r3 = r3 + 0x00000001u;
    }
    _itfN = fN; _itfZ = fZ; _itfC = fC; _itfV = fV;
    if (_itfZ) {
        *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 16)) = (uint32_t)r2;
    }
    if (_itfZ) {
        *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 20)) = (uint32_t)r3;
    }
    if (_itfZ) {
        *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 28)) = (uint32_t)r2;
    }
L0830560c:
    r0 = ext_083068f8(r0, r1, r2, r3);
    r0 = r4;
    r4 = *(uint32_t *)(_frame + 1000);
    r5 = *(uint32_t *)(_frame + 1004);
    r6 = *(uint32_t *)(_frame + 1008);
    r7 = *(uint32_t *)(_frame + 1012);
    r8 = *(uint32_t *)(_frame + 1016);
    return r0;
L08305618:
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fN == fV)) goto L083055b4;
L0830561c:
    { int64_t _d = (int64_t)(r1) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000001u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 4)) = (uint32_t)r1;
    { uint64_t _s = (uint64_t)(r3) + (0x0000003Cu);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x0000003Cu) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    goto L083055b2;
L08305624:
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fN == fV)) goto L083055c2;
L08305628:
    { int64_t _d = (int64_t)(r2) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000001u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 8)) = (uint32_t)r2;
    { uint64_t _s = (uint64_t)(r3) + (0x0000003Cu);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x0000003Cu) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    goto L083055c0;
L08305630:
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fN == fV)) goto L0830560c;
L08305634:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 28));
    { int64_t _d = (int64_t)(r2) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000001u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 28)) = (uint32_t)r2;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 24));
    { int64_t _d = (int64_t)(r2) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000001u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    _itfN = fN; _itfZ = fZ; _itfC = fC; _itfV = fV;
    if (_itfN) {
        r2 = 0x00000006u;
    }
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 24)) = (uint32_t)r2;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 12));
    { uint64_t _s = (uint64_t)(r3) + (0x00000018u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000018u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    { int64_t _d = (int64_t)(r2) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000001u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 12)) = (uint32_t)r2;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 8)) = (uint32_t)r3;
    { int64_t _d = (int64_t)(r2) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000000u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0830560c;
L08305652:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 16));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    if (fN) goto L08305664;
L08305658:
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 16)) = (uint32_t)r3;
L0830565a:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 16));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + (r3 << 2)));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 12)) = (uint32_t)r3;
    goto L0830560c;
L08305664:
    r3 = 0x0000000Bu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 16)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 20));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 20)) = (uint32_t)r2;
    r2 = r3 + 0x0000076Bu;
    r3 = sh_lsl(r2, 0x0000001Eu);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fZ) goto L08305682;
L08305676:
    r1 = 0x00000064u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = (uint32_t)(r1 == 0 ? 0 : ((int32_t)r2 == (-2147483647 - 1) && (int32_t)r1 == -1) ? (-2147483647 - 1) : (int32_t)r2 / (int32_t)r1);
    r3 = r2 - r1 * r3;
    if (r3 != 0) goto L0830569c;
L08305682:
    r1 = 0x00000190u;
    r3 = (uint32_t)(r1 == 0 ? 0 : ((int32_t)r2 == (-2147483647 - 1) && (int32_t)r1 == -1) ? (-2147483647 - 1) : (int32_t)r2 / (int32_t)r1);
    r3 = r2 - r1 * r3;
    r3 = r3 ? (uint32_t)__builtin_clz(r3) : 32u;
    r3 = sh_lsr(r3, 0x00000005u);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
L08305694:
    r3 = r3 + 0x0000016Cu;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 28)) = (uint32_t)r3;
    goto L0830565a;
L0830569c:
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08305694;
    return r0;
}

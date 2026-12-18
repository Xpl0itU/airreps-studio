/*
 * lc_fn_082ec3b8 -- S865 stock function at 0x082ec3b8.
 *
 * C conversion (Task EY, 2026-12-18) -- promoted to C-semantic under
 * the no-assembly rule. Acceptance is behavioural equivalence on the
 * emulator differential runner, NOT byte identity.
 * Proof (verify_ej.py, full chain, 2026-12-18): standard seeded differential PASS; generic directed corpora 55+25 compared, zero failures; bespoke 2 compared, zero failures (1 recovered CQ case, coverage-only, + 2 hand cases); block coverage 19/19.
 * The record sat at 15/19 through Tasks EW/EX: the four residual blocks are the bodies of the four late loops, gated on counts formed from the caller-frame stack arguments and the entry struct first word (N2 = [r0]>>2; B = (arg5+3)>>2, arg5 the [SP0] stack argument): loop B needs B >= 1, loop C needs 1 <= B < N2, loops D/E need N2 >= 1. The seeded corpora never form that combination (the stack arguments are seeded independently of [r0]). The hand cases in verify_ej.py (HAND 0x082ec3b8) form it directly ([OBJ] = 16/32, arg5 = 5/9, arg6 = 0, arg7 = 1; stack-argument pokes split into frame pokes, the record being FP-declared).
 * Callees are external symbols (ext_*), resolved by the link map.
 */

#include <stdint.h>
#include <stddef.h>

uint32_t ext_082eb780(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t lc_fn_082ec3b8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082ec3b8;
L082ec3b8:
    *(uint32_t *)(_frame + 988) = r4;
    *(uint32_t *)(_frame + 992) = r5;
    *(uint32_t *)(_frame + 996) = r6;
    *(uint32_t *)(_frame + 1000) = r7;
    *(uint32_t *)(_frame + 1004) = r8;
    *(uint32_t *)(_frame + 1008) = r9;
    *(uint32_t *)(_frame + 1012) = r10;
    *(uint32_t *)(_frame + 1016) = r11;
    *(uint32_t *)(_frame + 1020) = lr_;
    *(volatile uint32_t *)((_frame + 964)) = (uint32_t)r2;
    r2 = *(volatile uint32_t *)((_frame + 1028));
    *(volatile uint32_t *)((_frame + 952)) = (uint32_t)r3;
    { uint64_t _s = (uint64_t)(r2) + (0x00000002u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r2) ^ _res) & ((0x00000002u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + (r3 << 2)));
    *(volatile uint32_t *)((_frame + 956)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 8));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    *(volatile uint32_t *)((_frame + 968)) = (uint32_t)r3;
    r3 = 0x142466ACu;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    *(volatile uint32_t *)((_frame + 972)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)((_frame + 956));
    r3 = (uint32_t)(int32_t)(*(volatile int16_t *)(((uint8_t *)(uintptr_t)r3 + 4)));
    *(volatile uint32_t *)((_frame + 960)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0));
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 24));
    *(volatile uint32_t *)((_frame + 948)) = (uint32_t)r0;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082ec3e8:
    r4 = sh_asr(r3, 0x00000001u);
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    { int64_t _d = (int64_t)(r0) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (r2)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 932)) = (uint32_t)r4;
    if ((fN != fV)) goto L082ec540;
L082ec3f2:
    r3 = sh_asr(r3, 0x00000002u);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    *(volatile uint32_t *)((_frame + 940)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)((_frame + 972));
    r5 = *(volatile uint32_t *)((_frame + 932));
    { int64_t _d = (int64_t)(0x00000000u) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((0x00000000u) ^ (r3)) & ((0x00000000u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = _res;
    r7 = (r7 & 0x00000003u);
    r3 = r3 + r7;
    *(volatile uint32_t *)((_frame + 944)) = (uint32_t)r3;
    r3 = sh_lsl(r4, 0x00000002u);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    *(volatile uint32_t *)((_frame + 976)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)((_frame + 944));
    r2 = r3 + sh_lsl(r4, 2u);
    { int64_t _d = (int64_t)(0x00000000u) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((0x00000000u) ^ (r2)) & ((0x00000000u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r3 = (r3 & 0x00000007u);
    { uint64_t _s = (uint64_t)(r2) + (r3);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r2) ^ _res) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r2 = *(volatile uint32_t *)((_frame + 940));
    *(volatile uint32_t *)((_frame + 936)) = (uint32_t)r3;
    r2 = r3 + sh_lsl(r2, 3u);
    r3 = 0x142466ACu;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3)) = (uint32_t)r2;
    r3 = *(volatile uint32_t *)((_frame + 1024));
    r3 = sh_asr(r3, 0x00000001u);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r2 = r3 + 0x40000000u;
    { int64_t _d = (int64_t)(r2) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000001u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    r2 = r2 + r4;
    r0 = r1 + sh_lsl(r3, 2u);
    r1 = r1 + sh_lsl(r2, 2u);
    r2 = *(volatile uint32_t *)((_frame + 952));
    r7 = r1;
    lr_ = r2 + sh_lsl(r3, 1u);
    r2 = *(volatile uint32_t *)((_frame + 1024));
    r3 = lr_ - 0x00000002u;
    { uint64_t _s = (uint64_t)(r2) + (0x00000003u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r2) ^ _res) & ((0x00000003u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    r2 = ~0x00000003u;
    r8 = r2 * r5;
    r5 = 0x00000000u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = *(volatile uint32_t *)((_frame + 932));
    r4 = sh_asr(r4, 0x00000002u);
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r9 = r0 + sh_lsl(r2, 2u);
    r2 = *(volatile uint32_t *)((_frame + 944));
    { uint64_t _s = (uint64_t)(r2) + (0x00000004u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r2) ^ _res) & ((0x00000004u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    *(volatile uint32_t *)((_frame + 980)) = (uint32_t)r2;
L082ec45e:
    { int64_t _d = (int64_t)(r4) - (r5);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (r5)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r3 - 0x00000004u;
    if ((!fZ && (fN == fV))) goto L082ec550;
L082ec466:
    r3 = *(volatile uint32_t *)((_frame + 944));
    r2 = (r4 & ~sh_asr(r4, 31u));
    r7 = r3 + sh_lsl(r2, 3u);
    r6 = ~0x00000007u;
    r3 = *(volatile uint32_t *)((_frame + 1024));
    r5 = *(volatile uint32_t *)((_frame + 952));
    r3 = r3 + 0x80000000u;
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r10 = r5 + sh_lsl(r3, 1u);
    r5 = 0x00000000u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r6 * r2 + r1;
    r3 = *(volatile uint32_t *)((_frame + 940));
    r0 = r0 + sh_lsl(r2, 3u);
    { int64_t _d = (int64_t)(r3) - (r4);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r4)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    lr_ = r7 + 0x00000004u;
L082ec494:
    r12 = r2 + r5;
    { int64_t _d = (int64_t)(r4) - (r12);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (r12)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fZ && (fN == fV))) goto L082ec5e6;
L082ec49e:
    { int64_t _d = (int64_t)(r4) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (r2)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = r4 - r2;
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((fN == fV)) {
        r9 = r5;
    }
    if ((fN != fV)) {
        r9 = 0x00000000u;
    }
    r9 = r9 + r2;
    r2 = ~0x00000007u;
    r4 = r5 << (0x00000003u & 0xFFu);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((fN != fV)) {
        r4 = 0x00000000u;
    }
    r5 = r2 * r5;
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((fN != fV)) {
        r5 = 0x00000000u;
    }
    r3 = r10;
    r6 = 0x00000000u;
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r0 + r4;
    r1 = r1 + r5;
    r4 = r4 + r7;
    r12 = r0 + r8;
L082ec4d0:
    r5 = *(volatile uint32_t *)((_frame + 940));
    r2 = r9 + r6;
    { int64_t _d = (int64_t)(r5) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (r2)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = r4 + 0x00000008u;
    r3 = r3 - 0x00000004u;
    if ((!fZ && (fN == fV))) goto L082ec5fe;
L082ec4e4:
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = *(volatile uint32_t *)((_frame + 968));
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = sh_lsl(r0, r3);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r7 = *(volatile uint32_t *)((_frame + 944));
    r3 = *(volatile uint32_t *)((uint8_t *)((_frame + 944)) + 4);
    r3 = r3 + sh_lsl(r5, 1u);
    r9 = r3;
    r0 = sh_asr(r0, 0x00000001u);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    *(volatile uint32_t *)((_frame + 944)) = (uint32_t)r3;
L082ec4fa:
    r3 = *(volatile uint32_t *)((_frame + 940));
    { uint64_t _s = (uint64_t)(r7) + (0x00000008u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r7) ^ _res) & ((0x00000008u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = _res;
    { int64_t _d = (int64_t)(r4) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (r3)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fN != fV)) goto L082ec682;
L082ec504:
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = *(volatile uint32_t *)((_frame + 936));
    r0 = *(volatile uint32_t *)((_frame + 956));
    r0 = ext_082eb780(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)((_frame + 932));
    r2 = *(volatile uint32_t *)((_frame + 1032));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r3 = r2 * r3;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = *(volatile uint32_t *)((_frame + 964));
    r3 = r2 + sh_lsl(r3, 2u);
    r2 = *(volatile uint32_t *)((_frame + 1032));
    r8 = r2 << (0x00000003u & 0xFFu);
    r2 = *(volatile uint32_t *)((_frame + 936));
    r9 = 0x00000000u - r8;
    r10 = r2 + 0x00000004u;
L082ec52c:
    r2 = *(volatile uint32_t *)((_frame + 940));
    { int64_t _d = (int64_t)(r4) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (r2)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fN != fV)) goto L082ec724;
L082ec534:
    r3 = 0x142466ACu;
    r2 = *(volatile uint32_t *)((_frame + 972));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3)) = (uint32_t)r2;
    r4 = *(uint32_t *)(_frame + 988);
    r5 = *(uint32_t *)(_frame + 992);
    r6 = *(uint32_t *)(_frame + 996);
    r7 = *(uint32_t *)(_frame + 1000);
    r8 = *(uint32_t *)(_frame + 1004);
    r9 = *(uint32_t *)(_frame + 1008);
    r10 = *(uint32_t *)(_frame + 1012);
    r11 = *(uint32_t *)(_frame + 1016);
    return r0;
L082ec540:
    r3 = *(volatile uint32_t *)((_frame + 948));
    r4 = *(volatile uint32_t *)((_frame + 932));
    { uint64_t _s = (uint64_t)(r0) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r3 = r3 + sh_lsl(r4, 1u);
    *(volatile uint32_t *)((_frame + 948)) = (uint32_t)r3;
    r3 = r4;
    goto L082ec3e8;
L082ec550:
    r10 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r9 + (r5 << 3)));
    r2 = (uint32_t)(int32_t)(*(volatile int16_t *)(((uint8_t *)(uintptr_t)r3 + 4)));
    r12 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7));
    r6 = (uint32_t)(int32_t)(*(volatile int16_t *)(((uint8_t *)(uintptr_t)lr_ + (r5 << 2))));
    r11 = (uint32_t)((int32_t)r10 >> (0x00000010u & 0xFFu));
    r10 = r10 & 0xFFFFu;
    r11 = r2 * r11;
    r10 = r2 * r10;
    r2 = (uint32_t)((int32_t)r12 >> (0x00000010u & 0xFFu));
    r12 = r12 & 0xFFFFu;
    r12 = r6 * r12;
    r2 = r6 * r2;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r10 = (uint32_t)((int32_t)r10 >> (0x0000000Fu & 0xFFu));
    r12 = (uint32_t)((int32_t)r12 >> (0x0000000Fu & 0xFFu));
    r11 = r10 + sh_lsl(r11, 1u);
    r6 = *(volatile uint32_t *)((_frame + 944));
    r12 = r12 + sh_lsl(r2, 1u);
    r2 = r11 + r12;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + (r5 << 3))) = (uint32_t)r2;
    r10 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + (r5 << 3)));
    r2 = (uint32_t)(int32_t)(*(volatile int16_t *)(((uint8_t *)(uintptr_t)lr_ + (r5 << 2))));
    r12 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + r8));
    r6 = (uint32_t)(int32_t)(*(volatile int16_t *)(((uint8_t *)(uintptr_t)r3 + 4)));
    r11 = (uint32_t)((int32_t)r10 >> (0x00000010u & 0xFFu));
    r10 = r10 & 0xFFFFu;
    r11 = r2 * r11;
    r10 = r2 * r10;
    r2 = (uint32_t)((int32_t)r12 >> (0x00000010u & 0xFFu));
    r12 = r12 & 0xFFFFu;
    r12 = r6 * r12;
    r2 = r6 * r2;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r10 = (uint32_t)((int32_t)r10 >> (0x0000000Fu & 0xFFu));
    r12 = (uint32_t)((int32_t)r12 >> (0x0000000Fu & 0xFFu));
    r6 = *(volatile uint32_t *)((_frame + 980));
    r11 = r10 + sh_lsl(r11, 1u);
    r12 = r12 + sh_lsl(r2, 1u);
    r2 = r11 - r12;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + (r5 << 3))) = (uint32_t)r2;
    { int64_t _d = (int64_t)(r7) - (0x00000008u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000008u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = _res;
    { uint64_t _s = (uint64_t)(r5) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    goto L082ec45e;
L082ec5e6:
    r12 = r6 * r5;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + r12));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + (r5 << 3))) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + (r5 << 3)));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)lr_ + (r5 << 3))) = (uint32_t)r3;
    { uint64_t _s = (uint64_t)(r5) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    goto L082ec494;
L082ec5fe:
    lr_ = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1));
    r5 = *(volatile uint32_t *)((_frame + 952));
    r2 = (uint32_t)(int32_t)(*(volatile int16_t *)(((uint8_t *)(uintptr_t)r3 + 4)));
    r7 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r12 + (r6 << 3)));
    r5 = (uint32_t)(int32_t)(*(volatile int16_t *)(((uint8_t *)(uintptr_t)r5 + (r6 << 2))));
    r8 = (uint32_t)((int32_t)lr_ >> (0x00000010u & 0xFFu));
    lr_ = lr_ & 0xFFFFu;
    r8 = r2 * r8;
    lr_ = r2 * lr_;
    r2 = sh_asr(r7, 0x00000010u);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r7 = r7 & 0xFFFFu;
    r7 = r5 * r7;
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = r5 * r2;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    lr_ = (uint32_t)((int32_t)lr_ >> (0x0000000Fu & 0xFFu));
    r7 = sh_asr(r7, 0x0000000Fu);
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r8 = lr_ + sh_lsl(r8, 1u);
    r7 = r7 + sh_lsl(r2, 1u);
    r7 = r8 - r7;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + -8)) = (uint32_t)r7;
    r7 = *(volatile uint32_t *)((_frame + 976));
    lr_ = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + (r6 << 3)));
    r5 = *(volatile uint32_t *)((_frame + 952));
    r2 = (uint32_t)(int32_t)(*(volatile int16_t *)(((uint8_t *)(uintptr_t)r3 + 4)));
    r7 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + r7));
    r5 = (uint32_t)(int32_t)(*(volatile int16_t *)(((uint8_t *)(uintptr_t)r5 + (r6 << 2))));
    r8 = (uint32_t)((int32_t)lr_ >> (0x00000010u & 0xFFu));
    lr_ = lr_ & 0xFFFFu;
    r8 = r2 * r8;
    lr_ = r2 * lr_;
    r2 = sh_asr(r7, 0x00000010u);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r7 = r7 & 0xFFFFu;
    r7 = r5 * r7;
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = r5 * r2;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    lr_ = (uint32_t)((int32_t)lr_ >> (0x0000000Fu & 0xFFu));
    r7 = sh_asr(r7, 0x0000000Fu);
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r8 = lr_ + sh_lsl(r8, 1u);
    r7 = r7 + sh_lsl(r2, 1u);
    r7 = r7 + r8;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + -4)) = (uint32_t)r7;
    { int64_t _d = (int64_t)(r1) - (0x00000008u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000008u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    { uint64_t _s = (uint64_t)(r6) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r6) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
    goto L082ec4d0;
L082ec682:
    r3 = *(volatile uint32_t *)((_frame + 948));
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + -8));
    r5 = *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r7 + -8)) + 4);
    r3 = (uint32_t)(int32_t)(*(volatile int16_t *)(((uint8_t *)(uintptr_t)r3 + (r4 << 1))));
    r12 = (uint32_t)((int32_t)r1 >> (0x00000010u & 0xFFu));
    r1 = r1 & 0xFFFFu;
    r6 = r1 * r3;
    r2 = r12 * r3;
    lr_ = (uint32_t)(int32_t)(*(volatile int16_t *)(((uint8_t *)(uintptr_t)r9)));
    r9 += 2;
    r8 = (uint32_t)((int32_t)r5 >> (0x00000010u & 0xFFu));
    r5 = r5 & 0xFFFFu;
    r10 = r8 * lr_;
    r6 = sh_asr(r6, 0x0000000Fu);
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r8 = r8 * r3;
    r3 = r5 * r3;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = r6 + sh_lsl(r2, 1u);
    r2 = lr_ * r5;
    r3 = sh_asr(r3, 0x0000000Fu);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r1 = r1 * lr_;
    r8 = r3 + sh_lsl(r8, 1u);
    r12 = lr_ * r12;
    r3 = *(volatile uint32_t *)((_frame + 956));
    r2 = sh_asr(r2, 0x0000000Fu);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r2 = r2 + sh_lsl(r10, 1u);
    { int64_t _d = (int64_t)(r6) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (r2)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 48));
    r1 = sh_asr(r1, 0x0000000Fu);
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r3 = *(volatile uint32_t *)((_frame + 936));
    r12 = r1 + sh_lsl(r12, 1u);
    r1 = (uint32_t)(int32_t)(*(volatile int16_t *)(((uint8_t *)(uintptr_t)r2 + (r4 << 1))));
    r2 = *(volatile uint32_t *)((_frame + 960));
    r11 = r3 + sh_lsl(r1, 3u);
    r3 = r6 & 0xFFFFu;
    r6 = sh_asr(r6, 0x00000010u);
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r3 = r2 * r3;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = r2 * r6;
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = *(volatile uint32_t *)((_frame + 968));
    r3 = r6 + sh_asr(r3, 16u);
    r3 = r3 + r0;
    r3 = sh_asr(r3, r2);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r2 = *(volatile uint32_t *)((_frame + 936));
    r8 = r8 + r12;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + (r1 << 3))) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)((_frame + 960));
    r2 = r8 & 0xFFFFu;
    r8 = (uint32_t)((int32_t)r8 >> (0x00000010u & 0xFFu));
    r2 = r3 * r2;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r8 = r3 * r8;
    r3 = *(volatile uint32_t *)((_frame + 968));
    r2 = r8 + sh_asr(r2, 16u);
    r2 = r2 + r0;
    r2 = sh_asr(r2, r3);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r11 + 4)) = (uint32_t)r2;
    { uint64_t _s = (uint64_t)(r4) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    goto L082ec4fa;
L082ec724:
    r2 = *(volatile uint32_t *)((_frame + 944));
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r10 + (r4 << 3)));
    lr_ = (uint32_t)(int32_t)(*(volatile int16_t *)(((uint8_t *)(uintptr_t)r2)));
    r2 += 2;
    r6 = sh_asr(r1, 0x00000010u);
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    *(volatile uint32_t *)((_frame + 944)) = (uint32_t)r2;
    r2 = *(volatile uint32_t *)((_frame + 948));
    r1 = r1 & 0xFFFFu;
    r7 = (uint32_t)(int32_t)(*(volatile int16_t *)(((uint8_t *)(uintptr_t)r2 + (r4 << 1))));
    r0 = r1 * lr_;
    r2 = *(volatile uint32_t *)((_frame + 936));
    r5 = r6 * lr_;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + (r4 << 3)));
    r0 = sh_asr(r0, 0x0000000Fu);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r12 = (uint32_t)((int32_t)r2 >> (0x00000010u & 0xFFu));
    r2 = r2 & 0xFFFFu;
    r0 = r0 + sh_lsl(r5, 1u);
    r5 = r2 * r7;
    r11 = r12 * r7;
    r2 = r2 * lr_;
    r12 = r12 * lr_;
    r5 = sh_asr(r5, 0x0000000Fu);
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r5 = r5 + sh_lsl(r11, 1u);
    { int64_t _d = (int64_t)(r0) - (r5);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (r5)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    r0 = *(volatile uint32_t *)((_frame + 964));
    r2 = sh_asr(r2, 0x0000000Fu);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r12 = r2 + sh_lsl(r12, 1u);
    r2 = r0;
    r1 = r7 * r1;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = r7 * r6;
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = sh_asr(r1, 0x0000000Fu);
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r6 = r1 + sh_lsl(r6, 1u);
    r6 = r6 + r12;
    r2 = r2 + r8;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0)) = (uint32_t)r5;
    *(volatile uint32_t *)((_frame + 964)) = (uint32_t)r2;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3)) = (uint32_t)r6;
    { uint64_t _s = (uint64_t)(r4) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    r3 = r3 + r9;
    goto L082ec52c;
    return r0;
}

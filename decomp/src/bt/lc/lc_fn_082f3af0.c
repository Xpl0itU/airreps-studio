/* S865 C-conversion proof (Task FA2, 2026-12-18): C-semantic promotion.
 * Ladder: std PASS, gen 1 compared zero failures, gen2 14
 * compared zero failures, bespoke 34 compared (all HAND in
 * verify_ej.py _cases_082f3af0) zero failures; block coverage
 * 123/123.
 * The function is a coefficient-block scaler: the head
 * reconciles the entry value cell against the context table
 * value (0x40000000 sentinels, a sign-scan over the second
 * block region giving a clz-derived shift), clamps the shift
 * to [-31, 31], then runs either the phase-A helper pairs
 * (0x082f3308 / 0x082f359c, continuing into phase B with
 * count - 3) or the phase-B unrolled helper loops (0x082f3308,
 * mode-2 0x082f3830, 0x082f359c, mode-2 0x082f3990) driven by
 * count - 1 with remainder dispatchers on count & 3 / & 7,
 * followed by the lsl / asr shift-accumulate loops, a
 * zero-fill of the second window whose length is fixed by the
 * accumulated region growth in 0x48 steps (the 0x082f46e2 exit
 * needs growth 30: first-pass count 0x12, whose 0x38e38e39
 * umull high word has bit 2 set), and a negate pass over the
 * first blocks. The HAND builder forms the context, both
 * tables and both block regions in scratch and sweeps the
 * sentinel, scan, phase, mode, count and table-count space;
 * the helpers are pass-through stubs whose returns are unused.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082f3308(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082f359c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082f3830(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082f3990(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t lc_fn_082f3af0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082f3af0;
L082f3af0:
    *(uint32_t *)(_frame + 988) = r4;
    *(uint32_t *)(_frame + 992) = r5;
    *(uint32_t *)(_frame + 996) = r6;
    *(uint32_t *)(_frame + 1000) = r7;
    *(uint32_t *)(_frame + 1004) = r8;
    *(uint32_t *)(_frame + 1008) = r9;
    *(uint32_t *)(_frame + 1012) = r10;
    *(uint32_t *)(_frame + 1016) = r11;
    *(uint32_t *)(_frame + 1020) = lr_;
    *(volatile uint32_t *)((_frame + 972)) = (uint32_t)r1;
    *(volatile uint32_t *)((_frame + 964)) = (uint32_t)r2;
    *(volatile uint32_t *)((_frame + 968)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 80));
    r6 = *(volatile uint32_t *)((_frame + 968));
    r4 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + (r6 << 2)));
    r1 = r6 + sh_lsl(r6, 3u);
    r5 = sh_lsl(r1, 0x00000008u);
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    *(volatile uint32_t *)((_frame + 976)) = (uint32_t)r5;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 60));
    r10 = *(volatile uint32_t *)((_frame + 976));
    r10 = r10 + r2;
    r6 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0));
    { int64_t _d = (int64_t)(r6) - (r4);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (r4)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082f3c26;
L082f3b1c:
    { int64_t _d = (int64_t)(r6) - (0x40000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x40000000u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082f3b2e;
L082f3b22:
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0)) = (uint32_t)r4;
    r6 = r4;
    r11 = 0x00000000u;
    r4 = r11;
    goto L082f3c48;
L082f3b2e:
    { int64_t _d = (int64_t)(r4) - (0x40000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x40000000u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082f3c30;
L082f3b34:
    { int64_t _d = (int64_t)(r4) - (r6);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (r6)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    { int64_t _d = (int64_t)(r4) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000000u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fZ || (fN != fV))) goto L082f3c38;
L082f3b3a:
    r7 = *(volatile uint32_t *)((_frame + 964));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 64));
    r3 = *(volatile uint32_t *)((_frame + 976));
    r2 = r2 + r3;
    r9 = r2 + 0x00000900u;
    r8 = 0x00000000u;
    r12 = r9;
L082f3b4c:
    r5 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2));
    r7 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 4));
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 8));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 12));
    r11 = (r7 ^ sh_asr(r7, 31u));
    r9 = (r5 ^ sh_asr(r5, 31u));
    r5 = (r11 | r9);
    r7 = (r1 ^ sh_asr(r1, 31u));
    r1 = (r5 | r7);
    r3 = (r3 ^ sh_asr(r3, 31u));
    r5 = (r1 | r3);
    r8 = (r8 | r5);
    r11 = r2 + 0x00000010u;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 16));
    r7 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 20));
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 24));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 28));
    r9 = (r7 ^ sh_asr(r7, 31u));
    r5 = (r3 ^ sh_asr(r3, 31u));
    r3 = (r9 | r5);
    r7 = (r1 ^ sh_asr(r1, 31u));
    r1 = (r3 | r7);
    r2 = (r2 ^ sh_asr(r2, 31u));
    r5 = (r1 | r2);
    r3 = (r8 | r5);
    r5 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r11 + 16));
    r7 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r11 + 20));
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r11 + 24));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r11 + 28));
    r8 = (r7 ^ sh_asr(r7, 31u));
    r9 = (r5 ^ sh_asr(r5, 31u));
    r5 = (r8 | r9);
    r7 = (r1 ^ sh_asr(r1, 31u));
    r1 = (r5 | r7);
    r2 = (r2 ^ sh_asr(r2, 31u));
    r5 = (r1 | r2);
    r3 = (r3 | r5);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r11 + 32));
    r7 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r11 + 36));
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r11 + 40));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r11 + 44));
    r8 = (r7 ^ sh_asr(r7, 31u));
    r9 = (r5 ^ sh_asr(r5, 31u));
    r5 = (r8 | r9);
    r7 = (r1 ^ sh_asr(r1, 31u));
    r1 = (r5 | r7);
    r2 = (r2 ^ sh_asr(r2, 31u));
    r5 = (r1 | r2);
    r8 = (r3 | r5);
    r2 = r11 + 0x00000030u;
    { int64_t _d = (int64_t)(r2) - (r12);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r12)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082f3b4c;
L082f3c06:
    r12 = r8 ? (uint32_t)__builtin_clz(r8) : 32u;
    { int64_t _d = (int64_t)(r12) - (0x00000020u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r12) ^ (0x00000020u)) & ((r12) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082f3c3e;
L082f3c10:
    r9 = r12 + 0xFFFFFFFFu;
    { int64_t _d = (int64_t)(r4) - (r9);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (r9)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fZ || (fN != fV))) goto L082f3c44;
L082f3c18:
    r11 = r4 - r9;
    r4 = r6 + r11;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0)) = (uint32_t)r4;
    r4 = r9;
    goto L082f3c48;
L082f3c26:
    r6 = r4;
    r11 = 0x00000000u;
    r4 = r11;
    goto L082f3c48;
L082f3c30:
    r11 = 0x00000000u;
    r4 = r11;
    goto L082f3c48;
L082f3c38:
    r11 = 0x00000000u;
    goto L082f3c48;
L082f3c3e:
    r11 = 0x00000000u;
    goto L082f3c48;
L082f3c44:
    r11 = 0x00000000u;
L082f3c48:
    r0 = *(volatile uint32_t *)((_frame + 964));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 80));
    r7 = *(volatile uint32_t *)((_frame + 968));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + (r7 << 2))) = (uint32_t)r6;
    r1 = ~0x0000001Eu;
    { int64_t _d = (int64_t)(r4) - (r1);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (r1)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((fN != fV)) {
        r4 = r1;
    }
    { int64_t _d = (int64_t)(r4) - (0x0000001Fu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x0000001Fu)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((fN == fV)) {
        r4 = 0x0000001Fu;
    }
    r5 = *(volatile uint32_t *)((_frame + 972));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 64));
    { int64_t _d = (int64_t)(r2) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000000u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082f3cf8;
L082f3c6a:
    r2 = *(volatile uint32_t *)((_frame + 964));
    r5 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 64));
    r6 = *(volatile uint32_t *)((_frame + 976));
    r5 = r5 + r6;
    { int64_t _d = (int64_t)(r4) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000000u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fN != fV)) goto L082f3cb4;
L082f3c76:
    r6 = *(volatile uint32_t *)((_frame + 972));
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 60));
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fZ || (fN != fV))) goto L082f45e0;
L082f3c80:
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 928)) = (uint32_t)r1;
    r0 = r10;
    r1 = r5;
    r2 = r11;
    r3 = r4;
    r0 = ext_082f3308(r0, r1, r2, r3);
    r0 = r10 + 0x00000048u;
    r7 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 60));
    { int64_t _d = (int64_t)(r7) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000001u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fZ || (fN != fV))) goto L082f45de;
L082f3c9c:
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 928)) = (uint32_t)r3;
    r1 = r5 + 0x00000048u;
    r2 = r11;
    r3 = r4;
    r0 = ext_082f3308(r0, r1, r2, r3);
    r10 = r10 + 0x00000090u;
    goto L082f45e0;
L082f3cb4:
    r0 = *(volatile uint32_t *)((_frame + 972));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 60));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fZ || (fN != fV))) goto L082f45fc;
L082f3cbe:
    r8 = 0x00000000u - r4;
    r7 = 0x00000000u;
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 928)) = (uint32_t)r7;
    r0 = r10;
    r1 = r5;
    r2 = r11;
    r3 = r8;
    r0 = ext_082f359c(r0, r1, r2, r3);
    r0 = r10 + 0x00000048u;
    r1 = *(volatile uint32_t *)((_frame + 972));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 60));
    { int64_t _d = (int64_t)(r2) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000001u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fZ || (fN != fV))) goto L082f45fa;
L082f3ce0:
    r6 = 0x00000000u;
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 928)) = (uint32_t)r6;
    r1 = r5 + 0x00000048u;
    r2 = r11;
    r3 = r8;
    r0 = ext_082f359c(r0, r1, r2, r3);
    r10 = r10 + 0x00000090u;
    goto L082f45fc;
L082f3cf8:
    r6 = *(volatile uint32_t *)((_frame + 964));
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 64));
    r3 = *(volatile uint32_t *)((_frame + 976));
    r3 = r3 + r0;
    *(volatile uint32_t *)((_frame + 960)) = (uint32_t)r3;
    r7 = *(volatile uint32_t *)((_frame + 972));
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 60));
    { int64_t _d = (int64_t)(r1) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000001u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    *(volatile uint32_t *)((_frame + 940)) = (uint32_t)r5;
    { int64_t _d = (int64_t)(r4) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000000u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fN != fV)) goto L082f402c;
L082f3d10:
    r3 = *(volatile uint32_t *)((_frame + 972));
    r5 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 28));
    { int64_t _d = (int64_t)(r5) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000002u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082f3d20;
L082f3d18:
    r2 = *(volatile uint32_t *)((_frame + 940));
    { int64_t _d = (int64_t)(r2) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000000u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fN == fV)) goto L082f3dc4;
L082f3d1e:
    goto L082f3e96;
L082f3d20:
    r2 = *(volatile uint32_t *)((_frame + 940));
    { int64_t _d = (int64_t)(r2) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000000u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fN != fV)) goto L082f3e96;
L082f3d28:
    r9 = *(volatile uint32_t *)((_frame + 940));
    r6 = *(volatile uint32_t *)((_frame + 960));
    r0 = (r9 & 0x00000003u);
    *(volatile uint32_t *)((_frame + 952)) = (uint32_t)r0;
    *(volatile uint32_t *)((_frame + 928)) = (uint32_t)r5;
    r0 = r10;
    r1 = r6;
    r2 = r11;
    r3 = r4;
    r0 = ext_082f3308(r0, r1, r2, r3);
    r7 = r10 + 0x00000048u;
    { uint64_t _s = (uint64_t)(r6) + (0x00000048u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r6) ^ _res) & ((0x00000048u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
    r8 = r9 + 0xFFFFFFFFu;
    { int64_t _d = (int64_t)(r9) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r9) ^ (0x00000000u)) & ((r9) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082f46e8;
L082f3d54:
    goto L082f3dac;
L082f3d56:
    *(volatile uint32_t *)((_frame + 928)) = (uint32_t)r5;
    r0 = r7;
    r1 = r6;
    r2 = r11;
    r3 = r4;
    r0 = ext_082f3308(r0, r1, r2, r3);
    r9 = r7 + 0x00000048u;
    { uint64_t _s = (uint64_t)(r6) + (0x00000048u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r6) ^ _res) & ((0x00000048u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
    *(volatile uint32_t *)((_frame + 928)) = (uint32_t)r5;
    r0 = r9;
    r1 = r6;
    r2 = r11;
    r3 = r4;
    r0 = ext_082f3308(r0, r1, r2, r3);
    *(volatile uint32_t *)((_frame + 928)) = (uint32_t)r5;
    r0 = r9 + 0x00000048u;
    r1 = r6 + 0x00000048u;
    r2 = r11;
    r3 = r4;
    r0 = ext_082f3308(r0, r1, r2, r3);
    *(volatile uint32_t *)((_frame + 928)) = (uint32_t)r5;
    r0 = r9 + 0x00000090u;
    r1 = r6 + 0x00000090u;
    r2 = r11;
    r3 = r4;
    r0 = ext_082f3308(r0, r1, r2, r3);
    r7 = r9 + 0x000000D8u;
    { uint64_t _s = (uint64_t)(r6) + (0x000000D8u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r6) ^ _res) & ((0x000000D8u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
    r8 = r8 - 0x00000004u;
    { int64_t _d = (int64_t)(r8) - (0xFFFFFFFFu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (0xFFFFFFFFu)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082f3d56;
L082f3dac:
    r5 = *(volatile uint32_t *)((_frame + 940));
    r11 = r5 + 0x00000001u;
    r12 = r11 + sh_lsl(r11, 3u);
    r3 = r12 << (0x00000003u & 0xFFu);
    r10 = r10 + r3;
    r2 = *(volatile uint32_t *)((_frame + 960));
    r2 = r2 + r3;
    *(volatile uint32_t *)((_frame + 960)) = (uint32_t)r2;
    goto L082f3e96;
L082f3dc4:
    r9 = *(volatile uint32_t *)((_frame + 940));
    r7 = *(volatile uint32_t *)((_frame + 960));
    r8 = (r9 & 0x00000007u);
    r0 = r10;
    r1 = r7;
    r2 = r11;
    r3 = r4;
    r0 = ext_082f3830(r0, r1, r2, r3);
    r6 = r10 + 0x00000048u;
    r5 = r7 + 0x00000048u;
    r7 = r9 + 0xFFFFFFFFu;
    { int64_t _d = (int64_t)(r9) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r9) ^ (0x00000000u)) & ((r9) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082f4746;
L082f3dee:
    goto L082f3e80;
L082f3df0:
    r0 = r6;
    r1 = r5;
    r2 = r11;
    r3 = r4;
    r0 = ext_082f3830(r0, r1, r2, r3);
    r9 = r6 + 0x00000048u;
    r8 = r5 + 0x00000048u;
    r0 = r9;
    r1 = r8;
    r2 = r11;
    r3 = r4;
    r0 = ext_082f3830(r0, r1, r2, r3);
    r0 = r9 + 0x00000048u;
    r1 = r8 + 0x00000048u;
    r2 = r11;
    r3 = r4;
    r0 = ext_082f3830(r0, r1, r2, r3);
    r0 = r9 + 0x00000090u;
    r1 = r8 + 0x00000090u;
    r2 = r11;
    r3 = r4;
    r0 = ext_082f3830(r0, r1, r2, r3);
    r0 = r9 + 0x000000D8u;
    r1 = r8 + 0x000000D8u;
    r2 = r11;
    r3 = r4;
    r0 = ext_082f3830(r0, r1, r2, r3);
    r0 = r9 + 0x00000120u;
    r1 = r8 + 0x00000120u;
    r2 = r11;
    r3 = r4;
    r0 = ext_082f3830(r0, r1, r2, r3);
    r0 = r9 + 0x00000168u;
    r1 = r8 + 0x00000168u;
    r2 = r11;
    r3 = r4;
    r0 = ext_082f3830(r0, r1, r2, r3);
    r0 = r9 + 0x000001B0u;
    r1 = r8 + 0x000001B0u;
    r2 = r11;
    r3 = r4;
    r0 = ext_082f3830(r0, r1, r2, r3);
    r6 = r9 + 0x000001F8u;
    r5 = r8 + 0x000001F8u;
    { int64_t _d = (int64_t)(r7) - (0x00000008u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000008u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = _res;
    { int64_t _d = (int64_t)(r7) - (0xFFFFFFFFu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0xFFFFFFFFu)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082f3df0;
L082f3e80:
    r0 = *(volatile uint32_t *)((_frame + 940));
    r11 = r0 + 0x00000001u;
    r1 = r11 + sh_lsl(r11, 3u);
    r12 = r1 << (0x00000003u & 0xFFu);
    r10 = r10 + r12;
    r3 = *(volatile uint32_t *)((_frame + 960));
    r3 = r3 + r12;
    *(volatile uint32_t *)((_frame + 960)) = (uint32_t)r3;
L082f3e96:
    r0 = *(volatile uint32_t *)((_frame + 964));
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 84));
    r7 = *(volatile uint32_t *)((_frame + 968));
    r5 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + (r7 << 2)));
    r6 = *(volatile uint32_t *)((_frame + 972));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 60));
    { int64_t _d = (int64_t)(r5) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (r3)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    *(volatile uint32_t *)((_frame + 980)) = (uint32_t)r2;
    { int64_t _d = (int64_t)(r2) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000001u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    *(volatile uint32_t *)((_frame + 956)) = (uint32_t)r0;
    if (fN) goto L082f4358;
L082f3eb0:
    r1 = *(volatile uint32_t *)((_frame + 960));
    r8 = r1 + 0x00000004u;
    r9 = r1 + 0x00000008u;
    r7 = *(volatile uint32_t *)((_frame + 960));
    r5 = r7 + 0x0000000Cu;
    r0 = r7 + 0x00000010u;
    r1 = r7 + 0x00000014u;
    r6 = r10 - 0x00000004u;
    *(volatile uint32_t *)((_frame + 952)) = (uint32_t)r6;
    r3 = r10 - 0x00000008u;
    *(volatile uint32_t *)((_frame + 940)) = (uint32_t)r3;
    r2 = r7;
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r12 = r9;
L082f3eda:
    r6 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2));
    r7 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 4));
    *(volatile uint32_t *)((_frame + 948)) = (uint32_t)r7;
    r11 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 8));
    r7 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 12));
    *(volatile uint32_t *)((_frame + 944)) = (uint32_t)r7;
    r9 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 16));
    r7 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 20));
    *(volatile uint32_t *)((_frame + 936)) = (uint32_t)r7;
    r6 = sh_lsl(r6, r4);
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r10)) = (uint32_t)r6;
    r7 = r11 << (r4 & 0xFFu);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r10 + 4)) = (uint32_t)r7;
    r6 = r9 << (r4 & 0xFFu);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r10 + 8)) = (uint32_t)r6;
    r7 = *(volatile uint32_t *)((_frame + 948));
    r6 = r7 << (r4 & 0xFFu);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r10 + 68)) = (uint32_t)r6;
    r7 = *(volatile uint32_t *)((_frame + 944));
    r6 = r7 << (r4 & 0xFFu);
    r7 = *(volatile uint32_t *)((_frame + 952));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 68)) = (uint32_t)r6;
    r6 = *(volatile uint32_t *)((_frame + 936));
    r7 = r6 << (r4 & 0xFFu);
    r6 = *(volatile uint32_t *)((_frame + 940));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 68)) = (uint32_t)r7;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2)) = (uint32_t)r3;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 4)) = (uint32_t)r3;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 8)) = (uint32_t)r3;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 12)) = (uint32_t)r3;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 16)) = (uint32_t)r3;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 20)) = (uint32_t)r3;
    r6 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 24));
    r7 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8 + 24));
    *(volatile uint32_t *)((_frame + 944)) = (uint32_t)r7;
    r11 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r12 + 24));
    r7 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 24));
    *(volatile uint32_t *)((_frame + 948)) = (uint32_t)r7;
    r9 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 24));
    r7 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 24));
    *(volatile uint32_t *)((_frame + 936)) = (uint32_t)r7;
    r6 = sh_lsl(r6, r4);
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r10 + 12)) = (uint32_t)r6;
    r7 = r11 << (r4 & 0xFFu);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r10 + 16)) = (uint32_t)r7;
    r6 = r9 << (r4 & 0xFFu);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r10 + 20)) = (uint32_t)r6;
    r7 = *(volatile uint32_t *)((_frame + 944));
    r6 = r7 << (r4 & 0xFFu);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r10 + 56)) = (uint32_t)r6;
    r7 = *(volatile uint32_t *)((_frame + 948));
    r6 = r7 << (r4 & 0xFFu);
    r7 = *(volatile uint32_t *)((_frame + 952));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 56)) = (uint32_t)r6;
    r6 = *(volatile uint32_t *)((_frame + 936));
    r7 = r6 << (r4 & 0xFFu);
    r6 = *(volatile uint32_t *)((_frame + 940));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 56)) = (uint32_t)r7;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 24)) = (uint32_t)r3;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8 + 24)) = (uint32_t)r3;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r12 + 24)) = (uint32_t)r3;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 24)) = (uint32_t)r3;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 24)) = (uint32_t)r3;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 24)) = (uint32_t)r3;
    r6 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 48));
    r7 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8 + 48));
    *(volatile uint32_t *)((_frame + 944)) = (uint32_t)r7;
    r11 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r12 + 48));
    r7 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 48));
    *(volatile uint32_t *)((_frame + 948)) = (uint32_t)r7;
    r9 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 48));
    r7 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 48));
    *(volatile uint32_t *)((_frame + 936)) = (uint32_t)r7;
    r6 = sh_lsl(r6, r4);
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r10 + 24)) = (uint32_t)r6;
    r7 = r11 << (r4 & 0xFFu);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r10 + 28)) = (uint32_t)r7;
    r6 = r9 << (r4 & 0xFFu);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r10 + 32)) = (uint32_t)r6;
    r7 = *(volatile uint32_t *)((_frame + 944));
    r6 = r7 << (r4 & 0xFFu);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r10 + 44)) = (uint32_t)r6;
    r7 = *(volatile uint32_t *)((_frame + 948));
    r6 = r7 << (r4 & 0xFFu);
    r7 = *(volatile uint32_t *)((_frame + 952));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 44)) = (uint32_t)r6;
    r6 = *(volatile uint32_t *)((_frame + 936));
    r7 = r6 << (r4 & 0xFFu);
    r6 = *(volatile uint32_t *)((_frame + 940));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 44)) = (uint32_t)r7;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 48)) = (uint32_t)r3;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8 + 48)) = (uint32_t)r3;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r12 + 48)) = (uint32_t)r3;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 48)) = (uint32_t)r3;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 48)) = (uint32_t)r3;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 48)) = (uint32_t)r3;
    { uint64_t _s = (uint64_t)(r2) + (0x00000048u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r2) ^ _res) & ((0x00000048u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    r10 = r10 + 0x00000048u;
    r7 = *(volatile uint32_t *)((_frame + 956));
    { int64_t _d = (int64_t)(r7) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000001u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
    *(volatile uint32_t *)((_frame + 956)) = (uint32_t)r6;
    r8 = r8 + 0x00000048u;
    r12 = r12 + 0x00000048u;
    { uint64_t _s = (uint64_t)(r5) + (0x00000048u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000048u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    { uint64_t _s = (uint64_t)(r0) + (0x00000048u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000048u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    { uint64_t _s = (uint64_t)(r1) + (0x00000048u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r1) ^ _res) & ((0x00000048u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    r7 = *(volatile uint32_t *)((_frame + 952));
    r6 = r7 + 0x00000048u;
    *(volatile uint32_t *)((_frame + 952)) = (uint32_t)r6;
    r7 = *(volatile uint32_t *)((_frame + 940));
    r6 = r7 + 0x00000048u;
    *(volatile uint32_t *)((_frame + 940)) = (uint32_t)r6;
    r7 = *(volatile uint32_t *)((_frame + 956));
    { int64_t _d = (int64_t)(r7) - (0xFFFFFFFFu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0xFFFFFFFFu)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082f3eda;
L082f401c:
    r4 = *(volatile uint32_t *)((_frame + 980));
    r10 = r4 + sh_lsl(r4, 3u);
    r3 = *(volatile uint32_t *)((_frame + 960));
    r2 = r3 + sh_lsl(r10, 3u);
    *(volatile uint32_t *)((_frame + 960)) = (uint32_t)r2;
    goto L082f4358;
L082f402c:
    r6 = *(volatile uint32_t *)((_frame + 972));
    r8 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 28));
    { int64_t _d = (int64_t)(0x00000000u) - (r4);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((0x00000000u) ^ (r4)) & ((0x00000000u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    { int64_t _d = (int64_t)(r8) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (0x00000002u)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082f4042;
L082f403a:
    r5 = *(volatile uint32_t *)((_frame + 940));
    { int64_t _d = (int64_t)(r5) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000000u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fN == fV)) goto L082f40f4;
L082f4040:
    goto L082f41c4;
L082f4042:
    r2 = *(volatile uint32_t *)((_frame + 940));
    { int64_t _d = (int64_t)(r2) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000000u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fN != fV)) goto L082f41c4;
L082f404a:
    r9 = *(volatile uint32_t *)((_frame + 940));
    r5 = *(volatile uint32_t *)((_frame + 960));
    r7 = (r9 & 0x00000003u);
    *(volatile uint32_t *)((_frame + 952)) = (uint32_t)r7;
    *(volatile uint32_t *)((_frame + 928)) = (uint32_t)r8;
    r0 = r10;
    r1 = r5;
    r2 = r11;
    r3 = r4;
    r0 = ext_082f359c(r0, r1, r2, r3);
    r6 = r10 + 0x00000048u;
    { uint64_t _s = (uint64_t)(r5) + (0x00000048u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000048u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    r7 = r9 + 0xFFFFFFFFu;
    { int64_t _d = (int64_t)(r9) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r9) ^ (0x00000000u)) & ((r9) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082f47fc;
L082f4078:
    goto L082f40de;
L082f407a:
    lr_ = r4;
    r4 = r8;
    r8 = lr_;
    goto L082f4088;
L082f4082:
    r12 = r4;
    r4 = r8;
    r8 = r12;
L082f4088:
    *(volatile uint32_t *)((_frame + 928)) = (uint32_t)r4;
    r0 = r6;
    r1 = r5;
    r2 = r11;
    r3 = r8;
    r0 = ext_082f359c(r0, r1, r2, r3);
    r9 = r6 + 0x00000048u;
    { uint64_t _s = (uint64_t)(r5) + (0x00000048u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000048u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    *(volatile uint32_t *)((_frame + 928)) = (uint32_t)r4;
    r0 = r9;
    r1 = r5;
    r2 = r11;
    r3 = r8;
    r0 = ext_082f359c(r0, r1, r2, r3);
    *(volatile uint32_t *)((_frame + 928)) = (uint32_t)r4;
    r0 = r9 + 0x00000048u;
    r1 = r5 + 0x00000048u;
    r2 = r11;
    r3 = r8;
    r0 = ext_082f359c(r0, r1, r2, r3);
    *(volatile uint32_t *)((_frame + 928)) = (uint32_t)r4;
    r0 = r9 + 0x00000090u;
    r1 = r5 + 0x00000090u;
    r2 = r11;
    r3 = r8;
    r0 = ext_082f359c(r0, r1, r2, r3);
    r6 = r9 + 0x000000D8u;
    { uint64_t _s = (uint64_t)(r5) + (0x000000D8u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x000000D8u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    { int64_t _d = (int64_t)(r7) - (0x00000004u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000004u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = _res;
    { int64_t _d = (int64_t)(r7) - (0xFFFFFFFFu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0xFFFFFFFFu)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082f4088;
L082f40dc:
    r4 = r8;
L082f40de:
    r3 = *(volatile uint32_t *)((_frame + 940));
    r11 = r3 + 0x00000001u;
    r1 = r11 + sh_lsl(r11, 3u);
    r2 = sh_lsl(r1, 0x00000003u);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r10 = r10 + r2;
    r0 = *(volatile uint32_t *)((_frame + 960));
    r0 = r0 + r2;
    *(volatile uint32_t *)((_frame + 960)) = (uint32_t)r0;
    goto L082f41c4;
L082f40f4:
    r9 = *(volatile uint32_t *)((_frame + 940));
    r5 = *(volatile uint32_t *)((_frame + 960));
    r8 = (r9 & 0x00000007u);
    r0 = r10;
    r1 = r5;
    r2 = r11;
    r3 = r4;
    r0 = ext_082f3990(r0, r1, r2, r3);
    r6 = r10 + 0x00000048u;
    { uint64_t _s = (uint64_t)(r5) + (0x00000048u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000048u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    r7 = r9 + 0xFFFFFFFFu;
    { int64_t _d = (int64_t)(r9) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r9) ^ (0x00000000u)) & ((r9) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082f4858;
L082f411c:
    goto L082f41ae;
L082f411e:
    r0 = r6;
    r1 = r5;
    r2 = r11;
    r3 = r4;
    r0 = ext_082f3990(r0, r1, r2, r3);
    r9 = r6 + 0x00000048u;
    r8 = r5 + 0x00000048u;
    r0 = r9;
    r1 = r8;
    r2 = r11;
    r3 = r4;
    r0 = ext_082f3990(r0, r1, r2, r3);
    r0 = r9 + 0x00000048u;
    r1 = r8 + 0x00000048u;
    r2 = r11;
    r3 = r4;
    r0 = ext_082f3990(r0, r1, r2, r3);
    r0 = r9 + 0x00000090u;
    r1 = r8 + 0x00000090u;
    r2 = r11;
    r3 = r4;
    r0 = ext_082f3990(r0, r1, r2, r3);
    r0 = r9 + 0x000000D8u;
    r1 = r8 + 0x000000D8u;
    r2 = r11;
    r3 = r4;
    r0 = ext_082f3990(r0, r1, r2, r3);
    r0 = r9 + 0x00000120u;
    r1 = r8 + 0x00000120u;
    r2 = r11;
    r3 = r4;
    r0 = ext_082f3990(r0, r1, r2, r3);
    r0 = r9 + 0x00000168u;
    r1 = r8 + 0x00000168u;
    r2 = r11;
    r3 = r4;
    r0 = ext_082f3990(r0, r1, r2, r3);
    r0 = r9 + 0x000001B0u;
    r1 = r8 + 0x000001B0u;
    r2 = r11;
    r3 = r4;
    r0 = ext_082f3990(r0, r1, r2, r3);
    r6 = r9 + 0x000001F8u;
    r5 = r8 + 0x000001F8u;
    { int64_t _d = (int64_t)(r7) - (0x00000008u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000008u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = _res;
    { int64_t _d = (int64_t)(r7) - (0xFFFFFFFFu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0xFFFFFFFFu)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082f411e;
L082f41ae:
    r0 = *(volatile uint32_t *)((_frame + 940));
    r11 = r0 + 0x00000001u;
    r12 = r11 + sh_lsl(r11, 3u);
    r3 = r12 << (0x00000003u & 0xFFu);
    r10 = r10 + r3;
    r1 = *(volatile uint32_t *)((_frame + 960));
    r1 = r1 + r3;
    *(volatile uint32_t *)((_frame + 960)) = (uint32_t)r1;
L082f41c4:
    r6 = *(volatile uint32_t *)((_frame + 964));
    r5 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 84));
    r7 = *(volatile uint32_t *)((_frame + 968));
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + (r7 << 2)));
    r3 = *(volatile uint32_t *)((_frame + 972));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 60));
    { int64_t _d = (int64_t)(r1) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (r2)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    *(volatile uint32_t *)((_frame + 980)) = (uint32_t)r0;
    { int64_t _d = (int64_t)(r0) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000001u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
    *(volatile uint32_t *)((_frame + 956)) = (uint32_t)r6;
    if (fN) goto L082f4358;
L082f41de:
    r3 = *(volatile uint32_t *)((_frame + 960));
    r9 = r3 + 0x00000004u;
    r12 = r3 + 0x00000008u;
    r5 = r3 + 0x0000000Cu;
    r0 = r3 + 0x00000010u;
    r1 = r3 + 0x00000014u;
    r7 = r10 - 0x00000004u;
    *(volatile uint32_t *)((_frame + 940)) = (uint32_t)r7;
    r2 = r10 - 0x00000008u;
    *(volatile uint32_t *)((_frame + 952)) = (uint32_t)r2;
    r2 = r3;
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r8 = r12;
    r12 = r9;
L082f4208:
    r6 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2));
    r7 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 4));
    *(volatile uint32_t *)((_frame + 944)) = (uint32_t)r7;
    r11 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 8));
    r7 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 12));
    *(volatile uint32_t *)((_frame + 948)) = (uint32_t)r7;
    r9 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 16));
    r7 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 20));
    *(volatile uint32_t *)((_frame + 936)) = (uint32_t)r7;
    r6 = sh_asr(r6, r4);
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r10)) = (uint32_t)r6;
    r7 = (uint32_t)((int32_t)r11 >> (r4 & 0xFFu));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r10 + 4)) = (uint32_t)r7;
    r6 = (uint32_t)((int32_t)r9 >> (r4 & 0xFFu));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r10 + 8)) = (uint32_t)r6;
    r7 = *(volatile uint32_t *)((_frame + 944));
    r6 = (uint32_t)((int32_t)r7 >> (r4 & 0xFFu));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r10 + 68)) = (uint32_t)r6;
    r7 = *(volatile uint32_t *)((_frame + 948));
    r6 = (uint32_t)((int32_t)r7 >> (r4 & 0xFFu));
    r7 = *(volatile uint32_t *)((_frame + 940));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 68)) = (uint32_t)r6;
    r6 = *(volatile uint32_t *)((_frame + 936));
    r7 = (uint32_t)((int32_t)r6 >> (r4 & 0xFFu));
    r6 = *(volatile uint32_t *)((_frame + 952));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 68)) = (uint32_t)r7;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2)) = (uint32_t)r3;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 4)) = (uint32_t)r3;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 8)) = (uint32_t)r3;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 12)) = (uint32_t)r3;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 16)) = (uint32_t)r3;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 20)) = (uint32_t)r3;
    r6 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 24));
    r7 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r12 + 24));
    *(volatile uint32_t *)((_frame + 944)) = (uint32_t)r7;
    r11 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8 + 24));
    r7 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 24));
    *(volatile uint32_t *)((_frame + 948)) = (uint32_t)r7;
    r9 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 24));
    r7 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 24));
    *(volatile uint32_t *)((_frame + 936)) = (uint32_t)r7;
    r6 = sh_asr(r6, r4);
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r10 + 12)) = (uint32_t)r6;
    r7 = (uint32_t)((int32_t)r11 >> (r4 & 0xFFu));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r10 + 16)) = (uint32_t)r7;
    r6 = (uint32_t)((int32_t)r9 >> (r4 & 0xFFu));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r10 + 20)) = (uint32_t)r6;
    r7 = *(volatile uint32_t *)((_frame + 944));
    r6 = (uint32_t)((int32_t)r7 >> (r4 & 0xFFu));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r10 + 56)) = (uint32_t)r6;
    r7 = *(volatile uint32_t *)((_frame + 948));
    r6 = (uint32_t)((int32_t)r7 >> (r4 & 0xFFu));
    r7 = *(volatile uint32_t *)((_frame + 940));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 56)) = (uint32_t)r6;
    r6 = *(volatile uint32_t *)((_frame + 936));
    r7 = (uint32_t)((int32_t)r6 >> (r4 & 0xFFu));
    r6 = *(volatile uint32_t *)((_frame + 952));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 56)) = (uint32_t)r7;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 24)) = (uint32_t)r3;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r12 + 24)) = (uint32_t)r3;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8 + 24)) = (uint32_t)r3;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 24)) = (uint32_t)r3;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 24)) = (uint32_t)r3;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 24)) = (uint32_t)r3;
    r6 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 48));
    r7 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r12 + 48));
    *(volatile uint32_t *)((_frame + 944)) = (uint32_t)r7;
    r11 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8 + 48));
    r7 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 48));
    *(volatile uint32_t *)((_frame + 948)) = (uint32_t)r7;
    r9 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 48));
    r7 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 48));
    *(volatile uint32_t *)((_frame + 936)) = (uint32_t)r7;
    r6 = sh_asr(r6, r4);
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r10 + 24)) = (uint32_t)r6;
    r7 = (uint32_t)((int32_t)r11 >> (r4 & 0xFFu));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r10 + 28)) = (uint32_t)r7;
    r6 = (uint32_t)((int32_t)r9 >> (r4 & 0xFFu));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r10 + 32)) = (uint32_t)r6;
    r7 = *(volatile uint32_t *)((_frame + 944));
    r6 = (uint32_t)((int32_t)r7 >> (r4 & 0xFFu));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r10 + 44)) = (uint32_t)r6;
    r7 = *(volatile uint32_t *)((_frame + 948));
    r6 = (uint32_t)((int32_t)r7 >> (r4 & 0xFFu));
    r7 = *(volatile uint32_t *)((_frame + 940));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 44)) = (uint32_t)r6;
    r6 = *(volatile uint32_t *)((_frame + 936));
    r7 = (uint32_t)((int32_t)r6 >> (r4 & 0xFFu));
    r6 = *(volatile uint32_t *)((_frame + 952));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 44)) = (uint32_t)r7;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 48)) = (uint32_t)r3;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r12 + 48)) = (uint32_t)r3;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8 + 48)) = (uint32_t)r3;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 48)) = (uint32_t)r3;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 48)) = (uint32_t)r3;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 48)) = (uint32_t)r3;
    { uint64_t _s = (uint64_t)(r2) + (0x00000048u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r2) ^ _res) & ((0x00000048u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    r10 = r10 + 0x00000048u;
    r7 = *(volatile uint32_t *)((_frame + 956));
    { int64_t _d = (int64_t)(r7) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000001u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
    *(volatile uint32_t *)((_frame + 956)) = (uint32_t)r6;
    r12 = r12 + 0x00000048u;
    r8 = r8 + 0x00000048u;
    { uint64_t _s = (uint64_t)(r5) + (0x00000048u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000048u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    { uint64_t _s = (uint64_t)(r0) + (0x00000048u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000048u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    { uint64_t _s = (uint64_t)(r1) + (0x00000048u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r1) ^ _res) & ((0x00000048u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    r7 = *(volatile uint32_t *)((_frame + 940));
    r6 = r7 + 0x00000048u;
    *(volatile uint32_t *)((_frame + 940)) = (uint32_t)r6;
    r7 = *(volatile uint32_t *)((_frame + 952));
    r6 = r7 + 0x00000048u;
    *(volatile uint32_t *)((_frame + 952)) = (uint32_t)r6;
    r7 = *(volatile uint32_t *)((_frame + 956));
    { int64_t _d = (int64_t)(r7) - (0xFFFFFFFFu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0xFFFFFFFFu)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082f4208;
L082f434a:
    r4 = *(volatile uint32_t *)((_frame + 980));
    r10 = r4 + sh_lsl(r4, 3u);
    r3 = *(volatile uint32_t *)((_frame + 960));
    r2 = r3 + sh_lsl(r10, 3u);
    *(volatile uint32_t *)((_frame + 960)) = (uint32_t)r2;
L082f4358:
    r5 = *(volatile uint32_t *)((_frame + 976));
    r11 = r5 + 0x00000900u;
    r0 = *(volatile uint32_t *)((_frame + 964));
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 64));
    r11 = r11 + r1;
    r6 = *(volatile uint32_t *)((_frame + 960));
    r7 = r11 - r6;
    r4 = sh_asr(r7, 0x00000002u);
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    { int64_t _d = (int64_t)(r4) - (0x00000012u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000012u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    if (fN) goto L082f4470;
L082f4370:
    r9 = r6;
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x38E38E39u;
    { uint64_t _p = (uint64_t)r2 * (uint64_t)r4; r6 = (uint32_t)_p; r5 = (uint32_t)(_p >> 32); }
    r0 = (r5 >> 2) & 0x00000001u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r9)) = (uint32_t)r3;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r9 + 4)) = (uint32_t)r3;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r9 + 8)) = (uint32_t)r3;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r9 + 12)) = (uint32_t)r3;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r9 + 16)) = (uint32_t)r3;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r9 + 20)) = (uint32_t)r3;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r9 + 24)) = (uint32_t)r3;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r9 + 28)) = (uint32_t)r3;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r9 + 32)) = (uint32_t)r3;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r9 + 36)) = (uint32_t)r3;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r9 + 40)) = (uint32_t)r3;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r9 + 44)) = (uint32_t)r3;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r9 + 48)) = (uint32_t)r3;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r9 + 52)) = (uint32_t)r3;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r9 + 56)) = (uint32_t)r3;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r9 + 60)) = (uint32_t)r3;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r9 + 64)) = (uint32_t)r3;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r9 + 68)) = (uint32_t)r3;
    r8 = r9 + 0x00000048u;
    { int64_t _d = (int64_t)(r4) - (0x00000012u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000012u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    if (!fN) goto L082f468a;
L082f43d0:
    goto L082f4470;
L082f43d2:
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8)) = (uint32_t)r3;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8 + 4)) = (uint32_t)r3;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8 + 8)) = (uint32_t)r3;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8 + 12)) = (uint32_t)r3;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8 + 16)) = (uint32_t)r3;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8 + 20)) = (uint32_t)r3;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8 + 24)) = (uint32_t)r3;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8 + 28)) = (uint32_t)r3;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8 + 32)) = (uint32_t)r3;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8 + 36)) = (uint32_t)r3;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8 + 40)) = (uint32_t)r3;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8 + 44)) = (uint32_t)r3;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8 + 48)) = (uint32_t)r3;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8 + 52)) = (uint32_t)r3;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8 + 56)) = (uint32_t)r3;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8 + 60)) = (uint32_t)r3;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8 + 64)) = (uint32_t)r3;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8 + 68)) = (uint32_t)r3;
    { int64_t _d = (int64_t)(r4) - (0x00000012u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000012u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    r12 = r8 + 0x00000048u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8 + 72)) = (uint32_t)r3;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r12 + 4)) = (uint32_t)r3;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r12 + 8)) = (uint32_t)r3;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r12 + 12)) = (uint32_t)r3;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r12 + 16)) = (uint32_t)r3;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r12 + 20)) = (uint32_t)r3;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r12 + 24)) = (uint32_t)r3;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r12 + 28)) = (uint32_t)r3;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r12 + 32)) = (uint32_t)r3;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r12 + 36)) = (uint32_t)r3;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r12 + 40)) = (uint32_t)r3;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r12 + 44)) = (uint32_t)r3;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r12 + 48)) = (uint32_t)r3;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r12 + 52)) = (uint32_t)r3;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r12 + 56)) = (uint32_t)r3;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r12 + 60)) = (uint32_t)r3;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r12 + 64)) = (uint32_t)r3;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r12 + 68)) = (uint32_t)r3;
    r8 = r12 + 0x00000048u;
    { int64_t _d = (int64_t)(r4) - (0x00000012u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000012u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    if (!fN) goto L082f43d2;
L082f4470:
    r1 = *(volatile uint32_t *)((_frame + 972));
    r7 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 60));
    r4 = *(volatile uint32_t *)((_frame + 964));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 84));
    r6 = *(volatile uint32_t *)((_frame + 968));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + (r6 << 2)));
    { int64_t _d = (int64_t)(r2) - (r7);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r7)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((fN == fV)) {
        r5 = r2;
    }
    if ((fN != fV)) {
        r5 = r7;
    }
    { int64_t _d = (int64_t)(r5) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000002u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r10 = _res;
    if (fN) goto L082f45ce;
L082f448e:
    r0 = *(volatile uint32_t *)((_frame + 976));
    r11 = r0 + 0x0000004Cu;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 60));
    r11 = r11 + r1;
    r9 = (r10 >> 1) & 0x00000001u;
    r7 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r11));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r11 + 8));
    r5 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r11 + 16));
    r4 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r11 + 24));
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r11 + 32));
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r11 + 40));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r11 + 48));
    { int64_t _d = (int64_t)(0x00000000u) - (r7);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((0x00000000u) ^ (r7)) & ((0x00000000u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r11)) = (uint32_t)r6;
    { int64_t _d = (int64_t)(0x00000000u) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((0x00000000u) ^ (r3)) & ((0x00000000u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = _res;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r11 + 8)) = (uint32_t)r7;
    { int64_t _d = (int64_t)(0x00000000u) - (r5);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((0x00000000u) ^ (r5)) & ((0x00000000u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r11 + 16)) = (uint32_t)r3;
    { int64_t _d = (int64_t)(0x00000000u) - (r4);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((0x00000000u) ^ (r4)) & ((0x00000000u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r11 + 24)) = (uint32_t)r5;
    { int64_t _d = (int64_t)(0x00000000u) - (r0);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((0x00000000u) ^ (r0)) & ((0x00000000u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r11 + 32)) = (uint32_t)r4;
    { int64_t _d = (int64_t)(0x00000000u) - (r1);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((0x00000000u) ^ (r1)) & ((0x00000000u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r11 + 40)) = (uint32_t)r0;
    { int64_t _d = (int64_t)(0x00000000u) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((0x00000000u) ^ (r2)) & ((0x00000000u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r11 + 48)) = (uint32_t)r1;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r11 + 56));
    { int64_t _d = (int64_t)(0x00000000u) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((0x00000000u) ^ (r2)) & ((0x00000000u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r11 + 56)) = (uint32_t)r6;
    r7 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r11 + 64));
    { int64_t _d = (int64_t)(0x00000000u) - (r7);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((0x00000000u) ^ (r7)) & ((0x00000000u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r11 + 64)) = (uint32_t)r3;
    r12 = r11 + 0x00000090u;
    { int64_t _d = (int64_t)(r10) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r10) ^ (0x00000002u)) & ((r10) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r8 = _res;
    if (!fN) goto L082f461a;
L082f4502:
    goto L082f45ce;
L082f4504:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r12));
    r6 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r12 + 8));
    r5 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r12 + 16));
    r4 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r12 + 24));
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r12 + 32));
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r12 + 40));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r12 + 48));
    { int64_t _d = (int64_t)(0x00000000u) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((0x00000000u) ^ (r3)) & ((0x00000000u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = _res;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r12)) = (uint32_t)r7;
    { int64_t _d = (int64_t)(0x00000000u) - (r6);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((0x00000000u) ^ (r6)) & ((0x00000000u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r12 + 8)) = (uint32_t)r3;
    { int64_t _d = (int64_t)(0x00000000u) - (r5);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((0x00000000u) ^ (r5)) & ((0x00000000u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r12 + 16)) = (uint32_t)r6;
    { int64_t _d = (int64_t)(0x00000000u) - (r4);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((0x00000000u) ^ (r4)) & ((0x00000000u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r12 + 24)) = (uint32_t)r5;
    { int64_t _d = (int64_t)(0x00000000u) - (r0);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((0x00000000u) ^ (r0)) & ((0x00000000u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r12 + 32)) = (uint32_t)r4;
    { int64_t _d = (int64_t)(0x00000000u) - (r1);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((0x00000000u) ^ (r1)) & ((0x00000000u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r12 + 40)) = (uint32_t)r0;
    { int64_t _d = (int64_t)(0x00000000u) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((0x00000000u) ^ (r2)) & ((0x00000000u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r12 + 48)) = (uint32_t)r1;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r12 + 56));
    { int64_t _d = (int64_t)(0x00000000u) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((0x00000000u) ^ (r2)) & ((0x00000000u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = _res;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r12 + 56)) = (uint32_t)r7;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r12 + 64));
    { int64_t _d = (int64_t)(0x00000000u) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((0x00000000u) ^ (r3)) & ((0x00000000u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r12 + 64)) = (uint32_t)r6;
    r11 = r12 + 0x00000090u;
    r3 = r8 - 0x00000002u;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r12 + 144));
    r10 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r11 + 8));
    r9 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r11 + 16));
    r7 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r11 + 24));
    r6 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r11 + 32));
    r5 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r11 + 40));
    r4 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r11 + 48));
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r11 + 56));
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r11 + 64));
    { int64_t _d = (int64_t)(0x00000000u) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((0x00000000u) ^ (r2)) & ((0x00000000u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r12 + 144)) = (uint32_t)r2;
    r2 = 0x00000000u - r10;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r11 + 8)) = (uint32_t)r2;
    r2 = 0x00000000u - r9;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r11 + 16)) = (uint32_t)r2;
    { int64_t _d = (int64_t)(0x00000000u) - (r7);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((0x00000000u) ^ (r7)) & ((0x00000000u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = _res;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r11 + 24)) = (uint32_t)r7;
    { int64_t _d = (int64_t)(0x00000000u) - (r6);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((0x00000000u) ^ (r6)) & ((0x00000000u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r11 + 32)) = (uint32_t)r6;
    { int64_t _d = (int64_t)(0x00000000u) - (r5);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((0x00000000u) ^ (r5)) & ((0x00000000u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r11 + 40)) = (uint32_t)r5;
    { int64_t _d = (int64_t)(0x00000000u) - (r4);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((0x00000000u) ^ (r4)) & ((0x00000000u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r11 + 48)) = (uint32_t)r4;
    { int64_t _d = (int64_t)(0x00000000u) - (r0);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((0x00000000u) ^ (r0)) & ((0x00000000u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r11 + 56)) = (uint32_t)r0;
    { int64_t _d = (int64_t)(0x00000000u) - (r1);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((0x00000000u) ^ (r1)) & ((0x00000000u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r11 + 64)) = (uint32_t)r1;
    r12 = r11 + 0x00000090u;
    { int64_t _d = (int64_t)(r3) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000002u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r8 = _res;
    if (!fN) goto L082f4504;
L082f45ce:
    r3 = *(volatile uint32_t *)((_frame + 972));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 60));
    r7 = *(volatile uint32_t *)((_frame + 964));
    r5 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 84));
    r6 = *(volatile uint32_t *)((_frame + 968));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + (r6 << 2))) = (uint32_t)r2;
    goto L082f4614;
L082f45de:
    r10 = r0;
L082f45e0:
    r5 = *(volatile uint32_t *)((_frame + 976));
    r9 = r5 + 0x00000090u;
    r2 = *(volatile uint32_t *)((_frame + 964));
    r6 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 64));
    r6 = r6 + r9;
    *(volatile uint32_t *)((_frame + 960)) = (uint32_t)r6;
    r0 = *(volatile uint32_t *)((_frame + 972));
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 60));
    { int64_t _d = (int64_t)(r1) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000003u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = _res;
    *(volatile uint32_t *)((_frame + 940)) = (uint32_t)r7;
    goto L082f3d10;
L082f45fa:
    r10 = r0;
L082f45fc:
    r5 = *(volatile uint32_t *)((_frame + 976));
    r12 = r5 + 0x00000090u;
    r0 = *(volatile uint32_t *)((_frame + 964));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 64));
    r3 = r3 + r12;
    *(volatile uint32_t *)((_frame + 960)) = (uint32_t)r3;
    r7 = *(volatile uint32_t *)((_frame + 972));
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 60));
    { int64_t _d = (int64_t)(r1) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000003u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    *(volatile uint32_t *)((_frame + 940)) = (uint32_t)r2;
    goto L082f402c;
L082f4614:
    r4 = *(uint32_t *)(_frame + 988);
    r5 = *(uint32_t *)(_frame + 992);
    r6 = *(uint32_t *)(_frame + 996);
    r7 = *(uint32_t *)(_frame + 1000);
    r8 = *(uint32_t *)(_frame + 1004);
    r9 = *(uint32_t *)(_frame + 1008);
    r10 = *(uint32_t *)(_frame + 1012);
    r11 = *(uint32_t *)(_frame + 1016);
    return r0;
L082f461a:
    { int64_t _d = (int64_t)(r9) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r9) ^ (0x00000000u)) & ((r9) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082f4504;
L082f4622:
    r7 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r12));
    r6 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r12 + 8));
    r5 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r12 + 16));
    r4 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r12 + 24));
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r12 + 32));
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r12 + 40));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r12 + 48));
    { int64_t _d = (int64_t)(0x00000000u) - (r7);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((0x00000000u) ^ (r7)) & ((0x00000000u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r12)) = (uint32_t)r3;
    { int64_t _d = (int64_t)(0x00000000u) - (r6);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((0x00000000u) ^ (r6)) & ((0x00000000u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = _res;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r12 + 8)) = (uint32_t)r7;
    { int64_t _d = (int64_t)(0x00000000u) - (r5);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((0x00000000u) ^ (r5)) & ((0x00000000u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r12 + 16)) = (uint32_t)r6;
    { int64_t _d = (int64_t)(0x00000000u) - (r4);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((0x00000000u) ^ (r4)) & ((0x00000000u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r12 + 24)) = (uint32_t)r5;
    { int64_t _d = (int64_t)(0x00000000u) - (r0);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((0x00000000u) ^ (r0)) & ((0x00000000u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r12 + 32)) = (uint32_t)r4;
    { int64_t _d = (int64_t)(0x00000000u) - (r1);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((0x00000000u) ^ (r1)) & ((0x00000000u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r12 + 40)) = (uint32_t)r0;
    { int64_t _d = (int64_t)(0x00000000u) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((0x00000000u) ^ (r2)) & ((0x00000000u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r12 + 48)) = (uint32_t)r1;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r12 + 56));
    { int64_t _d = (int64_t)(0x00000000u) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((0x00000000u) ^ (r2)) & ((0x00000000u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r12 + 56)) = (uint32_t)r3;
    r7 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r12 + 64));
    { int64_t _d = (int64_t)(0x00000000u) - (r7);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((0x00000000u) ^ (r7)) & ((0x00000000u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r12 + 64)) = (uint32_t)r6;
    r12 = r12 + 0x00000090u;
    { int64_t _d = (int64_t)(r8) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (0x00000002u)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r8 = _res;
    if (!fN) goto L082f4504;
L082f4688:
    goto L082f45ce;
L082f468a:
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082f43d2;
L082f4690:
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8)) = (uint32_t)r3;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8 + 4)) = (uint32_t)r3;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8 + 8)) = (uint32_t)r3;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8 + 12)) = (uint32_t)r3;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8 + 16)) = (uint32_t)r3;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8 + 20)) = (uint32_t)r3;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8 + 24)) = (uint32_t)r3;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8 + 28)) = (uint32_t)r3;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8 + 32)) = (uint32_t)r3;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8 + 36)) = (uint32_t)r3;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8 + 40)) = (uint32_t)r3;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8 + 44)) = (uint32_t)r3;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8 + 48)) = (uint32_t)r3;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8 + 52)) = (uint32_t)r3;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8 + 56)) = (uint32_t)r3;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8 + 60)) = (uint32_t)r3;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8 + 64)) = (uint32_t)r3;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8 + 68)) = (uint32_t)r3;
    r8 = r8 + 0x00000048u;
    { int64_t _d = (int64_t)(r4) - (0x00000012u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000012u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    if (!fN) goto L082f43d2;
L082f46e2:
    goto L082f4470;
L082f46e8:
    r1 = *(volatile uint32_t *)((_frame + 952));
    { int64_t _d = (int64_t)(r1) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000000u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082f3d56;
L082f46f0:
    { int64_t _d = (int64_t)(r1) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000001u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082f4724;
L082f46f4:
    { int64_t _d = (int64_t)(r1) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000002u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082f470e;
L082f46f8:
    *(volatile uint32_t *)((_frame + 928)) = (uint32_t)r5;
    r0 = r7;
    r1 = r6;
    r2 = r11;
    r3 = r4;
    r0 = ext_082f3308(r0, r1, r2, r3);
    { uint64_t _s = (uint64_t)(r7) + (0x00000048u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r7) ^ _res) & ((0x00000048u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = _res;
    { uint64_t _s = (uint64_t)(r6) + (0x00000048u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r6) ^ _res) & ((0x00000048u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
    r8 = r8 + 0xFFFFFFFFu;
L082f470e:
    *(volatile uint32_t *)((_frame + 928)) = (uint32_t)r5;
    r0 = r7;
    r1 = r6;
    r2 = r11;
    r3 = r4;
    r0 = ext_082f3308(r0, r1, r2, r3);
    { uint64_t _s = (uint64_t)(r7) + (0x00000048u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r7) ^ _res) & ((0x00000048u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = _res;
    { uint64_t _s = (uint64_t)(r6) + (0x00000048u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r6) ^ _res) & ((0x00000048u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
    r8 = r8 + 0xFFFFFFFFu;
L082f4724:
    *(volatile uint32_t *)((_frame + 928)) = (uint32_t)r5;
    r0 = r7;
    r1 = r6;
    r2 = r11;
    r3 = r4;
    r0 = ext_082f3308(r0, r1, r2, r3);
    { uint64_t _s = (uint64_t)(r7) + (0x00000048u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r7) ^ _res) & ((0x00000048u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = _res;
    { uint64_t _s = (uint64_t)(r6) + (0x00000048u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r6) ^ _res) & ((0x00000048u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
    r8 = r8 + 0xFFFFFFFFu;
    { int64_t _d = (int64_t)(r8) - (0xFFFFFFFFu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (0xFFFFFFFFu)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082f3d56;
L082f4742:
    goto L082f3dac;
L082f4746:
    { int64_t _d = (int64_t)(r8) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (0x00000000u)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082f3df0;
L082f474e:
    { int64_t _d = (int64_t)(r8) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (0x00000001u)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082f47de;
L082f4754:
    { int64_t _d = (int64_t)(r8) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (0x00000002u)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082f47cc;
L082f475a:
    { int64_t _d = (int64_t)(r8) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (0x00000003u)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082f47ba;
L082f4760:
    { int64_t _d = (int64_t)(r8) - (0x00000004u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (0x00000004u)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082f47a8;
L082f4766:
    { int64_t _d = (int64_t)(r8) - (0x00000005u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (0x00000005u)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082f4796;
L082f476c:
    { int64_t _d = (int64_t)(r8) - (0x00000006u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (0x00000006u)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082f4784;
L082f4772:
    r0 = r6;
    r1 = r5;
    r2 = r11;
    r3 = r4;
    r0 = ext_082f3830(r0, r1, r2, r3);
    { uint64_t _s = (uint64_t)(r6) + (0x00000048u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r6) ^ _res) & ((0x00000048u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
    { uint64_t _s = (uint64_t)(r5) + (0x00000048u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000048u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    { int64_t _d = (int64_t)(r7) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000001u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = _res;
L082f4784:
    r0 = r6;
    r1 = r5;
    r2 = r11;
    r3 = r4;
    r0 = ext_082f3830(r0, r1, r2, r3);
    { uint64_t _s = (uint64_t)(r6) + (0x00000048u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r6) ^ _res) & ((0x00000048u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
    { uint64_t _s = (uint64_t)(r5) + (0x00000048u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000048u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    { int64_t _d = (int64_t)(r7) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000001u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = _res;
L082f4796:
    r0 = r6;
    r1 = r5;
    r2 = r11;
    r3 = r4;
    r0 = ext_082f3830(r0, r1, r2, r3);
    { uint64_t _s = (uint64_t)(r6) + (0x00000048u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r6) ^ _res) & ((0x00000048u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
    { uint64_t _s = (uint64_t)(r5) + (0x00000048u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000048u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    { int64_t _d = (int64_t)(r7) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000001u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = _res;
L082f47a8:
    r0 = r6;
    r1 = r5;
    r2 = r11;
    r3 = r4;
    r0 = ext_082f3830(r0, r1, r2, r3);
    { uint64_t _s = (uint64_t)(r6) + (0x00000048u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r6) ^ _res) & ((0x00000048u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
    { uint64_t _s = (uint64_t)(r5) + (0x00000048u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000048u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    { int64_t _d = (int64_t)(r7) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000001u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = _res;
L082f47ba:
    r0 = r6;
    r1 = r5;
    r2 = r11;
    r3 = r4;
    r0 = ext_082f3830(r0, r1, r2, r3);
    { uint64_t _s = (uint64_t)(r6) + (0x00000048u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r6) ^ _res) & ((0x00000048u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
    { uint64_t _s = (uint64_t)(r5) + (0x00000048u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000048u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    { int64_t _d = (int64_t)(r7) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000001u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = _res;
L082f47cc:
    r0 = r6;
    r1 = r5;
    r2 = r11;
    r3 = r4;
    r0 = ext_082f3830(r0, r1, r2, r3);
    { uint64_t _s = (uint64_t)(r6) + (0x00000048u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r6) ^ _res) & ((0x00000048u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
    { uint64_t _s = (uint64_t)(r5) + (0x00000048u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000048u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    { int64_t _d = (int64_t)(r7) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000001u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = _res;
L082f47de:
    r0 = r6;
    r1 = r5;
    r2 = r11;
    r3 = r4;
    r0 = ext_082f3830(r0, r1, r2, r3);
    { uint64_t _s = (uint64_t)(r6) + (0x00000048u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r6) ^ _res) & ((0x00000048u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
    { uint64_t _s = (uint64_t)(r5) + (0x00000048u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000048u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    { int64_t _d = (int64_t)(r7) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000001u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = _res;
    { int64_t _d = (int64_t)(r7) - (0xFFFFFFFFu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0xFFFFFFFFu)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082f3df0;
L082f47f8:
    goto L082f3e80;
L082f47fc:
    r0 = *(volatile uint32_t *)((_frame + 952));
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082f407a;
L082f4804:
    { int64_t _d = (int64_t)(r0) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000001u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082f4838;
L082f4808:
    { int64_t _d = (int64_t)(r0) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000002u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082f4822;
L082f480c:
    *(volatile uint32_t *)((_frame + 928)) = (uint32_t)r8;
    r0 = r6;
    r1 = r5;
    r2 = r11;
    r3 = r4;
    r0 = ext_082f359c(r0, r1, r2, r3);
    { uint64_t _s = (uint64_t)(r6) + (0x00000048u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r6) ^ _res) & ((0x00000048u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
    { uint64_t _s = (uint64_t)(r5) + (0x00000048u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000048u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    { int64_t _d = (int64_t)(r7) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000001u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = _res;
L082f4822:
    *(volatile uint32_t *)((_frame + 928)) = (uint32_t)r8;
    r0 = r6;
    r1 = r5;
    r2 = r11;
    r3 = r4;
    r0 = ext_082f359c(r0, r1, r2, r3);
    { uint64_t _s = (uint64_t)(r6) + (0x00000048u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r6) ^ _res) & ((0x00000048u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
    { uint64_t _s = (uint64_t)(r5) + (0x00000048u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000048u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    { int64_t _d = (int64_t)(r7) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000001u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = _res;
L082f4838:
    *(volatile uint32_t *)((_frame + 928)) = (uint32_t)r8;
    r0 = r6;
    r1 = r5;
    r2 = r11;
    r3 = r4;
    r0 = ext_082f359c(r0, r1, r2, r3);
    { uint64_t _s = (uint64_t)(r6) + (0x00000048u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r6) ^ _res) & ((0x00000048u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
    { uint64_t _s = (uint64_t)(r5) + (0x00000048u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000048u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    { int64_t _d = (int64_t)(r7) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000001u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = _res;
    { int64_t _d = (int64_t)(r7) - (0xFFFFFFFFu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0xFFFFFFFFu)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082f4082;
L082f4856:
    goto L082f40de;
L082f4858:
    { int64_t _d = (int64_t)(r8) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (0x00000000u)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082f411e;
L082f4860:
    { int64_t _d = (int64_t)(r8) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (0x00000001u)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082f48f0;
L082f4866:
    { int64_t _d = (int64_t)(r8) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (0x00000002u)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082f48de;
L082f486c:
    { int64_t _d = (int64_t)(r8) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (0x00000003u)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082f48cc;
L082f4872:
    { int64_t _d = (int64_t)(r8) - (0x00000004u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (0x00000004u)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082f48ba;
L082f4878:
    { int64_t _d = (int64_t)(r8) - (0x00000005u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (0x00000005u)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082f48a8;
L082f487e:
    { int64_t _d = (int64_t)(r8) - (0x00000006u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (0x00000006u)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082f4896;
L082f4884:
    r0 = r6;
    r1 = r5;
    r2 = r11;
    r3 = r4;
    r0 = ext_082f3990(r0, r1, r2, r3);
    { uint64_t _s = (uint64_t)(r6) + (0x00000048u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r6) ^ _res) & ((0x00000048u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
    { uint64_t _s = (uint64_t)(r5) + (0x00000048u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000048u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    { int64_t _d = (int64_t)(r7) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000001u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = _res;
L082f4896:
    r0 = r6;
    r1 = r5;
    r2 = r11;
    r3 = r4;
    r0 = ext_082f3990(r0, r1, r2, r3);
    { uint64_t _s = (uint64_t)(r6) + (0x00000048u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r6) ^ _res) & ((0x00000048u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
    { uint64_t _s = (uint64_t)(r5) + (0x00000048u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000048u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    { int64_t _d = (int64_t)(r7) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000001u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = _res;
L082f48a8:
    r0 = r6;
    r1 = r5;
    r2 = r11;
    r3 = r4;
    r0 = ext_082f3990(r0, r1, r2, r3);
    { uint64_t _s = (uint64_t)(r6) + (0x00000048u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r6) ^ _res) & ((0x00000048u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
    { uint64_t _s = (uint64_t)(r5) + (0x00000048u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000048u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    { int64_t _d = (int64_t)(r7) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000001u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = _res;
L082f48ba:
    r0 = r6;
    r1 = r5;
    r2 = r11;
    r3 = r4;
    r0 = ext_082f3990(r0, r1, r2, r3);
    { uint64_t _s = (uint64_t)(r6) + (0x00000048u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r6) ^ _res) & ((0x00000048u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
    { uint64_t _s = (uint64_t)(r5) + (0x00000048u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000048u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    { int64_t _d = (int64_t)(r7) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000001u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = _res;
L082f48cc:
    r0 = r6;
    r1 = r5;
    r2 = r11;
    r3 = r4;
    r0 = ext_082f3990(r0, r1, r2, r3);
    { uint64_t _s = (uint64_t)(r6) + (0x00000048u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r6) ^ _res) & ((0x00000048u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
    { uint64_t _s = (uint64_t)(r5) + (0x00000048u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000048u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    { int64_t _d = (int64_t)(r7) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000001u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = _res;
L082f48de:
    r0 = r6;
    r1 = r5;
    r2 = r11;
    r3 = r4;
    r0 = ext_082f3990(r0, r1, r2, r3);
    { uint64_t _s = (uint64_t)(r6) + (0x00000048u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r6) ^ _res) & ((0x00000048u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
    { uint64_t _s = (uint64_t)(r5) + (0x00000048u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000048u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    { int64_t _d = (int64_t)(r7) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000001u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = _res;
L082f48f0:
    r0 = r6;
    r1 = r5;
    r2 = r11;
    r3 = r4;
    r0 = ext_082f3990(r0, r1, r2, r3);
    { uint64_t _s = (uint64_t)(r6) + (0x00000048u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r6) ^ _res) & ((0x00000048u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
    { uint64_t _s = (uint64_t)(r5) + (0x00000048u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000048u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    { int64_t _d = (int64_t)(r7) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000001u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = _res;
    { int64_t _d = (int64_t)(r7) - (0xFFFFFFFFu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0xFFFFFFFFu)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082f411e;
L082f490a:
    goto L082f41ae;
    return r0;
}

/*
 * app_fn_082e6b84 -- S865 stock function at 0x082e6b84.
 *
 * C conversion (Task FI2, 2026-12-19) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (verify_ej.py, full chain, fresh Task FI2 run,
 * 2026-12-19): standard seeded differential PASS (56 cases);
 * generic directed corpora 100+42 compared, zero failures;
 * bespoke formed corpora 2 compared, zero failures; block
 * coverage 17/17 (full).
 * This is one of the six FP-arithmetic records (vnmul):
 * its candidate is built hard-float under the per-record
 * declaration (gen_band.FP_HARD, verify_dn.build_cand
 * mechanism check: no __aeabi_* FP libcalls, candidate
 * disassembly contains VFP arithmetic), the Task FI tier
 * that closed RESULTS-FH section 4.3's ceiling.
 * The last block (0x082e6c56) is the |s17| >= 0.5 arm of
 * the correlation tail: s17 is the ratio formed at
 * 0x082e6bfe from sums over the two entry arrays (r1,
 * r2; count = r0), and the seeded corpora never drew a
 * ratio that large. The bespoke cases form perfectly
 * correlated pairs (ratios exactly 1 and 2 in exact
 * arithmetic), landing in the arm on both its entries.
 * Callees are external symbols (ext_*), resolved by the link map.
 */

#include <stdint.h>
#include <stddef.h>

uint32_t ext_0821c028(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08303c88(uint32_t, uint32_t, uint32_t, uint32_t);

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

static inline __attribute__((always_inline)) float _f32(uint32_t b)
{   float f; __builtin_memcpy(&f, &b, 4); return f; }
static inline __attribute__((always_inline)) uint32_t _u32f(float f)
{   uint32_t b; __builtin_memcpy(&b, &f, 4); return b; }
uint32_t app_fn_082e6b84(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    uint32_t s0 = 0;
    uint32_t s12 = 0;
    uint32_t s13 = 0;
    uint32_t s14 = 0;
    uint32_t s15 = 0;
    uint32_t s16 = 0;
    uint32_t s17 = 0;
    uint32_t s18 = 0;
    uint32_t s19 = 0;
    uint32_t s20 = 0;
    uint32_t s21 = 0;
    uint32_t s22 = 0;
    uint32_t s23 = 0;
    uint32_t lr_ = 0, _res = 0;
    uintptr_t _ea = 0; (void)_ea;
    int fN = 0, fZ = 0, fC = 0, fV = 0;
    int fpN = 0, fpZ = 0, fpC = 0, fpV = 0;
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + 1024; _p++) *_p = 0;
    (void)_frame; (void)lr_;
    goto L082e6b84;
L082e6b84:
    *(uint32_t *)(_frame + 992) = r4;
    *(uint32_t *)(_frame + 996) = r5;
    *(uint32_t *)(_frame + 1000) = r6;
    *(uint32_t *)(_frame + 1004) = r7;
    *(uint32_t *)(_frame + 1008) = r8;
    *(uint32_t *)(_frame + 1012) = r9;
    *(uint32_t *)(_frame + 1016) = r10;
    *(uint32_t *)(_frame + 1020) = lr_;
    *(uint32_t *)(_frame + 960) = s16;
    *(uint32_t *)(_frame + 964) = s17;
    *(uint32_t *)(_frame + 968) = s18;
    *(uint32_t *)(_frame + 972) = s19;
    *(uint32_t *)(_frame + 976) = s20;
    *(uint32_t *)(_frame + 980) = s21;
    *(uint32_t *)(_frame + 984) = s22;
    *(uint32_t *)(_frame + 988) = s23;
    s18 = 0x00000000u;
    r10 = 0x0607EDC3u;
    r4 = r0;
    r6 = r1;
    r5 = r2;
    r9 = r1 - 0x00000004u;
    r8 = r2 - 0x00000004u;
    r7 = 0x00000000u;
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    s16 = s18;
    s17 = s18;
    s22 = s18;
    s19 = s18;
L082e6bb6:
    { int64_t _d = (int64_t)(r4) - (r7);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (r7)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fZ && (fN == fV))) goto L082e6cb2;
L082e6bba:
    s15 = r4;
    s0 = _u32f(-(_f32(s19) * _f32(s19)));
    s15 = _u32f((float)(int32_t)s15);
    s0 = _u32f(__builtin_fmaf(_f32(s22), _f32(s15), _f32(s0)));
    { uint32_t _a = s0, _b = 0u; int _nan = ((_a & 0x7F800000u) == 0x7F800000u && (_a & 0x7FFFFFu)) || ((_b & 0x7F800000u) == 0x7F800000u && (_b & 0x7FFFFFu)); uint32_t _ka = (_a & 0x80000000u) ? ~_a : (_a | 0x80000000u); uint32_t _kb = (_b & 0x80000000u) ? ~_b : (_b | 0x80000000u); int _eq = (_a == _b) || ((_a & 0x7FFFFFFFu) == 0 && (_b & 0x7FFFFFFFu) == 0); fpN = _nan ? 0 : (_ka < _kb); fpZ = _nan ? 0 : _eq; fpC = _nan ? 1 : (_ka >= _kb); fpV = _nan; }
    fN = fpN; fZ = fpZ; fC = fpC; fV = fpV; /* vmrs apsr_nzcv, fpscr (Task FI) */
    if (fZ) goto L082e6cee;
L082e6bd6:
    s21 = _u32f(-(_f32(s16) * _f32(s19)));
    s21 = _u32f(__builtin_fmaf(_f32(s17), _f32(s15), _f32(s21)));
    s17 = _u32f(-(_f32(s17) * _f32(s19)));
    s20 = _u32f(_f32(s21) / _f32(s0));
    s17 = _u32f(__builtin_fmaf(_f32(s22), _f32(s16), _f32(s17)));
    s16 = _u32f(-(_f32(s16) * _f32(s16)));
    s19 = _u32f(_f32(s17) / _f32(s0));
    s16 = _u32f(__builtin_fmaf(_f32(s18), _f32(s15), _f32(s16)));
    s0 = _u32f(_f32(s0) * _f32(s16));
    r0 = ext_08303c88(r0, r1, r2, r3);
    s17 = _u32f(_f32(s21) / _f32(s0));
L082e6c02:
    r0 = 0x0607EC9Fu;
    r1 = 0x00000003u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    s18 = 0x447A0000u;
    s16 = 0x49742400u;
    s15 = _u32f(_f32(s17) * _f32(s18));
    s13 = _u32f(_f32(s19) * _f32(s18));
    s15 = (uint32_t)(int32_t)_f32(s15);
    s14 = _u32f(_f32(s20) * _f32(s16));
    *(volatile uint32_t *)((_frame + 952)) = s15;
    s15 = (uint32_t)(int32_t)_f32(s13);
    r3 = s15;
    s15 = (uint32_t)(int32_t)_f32(s14);
    r2 = s15;
    r0 = ext_0821c028(r0, r1, r2, r3);
    s15 = 0x3F000000u;
    { uint32_t _a = s17, _b = s15; int _nan = ((_a & 0x7F800000u) == 0x7F800000u && (_a & 0x7FFFFFu)) || ((_b & 0x7F800000u) == 0x7F800000u && (_b & 0x7FFFFFu)); uint32_t _ka = (_a & 0x80000000u) ? ~_a : (_a | 0x80000000u); uint32_t _kb = (_b & 0x80000000u) ? ~_b : (_b | 0x80000000u); int _eq = (_a == _b) || ((_a & 0x7FFFFFFFu) == 0 && (_b & 0x7FFFFFFFu) == 0); fpN = _nan ? 0 : (_ka < _kb); fpZ = _nan ? 0 : _eq; fpC = _nan ? 1 : (_ka >= _kb); fpV = _nan; }
    fN = fpN; fZ = fpZ; fC = fpC; fV = fpV; /* vmrs apsr_nzcv, fpscr (Task FI) */
    s14 = s16;
    if ((fN == fV)) goto L082e6c56;
L082e6c48:
    s15 = 0xBF000000u;
    { uint32_t _a = s17, _b = s15; int _nan = ((_a & 0x7F800000u) == 0x7F800000u && (_a & 0x7FFFFFu)) || ((_b & 0x7F800000u) == 0x7F800000u && (_b & 0x7FFFFFu)); uint32_t _ka = (_a & 0x80000000u) ? ~_a : (_a | 0x80000000u); uint32_t _kb = (_b & 0x80000000u) ? ~_b : (_b | 0x80000000u); int _eq = (_a == _b) || ((_a & 0x7FFFFFFFu) == 0 && (_b & 0x7FFFFFFFu) == 0); fpN = _nan ? 0 : (_ka < _kb); fpZ = _nan ? 0 : _eq; fpC = _nan ? 1 : (_ka >= _kb); fpV = _nan; }
    fN = fpN; fZ = fpZ; fC = fpC; fV = fpV; /* vmrs apsr_nzcv, fpscr (Task FI) */
    if ((fC && !fZ)) goto L082e6cfc;
L082e6c56:
    r3 = r4 + 0x40000000u;
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r3 = r6 + sh_lsl(r3, 2u);
    s15 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    r3 = 0x1424669Cu;
    s15 = _u32f((float)s15);
    s13 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    r4 = sh_lsl(r4, 0x00000001u);
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    s19 = _u32f(__builtin_fmaf(_f32(s15), _f32(s20), _f32(s19)));
    s15 = _u32f(_f32(s13) / _f32(s14));
    s13 = r4;
    s12 = _u32f((float)(int32_t)s13);
    s15 = _u32f(_f32(s15) + _f32(s20));
    s13 = _u32f(_f32(s19) / _f32(s12));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 4)) = s15;
    s13 = _u32f(__builtin_fmaf(_f32(s15), _f32(s14), _f32(s13)));
    s15 = s13;
L082e6c94:
    r4 = 0x1424669Cu;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3)) = s15;
    s15 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4));
    s14 = 0x446D8000u;
    { uint32_t _a = s15, _b = s14; int _nan = ((_a & 0x7F800000u) == 0x7F800000u && (_a & 0x7FFFFFu)) || ((_b & 0x7F800000u) == 0x7F800000u && (_b & 0x7FFFFFu)); uint32_t _ka = (_a & 0x80000000u) ? ~_a : (_a | 0x80000000u); uint32_t _kb = (_b & 0x80000000u) ? ~_b : (_b | 0x80000000u); int _eq = (_a == _b) || ((_a & 0x7FFFFFFFu) == 0 && (_b & 0x7FFFFFFFu) == 0); fpN = _nan ? 0 : (_ka < _kb); fpZ = _nan ? 0 : _eq; fpC = _nan ? 1 : (_ka >= _kb); fpV = _nan; }
    fN = fpN; fZ = fpZ; fC = fpC; fV = fpV; /* vmrs apsr_nzcv, fpscr (Task FI) */
    if ((fN != fV)) goto L082e6d46;
L082e6cac:
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4)) = s14;
    goto L082e6d54;
L082e6cb2:
    _ea = (uintptr_t)(((uint8_t *)(uintptr_t)r8 + 4));
    r3 = *(volatile uint32_t *)(((uint8_t *)_ea));
    r8 = (uint32_t)_ea;
    *(volatile uint32_t *)((_frame + 952)) = (uint32_t)r3;
    _ea = (uintptr_t)(((uint8_t *)(uintptr_t)r9 + 4));
    r3 = *(volatile uint32_t *)(((uint8_t *)_ea));
    r9 = (uint32_t)_ea;
    r2 = r7;
    r1 = 0x00000003u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r10;
    r0 = ext_0821c028(r0, r1, r2, r3);
    s15 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r9));
    s14 = _u32f((float)s15);
    s15 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8));
    s15 = _u32f((float)(int32_t)s15);
    s22 = _u32f(__builtin_fmaf(_f32(s14), _f32(s14), _f32(s22)));
    { uint64_t _s = (uint64_t)(r7) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r7) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = _res;
    s17 = _u32f(__builtin_fmaf(_f32(s14), _f32(s15), _f32(s17)));
    s18 = _u32f(__builtin_fmaf(_f32(s15), _f32(s15), _f32(s18)));
    s19 = _u32f(_f32(s19) + _f32(s14));
    s16 = _u32f(_f32(s16) + _f32(s15));
    goto L082e6bb6;
L082e6cee:
    s17 = 0x00000000u;
    s19 = s17;
    s20 = s17;
    goto L082e6c02;
L082e6cfc:
    s15 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5));
    s13 = _u32f((float)(int32_t)s15);
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082e6d06:
    { int64_t _d = (int64_t)(r3) - (r4);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r4)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fN != fV)) goto L082e6d28;
L082e6d0a:
    r4 = sh_lsl(r4, 0x00000001u);
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    s15 = r4;
    s15 = _u32f((float)(int32_t)s15);
    r3 = 0x1424669Cu;
    s12 = _u32f(_f32(s13) / _f32(s15));
    s15 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 4));
    s12 = _u32f(__builtin_fmaf(_f32(s15), _f32(s14), _f32(s12)));
    s15 = s12;
    goto L082e6c94;
L082e6d28:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + (r3 << 2)));
    s15 = r2;
    s15 = _u32f((float)(int32_t)s15);
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    { uint32_t _a = s15, _b = s13; int _nan = ((_a & 0x7F800000u) == 0x7F800000u && (_a & 0x7FFFFFu)) || ((_b & 0x7F800000u) == 0x7F800000u && (_b & 0x7FFFFFu)); uint32_t _ka = (_a & 0x80000000u) ? ~_a : (_a | 0x80000000u); uint32_t _kb = (_b & 0x80000000u) ? ~_b : (_b | 0x80000000u); int _eq = (_a == _b) || ((_a & 0x7FFFFFFFu) == 0 && (_b & 0x7FFFFFFFu) == 0); fpN = _nan ? 0 : (_ka < _kb); fpZ = _nan ? 0 : _eq; fpC = _nan ? 1 : (_ka >= _kb); fpV = _nan; }
    fN = fpN; fZ = fpZ; fC = fpC; fV = fpV; /* vmrs apsr_nzcv, fpscr (Task FI) */
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fN) {
        s13 = s15;
    }
    goto L082e6d06;
L082e6d46:
    s14 = 0xC46D8000u;
    { uint32_t _a = s15, _b = s14; int _nan = ((_a & 0x7F800000u) == 0x7F800000u && (_a & 0x7FFFFFu)) || ((_b & 0x7F800000u) == 0x7F800000u && (_b & 0x7FFFFFu)); uint32_t _ka = (_a & 0x80000000u) ? ~_a : (_a | 0x80000000u); uint32_t _kb = (_b & 0x80000000u) ? ~_b : (_b | 0x80000000u); int _eq = (_a == _b) || ((_a & 0x7FFFFFFFu) == 0 && (_b & 0x7FFFFFFFu) == 0); fpN = _nan ? 0 : (_ka < _kb); fpZ = _nan ? 0 : _eq; fpC = _nan ? 1 : (_ka >= _kb); fpV = _nan; }
    fN = fpN; fZ = fpZ; fC = fpC; fV = fpV; /* vmrs apsr_nzcv, fpscr (Task FI) */
    if ((!fC || fZ)) goto L082e6cac;
L082e6d54:
    s15 = (uint32_t)(int32_t)_f32(s15);
    s13 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4));
    s14 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    r0 = 0x0607EC4Cu;
    r3 = s15;
    s13 = (uint32_t)(int32_t)_f32(s13);
    s18 = _u32f(_f32(s14) * _f32(s18));
    r3 = (uint32_t)((int32_t)(r3 << 16) >> 16);
    s15 = (uint32_t)(int32_t)_f32(s18);
    *(volatile uint32_t *)((_frame + 952)) = (uint32_t)r3;
    r3 = s13;
    r2 = s15;
    r3 = (uint32_t)((int32_t)(r3 << 16) >> 16);
    r1 = 0x00000003u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0821c028(r0, r1, r2, r3);
    s15 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4));
    s15 = (uint32_t)(int32_t)_f32(s15);
    r3 = s15;
    r0 = (uint32_t)((int32_t)(r3 << 16) >> 16);
    s16 = *(uint32_t *)(_frame + 960);
    s17 = *(uint32_t *)(_frame + 964);
    s18 = *(uint32_t *)(_frame + 968);
    s19 = *(uint32_t *)(_frame + 972);
    s20 = *(uint32_t *)(_frame + 976);
    s21 = *(uint32_t *)(_frame + 980);
    s22 = *(uint32_t *)(_frame + 984);
    s23 = *(uint32_t *)(_frame + 988);
    r4 = *(uint32_t *)(_frame + 992);
    r5 = *(uint32_t *)(_frame + 996);
    r6 = *(uint32_t *)(_frame + 1000);
    r7 = *(uint32_t *)(_frame + 1004);
    r8 = *(uint32_t *)(_frame + 1008);
    r9 = *(uint32_t *)(_frame + 1012);
    r10 = *(uint32_t *)(_frame + 1016);
    return r0;
    return r0;
}

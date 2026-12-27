/*
 * boot_080067e0 — shared-body unit, flash span [0x080067e0, 0x080068b0).
 * Task HO: the fragment family is converted as ONE unit at the whole
 * parent extent; every entry below was proven as an entry by
 * bootregion_probe.py (per-entry cases, coverage over the
 * union body). See decomp/cwork/RESULTS-HO.md.
 */
#include <stdint.h>
#include <stddef.h>

static int _shc;
static inline __attribute__((always_inline)) uint32_t sh_asr(uint32_t v, uint32_t n)
{   n &= 0xFFu;
    if (n == 0) { _shc = -1; return (uint32_t)(int32_t)v; }
    if (n < 32) { _shc = (int)(((int32_t)v >> (n - 1)) & 1); return (uint32_t)((int32_t)v >> n); }
    _shc = (int)((v >> 31) & 1u); return (uint32_t)((int32_t)v >> 31); }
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
static inline __attribute__((always_inline)) uint32_t sh_ror(uint32_t v, uint32_t n)
{   uint32_t m;
    n &= 0xFFu;
    if (n == 0) { _shc = -1; return v; }
    m = n & 31u;
    if (m == 0) { _shc = (int)((v >> 31) & 1u); return v; }
    v = (v >> m) | (v << (32 - m)); _shc = (int)((v >> 31) & 1u); return v; }
static inline __attribute__((always_inline)) uint32_t sh_rrx(uint32_t v, uint32_t c)
{   _shc = (int)(v & 1u); return (c << 31) | (v >> 1); }

__attribute__((section(".text.func_080067e0"), used))
uint32_t boot_080067e0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    int fpN = 0, fpZ = 0, fpC = 0, fpV = 0;
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + 1024; _p++) *_p = 0;
    (void)_frame; (void)lr_;
    goto L080067e0;
L080067e0:
    r2 = ~sh_asr(r2, 24u);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    /* itet: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r0 = r1;
    }
    if (fZ) {
        r3 = ~sh_asr(r3, 24u);
        _res = r3;
        fN = (int)(_res >> 31); fZ = (_res == 0);
        if (_shc >= 0) fC = _shc;
    }
    if (!fZ) {
        r1 = r0;
    }
    r2 = sh_lsl(r0, 0x00000009u);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    /* itte: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r3 = sh_lsl(r1, 0x00000009u);
        _res = r3;
        fN = (int)(_res >> 31); fZ = (_res == 0);
        if (_shc >= 0) fC = _shc;
    }
    if (fZ) {
        _res = (r0 ^ r1);
        fN = (int)(_res >> 31); fZ = (_res == 0);
    }
    if (!fZ) {
        r0 = (r0 | 0x00400000u);
    }
    return r0;
    return r0;
}

__attribute__((section(".text.func_08006800"), used))
uint32_t boot_08006800(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    int fpN = 0, fpZ = 0, fpC = 0, fpV = 0;
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + 1024; _p++) *_p = 0;
    (void)_frame; (void)lr_;
    goto L08006800;
L08006800:
    r3 = 0x00000000u;
    goto L08006810;
L08006810:
    r12 = r0;
    _res = r12;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        return r0;
    }
L08006818:
    r3 = (r3 | 0x4B000000u);
    r1 = r0;
    r0 = 0x00000000u;
    goto L0800685e;
L0800685e:
    r3 = r3 - 0x00800000u;
    r2 = r12 ? (uint32_t)__builtin_clz(r12) : 32u;
    { int64_t _d = (int64_t)(r2) - (0x00000008u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000008u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    r3 = r3 - sh_lsl(r2, 23u);
    if ((fN != fV)) goto L08006890;
L0800686e:
    r12 = r1 << (r2 & 0xFFu);
    r3 = r3 + r12;
    r12 = r0 << (r2 & 0xFFu);
    r2 = 0x00000020u - r2;
    { int64_t _d = (int64_t)(r12) - (0x80000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r12) ^ (0x80000000u)) & ((r12) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = r0 >> (r2 & 0xFFu);
    { uint64_t _s = (uint64_t)(r3) + (r2) + fC;
      _res = (uint32_t)_s; }
    r0 = _res;
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r0 = (r0 & ~0x00000001u);
    }
    return r0;
L08006890:
    r2 = r2 + 0x00000020u;
    r12 = r1 << (r2 & 0xFFu);
    r2 = 0x00000020u - r2;
    r0 = (r0 | sh_lsl(r12, 1u));
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r2 = r1 >> (r2 & 0xFFu);
    { uint64_t _s = (uint64_t)(r3) + (r2) + fC;
      _res = (uint32_t)_s; }
    r0 = _res;
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r0 = (r0 & ~sh_lsr(r12, 31u));
    }
    return r0;
    return r0;
}

__attribute__((section(".text.func_08006808"), used))
uint32_t boot_08006808(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    int fpN = 0, fpZ = 0, fpC = 0, fpV = 0;
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + 1024; _p++) *_p = 0;
    (void)_frame; (void)lr_;
    goto L08006808;
L08006808:
    r3 = (r0 & 0x80000000u);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fN) {
        r0 = 0x00000000u - r0;
    }
    r12 = r0;
    _res = r12;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        return r0;
    }
L08006818:
    r3 = (r3 | 0x4B000000u);
    r1 = r0;
    r0 = 0x00000000u;
    goto L0800685e;
L0800685e:
    r3 = r3 - 0x00800000u;
    r2 = r12 ? (uint32_t)__builtin_clz(r12) : 32u;
    { int64_t _d = (int64_t)(r2) - (0x00000008u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000008u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    r3 = r3 - sh_lsl(r2, 23u);
    if ((fN != fV)) goto L08006890;
L0800686e:
    r12 = r1 << (r2 & 0xFFu);
    r3 = r3 + r12;
    r12 = r0 << (r2 & 0xFFu);
    r2 = 0x00000020u - r2;
    { int64_t _d = (int64_t)(r12) - (0x80000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r12) ^ (0x80000000u)) & ((r12) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = r0 >> (r2 & 0xFFu);
    { uint64_t _s = (uint64_t)(r3) + (r2) + fC;
      _res = (uint32_t)_s; }
    r0 = _res;
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r0 = (r0 & ~0x00000001u);
    }
    return r0;
L08006890:
    r2 = r2 + 0x00000020u;
    r12 = r1 << (r2 & 0xFFu);
    r2 = 0x00000020u - r2;
    r0 = (r0 | sh_lsl(r12, 1u));
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r2 = r1 >> (r2 & 0xFFu);
    { uint64_t _s = (uint64_t)(r3) + (r2) + fC;
      _res = (uint32_t)_s; }
    r0 = _res;
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r0 = (r0 & ~sh_lsr(r12, 31u));
    }
    return r0;
    return r0;
}

__attribute__((section(".text.func_08006824"), used))
uint32_t boot_08006824(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    int fpN = 0, fpZ = 0, fpC = 0, fpV = 0;
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + 1024; _p++) *_p = 0;
    (void)_frame; (void)lr_;
    goto L08006824;
L08006824:
    r2 = (r0 | r1);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        return r0;
    }
L0800682c:
    r3 = 0x00000000u;
    goto L08006848;
L08006848:
    r12 = r1;
    _res = r12;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ittt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r12 = r0;
    }
    if (fZ) {
        r1 = r0;
    }
    if (fZ) {
        r0 = 0x00000000u;
    }
    r3 = (r3 | 0x5B000000u);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r3 = r3 - 0x10000000u;
    }
    r3 = r3 - 0x00800000u;
    r2 = r12 ? (uint32_t)__builtin_clz(r12) : 32u;
    { int64_t _d = (int64_t)(r2) - (0x00000008u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000008u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    r3 = r3 - sh_lsl(r2, 23u);
    if ((fN != fV)) goto L08006890;
L0800686e:
    r12 = r1 << (r2 & 0xFFu);
    r3 = r3 + r12;
    r12 = r0 << (r2 & 0xFFu);
    r2 = 0x00000020u - r2;
    { int64_t _d = (int64_t)(r12) - (0x80000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r12) ^ (0x80000000u)) & ((r12) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = r0 >> (r2 & 0xFFu);
    { uint64_t _s = (uint64_t)(r3) + (r2) + fC;
      _res = (uint32_t)_s; }
    r0 = _res;
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r0 = (r0 & ~0x00000001u);
    }
    return r0;
L08006890:
    r2 = r2 + 0x00000020u;
    r12 = r1 << (r2 & 0xFFu);
    r2 = 0x00000020u - r2;
    r0 = (r0 | sh_lsl(r12, 1u));
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r2 = r1 >> (r2 & 0xFFu);
    { uint64_t _s = (uint64_t)(r3) + (r2) + fC;
      _res = (uint32_t)_s; }
    r0 = _res;
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r0 = (r0 & ~sh_lsr(r12, 31u));
    }
    return r0;
    return r0;
}

__attribute__((section(".text.func_0800682c"), used))
uint32_t boot_0800682c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    int fpN = 0, fpZ = 0, fpC = 0, fpV = 0;
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + 1024; _p++) *_p = 0;
    (void)_frame; (void)lr_;
    goto L0800682c;
L0800682c:
    r3 = 0x00000000u;
    goto L08006848;
L08006848:
    r12 = r1;
    _res = r12;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ittt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r12 = r0;
    }
    if (fZ) {
        r1 = r0;
    }
    if (fZ) {
        r0 = 0x00000000u;
    }
    r3 = (r3 | 0x5B000000u);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r3 = r3 - 0x10000000u;
    }
    r3 = r3 - 0x00800000u;
    r2 = r12 ? (uint32_t)__builtin_clz(r12) : 32u;
    { int64_t _d = (int64_t)(r2) - (0x00000008u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000008u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    r3 = r3 - sh_lsl(r2, 23u);
    if ((fN != fV)) goto L08006890;
L0800686e:
    r12 = r1 << (r2 & 0xFFu);
    r3 = r3 + r12;
    r12 = r0 << (r2 & 0xFFu);
    r2 = 0x00000020u - r2;
    { int64_t _d = (int64_t)(r12) - (0x80000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r12) ^ (0x80000000u)) & ((r12) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = r0 >> (r2 & 0xFFu);
    { uint64_t _s = (uint64_t)(r3) + (r2) + fC;
      _res = (uint32_t)_s; }
    r0 = _res;
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r0 = (r0 & ~0x00000001u);
    }
    return r0;
L08006890:
    r2 = r2 + 0x00000020u;
    r12 = r1 << (r2 & 0xFFu);
    r2 = 0x00000020u - r2;
    r0 = (r0 | sh_lsl(r12, 1u));
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r2 = r1 >> (r2 & 0xFFu);
    { uint64_t _s = (uint64_t)(r3) + (r2) + fC;
      _res = (uint32_t)_s; }
    r0 = _res;
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r0 = (r0 & ~sh_lsr(r12, 31u));
    }
    return r0;
    return r0;
}

/*
 * boot_08006692 — shared-body unit, flash span [0x08006692, 0x080067e0).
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

__attribute__((section(".text.func_08006694"), used))
uint32_t boot_08006694(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08006694;
L08006694:
    r0 = (r0 ^ 0x80000000u);
    goto L080066a0;
L080066a0:
    r2 = sh_lsl(r0, 0x00000001u);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    /* itttt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r3 = sh_lsl(r1, 0x00000001u);
        _res = r3;
        fN = (int)(_res >> 31); fZ = (_res == 0);
        if (_shc >= 0) fC = _shc;
    }
    if (!fZ) {
        _res = (r2 ^ r3);
        fN = (int)(_res >> 31); fZ = (_res == 0);
    }
    if (!fZ) {
        r12 = ~sh_asr(r2, 24u);
        _res = r12;
        fN = (int)(_res >> 31); fZ = (_res == 0);
        if (_shc >= 0) fC = _shc;
    }
    if (!fZ) {
        r12 = ~sh_asr(r3, 24u);
        _res = r12;
        fN = (int)(_res >> 31); fZ = (_res == 0);
        if (_shc >= 0) fC = _shc;
    }
    if (fZ) goto L0800678c;
L080066b6:
    r2 = r2 >> (0x00000018u & 0xFFu);
    { int64_t _d = (int64_t)(sh_lsr(r3, 24u)) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((sh_lsr(r3, 24u)) ^ (r2)) & ((sh_lsr(r3, 24u)) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    /* itttt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((!fZ && (fN == fV))) {
        r2 = r2 + r3;
    }
    if ((!fZ && (fN == fV))) {
        r1 = (r1 ^ r0);
    }
    if ((!fZ && (fN == fV))) {
        r0 = (r0 ^ r1);
    }
    if ((!fZ && (fN == fV))) {
        r1 = (r1 ^ r0);
    }
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((fN != fV)) {
        r3 = 0x00000000u - r3;
    }
    { int64_t _d = (int64_t)(r3) - (0x00000019u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000019u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((fC && !fZ)) {
        return r0;
    }
L080066d2:
    _res = (r0 & 0x80000000u);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (r0 | 0x00800000u);
    r0 = (r0 & ~0xFF000000u);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r0 = 0x00000000u - r0;
    }
    _res = (r1 & 0x80000000u);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (r1 | 0x00800000u);
    r1 = (r1 & ~0xFF000000u);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r1 = 0x00000000u - r1;
    }
    _res = (r2 ^ r3);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08006778;
L080066f8:
    r2 = r2 - 0x00000001u;
    r12 = (uint32_t)((int32_t)r1 >> (r3 & 0xFFu));
    { uint64_t _s = (uint64_t)(r0) + (r12);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((r12) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r3 = 0x00000020u - r3;
    r1 = r1 << (r3 & 0xFFu);
    r3 = (r0 & 0x80000000u);
    if (!fN) goto L08006718;
L08006712:
    { int64_t _d = (int64_t)(0x00000000u) - (r1);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((0x00000000u) ^ (r1)) & ((0x00000000u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    { int64_t _d = (int64_t)(r0) - (sh_lsl(r0, 1u)) - (1 - fC);
      _res = (uint32_t)_d; }
    r0 = _res;
L08006718:
    { int64_t _d = (int64_t)(r0) - (0x00800000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00800000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fC) goto L08006746;
L0800671e:
    { int64_t _d = (int64_t)(r0) - (0x01000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x01000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fC) goto L08006732;
L08006724:
    r0 = sh_lsr(r0, 0x00000001u);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r1 = sh_rrx(r1, fC);
    r2 = r2 + 0x00000001u;
    { int64_t _d = (int64_t)(r2) - (0x000000FEu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x000000FEu)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fC) goto L080067d6;
L08006732:
    { int64_t _d = (int64_t)(r1) - (0x80000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x80000000u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { uint64_t _s = (uint64_t)(r0) + (sh_lsl(r2, 23u)) + fC;
      _res = (uint32_t)_s; }
    r0 = _res;
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r0 = (r0 & ~0x00000001u);
    }
    r0 = (r0 | r3);
    return r0;
L08006746:
    r1 = sh_lsl(r1, 0x00000001u);
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    { uint64_t _s = (uint64_t)(r0) + (r0) + fC;
      _res = (uint32_t)_s; }
    r0 = _res;
    { int64_t _d = (int64_t)(r2) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000001u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fC) {
        { int64_t _d = (int64_t)(r0) - (0x00800000u);
          _res = (uint32_t)_d; fC = (_d >= 0);
          fV = (int)((((r0) ^ (0x00800000u)) & ((r0) ^ _res)) >> 31) & 1; }
        fN = (int)(_res >> 31); fZ = (_res == 0);
    }
    if (fC) goto L08006732;
L08006756:
    r12 = r0 ? (uint32_t)__builtin_clz(r0) : 32u;
    r12 = r12 - 0x00000008u;
    { int64_t _d = (int64_t)(r2) - (r12);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r12)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    r0 = r0 << (r12 & 0xFFu);
    /* itet: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((fN == fV)) {
        r0 = r0 + sh_lsl(r2, 23u);
    }
    if ((fN != fV)) {
        r2 = 0x00000000u - r2;
    }
    if ((fN == fV)) {
        r0 = (r0 | r3);
    }
    /* itt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((fN != fV)) {
        r0 = r0 >> (r2 & 0xFFu);
    }
    if ((fN != fV)) {
        r0 = (r0 | r3);
    }
    return r0;
L08006778:
    _res = (r2 ^ 0x00000000u);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (r1 ^ 0x00800000u);
    /* itte: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r0 = (r0 ^ 0x00800000u);
    }
    if (fZ) {
        r2 = r2 + 0x00000001u;
    }
    if (!fZ) {
        r3 = r3 - 0x00000001u;
    }
    goto L080066f8;
L0800678c:
    r3 = r1 << (0x00000001u & 0xFFu);
    r12 = ~sh_asr(r2, 24u);
    _res = r12;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r12 = ~sh_asr(r3, 24u);
        _res = r12;
        fN = (int)(_res >> 31); fZ = (_res == 0);
        if (_shc >= 0) fC = _shc;
    }
    if (fZ) return r0;
L0800679c:
    _res = (r2 ^ r3);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L080067ac;
L080067a2:
    _res = (r2 ^ 0x00000000u);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r0 = r1;
    }
    return r0;
L080067ac:
    _res = (r0 ^ r1);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* itt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r0 = 0x00000000u;
    }
    if (!fZ) {
        return r0;
    }
L080067b6:
    _res = (r2 & 0xFF000000u);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L080067c6;
L080067bc:
    r0 = sh_lsl(r0, 0x00000001u);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fC) {
        r0 = (r0 | 0x80000000u);
    }
    return r0;
L080067c6:
    { uint64_t _s = (uint64_t)(r2) + (0x02000000u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r2) ^ _res) & ((0x02000000u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    /* itt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fC) {
        r0 = r0 + 0x00800000u;
    }
    if (!fC) {
        return r0;
    }
L080067d2:
    r3 = (r0 & 0x80000000u);
L080067d6:
    r0 = (r3 | 0x7F000000u);
    r0 = (r0 | 0x00800000u);
    return r0;
    return r0;
}

__attribute__((section(".text.func_0800669c"), used))
uint32_t boot_0800669c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0800669c;
L0800669c:
    r1 = (r1 ^ 0x80000000u);
    r2 = sh_lsl(r0, 0x00000001u);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    /* itttt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r3 = sh_lsl(r1, 0x00000001u);
        _res = r3;
        fN = (int)(_res >> 31); fZ = (_res == 0);
        if (_shc >= 0) fC = _shc;
    }
    if (!fZ) {
        _res = (r2 ^ r3);
        fN = (int)(_res >> 31); fZ = (_res == 0);
    }
    if (!fZ) {
        r12 = ~sh_asr(r2, 24u);
        _res = r12;
        fN = (int)(_res >> 31); fZ = (_res == 0);
        if (_shc >= 0) fC = _shc;
    }
    if (!fZ) {
        r12 = ~sh_asr(r3, 24u);
        _res = r12;
        fN = (int)(_res >> 31); fZ = (_res == 0);
        if (_shc >= 0) fC = _shc;
    }
    if (fZ) goto L0800678c;
L080066b6:
    r2 = r2 >> (0x00000018u & 0xFFu);
    { int64_t _d = (int64_t)(sh_lsr(r3, 24u)) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((sh_lsr(r3, 24u)) ^ (r2)) & ((sh_lsr(r3, 24u)) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    /* itttt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((!fZ && (fN == fV))) {
        r2 = r2 + r3;
    }
    if ((!fZ && (fN == fV))) {
        r1 = (r1 ^ r0);
    }
    if ((!fZ && (fN == fV))) {
        r0 = (r0 ^ r1);
    }
    if ((!fZ && (fN == fV))) {
        r1 = (r1 ^ r0);
    }
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((fN != fV)) {
        r3 = 0x00000000u - r3;
    }
    { int64_t _d = (int64_t)(r3) - (0x00000019u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000019u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((fC && !fZ)) {
        return r0;
    }
L080066d2:
    _res = (r0 & 0x80000000u);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (r0 | 0x00800000u);
    r0 = (r0 & ~0xFF000000u);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r0 = 0x00000000u - r0;
    }
    _res = (r1 & 0x80000000u);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (r1 | 0x00800000u);
    r1 = (r1 & ~0xFF000000u);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r1 = 0x00000000u - r1;
    }
    _res = (r2 ^ r3);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08006778;
L080066f8:
    r2 = r2 - 0x00000001u;
    r12 = (uint32_t)((int32_t)r1 >> (r3 & 0xFFu));
    { uint64_t _s = (uint64_t)(r0) + (r12);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((r12) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r3 = 0x00000020u - r3;
    r1 = r1 << (r3 & 0xFFu);
    r3 = (r0 & 0x80000000u);
    if (!fN) goto L08006718;
L08006712:
    { int64_t _d = (int64_t)(0x00000000u) - (r1);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((0x00000000u) ^ (r1)) & ((0x00000000u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    { int64_t _d = (int64_t)(r0) - (sh_lsl(r0, 1u)) - (1 - fC);
      _res = (uint32_t)_d; }
    r0 = _res;
L08006718:
    { int64_t _d = (int64_t)(r0) - (0x00800000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00800000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fC) goto L08006746;
L0800671e:
    { int64_t _d = (int64_t)(r0) - (0x01000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x01000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fC) goto L08006732;
L08006724:
    r0 = sh_lsr(r0, 0x00000001u);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r1 = sh_rrx(r1, fC);
    r2 = r2 + 0x00000001u;
    { int64_t _d = (int64_t)(r2) - (0x000000FEu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x000000FEu)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fC) goto L080067d6;
L08006732:
    { int64_t _d = (int64_t)(r1) - (0x80000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x80000000u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { uint64_t _s = (uint64_t)(r0) + (sh_lsl(r2, 23u)) + fC;
      _res = (uint32_t)_s; }
    r0 = _res;
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r0 = (r0 & ~0x00000001u);
    }
    r0 = (r0 | r3);
    return r0;
L08006746:
    r1 = sh_lsl(r1, 0x00000001u);
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    { uint64_t _s = (uint64_t)(r0) + (r0) + fC;
      _res = (uint32_t)_s; }
    r0 = _res;
    { int64_t _d = (int64_t)(r2) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000001u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fC) {
        { int64_t _d = (int64_t)(r0) - (0x00800000u);
          _res = (uint32_t)_d; fC = (_d >= 0);
          fV = (int)((((r0) ^ (0x00800000u)) & ((r0) ^ _res)) >> 31) & 1; }
        fN = (int)(_res >> 31); fZ = (_res == 0);
    }
    if (fC) goto L08006732;
L08006756:
    r12 = r0 ? (uint32_t)__builtin_clz(r0) : 32u;
    r12 = r12 - 0x00000008u;
    { int64_t _d = (int64_t)(r2) - (r12);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r12)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    r0 = r0 << (r12 & 0xFFu);
    /* itet: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((fN == fV)) {
        r0 = r0 + sh_lsl(r2, 23u);
    }
    if ((fN != fV)) {
        r2 = 0x00000000u - r2;
    }
    if ((fN == fV)) {
        r0 = (r0 | r3);
    }
    /* itt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((fN != fV)) {
        r0 = r0 >> (r2 & 0xFFu);
    }
    if ((fN != fV)) {
        r0 = (r0 | r3);
    }
    return r0;
L08006778:
    _res = (r2 ^ 0x00000000u);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (r1 ^ 0x00800000u);
    /* itte: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r0 = (r0 ^ 0x00800000u);
    }
    if (fZ) {
        r2 = r2 + 0x00000001u;
    }
    if (!fZ) {
        r3 = r3 - 0x00000001u;
    }
    goto L080066f8;
L0800678c:
    r3 = r1 << (0x00000001u & 0xFFu);
    r12 = ~sh_asr(r2, 24u);
    _res = r12;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r12 = ~sh_asr(r3, 24u);
        _res = r12;
        fN = (int)(_res >> 31); fZ = (_res == 0);
        if (_shc >= 0) fC = _shc;
    }
    if (fZ) return r0;
L0800679c:
    _res = (r2 ^ r3);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L080067ac;
L080067a2:
    _res = (r2 ^ 0x00000000u);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r0 = r1;
    }
    return r0;
L080067ac:
    _res = (r0 ^ r1);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* itt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r0 = 0x00000000u;
    }
    if (!fZ) {
        return r0;
    }
L080067b6:
    _res = (r2 & 0xFF000000u);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L080067c6;
L080067bc:
    r0 = sh_lsl(r0, 0x00000001u);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fC) {
        r0 = (r0 | 0x80000000u);
    }
    return r0;
L080067c6:
    { uint64_t _s = (uint64_t)(r2) + (0x02000000u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r2) ^ _res) & ((0x02000000u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    /* itt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fC) {
        r0 = r0 + 0x00800000u;
    }
    if (!fC) {
        return r0;
    }
L080067d2:
    r3 = (r0 & 0x80000000u);
L080067d6:
    r0 = (r3 | 0x7F000000u);
    r0 = (r0 | 0x00800000u);
    return r0;
    return r0;
}

__attribute__((section(".text.func_080066a0"), used))
uint32_t boot_080066a0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L080066a0;
L080066a0:
    r2 = sh_lsl(r0, 0x00000001u);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    /* itttt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r3 = sh_lsl(r1, 0x00000001u);
        _res = r3;
        fN = (int)(_res >> 31); fZ = (_res == 0);
        if (_shc >= 0) fC = _shc;
    }
    if (!fZ) {
        _res = (r2 ^ r3);
        fN = (int)(_res >> 31); fZ = (_res == 0);
    }
    if (!fZ) {
        r12 = ~sh_asr(r2, 24u);
        _res = r12;
        fN = (int)(_res >> 31); fZ = (_res == 0);
        if (_shc >= 0) fC = _shc;
    }
    if (!fZ) {
        r12 = ~sh_asr(r3, 24u);
        _res = r12;
        fN = (int)(_res >> 31); fZ = (_res == 0);
        if (_shc >= 0) fC = _shc;
    }
    if (fZ) goto L0800678c;
L080066b6:
    r2 = r2 >> (0x00000018u & 0xFFu);
    { int64_t _d = (int64_t)(sh_lsr(r3, 24u)) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((sh_lsr(r3, 24u)) ^ (r2)) & ((sh_lsr(r3, 24u)) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    /* itttt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((!fZ && (fN == fV))) {
        r2 = r2 + r3;
    }
    if ((!fZ && (fN == fV))) {
        r1 = (r1 ^ r0);
    }
    if ((!fZ && (fN == fV))) {
        r0 = (r0 ^ r1);
    }
    if ((!fZ && (fN == fV))) {
        r1 = (r1 ^ r0);
    }
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((fN != fV)) {
        r3 = 0x00000000u - r3;
    }
    { int64_t _d = (int64_t)(r3) - (0x00000019u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000019u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((fC && !fZ)) {
        return r0;
    }
L080066d2:
    _res = (r0 & 0x80000000u);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (r0 | 0x00800000u);
    r0 = (r0 & ~0xFF000000u);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r0 = 0x00000000u - r0;
    }
    _res = (r1 & 0x80000000u);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (r1 | 0x00800000u);
    r1 = (r1 & ~0xFF000000u);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r1 = 0x00000000u - r1;
    }
    _res = (r2 ^ r3);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08006778;
L080066f8:
    r2 = r2 - 0x00000001u;
    r12 = (uint32_t)((int32_t)r1 >> (r3 & 0xFFu));
    { uint64_t _s = (uint64_t)(r0) + (r12);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((r12) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r3 = 0x00000020u - r3;
    r1 = r1 << (r3 & 0xFFu);
    r3 = (r0 & 0x80000000u);
    if (!fN) goto L08006718;
L08006712:
    { int64_t _d = (int64_t)(0x00000000u) - (r1);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((0x00000000u) ^ (r1)) & ((0x00000000u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    { int64_t _d = (int64_t)(r0) - (sh_lsl(r0, 1u)) - (1 - fC);
      _res = (uint32_t)_d; }
    r0 = _res;
L08006718:
    { int64_t _d = (int64_t)(r0) - (0x00800000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00800000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fC) goto L08006746;
L0800671e:
    { int64_t _d = (int64_t)(r0) - (0x01000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x01000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fC) goto L08006732;
L08006724:
    r0 = sh_lsr(r0, 0x00000001u);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r1 = sh_rrx(r1, fC);
    r2 = r2 + 0x00000001u;
    { int64_t _d = (int64_t)(r2) - (0x000000FEu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x000000FEu)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fC) goto L080067d6;
L08006732:
    { int64_t _d = (int64_t)(r1) - (0x80000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x80000000u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { uint64_t _s = (uint64_t)(r0) + (sh_lsl(r2, 23u)) + fC;
      _res = (uint32_t)_s; }
    r0 = _res;
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r0 = (r0 & ~0x00000001u);
    }
    r0 = (r0 | r3);
    return r0;
L08006746:
    r1 = sh_lsl(r1, 0x00000001u);
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    { uint64_t _s = (uint64_t)(r0) + (r0) + fC;
      _res = (uint32_t)_s; }
    r0 = _res;
    { int64_t _d = (int64_t)(r2) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000001u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fC) {
        { int64_t _d = (int64_t)(r0) - (0x00800000u);
          _res = (uint32_t)_d; fC = (_d >= 0);
          fV = (int)((((r0) ^ (0x00800000u)) & ((r0) ^ _res)) >> 31) & 1; }
        fN = (int)(_res >> 31); fZ = (_res == 0);
    }
    if (fC) goto L08006732;
L08006756:
    r12 = r0 ? (uint32_t)__builtin_clz(r0) : 32u;
    r12 = r12 - 0x00000008u;
    { int64_t _d = (int64_t)(r2) - (r12);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r12)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    r0 = r0 << (r12 & 0xFFu);
    /* itet: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((fN == fV)) {
        r0 = r0 + sh_lsl(r2, 23u);
    }
    if ((fN != fV)) {
        r2 = 0x00000000u - r2;
    }
    if ((fN == fV)) {
        r0 = (r0 | r3);
    }
    /* itt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((fN != fV)) {
        r0 = r0 >> (r2 & 0xFFu);
    }
    if ((fN != fV)) {
        r0 = (r0 | r3);
    }
    return r0;
L08006778:
    _res = (r2 ^ 0x00000000u);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (r1 ^ 0x00800000u);
    /* itte: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r0 = (r0 ^ 0x00800000u);
    }
    if (fZ) {
        r2 = r2 + 0x00000001u;
    }
    if (!fZ) {
        r3 = r3 - 0x00000001u;
    }
    goto L080066f8;
L0800678c:
    r3 = r1 << (0x00000001u & 0xFFu);
    r12 = ~sh_asr(r2, 24u);
    _res = r12;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r12 = ~sh_asr(r3, 24u);
        _res = r12;
        fN = (int)(_res >> 31); fZ = (_res == 0);
        if (_shc >= 0) fC = _shc;
    }
    if (fZ) return r0;
L0800679c:
    _res = (r2 ^ r3);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L080067ac;
L080067a2:
    _res = (r2 ^ 0x00000000u);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r0 = r1;
    }
    return r0;
L080067ac:
    _res = (r0 ^ r1);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* itt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r0 = 0x00000000u;
    }
    if (!fZ) {
        return r0;
    }
L080067b6:
    _res = (r2 & 0xFF000000u);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L080067c6;
L080067bc:
    r0 = sh_lsl(r0, 0x00000001u);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fC) {
        r0 = (r0 | 0x80000000u);
    }
    return r0;
L080067c6:
    { uint64_t _s = (uint64_t)(r2) + (0x02000000u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r2) ^ _res) & ((0x02000000u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    /* itt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fC) {
        r0 = r0 + 0x00800000u;
    }
    if (!fC) {
        return r0;
    }
L080067d2:
    r3 = (r0 & 0x80000000u);
L080067d6:
    r0 = (r3 | 0x7F000000u);
    r0 = (r0 | 0x00800000u);
    return r0;
    return r0;
}

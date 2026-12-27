/*
 * boot_080060dc — shared-body unit, flash span [0x08005e64, 0x080061d0).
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

__attribute__((section(".text.func_080060dc"), used))
uint32_t boot_080060dc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L080060dc;
L08005f9c:
    _res = (r1 ^ 0x00000000u);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* itt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r1 = r0;
    }
    if (fZ) {
        r0 = 0x00000000u;
    }
    r3 = r1 ? (uint32_t)__builtin_clz(r1) : 32u;
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r3 = r3 + 0x00000020u;
    }
    r3 = r3 - 0x0000000Bu;
    { int64_t _d = (int64_t)(r3) - (0x00000020u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000020u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    if ((fN == fV)) goto L08005fd2;
L08005fb8:
    { uint64_t _s = (uint64_t)(r2) + (0x0000000Cu);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r2) ^ _res) & ((0x0000000Cu) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    if ((fZ || (fN != fV))) goto L08005fce;
L08005fbc:
    r12 = r2 + 0x00000014u;
    r2 = 0x0000000Cu - r2;
    r0 = r1 << (r12 & 0xFFu);
    r1 = r1 >> (r2 & 0xFFu);
    goto L08005fe8;
L08005fce:
    r2 = r2 + 0x00000014u;
L08005fd2:
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((fZ || (fN != fV))) {
        r12 = 0x00000020u - r2;
    }
    r1 = r1 << (r2 & 0xFFu);
    r12 = r0 >> (r12 & 0xFFu);
    /* itt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((fZ || (fN != fV))) {
        r1 = (r1 | r12);
    }
    if ((fZ || (fN != fV))) {
        r0 = r0 << (r2 & 0xFFu);
    }
L08005fe8:
    { int64_t _d = (int64_t)(r4) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (r3)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    /* ittt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((fN == fV)) {
        r1 = r1 + sh_lsl(r4, 20u);
    }
    if ((fN == fV)) {
        r1 = (r1 | r5);
    }
    if ((fN == fV)) {
        r4 = *(uint32_t *)(_frame + 1012);
        r5 = *(uint32_t *)(_frame + 1016);
        return r0;
    }
L08005ff4:
    r4 = ~r4;
    { int64_t _d = (int64_t)(r4) - (0x0000001Fu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x0000001Fu)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    if ((fN == fV)) goto L08006036;
L08005ffc:
    { uint64_t _s = (uint64_t)(r4) + (0x0000000Cu);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x0000000Cu) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    if ((!fZ && (fN == fV))) goto L0800601e;
L08006000:
    r4 = r4 + 0x00000014u;
    r2 = 0x00000020u - r4;
    r0 = r0 >> (r4 & 0xFFu);
    r3 = r1 << (r2 & 0xFFu);
    r0 = (r0 | r3);
    r3 = r1 >> (r4 & 0xFFu);
    r1 = (r5 | r3);
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    return r0;
L0800601e:
    r4 = 0x0000000Cu - r4;
    r2 = 0x00000020u - r4;
    r0 = r0 >> (r2 & 0xFFu);
    r3 = r1 << (r4 & 0xFFu);
    r0 = (r0 | r3);
    r1 = r5;
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    return r0;
L08006036:
    r0 = r1 >> (r4 & 0xFFu);
    r1 = r5;
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    return r0;
L080060dc:
    _res = (r0 ^ 0x00000000u);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* itt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r1 = 0x00000000u;
    }
    if (fZ) {
        return r0;
    }
L080060e6:
    *(uint32_t *)(_frame + 1012) = r4;
    *(uint32_t *)(_frame + 1016) = r5;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = 0x00000400u;
    r4 = r4 + 0x00000032u;
    r5 = 0x00000000u;
    r1 = 0x00000000u;
    goto L08005f9c;
    return r0;
}

__attribute__((section(".text.func_080060e6"), used))
uint32_t boot_080060e6(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L080060e6;
L08005f9c:
    _res = (r1 ^ 0x00000000u);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* itt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r1 = r0;
    }
    if (fZ) {
        r0 = 0x00000000u;
    }
    r3 = r1 ? (uint32_t)__builtin_clz(r1) : 32u;
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r3 = r3 + 0x00000020u;
    }
    r3 = r3 - 0x0000000Bu;
    { int64_t _d = (int64_t)(r3) - (0x00000020u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000020u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    if ((fN == fV)) goto L08005fd2;
L08005fb8:
    { uint64_t _s = (uint64_t)(r2) + (0x0000000Cu);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r2) ^ _res) & ((0x0000000Cu) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    if ((fZ || (fN != fV))) goto L08005fce;
L08005fbc:
    r12 = r2 + 0x00000014u;
    r2 = 0x0000000Cu - r2;
    r0 = r1 << (r12 & 0xFFu);
    r1 = r1 >> (r2 & 0xFFu);
    goto L08005fe8;
L08005fce:
    r2 = r2 + 0x00000014u;
L08005fd2:
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((fZ || (fN != fV))) {
        r12 = 0x00000020u - r2;
    }
    r1 = r1 << (r2 & 0xFFu);
    r12 = r0 >> (r12 & 0xFFu);
    /* itt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((fZ || (fN != fV))) {
        r1 = (r1 | r12);
    }
    if ((fZ || (fN != fV))) {
        r0 = r0 << (r2 & 0xFFu);
    }
L08005fe8:
    { int64_t _d = (int64_t)(r4) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (r3)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    /* ittt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((fN == fV)) {
        r1 = r1 + sh_lsl(r4, 20u);
    }
    if ((fN == fV)) {
        r1 = (r1 | r5);
    }
    if ((fN == fV)) {
        r4 = *(uint32_t *)(_frame + 1012);
        r5 = *(uint32_t *)(_frame + 1016);
        return r0;
    }
L08005ff4:
    r4 = ~r4;
    { int64_t _d = (int64_t)(r4) - (0x0000001Fu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x0000001Fu)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    if ((fN == fV)) goto L08006036;
L08005ffc:
    { uint64_t _s = (uint64_t)(r4) + (0x0000000Cu);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x0000000Cu) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    if ((!fZ && (fN == fV))) goto L0800601e;
L08006000:
    r4 = r4 + 0x00000014u;
    r2 = 0x00000020u - r4;
    r0 = r0 >> (r4 & 0xFFu);
    r3 = r1 << (r2 & 0xFFu);
    r0 = (r0 | r3);
    r3 = r1 >> (r4 & 0xFFu);
    r1 = (r5 | r3);
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    return r0;
L0800601e:
    r4 = 0x0000000Cu - r4;
    r2 = 0x00000020u - r4;
    r0 = r0 >> (r2 & 0xFFu);
    r3 = r1 << (r4 & 0xFFu);
    r0 = (r0 | r3);
    r1 = r5;
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    return r0;
L08006036:
    r0 = r1 >> (r4 & 0xFFu);
    r1 = r5;
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    return r0;
L080060e6:
    *(uint32_t *)(_frame + 1012) = r4;
    *(uint32_t *)(_frame + 1016) = r5;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = 0x00000400u;
    r4 = r4 + 0x00000032u;
    r5 = 0x00000000u;
    r1 = 0x00000000u;
    goto L08005f9c;
    return r0;
}

__attribute__((section(".text.func_08006106"), used))
uint32_t boot_08006106(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08006106;
L08005f9c:
    _res = (r1 ^ 0x00000000u);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* itt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r1 = r0;
    }
    if (fZ) {
        r0 = 0x00000000u;
    }
    r3 = r1 ? (uint32_t)__builtin_clz(r1) : 32u;
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r3 = r3 + 0x00000020u;
    }
    r3 = r3 - 0x0000000Bu;
    { int64_t _d = (int64_t)(r3) - (0x00000020u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000020u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    if ((fN == fV)) goto L08005fd2;
L08005fb8:
    { uint64_t _s = (uint64_t)(r2) + (0x0000000Cu);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r2) ^ _res) & ((0x0000000Cu) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    if ((fZ || (fN != fV))) goto L08005fce;
L08005fbc:
    r12 = r2 + 0x00000014u;
    r2 = 0x0000000Cu - r2;
    r0 = r1 << (r12 & 0xFFu);
    r1 = r1 >> (r2 & 0xFFu);
    goto L08005fe8;
L08005fce:
    r2 = r2 + 0x00000014u;
L08005fd2:
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((fZ || (fN != fV))) {
        r12 = 0x00000020u - r2;
    }
    r1 = r1 << (r2 & 0xFFu);
    r12 = r0 >> (r12 & 0xFFu);
    /* itt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((fZ || (fN != fV))) {
        r1 = (r1 | r12);
    }
    if ((fZ || (fN != fV))) {
        r0 = r0 << (r2 & 0xFFu);
    }
L08005fe8:
    { int64_t _d = (int64_t)(r4) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (r3)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    /* ittt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((fN == fV)) {
        r1 = r1 + sh_lsl(r4, 20u);
    }
    if ((fN == fV)) {
        r1 = (r1 | r5);
    }
    if ((fN == fV)) {
        r4 = *(uint32_t *)(_frame + 1012);
        r5 = *(uint32_t *)(_frame + 1016);
        return r0;
    }
L08005ff4:
    r4 = ~r4;
    { int64_t _d = (int64_t)(r4) - (0x0000001Fu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x0000001Fu)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    if ((fN == fV)) goto L08006036;
L08005ffc:
    { uint64_t _s = (uint64_t)(r4) + (0x0000000Cu);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x0000000Cu) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    if ((!fZ && (fN == fV))) goto L0800601e;
L08006000:
    r4 = r4 + 0x00000014u;
    r2 = 0x00000020u - r4;
    r0 = r0 >> (r4 & 0xFFu);
    r3 = r1 << (r2 & 0xFFu);
    r0 = (r0 | r3);
    r3 = r1 >> (r4 & 0xFFu);
    r1 = (r5 | r3);
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    return r0;
L0800601e:
    r4 = 0x0000000Cu - r4;
    r2 = 0x00000020u - r4;
    r0 = r0 >> (r2 & 0xFFu);
    r3 = r1 << (r4 & 0xFFu);
    r0 = (r0 | r3);
    r1 = r5;
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    return r0;
L08006036:
    r0 = r1 >> (r4 & 0xFFu);
    r1 = r5;
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    return r0;
L08006106:
    *(uint32_t *)(_frame + 1012) = r4;
    *(uint32_t *)(_frame + 1016) = r5;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = 0x00000400u;
    r4 = r4 + 0x00000032u;
    r5 = (r0 & 0x80000000u);
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fN) {
        r0 = 0x00000000u - r0;
    }
    r1 = 0x00000000u;
    goto L08005f9c;
    return r0;
}

__attribute__((section(".text.func_08006152"), used))
uint32_t boot_08006152(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08006152;
L08005f9c:
    _res = (r1 ^ 0x00000000u);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* itt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r1 = r0;
    }
    if (fZ) {
        r0 = 0x00000000u;
    }
    r3 = r1 ? (uint32_t)__builtin_clz(r1) : 32u;
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r3 = r3 + 0x00000020u;
    }
    r3 = r3 - 0x0000000Bu;
    { int64_t _d = (int64_t)(r3) - (0x00000020u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000020u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    if ((fN == fV)) goto L08005fd2;
L08005fb8:
    { uint64_t _s = (uint64_t)(r2) + (0x0000000Cu);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r2) ^ _res) & ((0x0000000Cu) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    if ((fZ || (fN != fV))) goto L08005fce;
L08005fbc:
    r12 = r2 + 0x00000014u;
    r2 = 0x0000000Cu - r2;
    r0 = r1 << (r12 & 0xFFu);
    r1 = r1 >> (r2 & 0xFFu);
    goto L08005fe8;
L08005fce:
    r2 = r2 + 0x00000014u;
L08005fd2:
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((fZ || (fN != fV))) {
        r12 = 0x00000020u - r2;
    }
    r1 = r1 << (r2 & 0xFFu);
    r12 = r0 >> (r12 & 0xFFu);
    /* itt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((fZ || (fN != fV))) {
        r1 = (r1 | r12);
    }
    if ((fZ || (fN != fV))) {
        r0 = r0 << (r2 & 0xFFu);
    }
L08005fe8:
    { int64_t _d = (int64_t)(r4) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (r3)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    /* ittt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((fN == fV)) {
        r1 = r1 + sh_lsl(r4, 20u);
    }
    if ((fN == fV)) {
        r1 = (r1 | r5);
    }
    if ((fN == fV)) {
        r4 = *(uint32_t *)(_frame + 1012);
        r5 = *(uint32_t *)(_frame + 1016);
        return r0;
    }
L08005ff4:
    r4 = ~r4;
    { int64_t _d = (int64_t)(r4) - (0x0000001Fu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x0000001Fu)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    if ((fN == fV)) goto L08006036;
L08005ffc:
    { uint64_t _s = (uint64_t)(r4) + (0x0000000Cu);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x0000000Cu) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    if ((!fZ && (fN == fV))) goto L0800601e;
L08006000:
    r4 = r4 + 0x00000014u;
    r2 = 0x00000020u - r4;
    r0 = r0 >> (r4 & 0xFFu);
    r3 = r1 << (r2 & 0xFFu);
    r0 = (r0 | r3);
    r3 = r1 >> (r4 & 0xFFu);
    r1 = (r5 | r3);
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    return r0;
L0800601e:
    r4 = 0x0000000Cu - r4;
    r2 = 0x00000020u - r4;
    r0 = r0 >> (r2 & 0xFFu);
    r3 = r1 << (r4 & 0xFFu);
    r0 = (r0 | r3);
    r1 = r5;
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    return r0;
L08006036:
    r0 = r1 >> (r4 & 0xFFu);
    r1 = r5;
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    return r0;
L08006152:
    *(uint32_t *)(_frame + 1012) = r4;
    *(uint32_t *)(_frame + 1016) = r5;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = 0x00000380u;
    r5 = (r1 & 0x80000000u);
    r1 = (r1 & ~0x80000000u);
    goto L08005f9c;
    return r0;
}

__attribute__((section(".text.func_0800616c"), used))
uint32_t boot_0800616c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0800616c;
L08005f4a:
    { int64_t _d = (int64_t)(r1) - (0x00100000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00100000u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fC) goto L08005f88;
L08005f50:
    { int64_t _d = (int64_t)(r1) - (0x00200000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00200000u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fC) goto L08005f70;
L08005f56:
    r1 = sh_lsr(r1, 0x00000001u);
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r0 = sh_rrx(r0, fC);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r12 = sh_rrx(r12, fC);
    r4 = r4 + 0x00000001u;
    r2 = r4 << (0x00000015u & 0xFFu);
    { uint64_t _s = (uint64_t)(r2) + (0x00400000u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r2) ^ _res) & ((0x00400000u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fC) goto L080060a4;
L08005f70:
    { int64_t _d = (int64_t)(r12) - (0x80000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r12) ^ (0x80000000u)) & ((r12) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r12 = sh_lsr(r0, 0x00000001u);
        _res = r12;
        fN = (int)(_res >> 31); fZ = (_res == 0);
        if (_shc >= 0) fC = _shc;
    }
    { uint64_t _s = (uint64_t)(r0) + (0x00000000u) + fC;
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000000u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    { uint64_t _s = (uint64_t)(r1) + (sh_lsl(r4, 20u)) + fC;
      _res = (uint32_t)_s; }
    r1 = _res;
    r1 = (r1 | r5);
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    return r0;
L08005f88:
    r12 = sh_lsl(r12, 0x00000001u);
    _res = r12;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    { uint64_t _s = (uint64_t)(r0) + (r0) + fC;
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    { uint64_t _s = (uint64_t)(r1) + (r1) + fC;
      _res = (uint32_t)_s; }
    r1 = _res;
    { int64_t _d = (int64_t)(r4) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000001u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fC) {
        { int64_t _d = (int64_t)(r1) - (0x00100000u);
          _res = (uint32_t)_d; fC = (_d >= 0);
          fV = (int)((((r1) ^ (0x00100000u)) & ((r1) ^ _res)) >> 31) & 1; }
        fN = (int)(_res >> 31); fZ = (_res == 0);
    }
    if (fC) goto L08005f70;
L08005f9c:
    _res = (r1 ^ 0x00000000u);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* itt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r1 = r0;
    }
    if (fZ) {
        r0 = 0x00000000u;
    }
    r3 = r1 ? (uint32_t)__builtin_clz(r1) : 32u;
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r3 = r3 + 0x00000020u;
    }
    r3 = r3 - 0x0000000Bu;
    { int64_t _d = (int64_t)(r3) - (0x00000020u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000020u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    if ((fN == fV)) goto L08005fd2;
L08005fb8:
    { uint64_t _s = (uint64_t)(r2) + (0x0000000Cu);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r2) ^ _res) & ((0x0000000Cu) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    if ((fZ || (fN != fV))) goto L08005fce;
L08005fbc:
    r12 = r2 + 0x00000014u;
    r2 = 0x0000000Cu - r2;
    r0 = r1 << (r12 & 0xFFu);
    r1 = r1 >> (r2 & 0xFFu);
    goto L08005fe8;
L08005fce:
    r2 = r2 + 0x00000014u;
L08005fd2:
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((fZ || (fN != fV))) {
        r12 = 0x00000020u - r2;
    }
    r1 = r1 << (r2 & 0xFFu);
    r12 = r0 >> (r12 & 0xFFu);
    /* itt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((fZ || (fN != fV))) {
        r1 = (r1 | r12);
    }
    if ((fZ || (fN != fV))) {
        r0 = r0 << (r2 & 0xFFu);
    }
L08005fe8:
    { int64_t _d = (int64_t)(r4) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (r3)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    /* ittt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((fN == fV)) {
        r1 = r1 + sh_lsl(r4, 20u);
    }
    if ((fN == fV)) {
        r1 = (r1 | r5);
    }
    if ((fN == fV)) {
        r4 = *(uint32_t *)(_frame + 1012);
        r5 = *(uint32_t *)(_frame + 1016);
        return r0;
    }
L08005ff4:
    r4 = ~r4;
    { int64_t _d = (int64_t)(r4) - (0x0000001Fu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x0000001Fu)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    if ((fN == fV)) goto L08006036;
L08005ffc:
    { uint64_t _s = (uint64_t)(r4) + (0x0000000Cu);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x0000000Cu) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    if ((!fZ && (fN == fV))) goto L0800601e;
L08006000:
    r4 = r4 + 0x00000014u;
    r2 = 0x00000020u - r4;
    r0 = r0 >> (r4 & 0xFFu);
    r3 = r1 << (r2 & 0xFFu);
    r0 = (r0 | r3);
    r3 = r1 >> (r4 & 0xFFu);
    r1 = (r5 | r3);
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    return r0;
L0800601e:
    r4 = 0x0000000Cu - r4;
    r2 = 0x00000020u - r4;
    r0 = r0 >> (r2 & 0xFFu);
    r3 = r1 << (r4 & 0xFFu);
    r0 = (r0 | r3);
    r1 = r5;
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    return r0;
L08006036:
    r0 = r1 >> (r4 & 0xFFu);
    r1 = r5;
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    return r0;
L080060a4:
    r1 = (r5 | 0x7F000000u);
    r1 = (r1 | 0x00F00000u);
    r0 = 0x00000000u;
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    return r0;
L0800616c:
    *(uint32_t *)(_frame + 1012) = r4;
    *(uint32_t *)(_frame + 1016) = r5;
    *(uint32_t *)(_frame + 1020) = lr_;
    r5 = 0x00000000u;
    goto L0800618a;
L0800618a:
    r4 = 0x00000400u;
    r4 = r4 + 0x00000032u;
    r12 = sh_lsr(r1, 0x00000016u);
    _res = r12;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (fZ) goto L08005f4a;
L0800619a:
    r2 = 0x00000003u;
    r12 = sh_lsr(r12, 0x00000003u);
    _res = r12;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r2 = r2 + 0x00000003u;
    }
    r12 = sh_lsr(r12, 0x00000003u);
    _res = r12;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r2 = r2 + 0x00000003u;
    }
    r2 = r2 + sh_lsr(r12, 3u);
    r3 = 0x00000020u - r2;
    r12 = r0 << (r3 & 0xFFu);
    r0 = r0 >> (r2 & 0xFFu);
    lr_ = r1 << (r3 & 0xFFu);
    r0 = (r0 | lr_);
    r1 = r1 >> (r2 & 0xFFu);
    r4 = r4 + r2;
    goto L08005f4a;
    return r0;
}

__attribute__((section(".text.func_0800617c"), used))
uint32_t boot_0800617c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0800617c;
L08005f4a:
    { int64_t _d = (int64_t)(r1) - (0x00100000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00100000u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fC) goto L08005f88;
L08005f50:
    { int64_t _d = (int64_t)(r1) - (0x00200000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00200000u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fC) goto L08005f70;
L08005f56:
    r1 = sh_lsr(r1, 0x00000001u);
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r0 = sh_rrx(r0, fC);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r12 = sh_rrx(r12, fC);
    r4 = r4 + 0x00000001u;
    r2 = r4 << (0x00000015u & 0xFFu);
    { uint64_t _s = (uint64_t)(r2) + (0x00400000u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r2) ^ _res) & ((0x00400000u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fC) goto L080060a4;
L08005f70:
    { int64_t _d = (int64_t)(r12) - (0x80000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r12) ^ (0x80000000u)) & ((r12) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r12 = sh_lsr(r0, 0x00000001u);
        _res = r12;
        fN = (int)(_res >> 31); fZ = (_res == 0);
        if (_shc >= 0) fC = _shc;
    }
    { uint64_t _s = (uint64_t)(r0) + (0x00000000u) + fC;
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000000u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    { uint64_t _s = (uint64_t)(r1) + (sh_lsl(r4, 20u)) + fC;
      _res = (uint32_t)_s; }
    r1 = _res;
    r1 = (r1 | r5);
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    return r0;
L08005f88:
    r12 = sh_lsl(r12, 0x00000001u);
    _res = r12;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    { uint64_t _s = (uint64_t)(r0) + (r0) + fC;
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    { uint64_t _s = (uint64_t)(r1) + (r1) + fC;
      _res = (uint32_t)_s; }
    r1 = _res;
    { int64_t _d = (int64_t)(r4) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000001u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fC) {
        { int64_t _d = (int64_t)(r1) - (0x00100000u);
          _res = (uint32_t)_d; fC = (_d >= 0);
          fV = (int)((((r1) ^ (0x00100000u)) & ((r1) ^ _res)) >> 31) & 1; }
        fN = (int)(_res >> 31); fZ = (_res == 0);
    }
    if (fC) goto L08005f70;
L08005f9c:
    _res = (r1 ^ 0x00000000u);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* itt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r1 = r0;
    }
    if (fZ) {
        r0 = 0x00000000u;
    }
    r3 = r1 ? (uint32_t)__builtin_clz(r1) : 32u;
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r3 = r3 + 0x00000020u;
    }
    r3 = r3 - 0x0000000Bu;
    { int64_t _d = (int64_t)(r3) - (0x00000020u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000020u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    if ((fN == fV)) goto L08005fd2;
L08005fb8:
    { uint64_t _s = (uint64_t)(r2) + (0x0000000Cu);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r2) ^ _res) & ((0x0000000Cu) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    if ((fZ || (fN != fV))) goto L08005fce;
L08005fbc:
    r12 = r2 + 0x00000014u;
    r2 = 0x0000000Cu - r2;
    r0 = r1 << (r12 & 0xFFu);
    r1 = r1 >> (r2 & 0xFFu);
    goto L08005fe8;
L08005fce:
    r2 = r2 + 0x00000014u;
L08005fd2:
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((fZ || (fN != fV))) {
        r12 = 0x00000020u - r2;
    }
    r1 = r1 << (r2 & 0xFFu);
    r12 = r0 >> (r12 & 0xFFu);
    /* itt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((fZ || (fN != fV))) {
        r1 = (r1 | r12);
    }
    if ((fZ || (fN != fV))) {
        r0 = r0 << (r2 & 0xFFu);
    }
L08005fe8:
    { int64_t _d = (int64_t)(r4) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (r3)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    /* ittt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((fN == fV)) {
        r1 = r1 + sh_lsl(r4, 20u);
    }
    if ((fN == fV)) {
        r1 = (r1 | r5);
    }
    if ((fN == fV)) {
        r4 = *(uint32_t *)(_frame + 1012);
        r5 = *(uint32_t *)(_frame + 1016);
        return r0;
    }
L08005ff4:
    r4 = ~r4;
    { int64_t _d = (int64_t)(r4) - (0x0000001Fu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x0000001Fu)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    if ((fN == fV)) goto L08006036;
L08005ffc:
    { uint64_t _s = (uint64_t)(r4) + (0x0000000Cu);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x0000000Cu) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    if ((!fZ && (fN == fV))) goto L0800601e;
L08006000:
    r4 = r4 + 0x00000014u;
    r2 = 0x00000020u - r4;
    r0 = r0 >> (r4 & 0xFFu);
    r3 = r1 << (r2 & 0xFFu);
    r0 = (r0 | r3);
    r3 = r1 >> (r4 & 0xFFu);
    r1 = (r5 | r3);
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    return r0;
L0800601e:
    r4 = 0x0000000Cu - r4;
    r2 = 0x00000020u - r4;
    r0 = r0 >> (r2 & 0xFFu);
    r3 = r1 << (r4 & 0xFFu);
    r0 = (r0 | r3);
    r1 = r5;
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    return r0;
L08006036:
    r0 = r1 >> (r4 & 0xFFu);
    r1 = r5;
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    return r0;
L080060a4:
    r1 = (r5 | 0x7F000000u);
    r1 = (r1 | 0x00F00000u);
    r0 = 0x00000000u;
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    return r0;
L0800617c:
    *(uint32_t *)(_frame + 1012) = r4;
    *(uint32_t *)(_frame + 1016) = r5;
    *(uint32_t *)(_frame + 1020) = lr_;
    r5 = (r1 & 0x80000000u);
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fN) goto L0800618a;
L08006184:
    { int64_t _d = (int64_t)(0x00000000u) - (r0);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((0x00000000u) ^ (r0)) & ((0x00000000u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    { int64_t _d = (int64_t)(r1) - (sh_lsl(r1, 1u)) - (1 - fC);
      _res = (uint32_t)_d; }
    r1 = _res;
L0800618a:
    r4 = 0x00000400u;
    r4 = r4 + 0x00000032u;
    r12 = sh_lsr(r1, 0x00000016u);
    _res = r12;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (fZ) goto L08005f4a;
L0800619a:
    r2 = 0x00000003u;
    r12 = sh_lsr(r12, 0x00000003u);
    _res = r12;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r2 = r2 + 0x00000003u;
    }
    r12 = sh_lsr(r12, 0x00000003u);
    _res = r12;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r2 = r2 + 0x00000003u;
    }
    r2 = r2 + sh_lsr(r12, 3u);
    r3 = 0x00000020u - r2;
    r12 = r0 << (r3 & 0xFFu);
    r0 = r0 >> (r2 & 0xFFu);
    lr_ = r1 << (r3 & 0xFFu);
    r0 = (r0 | lr_);
    r1 = r1 >> (r2 & 0xFFu);
    r4 = r4 + r2;
    goto L08005f4a;
    return r0;
}

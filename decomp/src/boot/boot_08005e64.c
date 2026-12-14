/*
 * boot_08005e64 — boot-region function at 0x08005E64, promoted to C
 * (Task CN, 2026-12-14). Tier C-semantic: the call-stubbing
 * differential against the original extent passes
 * (115 seeded cases (0 skipped): AAPCS registers + non-stack memory identical (call-stubbed model; steering contributed via 11 plan(s)); full block coverage 41/41; frame-private stack bytes differed in 115 case(s) (not gated, band model)), but no compiler in the ladder reproduces the
 * bytes, so the build keeps the .byte body in the band file;
 * this source is the proven-equivalent C form.
 * Candidate form: register-file simulation candidate (gen_band.py SIM backend via gen_bootregion_ce.py).
 * Proof record: decomp/cwork/results-bootregion-cn.json;
 * ledger: decomp/ledger-bootregion.json.
 */
#include <stdint.h>
#include <stddef.h>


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
static inline __attribute__((always_inline)) uint32_t sh_ror(uint32_t v, uint32_t n)
{   uint32_t m;
    n &= 0xFFu;
    if (n == 0) { _shc = -1; return v; }
    m = n & 31u;
    if (m == 0) { _shc = (int)((v >> 31) & 1u); return v; }
    v = (v >> m) | (v << (32 - m)); _shc = (int)((v >> 31) & 1u); return v; }
__attribute__((section(".text.func_08005e64"), used))
uint64_t boot_08005e64(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    (void)_frame; (void)lr_;
    for (int _k = 0; _k < 2048; _k++) _frame[_k] = (uint8_t)((_k - 1024) & 0xFF);
    int _spd = 0; (void)_spd;
    goto L08005e64;
L08005e64:
    *(uint32_t *)(_frame + 1024 + _spd + -12) = r4;
    *(uint32_t *)(_frame + 1024 + _spd + -8) = r5;
    *(uint32_t *)(_frame + 1024 + _spd + -4) = lr_;
    _spd -= 12;
    r4 = sh_lsl(r1, 0x00000001u);
    r5 = sh_lsl(r3, 0x00000001u);
    _res = (r4 ^ r5);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    _itfN = fN; _itfZ = fZ; _itfC = fC; _itfV = fV;
    if (fZ) {
        _res = (r0 ^ r2);
        fN = (int)(_res >> 31); fZ = (_res == 0);
    }
    _itfN = fN; _itfZ = fZ; _itfC = fC; _itfV = fV;
    if (!fZ) {
        r12 = (r4 | r0);
    }
    if (!fZ) {
        r12 = (r5 | r2);
    }
    if (!fZ) {
        r12 = ~sh_asr(r4, 21u);
    }
    if (!fZ) {
        r12 = ~sh_asr(r5, 21u);
        _res = r12;
        fN = (int)(_res >> 31); fZ = (_res == 0);
        if (_shc >= 0) fC = _shc;
    }
    if (fZ) goto L08006052;
L08005e8e:
    r4 = sh_lsr(r4, 0x00000015u);
    { int64_t _d = (int64_t)(sh_lsr(r5, 21u)) - (r4);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((sh_lsr(r5, 21u)) ^ (r4)) & ((sh_lsr(r5, 21u)) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    _itfN = fN; _itfZ = fZ; _itfC = fC; _itfV = fV;
    if ((fN != fV)) {
        r5 = 0x00000000u - r5;
    }
    if ((fZ || (fN != fV))) goto L08005eb6;
L08005e9c:
    r4 = r4 + r5;
    r2 = (r0 ^ r2);
    r3 = (r1 ^ r3);
    r0 = (r2 ^ r0);
    r1 = (r3 ^ r1);
    r2 = (r0 ^ r2);
    r3 = (r1 ^ r3);
L08005eb6:
    { int64_t _d = (int64_t)(r5) - (0x00000036u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000036u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    _itfN = fN; _itfZ = fZ; _itfC = fC; _itfV = fV;
    if ((fC && !fZ)) {
        r4 = *(uint32_t *)(_frame + 1024 + _spd + 0);
        r5 = *(uint32_t *)(_frame + 1024 + _spd + 4);
        _spd += 12;
        return ((uint64_t)r1 << 32) | r0;
    }
L08005ebc:
    _res = (r1 & 0x80000000u);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = sh_lsl(r1, 0x0000000Cu);
    r12 = 0x00100000u;
    r1 = (r12 | sh_lsr(r1, 12u));
    if (fZ) goto L08005ed4;
L08005ece:
    { int64_t _d = (int64_t)(0x00000000u) - (r0);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((0x00000000u) ^ (r0)) & ((0x00000000u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r1 = r1 - sh_lsl(r1, 1u) - (uint32_t)(1 - fC);
L08005ed4:
    _res = (r3 & 0x80000000u);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = sh_lsl(r3, 0x0000000Cu);
    r3 = (r12 | sh_lsr(r3, 12u));
    if (fZ) goto L08005ee8;
L08005ee2:
    { int64_t _d = (int64_t)(0x00000000u) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((0x00000000u) ^ (r2)) & ((0x00000000u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    r3 = r3 - sh_lsl(r3, 1u) - (uint32_t)(1 - fC);
L08005ee8:
    _res = (r4 ^ r5);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0800603e;
L08005ef0:
    r4 = r4 - 0x00000001u;
    { int64_t _d = (int64_t)(0x00000020u) - (r5);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((0x00000020u) ^ (r5)) & ((0x00000020u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    lr_ = _res;
    if ((fN != fV)) goto L08005f16;
L08005efa:
    r12 = sh_lsl(r2, lr_);
    r2 = sh_lsr(r2, r5);
    { uint64_t _s = (uint64_t)(r0) + (r2);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r1 = r1 + 0x00000000u + (uint32_t)fC;
    r2 = sh_lsl(r3, lr_);
    { uint64_t _s = (uint64_t)(r0) + (r2);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r3 = sh_asr(r3, r5);
    { uint64_t _s = (uint64_t)(r1) + (r3) + fC;
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r1) ^ _res) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    goto L08005f34;
L08005f16:
    r5 = r5 - 0x00000020u;
    lr_ = lr_ + 0x00000020u;
    { int64_t _d = (int64_t)(r2) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000001u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r12 = sh_lsl(r3, lr_);
    _itfN = fN; _itfZ = fZ; _itfC = fC; _itfV = fV;
    if (fC) {
        r12 = (r12 | 0x00000002u);
    }
    r3 = sh_asr(r3, r5);
    { uint64_t _s = (uint64_t)(r0) + (r3);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    { uint64_t _s = (uint64_t)(r1) + (sh_asr(r3, 31u)) + fC;
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r1) ^ _res) & ((sh_asr(r3, 31u)) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
L08005f34:
    r5 = (r1 & 0x80000000u);
    if (!fN) goto L08005f4a;
L08005f3a:
    lr_ = 0x00000000u;
    { int64_t _d = (int64_t)(0x00000000u) - (r12);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((0x00000000u) ^ (r12)) & ((0x00000000u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r12 = _res;
    { int64_t _d = (int64_t)(lr_) - (r0) - (1 - fC);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((lr_) ^ (r0)) & ((lr_) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r1 = lr_ - r1 - (uint32_t)(1 - fC);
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
    _res = ((uint32_t)fC << 31) | (r0 >> 1);
    fC = (int)(r0 & 1u);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r12 = ((uint32_t)fC << 31) | (r12 >> 1);
    r4 = r4 + 0x00000001u;
    r2 = sh_lsl(r4, 0x00000015u);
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
    _itfN = fN; _itfZ = fZ; _itfC = fC; _itfV = fV;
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
    r1 = r1 + sh_lsl(r4, 20u) + (uint32_t)fC;
    r1 = (r1 | r5);
    r4 = *(uint32_t *)(_frame + 1024 + _spd + 0);
    r5 = *(uint32_t *)(_frame + 1024 + _spd + 4);
    _spd += 12;
    return ((uint64_t)r1 << 32) | r0;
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
    r1 = r1 + r1 + (uint32_t)fC;
    { int64_t _d = (int64_t)(r4) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000001u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    _itfN = fN; _itfZ = fZ; _itfC = fC; _itfV = fV;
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
    _itfN = fN; _itfZ = fZ; _itfC = fC; _itfV = fV;
    if (fZ) {
        r1 = r0;
    }
    if (fZ) {
        r0 = 0x00000000u;
    }
    r3 = r1 ? (uint32_t)__builtin_clz(r1) : 32u;
    _itfN = fN; _itfZ = fZ; _itfC = fC; _itfV = fV;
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
    r0 = sh_lsl(r1, r12);
    r1 = sh_lsr(r1, r2);
    goto L08005fe8;
L08005fce:
    r2 = r2 + 0x00000014u;
L08005fd2:
    _itfN = fN; _itfZ = fZ; _itfC = fC; _itfV = fV;
    if ((fZ || (fN != fV))) {
        r12 = 0x00000020u - r2;
    }
    r1 = sh_lsl(r1, r2);
    r12 = sh_lsr(r0, r12);
    _itfN = fN; _itfZ = fZ; _itfC = fC; _itfV = fV;
    if ((fZ || (fN != fV))) {
        r1 = (r1 | r12);
    }
    if ((fZ || (fN != fV))) {
        r0 = sh_lsl(r0, r2);
    }
L08005fe8:
    { int64_t _d = (int64_t)(r4) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (r3)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    _itfN = fN; _itfZ = fZ; _itfC = fC; _itfV = fV;
    if ((fN == fV)) {
        r1 = r1 + sh_lsl(r4, 20u);
    }
    if ((fN == fV)) {
        r1 = (r1 | r5);
    }
    if ((fN == fV)) {
        r4 = *(uint32_t *)(_frame + 1024 + _spd + 0);
        r5 = *(uint32_t *)(_frame + 1024 + _spd + 4);
        _spd += 12;
        return ((uint64_t)r1 << 32) | r0;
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
    r0 = sh_lsr(r0, r4);
    r3 = sh_lsl(r1, r2);
    r0 = (r0 | r3);
    r3 = sh_lsr(r1, r4);
    r1 = (r5 | r3);
    r4 = *(uint32_t *)(_frame + 1024 + _spd + 0);
    r5 = *(uint32_t *)(_frame + 1024 + _spd + 4);
    _spd += 12;
    return ((uint64_t)r1 << 32) | r0;
L0800601e:
    r4 = 0x0000000Cu - r4;
    r2 = 0x00000020u - r4;
    r0 = sh_lsr(r0, r2);
    r3 = sh_lsl(r1, r4);
    r0 = (r0 | r3);
    r1 = r5;
    r4 = *(uint32_t *)(_frame + 1024 + _spd + 0);
    r5 = *(uint32_t *)(_frame + 1024 + _spd + 4);
    _spd += 12;
    return ((uint64_t)r1 << 32) | r0;
L08006036:
    r0 = sh_lsr(r1, r4);
    r1 = r5;
    r4 = *(uint32_t *)(_frame + 1024 + _spd + 0);
    r5 = *(uint32_t *)(_frame + 1024 + _spd + 4);
    _spd += 12;
    return ((uint64_t)r1 << 32) | r0;
L0800603e:
    _res = (r4 ^ 0x00000000u);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = (r3 ^ 0x00100000u);
    _itfN = fN; _itfZ = fZ; _itfC = fC; _itfV = fV;
    if (fZ) {
        r1 = (r1 ^ 0x00100000u);
    }
    if (fZ) {
        r4 = r4 + 0x00000001u;
    }
    if (!fZ) {
        r5 = r5 - 0x00000001u;
    }
    goto L08005ef0;
L08006052:
    r12 = ~sh_asr(r4, 21u);
    _res = r12;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    _itfN = fN; _itfZ = fZ; _itfC = fC; _itfV = fV;
    if (!fZ) {
        r12 = ~sh_asr(r5, 21u);
        _res = r12;
        fN = (int)(_res >> 31); fZ = (_res == 0);
        if (_shc >= 0) fC = _shc;
    }
    if (fZ) goto L080060b2;
L0800605e:
    _res = (r4 ^ r5);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    _itfN = fN; _itfZ = fZ; _itfC = fC; _itfV = fV;
    if (fZ) {
        _res = (r0 ^ r2);
        fN = (int)(_res >> 31); fZ = (_res == 0);
    }
    if (fZ) goto L08006076;
L0800606a:
    r12 = (r4 | r0);
    _res = r12;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    _itfN = fN; _itfZ = fZ; _itfC = fC; _itfV = fV;
    if (fZ) {
        r1 = r3;
    }
    if (fZ) {
        r0 = r2;
    }
    r4 = *(uint32_t *)(_frame + 1024 + _spd + 0);
    r5 = *(uint32_t *)(_frame + 1024 + _spd + 4);
    _spd += 12;
    return ((uint64_t)r1 << 32) | r0;
L08006076:
    _res = (r1 ^ r3);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    _itfN = fN; _itfZ = fZ; _itfC = fC; _itfV = fV;
    if (!fZ) {
        r1 = 0x00000000u;
    }
    if (!fZ) {
        r0 = 0x00000000u;
    }
    if (!fZ) {
        r4 = *(uint32_t *)(_frame + 1024 + _spd + 0);
        r5 = *(uint32_t *)(_frame + 1024 + _spd + 4);
        _spd += 12;
        return ((uint64_t)r1 << 32) | r0;
    }
L08006082:
    r12 = sh_lsr(r4, 0x00000015u);
    _res = r12;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fZ) goto L08006094;
L08006088:
    r0 = sh_lsl(r0, 0x00000001u);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    { uint64_t _s = (uint64_t)(r1) + (r1) + fC;
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r1) ^ _res) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    _itfN = fN; _itfZ = fZ; _itfC = fC; _itfV = fV;
    if (fC) {
        r1 = (r1 | 0x80000000u);
    }
    r4 = *(uint32_t *)(_frame + 1024 + _spd + 0);
    r5 = *(uint32_t *)(_frame + 1024 + _spd + 4);
    _spd += 12;
    return ((uint64_t)r1 << 32) | r0;
L08006094:
    { uint64_t _s = (uint64_t)(r4) + (0x00400000u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00400000u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    _itfN = fN; _itfZ = fZ; _itfC = fC; _itfV = fV;
    if (!fC) {
        r1 = r1 + 0x00100000u;
    }
    if (!fC) {
        r4 = *(uint32_t *)(_frame + 1024 + _spd + 0);
        r5 = *(uint32_t *)(_frame + 1024 + _spd + 4);
        _spd += 12;
        return ((uint64_t)r1 << 32) | r0;
    }
L080060a0:
    r5 = (r1 & 0x80000000u);
L080060a4:
    r1 = (r5 | 0x7F000000u);
    r1 = (r1 | 0x00F00000u);
    r0 = 0x00000000u;
    r4 = *(uint32_t *)(_frame + 1024 + _spd + 0);
    r5 = *(uint32_t *)(_frame + 1024 + _spd + 4);
    _spd += 12;
    return ((uint64_t)r1 << 32) | r0;
L080060b2:
    r12 = ~sh_asr(r4, 21u);
    _res = r12;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    _itfN = fN; _itfZ = fZ; _itfC = fC; _itfV = fV;
    if (!fZ) {
        r1 = r3;
    }
    if (!fZ) {
        r0 = r2;
    }
    if (fZ) {
        r12 = ~sh_asr(r5, 21u);
        _res = r12;
        fN = (int)(_res >> 31); fZ = (_res == 0);
        if (_shc >= 0) fC = _shc;
    }
    _itfN = fN; _itfZ = fZ; _itfC = fC; _itfV = fV;
    if (!fZ) {
        r3 = r1;
    }
    if (!fZ) {
        r2 = r0;
    }
    r4 = (r0 | sh_lsl(r1, 12u));
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    _itfN = fN; _itfZ = fZ; _itfC = fC; _itfV = fV;
    if (fZ) {
        r5 = (r2 | sh_lsl(r3, 12u));
    }
    if (fZ) {
        _res = (r1 ^ r3);
        fN = (int)(_res >> 31); fZ = (_res == 0);
    }
    if (!fZ) {
        r1 = (r1 | 0x00080000u);
    }
    r4 = *(uint32_t *)(_frame + 1024 + _spd + 0);
    r5 = *(uint32_t *)(_frame + 1024 + _spd + 4);
    _spd += 12;
    return ((uint64_t)r1 << 32) | r0;
    return ((uint64_t)r1 << 32) | r0;
}

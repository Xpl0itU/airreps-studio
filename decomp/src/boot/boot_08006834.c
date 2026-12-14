/*
 * boot_08006834 — boot-region function at 0x08006834, promoted to C
 * (Task CN, 2026-12-14). Tier C-semantic: the call-stubbing
 * differential against the original extent passes
 * (104 seeded cases (0 skipped): AAPCS registers + non-stack memory identical (call-stubbed model); full block coverage 6/6; frame-private stack bytes differed in 104 case(s) (not gated, band model)), but no compiler in the ladder reproduces the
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
__attribute__((section(".text.func_08006834"), used))
uint32_t boot_08006834(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08006834;
L08006834:
    r2 = (r0 | r1);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    _itfN = fN; _itfZ = fZ; _itfC = fC; _itfV = fV;
    if (fZ) {
        return r0;
    }
L0800683c:
    r3 = (r1 & 0x80000000u);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fN) goto L08006848;
L08006842:
    { int64_t _d = (int64_t)(0x00000000u) - (r0);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((0x00000000u) ^ (r0)) & ((0x00000000u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r1 = r1 - sh_lsl(r1, 1u) - (uint32_t)(1 - fC);
L08006848:
    r12 = r1;
    _res = r12;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    _itfN = fN; _itfZ = fZ; _itfC = fC; _itfV = fV;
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
    _itfN = fN; _itfZ = fZ; _itfC = fC; _itfV = fV;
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
    r12 = sh_lsl(r1, r2);
    r3 = r3 + r12;
    r12 = sh_lsl(r0, r2);
    r2 = 0x00000020u - r2;
    { int64_t _d = (int64_t)(r12) - (0x80000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r12) ^ (0x80000000u)) & ((r12) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = sh_lsr(r0, r2);
    r0 = r3 + r2 + (uint32_t)fC;
    _itfN = fN; _itfZ = fZ; _itfC = fC; _itfV = fV;
    if (fZ) {
        r0 = (r0 & ~0x00000001u);
    }
    return r0;
L08006890:
    r2 = r2 + 0x00000020u;
    r12 = sh_lsl(r1, r2);
    r2 = 0x00000020u - r2;
    r0 = (r0 | sh_lsl(r12, 1u));
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r2 = sh_lsr(r1, r2);
    r0 = r3 + r2 + (uint32_t)fC;
    _itfN = fN; _itfZ = fZ; _itfC = fC; _itfV = fV;
    if (fZ) {
        r0 = (r0 & ~sh_lsr(r12, 31u));
    }
    return r0;
    return r0;
}

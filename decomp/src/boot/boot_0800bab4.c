/*
 * boot_0800bab4 — boot-region function at 0x0800BAB4, promoted to C
 * (Task CE, 2026-12-14). Tier C-semantic: the call-stubbing
 * differential against the original extent passes
 * (47 seeded cases (49 skipped): AAPCS registers + non-stack memory identical (call-stubbed model); full block coverage 6/6; stack bytes also identical), but no compiler in the ladder reproduces the
 * bytes, so the build keeps the .byte body in the band file;
 * this source is the proven-equivalent C form.
 * Candidate form: register-file simulation candidate (gen_band.py SIM backend via gen_bootregion_ce.py).
 * Proof record: decomp/cwork/results-bootregion-ce.json;
 * ledger: decomp/ledger-bootregion.json.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0800b8d4(uint32_t, uint32_t, uint32_t, uint32_t);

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
__attribute__((section(".text.func_0800bab4"), used))
uint32_t boot_0800bab4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0800bab4;
L0800bab4:
    *(uint32_t *)(_frame + 1016) = r4;
    *(uint32_t *)(_frame + 1020) = lr_;
    r3 = 0xA2020000u;
    r4 = *(uint32_t *)(((uint8_t *)(uintptr_t)r3 + 1028));
    r4 &= ~0x00010000u;
    *(uint32_t *)(((uint8_t *)(uintptr_t)r3 + 1028)) = (uint32_t)r4;
    r4 = *(uint32_t *)(((uint8_t *)(uintptr_t)r3 + 1028));
    r4 = (r4 | 0x01000000u);
    *(uint32_t *)(((uint8_t *)(uintptr_t)r3 + 1028)) = (uint32_t)r4;
    r4 = *(uint32_t *)(((uint8_t *)(uintptr_t)r3 + 1028));
    r1 = r1 + sh_lsl(r0, 8u);
    r4 &= ~0x01000000u;
    *(uint32_t *)(((uint8_t *)(uintptr_t)r3 + 1028)) = (uint32_t)r4;
    *(uint32_t *)(((uint8_t *)(uintptr_t)r3 + 548)) = (uint32_t)r1;
    r1 = *(uint32_t *)(((uint8_t *)(uintptr_t)r3 + 1024));
    r1 = (r1 & ~0x001FFFFFu) | ((r2 << 0) & 0x001FFFFFu);
    *(uint32_t *)(((uint8_t *)(uintptr_t)r3 + 1024)) = (uint32_t)r1;
    r2 = *(uint32_t *)(((uint8_t *)(uintptr_t)r3 + 1028));
    { int64_t _d = (int64_t)(r0) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000001u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = (r2 | 0x00010000u);
    *(uint32_t *)(((uint8_t *)(uintptr_t)r3 + 1028)) = (uint32_t)r2;
    r4 = r3;
    if (fZ) goto L0800bb1e;
L0800bb02:
    { int64_t _d = (int64_t)(r0) - (0x00000004u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000004u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    { int64_t _d = (int64_t)(r0) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000001u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    _itfN = fN; _itfZ = fZ; _itfC = fC; _itfV = fV;
    if ((!_itfC || _itfZ)) {
        r0 = 0x00000064u;
        _res = r0;
        fN = (int)(_res >> 31); fZ = (_res == 0);
    }
    if ((_itfC && !_itfZ)) {
        r0 = 0x00000005u;
        _res = r0;
        fN = (int)(_res >> 31); fZ = (_res == 0);
    }
L0800bb0c:
    r0 = ext_0800b8d4(r0, r1, r2, r3);
L0800bb10:
    r3 = *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 1028));
    r3 = sh_lsl(r3, 0x00000018u);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (fN) goto L0800bb10;
L0800bb18:
    r0 = *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 1036));
    r4 = *(uint32_t *)(_frame + 1016);
    return r0;
L0800bb1e:
    r0 = 0x00000064u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0800bb0c;
    return r0;
}

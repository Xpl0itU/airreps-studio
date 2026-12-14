/*
 * boot_08008970 — boot-region function at 0x08008970, promoted to C
 * (Task CN, 2026-12-14). Tier C-semantic: the call-stubbing
 * differential against the original extent passes
 * (104 seeded cases (0 skipped): AAPCS registers + non-stack memory identical (call-stubbed model); full block coverage 14/14; stack bytes also identical), but no compiler in the ladder reproduces the
 * bytes, so the build keeps the .byte body in the band file;
 * this source is the proven-equivalent C form.
 * Candidate form: register-file simulation candidate (gen_band.py SIM backend via gen_bootregion_ce.py).
 * Proof record: decomp/cwork/results-bootregion-cn.json;
 * ledger: decomp/ledger-bootregion.json.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08008938(uint32_t, uint32_t, uint32_t, uint32_t);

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
__attribute__((section(".text.func_08008970"), used))
uint32_t boot_08008970(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    (void)_frame; (void)lr_;
    for (int _k = 0; _k < 2048; _k++) _frame[_k] = (uint8_t)((_k - 1024) & 0xFF);
    goto L08008970;
L08008970:
    *(uint32_t *)(_frame + 1008) = r4;
    *(uint32_t *)(_frame + 1012) = r5;
    *(uint32_t *)(_frame + 1016) = r6;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = 0xA0020004u;
    r6 = r0;
    r0 = 0xA0021200u;
    r5 = r2;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(uint32_t *)(((uint8_t *)(uintptr_t)r0)) = (uint32_t)r2;
    *(uint32_t *)(((uint8_t *)(uintptr_t)r4)) = (uint32_t)r2;
    r2 = *(uint32_t *)(((uint8_t *)(uintptr_t)r4));
    r2 = (r2 & ~0x00000003u);
    *(uint32_t *)(((uint8_t *)(uintptr_t)r4)) = (uint32_t)r2;
    if (r3 != 0) goto L080089aa;
L0800898a:
    r3 = *(uint32_t *)(((uint8_t *)(uintptr_t)r4));
    r3 = (r3 & ~0x00000004u);
    *(uint32_t *)(((uint8_t *)(uintptr_t)r4)) = (uint32_t)r3;
    r3 = *(uint32_t *)(((uint8_t *)(uintptr_t)r4));
    r3 = (r3 & ~0x00000008u);
    *(uint32_t *)(((uint8_t *)(uintptr_t)r4)) = (uint32_t)r3;
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0800899c:
    r0 = ext_08008938(r0, r1, r2, r3);
L080089a0:
    r5 = sh_lsr(r5, 0x00000002u);
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 12)) = (uint32_t)r6;
    *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 28)) = (uint32_t)r1;
    *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 8)) = (uint32_t)r5;
    r4 = *(uint32_t *)(_frame + 1008);
    r5 = *(uint32_t *)(_frame + 1012);
    r6 = *(uint32_t *)(_frame + 1016);
    return r0;
L080089aa:
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L080089c2;
L080089ae:
    r3 = *(uint32_t *)(((uint8_t *)(uintptr_t)r4));
    r3 = (r3 & ~0x00000004u);
    *(uint32_t *)(((uint8_t *)(uintptr_t)r4)) = (uint32_t)r3;
    r3 = *(uint32_t *)(((uint8_t *)(uintptr_t)r4));
    r3 = (r3 & ~0x00000008u);
    *(uint32_t *)(((uint8_t *)(uintptr_t)r4)) = (uint32_t)r3;
    r0 = 0x00000002u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0800899c;
L080089c2:
    { int64_t _d = (int64_t)(r3) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000003u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L080089d8;
L080089c6:
    r3 = *(uint32_t *)(((uint8_t *)(uintptr_t)r4));
    r3 = (r3 & ~0x00000C00u);
    *(uint32_t *)(((uint8_t *)(uintptr_t)r4)) = (uint32_t)r3;
    r3 = *(uint32_t *)(((uint8_t *)(uintptr_t)r4));
    r3 = (r3 | 0x00000008u);
L080089d4:
    *(uint32_t *)(((uint8_t *)(uintptr_t)r4)) = (uint32_t)r3;
    goto L080089a0;
L080089d8:
    { int64_t _d = (int64_t)(r3) - (0x00000004u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000004u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L080089f4;
L080089dc:
    r3 = *(uint32_t *)(((uint8_t *)(uintptr_t)r4));
    r3 = (r3 & ~0x00000C00u);
    *(uint32_t *)(((uint8_t *)(uintptr_t)r4)) = (uint32_t)r3;
    r3 = *(uint32_t *)(((uint8_t *)(uintptr_t)r4));
    r3 = (r3 | 0x00000008u);
    *(uint32_t *)(((uint8_t *)(uintptr_t)r4)) = (uint32_t)r3;
    r3 = *(uint32_t *)(((uint8_t *)(uintptr_t)r4));
    r3 = (r3 | 0x00000400u);
    goto L080089d4;
L080089f4:
    { int64_t _d = (int64_t)(r3) - (0x00000005u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000005u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = *(uint32_t *)(((uint8_t *)(uintptr_t)r4));
    if (!fZ) goto L08008a10;
L080089fa:
    r3 = (r3 & ~0x00000C00u);
    *(uint32_t *)(((uint8_t *)(uintptr_t)r4)) = (uint32_t)r3;
    r3 = *(uint32_t *)(((uint8_t *)(uintptr_t)r4));
    r3 = (r3 | 0x00000008u);
    *(uint32_t *)(((uint8_t *)(uintptr_t)r4)) = (uint32_t)r3;
    r3 = *(uint32_t *)(((uint8_t *)(uintptr_t)r4));
    r3 = (r3 | 0x00000800u);
    goto L080089d4;
L08008a10:
    r3 = (r3 | 0x00000004u);
    *(uint32_t *)(((uint8_t *)(uintptr_t)r4)) = (uint32_t)r3;
    r3 = *(uint32_t *)(((uint8_t *)(uintptr_t)r4));
    r3 = (r3 & ~0x00000008u);
    goto L080089d4;
    return r0;
}

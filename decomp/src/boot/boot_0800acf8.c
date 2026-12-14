/*
 * boot_0800acf8 — boot-region function at 0x0800ACF8, promoted to C
 * (Task CN, 2026-12-14). Tier C-semantic: the call-stubbing
 * differential against the original extent passes
 * (82 seeded cases (24 skipped): AAPCS registers + non-stack memory identical (call-stubbed model; steering contributed via 2 plan(s)); full block coverage 40/40; frame-private stack bytes differed in 82 case(s) (not gated, band model)), but no compiler in the ladder reproduces the
 * bytes, so the build keeps the .byte body in the band file;
 * this source is the proven-equivalent C form.
 * Candidate form: register-file simulation candidate (gen_band.py SIM backend via gen_bootregion_ce.py).
 * Proof record: decomp/cwork/results-bootregion-cn.json;
 * ledger: decomp/ledger-bootregion.json.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_080045e0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08004ea0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0800a60c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0800ac70(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0800b84c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0800b8d4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0800ba4c(uint32_t, uint32_t, uint32_t, uint32_t);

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
__attribute__((section(".text.func_0800acf8"), used))
uint32_t boot_0800acf8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0800acf8;
L0800acf8:
    *(uint32_t *)(_frame + 1008) = r4;
    *(uint32_t *)(_frame + 1012) = r5;
    *(uint32_t *)(_frame + 1016) = r6;
    *(uint32_t *)(_frame + 1020) = lr_;
    r5 = (r0 & 0x00000007u);
    { int64_t _d = (int64_t)(r5) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000002u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0800ade0;
L0800ad02:
    if ((fC && !fZ)) goto L0800add8;
L0800ad04:
    { int64_t _d = (int64_t)(r5) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000001u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L0800addc;
L0800ad08:
    r3 = 0xA2050000u;
    r3 = *(uint32_t *)(((uint8_t *)(uintptr_t)r3 + 4));
    r1 = sh_lsl(r3, 0x0000001Fu);
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L0800ad30;
L0800ad10:
    r0 = ext_0800a60c(r0, r1, r2, r3);
    r4 = r0 & 0xFFu;
    { int64_t _d = (int64_t)(r5) - (r4);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (r4)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0800addc;
L0800ad1a:
    r0 = ext_0800a60c(r0, r1, r2, r3);
    r1 = 0x040062C0u;
    r2 = r0;
    r3 = r5;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_080045e0(r0, r1, r2, r3);
    r0 = r4;
    r0 = ext_0800ac70(r0, r1, r2, r3);
L0800ad30:
    r4 = 0xA2050000u;
    r3 = *(uint32_t *)(((uint8_t *)(uintptr_t)r4));
    r3 = (r3 | 0x01000000u);
    *(uint32_t *)(((uint8_t *)(uintptr_t)r4)) = (uint32_t)r3;
    r3 = *(uint32_t *)(((uint8_t *)(uintptr_t)r4));
    r3 = (r3 | 0x00000001u);
    *(uint32_t *)(((uint8_t *)(uintptr_t)r4)) = (uint32_t)r3;
    r0 = 0x00000005u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0800b8d4(r0, r1, r2, r3);
    r3 = *(uint32_t *)(((uint8_t *)(uintptr_t)r4));
    r2 = 0x0F1FAA4Cu;
    r1 = 0x0F1FAA4Eu;
    { int64_t _d = (int64_t)(r5) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000000u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 &= ~0x00000100u;
    *(uint32_t *)(((uint8_t *)(uintptr_t)r4)) = (uint32_t)r3;
    r3 = 0x0DE517A9u;
    _itfN = fN; _itfZ = fZ; _itfC = fC; _itfV = fV;
    if (!fZ) {
        r3 = r2;
    }
    r2 = 0x0DE517ABu;
    _itfN = fN; _itfZ = fZ; _itfC = fC; _itfV = fV;
    if (!fZ) {
        r2 = r1;
    }
    *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 40)) = (uint32_t)r2;
    *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 56)) = (uint32_t)r3;
    r3 = *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    r3 = (r3 | 0x00000100u);
    *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 4)) = (uint32_t)r3;
    r3 = *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 64));
    r3 = (r3 | 0x00010000u);
    *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 64)) = (uint32_t)r3;
    r3 = *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 20));
    r3 = (r3 | 0x01000000u);
    *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 20)) = (uint32_t)r3;
    r3 = *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 44));
    r3 = (r3 | 0x00000001u);
    *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 44)) = (uint32_t)r3;
    r3 = *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 24));
    r2 = 0x00000004u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = (r3 & ~0x00000007u) | ((r2 << 0) & 0x00000007u);
    *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 24)) = (uint32_t)r3;
    r3 = *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    r3 = (r3 | 0x00000001u);
    *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 4)) = (uint32_t)r3;
    r0 = 0x00000032u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0800b8d4(r0, r1, r2, r3);
    r3 = *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 1024));
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = (r3 & ~0x0000001Fu) | ((r2 << 0) & 0x0000001Fu);
    *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 1024)) = (uint32_t)r3;
    r3 = *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 28));
    r3 = (r3 | 0x00000100u);
    *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 28)) = (uint32_t)r3;
    r0 = 0x0000000Au;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0800adb6:
    r0 = ext_0800b8d4(r0, r1, r2, r3);
    r2 = *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 1028));
    r3 = (r2 & 0x0000000Fu);
    r2 = sh_lsl(r2, 0x0000001Cu);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (fN) goto L0800aede;
L0800adc8:
    r6 = sh_lsl(r3, 0x0000001Eu);
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L0800aec4;
L0800adcc:
    r3 = *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 24));
    r3 = (r3 >> 16) & 0x0000000Fu;
    { int64_t _d = (int64_t)(r3) - (0x0000000Fu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x0000000Fu)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0800aeb0;
L0800add6:
    goto L0800add6;
L0800add8:
    { int64_t _d = (int64_t)(r5) - (0x00000005u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000005u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0800ade6;
L0800addc:
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = *(uint32_t *)(_frame + 1008);
    r5 = *(uint32_t *)(_frame + 1012);
    r6 = *(uint32_t *)(_frame + 1016);
    return r0;
L0800ade0:
    r0 = ext_08004ea0(r0, r1, r2, r3);
    goto L0800addc;
L0800ade6:
    r4 = 0xA2040000u;
    r3 = *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 256));
    r0 = sh_lsl(r3, 0x0000001Fu);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (fN) goto L0800addc;
L0800adf0:
    r0 = 0x0000005Au;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0800b84c(r0, r1, r2, r3);
    r6 = *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 256));
    r6 = (r6 & 0x00000001u);
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0800aea2;
L0800ae00:
    r3 = *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 288));
    r3 = (r3 | 0x00000001u);
    *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 288)) = (uint32_t)r3;
    r0 = r5;
    r0 = ext_0800b8d4(r0, r1, r2, r3);
    r3 = *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 284));
    r3 = (r3 | 0x00000001u);
    *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 284)) = (uint32_t)r3;
    r3 = *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 292));
    r3 = (r3 | 0x00000100u);
    *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 292)) = (uint32_t)r3;
    r3 = *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 256));
    r3 = (r3 & ~0x00000300u) | ((r6 << 8) & 0x00000300u);
    *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 256)) = (uint32_t)r3;
    r3 = *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 260));
    r2 = 0x00000018u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = (r3 & ~0x000000FFu) | ((r2 << 0) & 0x000000FFu);
    *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 260)) = (uint32_t)r3;
    r3 = *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 256));
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = (r3 & ~0x00030000u) | ((r2 << 16) & 0x00030000u);
    *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 256)) = (uint32_t)r3;
    r3 = *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 256));
    r3 = (r3 | r2);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 256)) = (uint32_t)r3;
    r3 = *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 260));
    r3 = (r3 | 0x00010000u);
    *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 260)) = (uint32_t)r3;
    r0 = 0x00000014u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0800b8d4(r0, r1, r2, r3);
    r3 = *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    r3 = (r3 | 0x01000000u);
    *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 4)) = (uint32_t)r3;
    r3 = 0xA20A0444u;
    r2 = *(uint32_t *)(((uint8_t *)(uintptr_t)r3));
    r0 = sh_lsl(r2, 0x0000001Fu);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L0800aefc;
L0800ae7e:
    r2 = *(uint32_t *)(((uint8_t *)(uintptr_t)r3));
    r1 = *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 284));
    r2 = (r2 >> 1) & 0x0000000Fu;
    r1 = (r1 & ~0x000F0000u) | ((r2 << 16) & 0x000F0000u);
    *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 284)) = (uint32_t)r1;
    r3 = *(uint32_t *)(((uint8_t *)(uintptr_t)r3));
    r2 = *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 296));
    r3 = (r3 >> 5) & 0x00000007u;
    r2 = (r2 & ~0x00000007u) | ((r3 << 0) & 0x00000007u);
    *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 296)) = (uint32_t)r2;
L0800aea2:
    r0 = 0x00000014u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0800b8d4(r0, r1, r2, r3);
    r0 = 0x0000005Au;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0800ba4c(r0, r1, r2, r3);
    goto L0800addc;
L0800aeb0:
    r3 = *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 24));
    r3 = (r3 >> 16) & 0x0000000Fu;
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
L0800aeb8:
    r2 = *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 24));
    r2 = (r2 & ~0x000F0000u) | ((r3 << 16) & 0x000F0000u);
    *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 24)) = (uint32_t)r2;
    r0 = 0x00000032u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0800adb6;
L0800aec4:
    r5 = sh_lsl(r3, 0x0000001Du);
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L0800aedc;
L0800aec8:
    r3 = *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 24));
    _res = (r3 & 0x000F0000u);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0800aed2;
L0800aed0:
    goto L0800aed0;
L0800aed2:
    r3 = *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 24));
    r3 = (r3 >> 16) & 0x0000000Fu;
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    goto L0800aeb8;
L0800aedc:
    goto L0800aedc;
L0800aede:
    r3 = *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 1024));
    r3 &= ~0x0000001Fu;
    *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 1024)) = (uint32_t)r3;
    r3 = *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 28));
    r3 &= ~0x00000100u;
    *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 28)) = (uint32_t)r3;
    r3 = *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 52));
    r3 = (r3 | 0x00000001u);
    *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 52)) = (uint32_t)r3;
    goto L0800addc;
L0800aefc:
    r3 = *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 1284));
    r2 = 0x00000016u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = (r3 & ~0x000000FFu) | ((r2 << 0) & 0x000000FFu);
    *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 1284)) = (uint32_t)r3;
    r3 = *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 280));
    r3 = (r3 | 0x00010000u);
    *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 280)) = (uint32_t)r3;
    r0 = 0x0000000Au;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0800af18:
    r0 = ext_0800b8d4(r0, r1, r2, r3);
    r2 = *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 1292));
    r1 = sh_lsl(r2, 0x0000001Du);
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r3 = (r2 & 0x0000000Fu);
    if (fN) goto L0800af72;
L0800af28:
    r2 = sh_lsl(r3, 0x0000001Eu);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L0800af54;
L0800af2c:
    r3 = *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 284));
    r3 = (r3 >> 16) & 0x0000000Fu;
    { int64_t _d = (int64_t)(r3) - (0x0000000Fu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x0000000Fu)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0800af3a;
L0800af38:
    goto L0800af38;
L0800af3a:
    r3 = *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 284));
    r3 = (r3 >> 16) & 0x0000000Fu;
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
L0800af44:
    r2 = *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 284));
    r2 = (r2 & ~0x000F0000u) | ((r3 << 16) & 0x000F0000u);
    *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 284)) = (uint32_t)r2;
    r0 = 0x00000032u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0800af18;
L0800af54:
    r3 = sh_lsl(r3, 0x0000001Fu);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L0800af70;
L0800af58:
    r3 = *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 284));
    _res = (r3 & 0x000F0000u);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0800af64;
L0800af62:
    goto L0800af62;
L0800af64:
    r3 = *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 284));
    r3 = (r3 >> 16) & 0x0000000Fu;
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    goto L0800af44;
L0800af70:
    goto L0800af70;
L0800af72:
    r3 = *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 1284));
    r3 &= ~0x000000FFu;
    *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 1284)) = (uint32_t)r3;
    r3 = *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 280));
    r3 &= ~0x00010000u;
    *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 280)) = (uint32_t)r3;
    goto L0800aea2;
    return r0;
}

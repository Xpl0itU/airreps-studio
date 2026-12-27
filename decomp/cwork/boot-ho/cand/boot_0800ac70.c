/*
 * boot_0800ac70 — boot region, flash 0x0800AC70, entry of shared-body
 * unit span [0x0800AC70, 0x0800ACF8).
 * GENERATED candidate (Task HO, gen_band.py sim backend with the
 * descent floor at the unit base) from the original:
 *   0x0800ac70  cmp r0, #1
 *   0x0800ac72  push {r4, lr}
 *   0x0800ac74  bls #0x800ac80
 *   0x0800ac76  cmp r0, #5
 *   0x0800ac78  beq #0x800ac88
 *   0x0800ac7a  mvn r0, #1
 *   0x0800ac7e  pop {r4, pc}
 *   0x0800ac80  bl #0x800a5c4
 *   0x0800ac84  movs r0, #0
 *   0x0800ac86  b #0x800ac7e
 *   0x0800ac88  ldr r4, [pc, #0x68]
 *   0x0800ac8a  ldr.w r0, [r4, #0x100]
 *   0x0800ac8e  ands r0, r0, #1
 *   0x0800ac92  beq #0x800ac7e
 *   0x0800ac94  movs r0, #0x5a
 *   0x0800ac96  bl #0x800b84c
 *   0x0800ac9a  ldr.w r3, [r4, #0x100]
 *   0x0800ac9e  lsls r3, r3, #0x1f
 *   0x0800aca0  bpl #0x800ace6
 *   0x0800aca2  ldr r3, [r4, #4]
 *   0x0800aca4  bfc r3, #0x18, #1
 *   0x0800aca8  str r3, [r4, #4]
 *   0x0800acaa  ldr.w r3, [r4, #0x104]
 *   0x0800acae  bfc r3, #0x10, #1
 *   0x0800acb2  str.w r3, [r4, #0x104]
 *   0x0800acb6  ldr.w r3, [r4, #0x100]
 *   0x0800acba  bfc r3, #0, #1
 *   0x0800acbe  str.w r3, [r4, #0x100]
 *   0x0800acc2  ldr.w r3, [r4, #0x11c]
 *   0x0800acc6  bfc r3, #0, #1
 *   0x0800acca  str.w r3, [r4, #0x11c]
 *   0x0800acce  ldr.w r3, [r4, #0x124]
 *   0x0800acd2  bfc r3, #8, #1
 *   0x0800acd6  str.w r3, [r4, #0x124]
 *   0x0800acda  ldr.w r3, [r4, #0x120]
 *   0x0800acde  bfc r3, #0, #1
 *   0x0800ace2  str.w r3, [r4, #0x120]
 *   0x0800ace6  movs r0, #0x14
 *   0x0800ace8  bl #0x800b8d4
 *   0x0800acec  movs r0, #0x5a
 *   0x0800acee  bl #0x800ba4c
 *   0x0800acf2  b #0x800ac84
 * Proof decides: this file converts nothing until
 * bootregion_probe.py records C-semantic for the entry.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0800a5c4(uint32_t, uint32_t, uint32_t, uint32_t);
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
static inline __attribute__((always_inline)) uint32_t sh_rrx(uint32_t v, uint32_t c)
{   _shc = (int)(v & 1u); return (c << 31) | (v >> 1); }
static inline __attribute__((always_inline)) uint32_t sh_ror(uint32_t v, uint32_t n)
{   uint32_t m;
    n &= 0xFFu;
    if (n == 0) { _shc = -1; return v; }
    m = n & 31u;
    if (m == 0) { _shc = (int)((v >> 31) & 1u); return v; }
    v = (v >> m) | (v << (32 - m)); _shc = (int)((v >> 31) & 1u); return v; }
__attribute__((section(".text.func_0800ac70"), used))
uint32_t boot_0800ac70(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0800ac70;
L0800ac70:
    { int64_t _d = (int64_t)(r0) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000001u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(uint32_t *)(_frame + 1016) = r4;
    *(uint32_t *)(_frame + 1020) = lr_;
    if ((!fC || fZ)) goto L0800ac80;
L0800ac76:
    { int64_t _d = (int64_t)(r0) - (0x00000005u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000005u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0800ac88;
L0800ac7a:
    r0 = ~0x00000001u;
L0800ac7e:
    r4 = *(uint32_t *)(_frame + 1016);
    return r0;
L0800ac80:
    r0 = ext_0800a5c4(r0, r1, r2, r3);
L0800ac84:
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0800ac7e;
L0800ac88:
    r4 = 0xA2040000u;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 256));
    r0 = (r0 & 0x00000001u);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0800ac7e;
L0800ac94:
    r0 = 0x0000005Au;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0800b84c(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 256));
    r3 = sh_lsl(r3, 0x0000001Fu);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L0800ace6;
L0800aca2:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    r3 &= ~0x01000000u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 4)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 260));
    r3 &= ~0x00010000u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 260)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 256));
    r3 &= ~0x00000001u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 256)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 284));
    r3 &= ~0x00000001u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 284)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 292));
    r3 &= ~0x00000100u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 292)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 288));
    r3 &= ~0x00000001u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 288)) = (uint32_t)r3;
L0800ace6:
    r0 = 0x00000014u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0800b8d4(r0, r1, r2, r3);
    r0 = 0x0000005Au;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0800ba4c(r0, r1, r2, r3);
    goto L0800ac84;
    return r0;
}

/*
 * fn_08267818 — S865 CM4 image, flash 0x08267818, 68 bytes.
 * GENERATED candidate (tools/gen_band.py, sim backend) from
 * the original:
 *   0x08267818  push {r2, r3}
 *   0x0826781a  push {r4, r5, r6, lr}
 *   0x0826781c  sub sp, #0x68
 *   0x0826781e  add r3, sp, #0x78
 *   0x08267820  ldr r5, [r3], #4
 *   0x08267824  str r3, [sp, #4]
 *   0x08267826  cmp r5, #0x14
 *   0x08267828  bhi #0x8267846
 *   0x0826782a  movs r2, #0
 *   0x0826782c  add r4, sp, #0x18
 *   0x0826782e  cmp r2, r5
 *   0x08267830  bne #0x8267850
 *   0x08267832  movs r3, #0
 *   0x08267834  lsls r2, r2, #2
 *   0x08267836  str r2, [sp, #0x10]
 *   0x08267838  str r3, [sp, #0xc]
 *   0x0826783a  str r3, [sp, #0x14]
 *   0x0826783c  add r2, sp, #8
 *   0x0826783e  add r3, sp, #0x10
 *   0x08267840  str r4, [sp, #8]
 *   0x08267842  bl #0x8266b10
 *   0x08267846  add sp, #0x68
 *   0x08267848  pop.w {r4, r5, r6, lr}
 *   0x0826784c  add sp, #8
 *   0x0826784e  bx lr
 *   0x08267850  ldr r6, [r3], #4
 *   0x08267854  str.w r6, [r4, r2, lsl #2]
 *   0x08267858  adds r2, #1
 *   0x0826785a  b #0x826782e
 * Proof decides: this file converts nothing until the ae2_probe
 * ladder records C-byte or C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08266b10(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t fn_08267818(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08267818;
L08267818:
    *(uint32_t *)(_frame + 1016) = r2;
    *(uint32_t *)(_frame + 1020) = r3;
    *(uint32_t *)(_frame + 1000) = r4;
    *(uint32_t *)(_frame + 1004) = r5;
    *(uint32_t *)(_frame + 1008) = r6;
    *(uint32_t *)(_frame + 1012) = lr_;
    r3 = (uint32_t)(uintptr_t)(_frame + 896) + 0x00000078u;
    r5 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    r3 += 4;
    *(volatile uint32_t *)((_frame + 900)) = (uint32_t)r3;
    { int64_t _d = (int64_t)(r5) - (0x00000014u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000014u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L08267846;
L0826782a:
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = (uint32_t)(uintptr_t)(_frame + 896) + 0x00000018u;
L0826782e:
    { int64_t _d = (int64_t)(r2) - (r5);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r5)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08267850;
L08267832:
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = sh_lsl(r2, 0x00000002u);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    *(volatile uint32_t *)((_frame + 912)) = (uint32_t)r2;
    *(volatile uint32_t *)((_frame + 908)) = (uint32_t)r3;
    *(volatile uint32_t *)((_frame + 916)) = (uint32_t)r3;
    r2 = (uint32_t)(uintptr_t)(_frame + 896) + 0x00000008u;
    r3 = (uint32_t)(uintptr_t)(_frame + 896) + 0x00000010u;
    *(volatile uint32_t *)((_frame + 904)) = (uint32_t)r4;
    r0 = ext_08266b10(r0, r1, r2, r3);
L08267846:
    r4 = *(uint32_t *)(_frame + 1000);
    r5 = *(uint32_t *)(_frame + 1004);
    r6 = *(uint32_t *)(_frame + 1008);
    lr_ = *(uint32_t *)(_frame + 1012);
    return r0;
L08267850:
    r6 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    r3 += 4;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + (r2 << 2))) = (uint32_t)r6;
    { uint64_t _s = (uint64_t)(r2) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r2) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    goto L0826782e;
    return r0;
}

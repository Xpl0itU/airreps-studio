/*
 * fn_08361478 — S865 CM4 image, flash 0x08361478, 84 bytes.
 * GENERATED candidate (tools/gen_band.py, sim backend) from
 * the original:
 *   0x08361478  push.w {r4, r5, r6, r7, r8, lr}
 *   0x0836147c  movs r3, #0
 *   0x0836147e  ldr r4, [r0, #4]
 *   0x08361480  udiv r6, r4, r1
 *   0x08361484  uxth r7, r6
 *   0x08361486  strd r3, r7, [r2]
 *   0x0836148a  mls r6, r1, r6, r4
 *   0x0836148e  ldrh r3, [r0, #2]
 *   0x08361490  ldrd r4, r5, [r2]
 *   0x08361494  add.w r6, r3, r6, lsl #16
 *   0x08361498  udiv r3, r6, r1
 *   0x0836149c  lsls r7, r3, #0x10
 *   0x0836149e  adds r4, r4, r7
 *   0x083614a0  adc.w r5, r5, r7, asr #31
 *   0x083614a4  strd r4, r5, [r2]
 *   0x083614a8  ldr r0, [r0]
 *   0x083614aa  mls r3, r1, r3, r6
 *   0x083614ae  add.w r3, r0, r3, lsl #16
 *   0x083614b2  udiv r0, r3, r1
 *   0x083614b6  uxth r6, r0
 *   0x083614b8  adds r4, r4, r6
 *   0x083614ba  adc.w r5, r5, r6, asr #31
 *   0x083614be  mls r0, r1, r0, r3
 *   0x083614c2  strd r4, r5, [r2]
 *   0x083614c6  uxth r0, r0
 *   0x083614c8  pop.w {r4, r5, r6, r7, r8, pc}
 * Proof decides: this file converts nothing until the ae2_probe
 * ladder records C-byte or C-semantic for it.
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
static inline __attribute__((always_inline)) uint32_t sh_rrx(uint32_t v, uint32_t c)
{   _shc = (int)(v & 1u); return (c << 31) | (v >> 1); }
static inline __attribute__((always_inline)) uint32_t sh_ror(uint32_t v, uint32_t n)
{   uint32_t m;
    n &= 0xFFu;
    if (n == 0) { _shc = -1; return v; }
    m = n & 31u;
    if (m == 0) { _shc = (int)((v >> 31) & 1u); return v; }
    v = (v >> m) | (v << (32 - m)); _shc = (int)((v >> 31) & 1u); return v; }
uint32_t fn_08361478(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08361478;
L08361478:
    *(uint32_t *)(_frame + 1000) = r4;
    *(uint32_t *)(_frame + 1004) = r5;
    *(uint32_t *)(_frame + 1008) = r6;
    *(uint32_t *)(_frame + 1012) = r7;
    *(uint32_t *)(_frame + 1016) = r8;
    *(uint32_t *)(_frame + 1020) = lr_;
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 4));
    r6 = r1 ? (r4 / r1) : 0;
    r7 = r6 & 0xFFFFu;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2)) = r3;
    *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r2)) + 4) = r7;
    r6 = r4 - r1 * r6;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0 + 2));
    r4 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2));
    r5 = *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r2)) + 4);
    r6 = r3 + sh_lsl(r6, 16u);
    r3 = r1 ? (r6 / r1) : 0;
    r7 = sh_lsl(r3, 0x00000010u);
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    { uint64_t _s = (uint64_t)(r4) + (r7);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    { uint64_t _s = (uint64_t)(r5) + (sh_asr(r7, 31u)) + fC;
      _res = (uint32_t)_s; }
    r5 = _res;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2)) = r4;
    *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r2)) + 4) = r5;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0));
    r3 = r6 - r1 * r3;
    r3 = r0 + sh_lsl(r3, 16u);
    r0 = r1 ? (r3 / r1) : 0;
    r6 = r0 & 0xFFFFu;
    { uint64_t _s = (uint64_t)(r4) + (r6);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    { uint64_t _s = (uint64_t)(r5) + (sh_asr(r6, 31u)) + fC;
      _res = (uint32_t)_s; }
    r5 = _res;
    r0 = r3 - r1 * r0;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2)) = r4;
    *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r2)) + 4) = r5;
    r0 = r0 & 0xFFFFu;
    r4 = *(uint32_t *)(_frame + 1000);
    r5 = *(uint32_t *)(_frame + 1004);
    r6 = *(uint32_t *)(_frame + 1008);
    r7 = *(uint32_t *)(_frame + 1012);
    r8 = *(uint32_t *)(_frame + 1016);
    return r0;
    return r0;
}

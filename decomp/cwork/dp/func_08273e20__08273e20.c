/*
 * func_08273e20 — S865 CM4 image, flash 0x08273E20, 96 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x08273e20  push {r3, r4, r5, r6, r7, lr}
 *   0x08273e22  ldr r1, [pc, #0x5c]
 *   0x08273e24  ldr r0, [pc, #0x5c]
 *   0x08273e26  ldr r5, [pc, #0x60]
 *   0x08273e28  ldr r6, [pc, #0x60]
 *   0x08273e2a  ldr r7, [pc, #0x58]
 *   0x08273e2c  movs r2, #0
 *   0x08273e2e  bl #0x81fc2e4
 *   0x08273e32  ldr.w r4, [r5, #0x138]
 *   0x08273e36  cbnz r4, #0x8273e3a
 *   0x08273e38  pop {r3, r4, r5, r6, r7, pc}
 *   0x08273e3a  ldrb r3, [r4, #4]
 *   0x08273e3c  mov r1, r6
 *   0x08273e3e  mov r0, r7
 *   0x08273e40  movs r2, #1
 *   0x08273e42  bl #0x81fc2e4
 *   0x08273e46  ldr r3, [r4]
 *   0x08273e48  str.w r3, [r5, #0x138]
 *   0x08273e4c  ldrb r3, [r4, #4]
 *   0x08273e4e  add.w r1, r5, r3, lsr #3
 *   0x08273e52  movs r2, #1
 *   0x08273e54  and r3, r3, #7
 *   0x08273e58  lsls r2, r3
 *   0x08273e5a  ldrb.w r3, [r1, #0x13c]
 *   0x08273e5e  bic.w r3, r3, r2
 *   0x08273e62  strb.w r3, [r1, #0x13c]
 *   0x08273e66  movs r3, #0
 *   0x08273e68  strb r3, [r4]
 *   0x08273e6a  strb r3, [r4, #1]
 *   0x08273e6c  strb r3, [r4, #2]
 *   0x08273e6e  strb r3, [r4, #3]
 *   0x08273e70  ldr r2, [pc, #0x1c]
 *   0x08273e72  movw r3, #0x292
 *   0x08273e76  mov r1, r4
 *   0x08273e78  movs r0, #0x11
 *   0x08273e7a  bl #0x828298c
 *   0x08273e7e  b #0x8273e32
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc2e4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0828298c(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t func_08273e20(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    for (volatile uint8_t *_p = _frame; _p < _frame + sizeof(_frame); _p++) *_p = 0;
    (void)_frame; (void)lr_;
    goto L08273e20;
L08273e20:
    *(uint32_t *)(_frame + 1000) = r3;
    *(uint32_t *)(_frame + 1004) = r4;
    *(uint32_t *)(_frame + 1008) = r5;
    *(uint32_t *)(_frame + 1012) = r6;
    *(uint32_t *)(_frame + 1016) = r7;
    *(uint32_t *)(_frame + 1020) = lr_;
    r1 = 0x060489A0u;
    r0 = 0x0830F803u;
    r5 = 0x14241518u;
    r6 = 0x06048959u;
    r7 = 0x0830F803u;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc2e4(r0, r1, r2, r3);
L08273e32:
    r4 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 312));
    if (r4 != 0) goto L08273e3a;
L08273e38:
    r3 = *(uint32_t *)(_frame + 1000);
    r4 = *(uint32_t *)(_frame + 1004);
    r5 = *(uint32_t *)(_frame + 1008);
    r6 = *(uint32_t *)(_frame + 1012);
    r7 = *(uint32_t *)(_frame + 1016);
    return r0;
L08273e3a:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    r1 = r6;
    r0 = r7;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 312)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    r1 = r5 + sh_lsr(r3, 3u);
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = (r3 & 0x00000007u);
    r2 = sh_lsl(r2, r3);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + 316));
    r3 = (r3 & ~r2);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + 316)) = (uint8_t)r3;
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4)) = (uint8_t)r3;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1)) = (uint8_t)r3;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 2)) = (uint8_t)r3;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 3)) = (uint8_t)r3;
    r2 = 0x0832C4F0u;
    r3 = 0x0292u;
    r1 = r4;
    r0 = 0x00000011u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0828298c(r0, r1, r2, r3);
    goto L08273e32;
    return r0;
}

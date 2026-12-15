/*
 * func_08277db4 — S865 CM4 image, flash 0x08277DB4, 54 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x08277db4  push {r3, r4, r5, lr}
 *   0x08277db6  ldr r4, [pc, #0x34]
 *   0x08277db8  ldr.w r5, [r4, #0x18c]
 *   0x08277dbc  cbnz r5, #0x8277dce
 *   0x08277dbe  ldr r2, [pc, #0x30]
 *   0x08277dc0  movw r3, #0x246
 *   0x08277dc4  add.w r1, r2, #0x4b
 *   0x08277dc8  mov r0, r5
 *   0x08277dca  bl #0x81fc7fc
 *   0x08277dce  ldrb.w r3, [r4, #0x19a]
 *   0x08277dd2  cbz r3, #0x8277de8
 *   0x08277dd4  ldrh r0, [r5, #0x16]
 *   0x08277dd6  orr.w r0, r3, r0, lsl #8
 *   0x08277dda  orr r0, r0, #0x10000000
 *   0x08277dde  bl #0x8282b50
 *   0x08277de2  movs r3, #0
 *   0x08277de4  strb.w r3, [r4, #0x19a]
 *   0x08277de8  pop {r3, r4, r5, pc}
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc7fc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08282b50(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t func_08277db4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08277db4;
L08277db4:
    *(uint32_t *)(_frame + 1008) = r3;
    *(uint32_t *)(_frame + 1012) = r4;
    *(uint32_t *)(_frame + 1016) = r5;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = 0x14241518u;
    r5 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 396));
    if (r5 != 0) goto L08277dce;
L08277dbe:
    r2 = 0x060D822Au;
    r3 = 0x0246u;
    r1 = r2 + 0x0000004Bu;
    r0 = r5;
    r0 = ext_081fc7fc(r0, r1, r2, r3);
L08277dce:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 410));
    if (r3 == 0) goto L08277de8;
L08277dd4:
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 22));
    r0 = (r3 | sh_lsl(r0, 8u));
    r0 = (r0 | 0x10000000u);
    r0 = ext_08282b50(r0, r1, r2, r3);
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 410)) = (uint8_t)r3;
L08277de8:
    r3 = *(uint32_t *)(_frame + 1008);
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    return r0;
    return r0;
}

/*
 * func_0826e2a8 — S865 CM4 image, flash 0x0826E2A8, 68 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x0826e2a8  push {r4, r5, r6, lr}
 *   0x0826e2aa  ldr r5, [pc, #0x40]
 *   0x0826e2ac  mov r4, r0
 *   0x0826e2ae  ldr r0, [r5]
 *   0x0826e2b0  cbnz r0, #0x826e2ea
 *   0x0826e2b2  ldrb r6, [r4, #3]
 *   0x0826e2b4  ldr r2, [pc, #0x38]
 *   0x0826e2b6  movs r1, #1
 *   0x0826e2b8  movw r3, #0x1df
 *   0x0826e2bc  add.w r1, r1, r6, lsl #2
 *   0x0826e2c0  bl #0x82822e4
 *   0x0826e2c4  str r0, [r5]
 *   0x0826e2c6  cbnz r0, #0x826e2d6
 *   0x0826e2c8  ldr r2, [pc, #0x28]
 *   0x0826e2ca  mov.w r3, #0x1e0
 *   0x0826e2ce  add.w r1, r2, #0x4a
 *   0x0826e2d2  bl #0x81fc7fc
 *   0x0826e2d6  ldr r0, [r5]
 *   0x0826e2d8  ldrb r2, [r4, #3]
 *   0x0826e2da  strb r2, [r0], #1
 *   0x0826e2de  adds r1, r4, #4
 *   0x0826e2e0  lsls r2, r2, #2
 *   0x0826e2e2  pop.w {r4, r5, r6, lr}
 *   0x0826e2e6  b.w #0x8283798
 *   0x0826e2ea  pop {r4, r5, r6, pc}
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc7fc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082822e4(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t func_0826e2a8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0826e2a8;
L0826e2a8:
    *(uint32_t *)(_frame + 1008) = r4;
    *(uint32_t *)(_frame + 1012) = r5;
    *(uint32_t *)(_frame + 1016) = r6;
    *(uint32_t *)(_frame + 1020) = lr_;
    r5 = 0x1424141Cu;
    r4 = r0;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5));
    if (r0 != 0) goto L0826e2ea;
L0826e2b2:
    r6 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 3));
    r2 = 0x0832C06Du;
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = 0x01DFu;
    r1 = r1 + sh_lsl(r6, 2u);
    r0 = ext_082822e4(r0, r1, r2, r3);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5)) = (uint32_t)r0;
    if (r0 != 0) goto L0826e2d6;
L0826e2c8:
    r2 = 0x060D5059u;
    r3 = 0x000001E0u;
    r1 = r2 + 0x0000004Au;
    r0 = ext_081fc7fc(r0, r1, r2, r3);
L0826e2d6:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5));
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 3));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0)) = (uint8_t)r2;
    r0 += 1;
    { uint64_t _s = (uint64_t)(r4) + (0x00000004u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000004u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    r2 = sh_lsl(r2, 0x00000002u);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r4 = *(uint32_t *)(_frame + 1008);
    r5 = *(uint32_t *)(_frame + 1012);
    r6 = *(uint32_t *)(_frame + 1016);
    lr_ = *(uint32_t *)(_frame + 1020);
    return r0;
L0826e2ea:
    r4 = *(uint32_t *)(_frame + 1008);
    r5 = *(uint32_t *)(_frame + 1012);
    r6 = *(uint32_t *)(_frame + 1016);
    return r0;
    return r0;
}

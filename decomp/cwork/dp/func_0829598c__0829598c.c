/*
 * func_0829598c — S865 CM4 image, flash 0x0829598C, 118 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x0829598c  push.w {r4, r5, r6, r7, r8, lr}
 *   0x08295990  ldrb r3, [r1, #2]
 *   0x08295992  ldrb r7, [r1, #3]
 *   0x08295994  ldrb.w r8, [r1]
 *   0x08295998  ldrb r6, [r1, #1]
 *   0x0829599a  orr.w r7, r3, r7, lsl #8
 *   0x0829599e  lsls r3, r3, #0x1e
 *   0x082959a0  mov r5, r0
 *   0x082959a2  mov r4, r1
 *   0x082959a4  bne #0x82959ac
 *   0x082959a6  cmp.w r7, #0x400
 *   0x082959aa  blo #0x82959bc
 *   0x082959ac  ldr r2, [pc, #0x54]
 *   0x082959ae  mov.w r3, #0x220
 *   0x082959b2  add.w r1, r2, #0x5e
 *   0x082959b6  movs r0, #0
 *   0x082959b8  bl #0x81fc7fc
 *   0x082959bc  tst.w r8, #0x80
 *   0x082959c0  beq #0x82959fe
 *   0x082959c2  adds r2, r4, #4
 *   0x082959c4  movs r3, #0
 *   0x082959c6  add r4, r7
 *   0x082959c8  cmp r2, r4
 *   0x082959ca  bne #0x82959f6
 *   0x082959cc  ldrb r1, [r5, #0xf]
 *   0x082959ce  ubfx r2, r6, #4, #3
 *   0x082959d2  cmp.w r2, r1, lsr #4
 *   0x082959d6  bne #0x82959e2
 *   0x082959d8  ldrb r1, [r5, #0x10]
 *   0x082959da  cmp r1, r3
 *   0x082959dc  bne #0x82959e2
 *   0x082959de  ldrb r1, [r5, #0x11]
 *   0x082959e0  cbnz r1, #0x82959fe
 *   0x082959e2  ldrb r1, [r5, #0xf]
 *   0x082959e4  strb r3, [r5, #0x10]
 *   0x082959e6  bfi r1, r2, #4, #4
 *   0x082959ea  movs r3, #1
 *   0x082959ec  strb r1, [r5, #0xf]
 *   0x082959ee  strb r3, [r5, #0x11]
 *   0x082959f0  movs r0, #0
 *   0x082959f2  pop.w {r4, r5, r6, r7, r8, pc}
 *   0x082959f6  ldrb r1, [r2], #1
 *   0x082959fa  eors r3, r1
 *   0x082959fc  b #0x82959c8
 *   0x082959fe  movs r0, #1
 *   0x08295a00  b #0x82959f2
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc7fc(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t func_0829598c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0829598c;
L0829598c:
    *(uint32_t *)(_frame + 1000) = r4;
    *(uint32_t *)(_frame + 1004) = r5;
    *(uint32_t *)(_frame + 1008) = r6;
    *(uint32_t *)(_frame + 1012) = r7;
    *(uint32_t *)(_frame + 1016) = r8;
    *(uint32_t *)(_frame + 1020) = lr_;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + 2));
    r7 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + 3));
    r8 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1));
    r6 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + 1));
    r7 = (r3 | sh_lsl(r7, 8u));
    r3 = sh_lsl(r3, 0x0000001Eu);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r5 = r0;
    r4 = r1;
    if (!fZ) goto L082959ac;
L082959a6:
    { int64_t _d = (int64_t)(r7) - (0x00000400u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000400u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fC) goto L082959bc;
L082959ac:
    r2 = 0x060E2E6Eu;
    r3 = 0x00000220u;
    r1 = r2 + 0x0000005Eu;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc7fc(r0, r1, r2, r3);
L082959bc:
    _res = (r8 & 0x00000080u);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082959fe;
L082959c2:
    { uint64_t _s = (uint64_t)(r4) + (0x00000004u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000004u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = r4 + r7;
L082959c8:
    { int64_t _d = (int64_t)(r2) - (r4);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r4)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082959f6;
L082959cc:
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 15));
    r2 = (r6 >> 4) & 0x00000007u;
    { int64_t _d = (int64_t)(r2) - (sh_lsr(r1, 4u));
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (sh_lsr(r1, 4u))) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082959e2;
L082959d8:
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 16));
    { int64_t _d = (int64_t)(r1) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (r3)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082959e2;
L082959de:
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 17));
    if (r1 != 0) goto L082959fe;
L082959e2:
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 15));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 16)) = (uint8_t)r3;
    r1 = (r1 & ~0x000000F0u) | ((r2 << 4) & 0x000000F0u);
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 15)) = (uint8_t)r1;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 17)) = (uint8_t)r3;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082959f2:
    r4 = *(uint32_t *)(_frame + 1000);
    r5 = *(uint32_t *)(_frame + 1004);
    r6 = *(uint32_t *)(_frame + 1008);
    r7 = *(uint32_t *)(_frame + 1012);
    r8 = *(uint32_t *)(_frame + 1016);
    return r0;
L082959f6:
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2));
    r2 += 1;
    r3 = (r3 ^ r1);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082959c8;
L082959fe:
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082959f2;
    return r0;
}

/*
 * func_08296238 — S865 CM4 image, flash 0x08296238, 80 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x08296238  push {r4, r5, r6, lr}
 *   0x0829623a  ldrh r3, [r1, #6]
 *   0x0829623c  ldr r0, [pc, #0x48]
 *   0x0829623e  adds r3, #6
 *   0x08296240  adds r5, r1, r3
 *   0x08296242  ldrb r6, [r1, r3]
 *   0x08296244  mov r4, r1
 *   0x08296246  movs r2, #0x40
 *   0x08296248  movs r1, #0
 *   0x0829624a  bl #0x828380c
 *   0x0829624e  ldr r1, [pc, #0x38]
 *   0x08296250  cmp r6, #0x11
 *   0x08296252  bne #0x8296264
 *   0x08296254  ldr r5, [pc, #0x34]
 *   0x08296256  mov r0, r4
 *   0x08296258  str r4, [r5, #4]
 *   0x0829625a  bl #0x826be34
 *   0x0829625e  movs r3, #2
 *   0x08296260  strb r3, [r5, #9]
 *   0x08296262  pop {r4, r5, r6, pc}
 *   0x08296264  and r3, r6, #0x3f
 *   0x08296268  ldrb r0, [r5, #1]
 *   0x0829626a  strb.w r3, [r1, r3, lsl #2]
 *   0x0829626e  add.w r3, r1, r3, lsl #2
 *   0x08296272  ldrb r2, [r3, #1]
 *   0x08296274  adds r2, #1
 *   0x08296276  strb r2, [r3, #1]
 *   0x08296278  add.w r3, r3, r6, lsr #6
 *   0x0829627c  strb r0, [r3, #2]
 *   0x0829627e  ldrb r3, [r5, #1]
 *   0x08296280  adds r3, #2
 *   0x08296282  add r5, r3
 *   0x08296284  ldrb r6, [r5]
 *   0x08296286  b #0x8296250
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0826be34(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0828380c(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t func_08296238(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08296238;
L08296238:
    *(uint32_t *)(_frame + 1008) = r4;
    *(uint32_t *)(_frame + 1012) = r5;
    *(uint32_t *)(_frame + 1016) = r6;
    *(uint32_t *)(_frame + 1020) = lr_;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r1 + 6));
    r0 = 0x14241994u;
    { uint64_t _s = (uint64_t)(r3) + (0x00000006u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000006u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    { uint64_t _s = (uint64_t)(r1) + (r3);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r1) ^ _res) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    r6 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + r3));
    r4 = r1;
    r2 = 0x00000040u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0828380c(r0, r1, r2, r3);
    r1 = 0x14241994u;
L08296250:
    { int64_t _d = (int64_t)(r6) - (0x00000011u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000011u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08296264;
L08296254:
    r5 = 0x1424193Cu;
    r0 = r4;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 4)) = (uint32_t)r4;
    r0 = ext_0826be34(r0, r1, r2, r3);
    r3 = 0x00000002u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 9)) = (uint8_t)r3;
    r4 = *(uint32_t *)(_frame + 1008);
    r5 = *(uint32_t *)(_frame + 1012);
    r6 = *(uint32_t *)(_frame + 1016);
    return r0;
L08296264:
    r3 = (r6 & 0x0000003Fu);
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 1));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + (r3 << 2))) = (uint8_t)r3;
    r3 = r1 + sh_lsl(r3, 2u);
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 1));
    { uint64_t _s = (uint64_t)(r2) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r2) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 1)) = (uint8_t)r2;
    r3 = r3 + sh_lsr(r6, 6u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 2)) = (uint8_t)r0;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 1));
    { uint64_t _s = (uint64_t)(r3) + (0x00000002u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000002u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r5 = r5 + r3;
    r6 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5));
    goto L08296250;
    return r0;
}

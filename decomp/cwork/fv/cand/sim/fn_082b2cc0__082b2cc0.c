/*
 * fn_082b2cc0 — S865 CM4 image, flash 0x082B2CC0, 88 bytes.
 * GENERATED candidate (tools/gen_band.py, sim backend) from
 * the original:
 *   0x082b2cc0  push.w {r3, r4, r5, r6, r7, r8, sb, sl, fp, lr}
 *   0x082b2cc4  ldr r3, [pc, #0x50]
 *   0x082b2cc6  ldr.w sl, [pc, #0x54]
 *   0x082b2cca  ldr.w r8, [r3, #0x2f0]
 *   0x082b2cce  mov r5, r0
 *   0x082b2cd0  mov r6, r1
 *   0x082b2cd2  movs r4, #0
 *   0x082b2cd4  mov.w sb, #1
 *   0x082b2cd8  mov.w fp, #0x30
 *   0x082b2cdc  cmp r4, #8
 *   0x082b2cde  uxtb r7, r4
 *   0x082b2ce0  bne #0x82b2ce6
 *   0x082b2ce2  movs r7, #0xff
 *   0x082b2ce4  b #0x82b2d12
 *   0x082b2ce6  lsl.w r3, sb, r4
 *   0x082b2cea  tst.w r3, r8
 *   0x082b2cee  bne #0x82b2cf4
 *   0x082b2cf0  adds r4, #1
 *   0x082b2cf2  b #0x82b2cdc
 *   0x082b2cf4  ldr.w r1, [sl]
 *   0x082b2cf8  mla r1, fp, r4, r1
 *   0x082b2cfc  ldrb r3, [r1, #0xc]
 *   0x082b2cfe  and r3, r3, #1
 *   0x082b2d02  cmp r3, r5
 *   0x082b2d04  bne #0x82b2cf0
 *   0x082b2d06  movs r2, #6
 *   0x082b2d08  mov r0, r6
 *   0x082b2d0a  bl #0x83056a8
 *   0x082b2d0e  cmp r0, #0
 *   0x082b2d10  bne #0x82b2cf0
 *   0x082b2d12  mov r0, r7
 *   0x082b2d14  pop.w {r3, r4, r5, r6, r7, r8, sb, sl, fp, pc}
 * Proof decides: this file converts nothing until the ae2_probe
 * ladder records C-byte or C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_083056a8(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t fn_082b2cc0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082b2cc0;
L082b2cc0:
    *(uint32_t *)(_frame + 984) = r3;
    *(uint32_t *)(_frame + 988) = r4;
    *(uint32_t *)(_frame + 992) = r5;
    *(uint32_t *)(_frame + 996) = r6;
    *(uint32_t *)(_frame + 1000) = r7;
    *(uint32_t *)(_frame + 1004) = r8;
    *(uint32_t *)(_frame + 1008) = r9;
    *(uint32_t *)(_frame + 1012) = r10;
    *(uint32_t *)(_frame + 1016) = r11;
    *(uint32_t *)(_frame + 1020) = lr_;
    r3 = 0xB0010000u;
    r10 = 0x14242C4Cu;
    r8 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 752));
    r5 = r0;
    r6 = r1;
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r9 = 0x00000001u;
    r11 = 0x00000030u;
L082b2cdc:
    { int64_t _d = (int64_t)(r4) - (0x00000008u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000008u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = r4 & 0xFFu;
    if (!fZ) goto L082b2ce6;
L082b2ce2:
    r7 = 0x000000FFu;
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082b2d12;
L082b2ce6:
    r3 = r9 << (r4 & 0xFFu);
    _res = (r3 & r8);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082b2cf4;
L082b2cf0:
    { uint64_t _s = (uint64_t)(r4) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    goto L082b2cdc;
L082b2cf4:
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r10));
    r1 = r11 * r4 + r1;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + 12));
    r3 = (r3 & 0x00000001u);
    { int64_t _d = (int64_t)(r3) - (r5);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r5)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082b2cf0;
L082b2d06:
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r6;
    r0 = ext_083056a8(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082b2cf0;
L082b2d12:
    r0 = r7;
    r3 = *(uint32_t *)(_frame + 984);
    r4 = *(uint32_t *)(_frame + 988);
    r5 = *(uint32_t *)(_frame + 992);
    r6 = *(uint32_t *)(_frame + 996);
    r7 = *(uint32_t *)(_frame + 1000);
    r8 = *(uint32_t *)(_frame + 1004);
    r9 = *(uint32_t *)(_frame + 1008);
    r10 = *(uint32_t *)(_frame + 1012);
    r11 = *(uint32_t *)(_frame + 1016);
    return r0;
    return r0;
}

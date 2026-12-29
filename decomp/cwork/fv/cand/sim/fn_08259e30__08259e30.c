/*
 * fn_08259e30 — S865 CM4 image, flash 0x08259E30, 92 bytes.
 * GENERATED candidate (tools/gen_band.py, sim backend) from
 * the original:
 *   0x08259e30  push {r0, r1, r2, r3, r4, r5, r6, lr}
 *   0x08259e32  ldr r5, [pc, #0x58]
 *   0x08259e34  ldrb r3, [r5]
 *   0x08259e36  cmp r3, #1
 *   0x08259e38  beq #0x8259e88
 *   0x08259e3a  ldrb r4, [r5, #7]
 *   0x08259e3c  cmp r4, #1
 *   0x08259e3e  beq #0x8259e48
 *   0x08259e40  ldrb r3, [r5, #0xe]
 *   0x08259e42  cmp r3, #1
 *   0x08259e44  bne #0x8259e84
 *   0x08259e46  movs r4, #2
 *   0x08259e48  movs r6, #0
 *   0x08259e4a  ldr r1, [pc, #0x44]
 *   0x08259e4c  ldr r0, [pc, #0x44]
 *   0x08259e4e  str r6, [sp, #0xc]
 *   0x08259e50  mov r2, r6
 *   0x08259e52  rsb r4, r4, r4, lsl #3
 *   0x08259e56  strd r6, r6, [sp, #4]
 *   0x08259e5a  bl #0x8309260
 *   0x08259e5e  movs r3, #2
 *   0x08259e60  strb r3, [r5, r4]
 *   0x08259e62  adds r4, #1
 *   0x08259e64  movs r2, #6
 *   0x08259e66  adds r1, r5, r4
 *   0x08259e68  add r0, sp, #4
 *   0x08259e6a  bl #0x8309de0
 *   0x08259e6e  movs r3, #0x40
 *   0x08259e70  add r0, sp, #4
 *   0x08259e72  str r3, [sp, #0xc]
 *   0x08259e74  bl #0x81ff3cc
 *   0x08259e78  movs r3, #0xc8
 *   0x08259e7a  mov r2, r6
 *   0x08259e7c  mov r1, r6
 *   0x08259e7e  movs r0, #5
 *   0x08259e80  bl #0x825c530
 *   0x08259e84  add sp, #0x10
 *   0x08259e86  pop {r4, r5, r6, pc}
 *   0x08259e88  movs r4, #0
 *   0x08259e8a  b #0x8259e48
 * Proof decides: this file converts nothing until the ae2_probe
 * ladder records C-byte or C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081ff3cc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0825c530(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309de0(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t fn_08259e30(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08259e30;
L08259e30:
    *(uint32_t *)(_frame + 992) = r0;
    *(uint32_t *)(_frame + 996) = r1;
    *(uint32_t *)(_frame + 1000) = r2;
    *(uint32_t *)(_frame + 1004) = r3;
    *(uint32_t *)(_frame + 1008) = r4;
    *(uint32_t *)(_frame + 1012) = r5;
    *(uint32_t *)(_frame + 1016) = r6;
    *(uint32_t *)(_frame + 1020) = lr_;
    r5 = 0x1423B249u;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08259e88;
L08259e3a:
    r4 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 7));
    { int64_t _d = (int64_t)(r4) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000001u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08259e48;
L08259e40:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 14));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08259e84;
L08259e46:
    r4 = 0x00000002u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L08259e48:
    r6 = 0x00000000u;
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x060B6158u;
    r0 = 0x08339008u;
    *(volatile uint32_t *)((_frame + 1004)) = (uint32_t)r6;
    r2 = r6;
    r4 = sh_lsl(r4, 3u) - r4;
    *(volatile uint32_t *)((_frame + 996)) = r6;
    *(volatile uint32_t *)((uint8_t *)((_frame + 996)) + 4) = r6;
    r0 = ext_08309260(r0, r1, r2, r3);
    r3 = 0x00000002u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + r4)) = (uint8_t)r3;
    { uint64_t _s = (uint64_t)(r4) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { uint64_t _s = (uint64_t)(r5) + (r4);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    r0 = (uint32_t)(uintptr_t)(_frame + 992) + 0x00000004u;
    r0 = ext_08309de0(r0, r1, r2, r3);
    r3 = 0x00000040u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 992) + 0x00000004u;
    *(volatile uint32_t *)((_frame + 1004)) = (uint32_t)r3;
    r0 = ext_081ff3cc(r0, r1, r2, r3);
    r3 = 0x000000C8u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = r6;
    r1 = r6;
    r0 = 0x00000005u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0825c530(r0, r1, r2, r3);
L08259e84:
    r4 = *(uint32_t *)(_frame + 1008);
    r5 = *(uint32_t *)(_frame + 1012);
    r6 = *(uint32_t *)(_frame + 1016);
    return r0;
L08259e88:
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08259e48;
    return r0;
}

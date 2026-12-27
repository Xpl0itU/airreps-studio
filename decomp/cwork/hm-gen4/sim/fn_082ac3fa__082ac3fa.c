/*
 * fn_082ac3fa — S865 CM4 image, flash 0x082AC3FA, 1014 bytes.
 * GENERATED candidate (tools/gen_band.py, sim backend) from
 * the original:
 *   0x082ac3fa  mov r0, r4
 *   0x082ac3fc  pop.w {r3, r4, r5, lr}
 *   0x082ac400  b.w #0x82ac798
 *   0x082ac798  push {r3, r4, r5, r6, r7, lr}
 *   0x082ac79a  movs r1, #1
 *   0x082ac79c  ldrh r7, [r0]
 *   0x082ac79e  mov r5, r0
 *   0x082ac7a0  movw r0, #0xfc07
 *   0x082ac7a4  bl #0x82abdb2
 *   0x082ac7a8  mov r4, r0
 *   0x082ac7aa  cbz r0, #0x82ac7ec
 *   0x082ac7ac  ldrh r6, [r0]
 *   0x082ac7ae  add r7, r5
 *   0x082ac7b0  add r6, r0
 *   0x082ac7b2  ldrh.w r0, [r7, #3]
 *   0x082ac7b6  bl #0x82d0d34
 *   0x082ac7ba  ldr r2, [pc, #0x34]
 *   0x082ac7bc  ldrb r2, [r2, #4]
 *   0x082ac7be  lsls r2, r2, #0x1e
 *   0x082ac7c0  bmi #0x82ac7d6
 *   0x082ac7c2  movs r3, #0x11
 *   0x082ac7c4  strb r3, [r6, #5]
 *   0x082ac7c6  mov r0, r5
 *   0x082ac7c8  bl #0x8309150
 *   0x082ac7cc  mov r0, r4
 *   0x082ac7ce  bl #0x82abc2c
 *   0x082ac7d2  movs r0, #0
 *   0x082ac7d4  pop {r3, r4, r5, r6, r7, pc}
 *   0x082ac7d6  cbz r0, #0x82ac7de
 *   0x082ac7d8  ldrb r3, [r0]
 *   0x082ac7da  cmp r3, #1
 *   0x082ac7dc  beq #0x82ac7e2
 *   0x082ac7de  movs r3, #2
 *   0x082ac7e0  b #0x82ac7c4
 *   0x082ac7e2  mov r2, r5
 *   0x082ac7e4  movs r1, #0x1a
 *   0x082ac7e6  bl #0x82d0d90
 *   0x082ac7ea  b #0x82ac7cc
 *   0x082ac7ec  movs r0, #1
 *   0x082ac7ee  b #0x82ac7d4
 * Proof decides: this file converts nothing until the ae2_probe
 * ladder records C-byte or C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082abc2c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082abdb2(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d0d34(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d0d90(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309150(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t fn_082ac3fa(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082ac3fa;
L082ac3fa:
    r0 = r4;
    r3 = *(uint32_t *)(_frame + 1024);
    r4 = *(uint32_t *)(_frame + 1028);
    r5 = *(uint32_t *)(_frame + 1032);
    lr_ = *(uint32_t *)(_frame + 1036);
    goto L082ac798;
L082ac798:
    *(uint32_t *)(_frame + 1016) = r3;
    *(uint32_t *)(_frame + 1020) = r4;
    *(uint32_t *)(_frame + 1024) = r5;
    *(uint32_t *)(_frame + 1028) = r6;
    *(uint32_t *)(_frame + 1032) = r7;
    *(uint32_t *)(_frame + 1036) = lr_;
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0));
    r5 = r0;
    r0 = 0xFC07u;
    r0 = ext_082abdb2(r0, r1, r2, r3);
    r4 = r0;
    if (r0 == 0) goto L082ac7ec;
L082ac7ac:
    r6 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0));
    r7 = r7 + r5;
    r6 = r6 + r0;
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r7 + 3));
    r0 = ext_082d0d34(r0, r1, r2, r3);
    r2 = 0x142423C4u;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 4));
    r2 = sh_lsl(r2, 0x0000001Eu);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (fN) goto L082ac7d6;
L082ac7c2:
    r3 = 0x00000011u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082ac7c4:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 5)) = (uint8_t)r3;
    r0 = r5;
    r0 = ext_08309150(r0, r1, r2, r3);
L082ac7cc:
    r0 = r4;
    r0 = ext_082abc2c(r0, r1, r2, r3);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082ac7d4:
    r3 = *(uint32_t *)(_frame + 1016);
    r4 = *(uint32_t *)(_frame + 1020);
    r5 = *(uint32_t *)(_frame + 1024);
    r6 = *(uint32_t *)(_frame + 1028);
    r7 = *(uint32_t *)(_frame + 1032);
    return r0;
L082ac7d6:
    if (r0 == 0) goto L082ac7de;
L082ac7d8:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082ac7e2;
L082ac7de:
    r3 = 0x00000002u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082ac7c4;
L082ac7e2:
    r2 = r5;
    r1 = 0x0000001Au;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082d0d90(r0, r1, r2, r3);
    goto L082ac7cc;
L082ac7ec:
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082ac7d4;
    return r0;
}

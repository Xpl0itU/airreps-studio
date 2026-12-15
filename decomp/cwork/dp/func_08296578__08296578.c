/*
 * func_08296578 — S865 CM4 image, flash 0x08296578, 118 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x08296578  push {r4, r5, lr}
 *   0x0829657a  mov r5, r1
 *   0x0829657c  sub sp, #0x34
 *   0x0829657e  mov r1, r2
 *   0x08296580  lsls r2, r5, #0x1a
 *   0x08296582  str r0, [sp, #4]
 *   0x08296584  bpl #0x82965e8
 *   0x08296586  ldr r4, [pc, #0x68]
 *   0x08296588  ldr r2, [r4, #8]
 *   0x0829658a  str r2, [sp, #8]
 *   0x0829658c  ldr r2, [r4, #0x14]
 *   0x0829658e  str r2, [sp, #0xc]
 *   0x08296590  ldr r2, [r4, #0x18]
 *   0x08296592  str r2, [sp, #0x10]
 *   0x08296594  ldr r2, [r4, #0x1c]
 *   0x08296596  str r2, [sp, #0x14]
 *   0x08296598  ldr r2, [r4, #0x20]
 *   0x0829659a  str r2, [sp, #0x18]
 *   0x0829659c  ldr r2, [r4, #0x28]
 *   0x0829659e  str r2, [sp, #0x1c]
 *   0x082965a0  ldr r2, [r4, #0x2c]
 *   0x082965a2  str r2, [sp, #0x20]
 *   0x082965a4  ldr r2, [r4, #0x30]
 *   0x082965a6  str r2, [sp, #0x24]
 *   0x082965a8  movs r0, #0
 *   0x082965aa  ldr r2, [pc, #0x48]
 *   0x082965ac  mov r5, r0
 *   0x082965ae  cmp r5, #0x10
 *   0x082965b0  beq #0x82965c8
 *   0x082965b2  ldrb r4, [r2, #2]
 *   0x082965b4  cbz r4, #0x82965ba
 *   0x082965b6  adds r0, #2
 *   0x082965b8  add r0, r4
 *   0x082965ba  ldrb r4, [r2, #3]
 *   0x082965bc  cbz r4, #0x82965c2
 *   0x082965be  adds r4, #2
 *   0x082965c0  add r0, r4
 *   0x082965c2  adds r5, #1
 *   0x082965c4  adds r2, #4
 *   0x082965c6  b #0x82965ae
 *   0x082965c8  adds r4, r3, r0
 *   0x082965ca  adds r0, #3
 *   0x082965cc  ldrb r5, [r4, #2]
 *   0x082965ce  ldrb r2, [r4, #1]
 *   0x082965d0  add r0, r3
 *   0x082965d2  orr.w r2, r2, r5, lsl #8
 *   0x082965d6  str r0, [sp, #0x2c]
 *   0x082965d8  ldr r0, [pc, #0x1c]
 *   0x082965da  strh.w r2, [sp, #0x28]
 *   0x082965de  add r2, sp, #4
 *   0x082965e0  bl #0x81fd558
 *   0x082965e4  add sp, #0x34
 *   0x082965e6  pop {r4, r5, pc}
 *   0x082965e8  ldr r0, [pc, #0x10]
 *   0x082965ea  add r2, sp, #4
 *   0x082965ec  b #0x82965e0
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fd558(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t func_08296578(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08296578;
L08296578:
    *(uint32_t *)(_frame + 1012) = r4;
    *(uint32_t *)(_frame + 1016) = r5;
    *(uint32_t *)(_frame + 1020) = lr_;
    r5 = r1;
    r1 = r2;
    r2 = sh_lsl(r5, 0x0000001Au);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    *(volatile uint32_t *)((_frame + 964)) = (uint32_t)r0;
    if (!fN) goto L082965e8;
L08296586:
    r4 = 0x14241954u;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 8));
    *(volatile uint32_t *)((_frame + 968)) = (uint32_t)r2;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 20));
    *(volatile uint32_t *)((_frame + 972)) = (uint32_t)r2;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 24));
    *(volatile uint32_t *)((_frame + 976)) = (uint32_t)r2;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 28));
    *(volatile uint32_t *)((_frame + 980)) = (uint32_t)r2;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 32));
    *(volatile uint32_t *)((_frame + 984)) = (uint32_t)r2;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 40));
    *(volatile uint32_t *)((_frame + 988)) = (uint32_t)r2;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 44));
    *(volatile uint32_t *)((_frame + 992)) = (uint32_t)r2;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 48));
    *(volatile uint32_t *)((_frame + 996)) = (uint32_t)r2;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x14241994u;
    r5 = r0;
L082965ae:
    { int64_t _d = (int64_t)(r5) - (0x00000010u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000010u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082965c8;
L082965b2:
    r4 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 2));
    if (r4 == 0) goto L082965ba;
L082965b6:
    { uint64_t _s = (uint64_t)(r0) + (0x00000002u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000002u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r0 = r0 + r4;
L082965ba:
    r4 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 3));
    if (r4 == 0) goto L082965c2;
L082965be:
    { uint64_t _s = (uint64_t)(r4) + (0x00000002u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000002u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    r0 = r0 + r4;
L082965c2:
    { uint64_t _s = (uint64_t)(r5) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    { uint64_t _s = (uint64_t)(r2) + (0x00000004u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r2) ^ _res) & ((0x00000004u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    goto L082965ae;
L082965c8:
    { uint64_t _s = (uint64_t)(r3) + (r0);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    { uint64_t _s = (uint64_t)(r0) + (0x00000003u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000003u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r5 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 2));
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1));
    r0 = r0 + r3;
    r2 = (r2 | sh_lsl(r5, 8u));
    *(volatile uint32_t *)((_frame + 1004)) = (uint32_t)r0;
    r0 = 0x50000009u;
    *(volatile uint16_t *)((_frame + 1000)) = (uint16_t)r2;
    r2 = (uint32_t)(uintptr_t)(_frame + 960) + 0x00000004u;
L082965e0:
    r0 = ext_081fd558(r0, r1, r2, r3);
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    return r0;
L082965e8:
    r0 = 0x50000008u;
    r2 = (uint32_t)(uintptr_t)(_frame + 960) + 0x00000004u;
    goto L082965e0;
    return r0;
}

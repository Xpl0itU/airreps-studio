/*
 * func_0827801c — S865 CM4 image, flash 0x0827801C, 226 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x0827801c  push {r0, r1, r2, r4, r5, lr}
 *   0x0827801e  ldr r5, [pc, #0xe0]
 *   0x08278020  ldr r1, [pc, #0xe0]
 *   0x08278022  ldr.w r3, [r5, #0x18c]
 *   0x08278026  str r3, [sp]
 *   0x08278028  mov r4, r0
 *   0x0827802a  mov r3, r0
 *   0x0827802c  movs r2, #2
 *   0x0827802e  ldr r0, [pc, #0xd8]
 *   0x08278030  bl #0x81fc310
 *   0x08278034  cmp r4, #0
 *   0x08278036  beq #0x82780fa
 *   0x08278038  ldr.w r3, [r5, #0x18c]
 *   0x0827803c  ldr r1, [pc, #0xcc]
 *   0x0827803e  ldr r0, [pc, #0xc8]
 *   0x08278040  subs r3, #0
 *   0x08278042  it ne
 *   0x08278044  movs r3, #1
 *   0x08278046  str r3, [sp]
 *   0x08278048  movs r2, #2
 *   0x0827804a  ldrh r3, [r4, #0x14]
 *   0x0827804c  bl #0x81fc310
 *   0x08278050  ldr.w r3, [r5, #0x18c]
 *   0x08278054  cmp r4, r3
 *   0x08278056  bne #0x827805c
 *   0x08278058  bl #0x8277db4
 *   0x0827805c  ldr.w r1, [r5, #0x1bc]
 *   0x08278060  cbz r1, #0x8278076
 *   0x08278062  movw r3, #0x191
 *   0x08278066  ldr r2, [pc, #0xa8]
 *   0x08278068  subs r1, #0x13
 *   0x0827806a  movs r0, #0
 *   0x0827806c  bl #0x82824b0
 *   0x08278070  movs r3, #0
 *   0x08278072  str.w r3, [r5, #0x1bc]
 *   0x08278076  ldr.w r1, [r5, #0x190]
 *   0x0827807a  cbz r1, #0x8278098
 *   0x0827807c  ldr.w r3, [r5, #0x18c]
 *   0x08278080  cmp r4, r3
 *   0x08278082  bne #0x8278098
 *   0x08278084  mov.w r3, #0x196
 *   0x08278088  ldr r2, [pc, #0x84]
 *   0x0827808a  subs r1, #0x13
 *   0x0827808c  movs r0, #0
 *   0x0827808e  bl #0x82824b0
 *   0x08278092  movs r3, #0
 *   0x08278094  str.w r3, [r5, #0x190]
 *   0x08278098  movs r3, #0
 *   0x0827809a  strb.w r3, [r4, #0x21]
 *   0x0827809e  ldrh r3, [r4, #0x14]
 *   0x082780a0  bic r3, r3, #0x20
 *   0x082780a4  uxth r3, r3
 *   0x082780a6  strh r3, [r4, #0x14]
 *   0x082780a8  lsls r3, r3, #0x10
 *   0x082780aa  bpl #0x82780de
 *   0x082780ac  movs r1, #5
 *   0x082780ae  mov r0, r4
 *   0x082780b0  bl #0x827a8a0
 *   0x082780b4  mov r0, r4
 *   0x082780b6  movs r1, #5
 *   0x082780b8  bl #0x827a830
 *   0x082780bc  mov r0, r4
 *   0x082780be  bl #0x8295434
 *   0x082780c2  cbz r0, #0x82780de
 *   0x082780c4  ldr r3, [r4, #4]
 *   0x082780c6  cbnz r3, #0x82780de
 *   0x082780c8  ldrh r0, [r4, #0x16]
 *   0x082780ca  ldr r3, [pc, #0x48]
 *   0x082780cc  orr r0, r0, #0x10000000
 *   0x082780d0  mov.w r2, #0xfa0
 *   0x082780d4  mov r1, r4
 *   0x082780d6  orr r0, r0, #0xf0000
 *   0x082780da  bl #0x8282cb4
 *   0x082780de  ldr.w r3, [r5, #0x18c]
 *   0x082780e2  cmp r4, r3
 *   0x082780e4  bne #0x82780fa
 *   0x082780e6  ldr r0, [pc, #0x30]
 *   0x082780e8  movs r2, #0
 *   0x082780ea  movs r1, #5
 *   0x082780ec  str.w r2, [r5, #0x18c]
 *   0x082780f0  add sp, #0xc
 *   0x082780f2  pop.w {r4, r5, lr}
 *   0x082780f6  b.w #0x8272104
 *   0x082780fa  add sp, #0xc
 *   0x082780fc  pop {r4, r5, pc}
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc310(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08277db4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0827a830(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0827a8a0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082824b0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08282cb4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08295434(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t func_0827801c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0827801c;
L0827801c:
    *(uint32_t *)(_frame + 1000) = r0;
    *(uint32_t *)(_frame + 1004) = r1;
    *(uint32_t *)(_frame + 1008) = r2;
    *(uint32_t *)(_frame + 1012) = r4;
    *(uint32_t *)(_frame + 1016) = r5;
    *(uint32_t *)(_frame + 1020) = lr_;
    r5 = 0x14241518u;
    r1 = 0x0604CCDAu;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 396));
    *(volatile uint32_t *)((_frame + 1000)) = (uint32_t)r3;
    r4 = r0;
    r3 = r0;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x0830F803u;
    r0 = ext_081fc310(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r4) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000000u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082780fa;
L08278038:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 396));
    r1 = 0x0604CC79u;
    r0 = 0x0830F803u;
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r3 = 0x00000001u;
    }
    *(volatile uint32_t *)((_frame + 1000)) = (uint32_t)r3;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 20));
    r0 = ext_081fc310(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 396));
    { int64_t _d = (int64_t)(r4) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (r3)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0827805c;
L08278058:
    r0 = ext_08277db4(r0, r1, r2, r3);
L0827805c:
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 444));
    if (r1 == 0) goto L08278076;
L08278062:
    r3 = 0x0191u;
    r2 = 0x0832C721u;
    { int64_t _d = (int64_t)(r1) - (0x00000013u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000013u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082824b0(r0, r1, r2, r3);
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 444)) = (uint32_t)r3;
L08278076:
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 400));
    if (r1 == 0) goto L08278098;
L0827807c:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 396));
    { int64_t _d = (int64_t)(r4) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (r3)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08278098;
L08278084:
    r3 = 0x00000196u;
    r2 = 0x0832C721u;
    { int64_t _d = (int64_t)(r1) - (0x00000013u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000013u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082824b0(r0, r1, r2, r3);
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 400)) = (uint32_t)r3;
L08278098:
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 33)) = (uint8_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 20));
    r3 = (r3 & ~0x00000020u);
    r3 = r3 & 0xFFFFu;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 20)) = (uint16_t)r3;
    r3 = sh_lsl(r3, 0x00000010u);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L082780de;
L082780ac:
    r1 = 0x00000005u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r4;
    r0 = ext_0827a8a0(r0, r1, r2, r3);
    r0 = r4;
    r1 = 0x00000005u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0827a830(r0, r1, r2, r3);
    r0 = r4;
    r0 = ext_08295434(r0, r1, r2, r3);
    if (r0 == 0) goto L082780de;
L082780c4:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    if (r3 != 0) goto L082780de;
L082780c8:
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 22));
    r3 = 0x08276AA5u;
    r0 = (r0 | 0x10000000u);
    r2 = 0x00000FA0u;
    r1 = r4;
    r0 = (r0 | 0x000F0000u);
    r0 = ext_08282cb4(r0, r1, r2, r3);
L082780de:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 396));
    { int64_t _d = (int64_t)(r4) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (r3)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082780fa;
L082780e6:
    r0 = 0x1000011Au;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000005u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 396)) = (uint32_t)r2;
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    lr_ = *(uint32_t *)(_frame + 1020);
    return r0;
L082780fa:
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    return r0;
    return r0;
}

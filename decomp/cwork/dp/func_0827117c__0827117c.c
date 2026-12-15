/*
 * func_0827117c — S865 CM4 image, flash 0x0827117C, 168 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x0827117c  push {r4, r5, r6, r7, lr}
 *   0x0827117e  ldr r4, [pc, #0xa4]
 *   0x08271180  ldr.w r5, [r4, #0x138]
 *   0x08271184  sub sp, #0x24
 *   0x08271186  mov r7, r0
 *   0x08271188  cbnz r5, #0x82711d8
 *   0x0827118a  ldr r6, [pc, #0x9c]
 *   0x0827118c  ldr r1, [pc, #0x9c]
 *   0x0827118e  ldr r3, [r6]
 *   0x08271190  str r3, [sp, #0x18]
 *   0x08271192  ldrb.w r3, [r4, #0x1c1]
 *   0x08271196  str r3, [sp, #0x14]
 *   0x08271198  ldr.w r3, [r4, #0x130]
 *   0x0827119c  str r3, [sp, #0x10]
 *   0x0827119e  ldrb.w r3, [r4, #0x15e]
 *   0x082711a2  str r3, [sp, #0xc]
 *   0x082711a4  ldr r3, [r4, #0x30]
 *   0x082711a6  ldr r0, [pc, #0x88]
 *   0x082711a8  clz r3, r3
 *   0x082711ac  lsrs r3, r3, #5
 *   0x082711ae  str r3, [sp, #8]
 *   0x082711b0  ldrb.w r3, [r4, #0x15d]
 *   0x082711b4  movs r2, #8
 *   0x082711b6  strd r7, r3, [sp]
 *   0x082711ba  ldrb.w r3, [r4, #0x15f]
 *   0x082711be  bl #0x81fc2e4
 *   0x082711c2  ldrb.w r3, [r4, #0x15f]
 *   0x082711c6  cbz r3, #0x82711d4
 *   0x082711c8  cbz r7, #0x82711e8
 *   0x082711ca  bl #0x82972c2
 *   0x082711ce  movs r3, #0
 *   0x082711d0  strb.w r3, [r4, #0x15f]
 *   0x082711d4  add sp, #0x24
 *   0x082711d6  pop {r4, r5, r6, r7, pc}
 *   0x082711d8  ldrb r3, [r5, #0xc]
 *   0x082711da  cmp r3, #0
 *   0x082711dc  bne #0x827118a
 *   0x082711de  ldrb r3, [r5, #0xd]
 *   0x082711e0  cmp r3, #0
 *   0x082711e2  bne #0x827118a
 *   0x082711e4  ldr r5, [r5]
 *   0x082711e6  b #0x8271188
 *   0x082711e8  movs r0, #1
 *   0x082711ea  bl #0x82829f0
 *   0x082711ee  cmp r0, #1
 *   0x082711f0  bls #0x8271214
 *   0x082711f2  ldr r3, [r4, #0x30]
 *   0x082711f4  cbz r3, #0x8271214
 *   0x082711f6  ldr r3, [r3]
 *   0x082711f8  cmp r3, #0
 *   0x082711fa  bne #0x82711d4
 *   0x082711fc  ldr.w r3, [r4, #0x130]
 *   0x08271200  cmp r3, #0
 *   0x08271202  bne #0x82711d4
 *   0x08271204  ldrb.w r2, [r4, #0x15d]
 *   0x08271208  ldrb.w r3, [r4, #0x15e]
 *   0x0827120c  orrs r3, r2
 *   0x0827120e  bne #0x82711d4
 *   0x08271210  cmp r5, #0
 *   0x08271212  bne #0x82711d4
 *   0x08271214  ldrb.w r3, [r4, #0x1c1]
 *   0x08271218  cmp r3, #0
 *   0x0827121a  bne #0x82711d4
 *   0x0827121c  ldr r3, [r6]
 *   0x0827121e  cmp r3, #0
 *   0x08271220  beq #0x82711ca
 *   0x08271222  b #0x82711d4
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc2e4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082829f0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082972c2(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t func_0827117c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0827117c;
L0827117c:
    *(uint32_t *)(_frame + 1004) = r4;
    *(uint32_t *)(_frame + 1008) = r5;
    *(uint32_t *)(_frame + 1012) = r6;
    *(uint32_t *)(_frame + 1016) = r7;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = 0x14241518u;
    r5 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 312));
    r7 = r0;
L08271188:
    if (r5 != 0) goto L082711d8;
L0827118a:
    r6 = 0x14241424u;
    r1 = 0x0604AD80u;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    *(volatile uint32_t *)((_frame + 992)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 449));
    *(volatile uint32_t *)((_frame + 988)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 304));
    *(volatile uint32_t *)((_frame + 984)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 350));
    *(volatile uint32_t *)((_frame + 980)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 48));
    r0 = 0x0830F803u;
    r3 = r3 ? (uint32_t)__builtin_clz(r3) : 32u;
    r3 = sh_lsr(r3, 0x00000005u);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    *(volatile uint32_t *)((_frame + 976)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 349));
    r2 = 0x00000008u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 968)) = r7;
    *(volatile uint32_t *)((uint8_t *)((_frame + 968)) + 4) = r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 351));
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 351));
    if (r3 == 0) goto L082711d4;
L082711c8:
    if (r7 == 0) goto L082711e8;
L082711ca:
    r0 = ext_082972c2(r0, r1, r2, r3);
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 351)) = (uint8_t)r3;
L082711d4:
    r4 = *(uint32_t *)(_frame + 1004);
    r5 = *(uint32_t *)(_frame + 1008);
    r6 = *(uint32_t *)(_frame + 1012);
    r7 = *(uint32_t *)(_frame + 1016);
    return r0;
L082711d8:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 12));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0827118a;
L082711de:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 13));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0827118a;
L082711e4:
    r5 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5));
    goto L08271188;
L082711e8:
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082829f0(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000001u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L08271214;
L082711f2:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 48));
    if (r3 == 0) goto L08271214;
L082711f6:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082711d4;
L082711fc:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 304));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082711d4;
L08271204:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 349));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 350));
    r3 = (r3 | r2);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082711d4;
L08271210:
    { int64_t _d = (int64_t)(r5) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000000u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082711d4;
L08271214:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 449));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082711d4;
L0827121c:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082711ca;
L08271222:
    goto L082711d4;
    return r0;
}

/*
 * func_081fa67c — S865 CM4 image, flash 0x081FA67C, 170 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x081fa67c  push {r0, r1, r2, r4, r5, lr}
 *   0x081fa67e  ldr r5, [pc, #0xa8]
 *   0x081fa680  mov r4, r0
 *   0x081fa682  bl #0x82832d0
 *   0x081fa686  ldr r3, [r5, #0x20]
 *   0x081fa688  str r3, [sp, #4]
 *   0x081fa68a  ldr r3, [r5, #0x1c]
 *   0x081fa68c  ldr r1, [pc, #0x9c]
 *   0x081fa68e  ldr r0, [pc, #0xa0]
 *   0x081fa690  str r3, [sp]
 *   0x081fa692  movs r2, #3
 *   0x081fa694  mov r3, r4
 *   0x081fa696  bl #0x8309260
 *   0x081fa69a  movs r2, #1
 *   0x081fa69c  ldr r3, [r5, #0x18]
 *   0x081fa69e  ldr r1, [pc, #0x94]
 *   0x081fa6a0  ldr r0, [pc, #0x8c]
 *   0x081fa6a2  bl #0x8309260
 *   0x081fa6a6  ldr r2, [r5, #0x18]
 *   0x081fa6a8  tst.w r2, #1
 *   0x081fa6ac  beq #0x81fa6c0
 *   0x081fa6ae  bic r2, r2, #1
 *   0x081fa6b2  str r2, [r5, #0x18]
 *   0x081fa6b4  bl #0x81fa608
 *   0x081fa6b8  bl #0x82832ec
 *   0x081fa6bc  movs r0, #0
 *   0x081fa6be  b #0x81fa6de
 *   0x081fa6c0  cmp r4, #0x3f
 *   0x081fa6c2  bhi #0x81fa6ce
 *   0x081fa6c4  ldrd r1, r2, [r5, #0x1c]
 *   0x081fa6c8  orrs.w r0, r1, r2
 *   0x081fa6cc  bne #0x81fa6e2
 *   0x081fa6ce  ldr r1, [pc, #0x68]
 *   0x081fa6d0  ldr r0, [pc, #0x5c]
 *   0x081fa6d2  movs r2, #0
 *   0x081fa6d4  bl #0x8309260
 *   0x081fa6d8  bl #0x82832ec
 *   0x081fa6dc  ldr r0, [pc, #0x5c]
 *   0x081fa6de  add sp, #0xc
 *   0x081fa6e0  pop {r4, r5, pc}
 *   0x081fa6e2  cmp r4, #0x1f
 *   0x081fa6e4  it hi
 *   0x081fa6e6  subs r4, #0x20
 *   0x081fa6e8  mov.w r0, #1
 *   0x081fa6ec  itete ls
 *   0x081fa6ee  lsl.w r4, r0, r4
 *   0x081fa6f2  lsl.w r4, r0, r4
 *   0x081fa6f6  bic.w r4, r1, r4
 *   0x081fa6fa  bic.w r4, r2, r4
 *   0x081fa6fe  ite ls
 *   0x081fa700  str r4, [r5, #0x1c]
 *   0x081fa702  str r4, [r5, #0x20]
 *   0x081fa704  ldrd r1, r2, [r5, #0x1c]
 *   0x081fa708  orrs r2, r1
 *   0x081fa70a  bne #0x81fa6b8
 *   0x081fa70c  ldr r0, [r5, #0x24]
 *   0x081fa70e  bl #0x81fa24c
 *   0x081fa712  bl #0x81fa390
 *   0x081fa716  cmp r0, #0
 *   0x081fa718  beq #0x81fa6b8
 *   0x081fa71a  ldr r2, [pc, #0x24]
 *   0x081fa71c  cmp r0, r2
 *   0x081fa71e  beq #0x81fa6b8
 *   0x081fa720  bl #0x81fa404
 *   0x081fa724  b #0x81fa6d8
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fa24c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fa390(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fa404(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fa608(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082832d0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082832ec(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t func_081fa67c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L081fa67c;
L081fa67c:
    *(uint32_t *)(_frame + 1000) = r0;
    *(uint32_t *)(_frame + 1004) = r1;
    *(uint32_t *)(_frame + 1008) = r2;
    *(uint32_t *)(_frame + 1012) = r4;
    *(uint32_t *)(_frame + 1016) = r5;
    *(uint32_t *)(_frame + 1020) = lr_;
    r5 = 0x142318B0u;
    r4 = r0;
    r0 = ext_082832d0(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 32));
    *(volatile uint32_t *)((_frame + 1004)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 28));
    r1 = 0x060271A0u;
    r0 = 0x08338D4Cu;
    *(volatile uint32_t *)((_frame + 1000)) = (uint32_t)r3;
    r2 = 0x00000003u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r4;
    r0 = ext_08309260(r0, r1, r2, r3);
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 24));
    r1 = 0x06027200u;
    r0 = 0x08338D4Cu;
    r0 = ext_08309260(r0, r1, r2, r3);
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 24));
    _res = (r2 & 0x00000001u);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081fa6c0;
L081fa6ae:
    r2 = (r2 & ~0x00000001u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 24)) = (uint32_t)r2;
    r0 = ext_081fa608(r0, r1, r2, r3);
L081fa6b8:
    r0 = ext_082832ec(r0, r1, r2, r3);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L081fa6de;
L081fa6c0:
    { int64_t _d = (int64_t)(r4) - (0x0000003Fu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x0000003Fu)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L081fa6ce;
L081fa6c4:
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 28));
    r2 = *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r5 + 28)) + 4);
    r0 = (r1 | r2);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081fa6e2;
L081fa6ce:
    r1 = 0x0602723Bu;
    r0 = 0x08338D4Cu;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
L081fa6d8:
    r0 = ext_082832ec(r0, r1, r2, r3);
    r0 = 0x03FFFFF1u;
L081fa6de:
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    return r0;
L081fa6e2:
    { int64_t _d = (int64_t)(r4) - (0x0000001Fu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x0000001Fu)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((fC && !fZ)) {
        r4 = r4 - 0x00000020u;
    }
    r0 = 0x00000001u;
    /* itete: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((!fC || fZ)) {
        r4 = r0 << (r4 & 0xFFu);
    }
    if ((fC && !fZ)) {
        r4 = r0 << (r4 & 0xFFu);
    }
    if ((!fC || fZ)) {
        r4 = (r1 & ~r4);
    }
    if ((fC && !fZ)) {
        r4 = (r2 & ~r4);
    }
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((!fC || fZ)) {
        *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 28)) = (uint32_t)r4;
    }
    if ((fC && !fZ)) {
        *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 32)) = (uint32_t)r4;
    }
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 28));
    r2 = *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r5 + 28)) + 4);
    r2 = (r2 | r1);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081fa6b8;
L081fa70c:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 36));
    r0 = ext_081fa24c(r0, r1, r2, r3);
    r0 = ext_081fa390(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081fa6b8;
L081fa71a:
    r2 = 0x03FFFFFAu;
    { int64_t _d = (int64_t)(r0) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (r2)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081fa6b8;
L081fa720:
    r0 = ext_081fa404(r0, r1, r2, r3);
    goto L081fa6d8;
    return r0;
}

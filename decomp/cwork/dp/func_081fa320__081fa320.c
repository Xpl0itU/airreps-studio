/*
 * func_081fa320 — S865 CM4 image, flash 0x081FA320, 92 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x081fa320  push {r0, r1, r2, r4, r5, lr}
 *   0x081fa322  ldr r3, [r1]
 *   0x081fa324  mov r4, r1
 *   0x081fa326  mov r5, r2
 *   0x081fa328  cbnz r3, #0x81fa346
 *   0x081fa32a  ldr r2, [pc, #0x50]
 *   0x081fa32c  str r2, [sp]
 *   0x081fa32e  movw r1, #0xffff
 *   0x081fa332  mov r2, r3
 *   0x081fa334  bl #0x8309920
 *   0x081fa338  ldr r1, [pc, #0x44]
 *   0x081fa33a  str r0, [r4]
 *   0x081fa33c  mov r3, r0
 *   0x081fa33e  movs r2, #1
 *   0x081fa340  ldr r0, [pc, #0x40]
 *   0x081fa342  bl #0x8309e10
 *   0x081fa346  ldr r0, [r4]
 *   0x081fa348  cbz r0, #0x81fa378
 *   0x081fa34a  movs r3, #0
 *   0x081fa34c  str r3, [sp]
 *   0x081fa34e  adds r2, r5, #1
 *   0x081fa350  movs r1, #4
 *   0x081fa352  bl #0x8309850
 *   0x081fa356  cmp r0, #1
 *   0x081fa358  mov r3, r0
 *   0x081fa35a  beq #0x81fa378
 *   0x081fa35c  ldr r1, [pc, #0x28]
 *   0x081fa35e  ldr r0, [pc, #0x24]
 *   0x081fa360  movs r2, #1
 *   0x081fa362  bl #0x8309e10
 *   0x081fa366  ldr r1, [pc, #0x24]
 *   0x081fa368  movs r2, #0xa9
 *   0x081fa36a  add.w r0, r1, #0x49
 *   0x081fa36e  add sp, #0xc
 *   0x081fa370  pop.w {r4, r5, lr}
 *   0x081fa374  b.w #0x8267e20
 *   0x081fa378  add sp, #0xc
 *   0x081fa37a  pop {r4, r5, pc}
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08309850(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309920(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309e10(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_081fa320(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L081fa320;
L081fa320:
    *(uint32_t *)(_frame + 1000) = r0;
    *(uint32_t *)(_frame + 1004) = r1;
    *(uint32_t *)(_frame + 1008) = r2;
    *(uint32_t *)(_frame + 1012) = r4;
    *(uint32_t *)(_frame + 1016) = r5;
    *(uint32_t *)(_frame + 1020) = lr_;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1));
    r4 = r1;
    r5 = r2;
    if (r3 != 0) goto L081fa346;
L081fa32a:
    r2 = 0x081FA149u;
    *(volatile uint32_t *)((_frame + 1000)) = (uint32_t)r2;
    r1 = 0xFFFFu;
    r2 = r3;
    r0 = ext_08309920(r0, r1, r2, r3);
    r1 = 0x06026E5Bu;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4)) = (uint32_t)r0;
    r3 = r0;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x08338D4Cu;
    r0 = ext_08309e10(r0, r1, r2, r3);
L081fa346:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4));
    if (r0 == 0) goto L081fa378;
L081fa34a:
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 1000)) = (uint32_t)r3;
    { uint64_t _s = (uint64_t)(r5) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    r1 = 0x00000004u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309850(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000001u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r0;
    if (fZ) goto L081fa378;
L081fa35c:
    r1 = 0x06026E8Bu;
    r0 = 0x08338D4Cu;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309e10(r0, r1, r2, r3);
    r1 = 0x06026EC0u;
    r2 = 0x000000A9u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r1 + 0x00000049u;
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    lr_ = *(uint32_t *)(_frame + 1020);
    return r0;
L081fa378:
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    return r0;
    return r0;
}

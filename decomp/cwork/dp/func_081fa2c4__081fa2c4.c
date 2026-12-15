/*
 * func_081fa2c4 — S865 CM4 image, flash 0x081FA2C4, 76 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x081fa2c4  push {r0, r1, r2, r4, r5, lr}
 *   0x081fa2c6  mov r5, r1
 *   0x081fa2c8  str r0, [sp, #4]
 *   0x081fa2ca  bl #0x8295e70
 *   0x081fa2ce  mov r4, r0
 *   0x081fa2d0  bl #0x81fdaf8
 *   0x081fa2d4  movs r2, #6
 *   0x081fa2d6  mov r1, r0
 *   0x081fa2d8  mov r0, r4
 *   0x081fa2da  bl #0x83056a8
 *   0x081fa2de  ldr r3, [sp, #4]
 *   0x081fa2e0  movs r2, #1
 *   0x081fa2e2  cbz r0, #0x81fa302
 *   0x081fa2e4  ldr r1, [pc, #0x28]
 *   0x081fa2e6  ldr r0, [pc, #0x2c]
 *   0x081fa2e8  bl #0x8309260
 *   0x081fa2ec  ldr r0, [pc, #0x28]
 *   0x081fa2ee  ldr r3, [sp, #4]
 *   0x081fa2f0  str r3, [r0, #8]
 *   0x081fa2f2  movs r2, #6
 *   0x081fa2f4  mov r1, r4
 *   0x081fa2f6  strb r5, [r0, #0x14]
 *   0x081fa2f8  add sp, #0xc
 *   0x081fa2fa  pop.w {r4, r5, lr}
 *   0x081fa2fe  b.w #0x8309de0
 *   0x081fa302  ldr r1, [pc, #0x18]
 *   0x081fa304  ldr r0, [pc, #0xc]
 *   0x081fa306  add sp, #0xc
 *   0x081fa308  pop.w {r4, r5, lr}
 *   0x081fa30c  b.w #0x8309260
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fdaf8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08295e70(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083056a8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_081fa2c4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L081fa2c4;
L081fa2c4:
    *(uint32_t *)(_frame + 1000) = r0;
    *(uint32_t *)(_frame + 1004) = r1;
    *(uint32_t *)(_frame + 1008) = r2;
    *(uint32_t *)(_frame + 1012) = r4;
    *(uint32_t *)(_frame + 1016) = r5;
    *(uint32_t *)(_frame + 1020) = lr_;
    r5 = r1;
    *(volatile uint32_t *)((_frame + 1004)) = (uint32_t)r0;
    r0 = ext_08295e70(r0, r1, r2, r3);
    r4 = r0;
    r0 = ext_081fdaf8(r0, r1, r2, r3);
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r0;
    r0 = r4;
    r0 = ext_083056a8(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)((_frame + 1004));
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (r0 == 0) goto L081fa302;
L081fa2e4:
    r1 = 0x06026DD5u;
    r0 = 0x08338D4Cu;
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = 0x142318B0u;
    r3 = *(volatile uint32_t *)((_frame + 1004));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 8)) = (uint32_t)r3;
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r4;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 20)) = (uint8_t)r5;
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    lr_ = *(uint32_t *)(_frame + 1020);
    return r0;
L081fa302:
    r1 = 0x06026E15u;
    r0 = 0x08338D4Cu;
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    lr_ = *(uint32_t *)(_frame + 1020);
    return ext_08309260(r0, r1, r2, r3);
    return r0;
}

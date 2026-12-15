/*
 * func_081fa540 — S865 CM4 image, flash 0x081FA540, 110 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x081fa540  push {r0, r1, r2, r4, r5, lr}
 *   0x081fa542  ldr r4, [pc, #0x6c]
 *   0x081fa544  bl #0x82832d0
 *   0x081fa548  ldrb r3, [r4, #6]
 *   0x081fa54a  str r3, [sp, #4]
 *   0x081fa54c  ldr r3, [r4, #8]
 *   0x081fa54e  str r3, [sp]
 *   0x081fa550  ldrb r3, [r4, #7]
 *   0x081fa552  ldr r1, [pc, #0x60]
 *   0x081fa554  ldr r0, [pc, #0x60]
 *   0x081fa556  movs r2, #3
 *   0x081fa558  bl #0x8309260
 *   0x081fa55c  bl #0x81fdb00
 *   0x081fa560  ldrb r5, [r4, #7]
 *   0x081fa562  strb r0, [r4, #6]
 *   0x081fa564  cbnz r5, #0x81fa5a6
 *   0x081fa566  ldr r0, [r4, #8]
 *   0x081fa568  cbnz r0, #0x81fa576
 *   0x081fa56a  ldr r4, [pc, #0x50]
 *   0x081fa56c  bl #0x82832ec
 *   0x081fa570  mov r0, r4
 *   0x081fa572  add sp, #0xc
 *   0x081fa574  pop {r4, r5, pc}
 *   0x081fa576  bl #0x8295e70
 *   0x081fa57a  mov r1, r0
 *   0x081fa57c  cmp r0, #0
 *   0x081fa57e  beq #0x81fa56a
 *   0x081fa580  movs r2, #6
 *   0x081fa582  mov r0, r4
 *   0x081fa584  bl #0x8309de0
 *   0x081fa588  ldrb r3, [r4, #6]
 *   0x081fa58a  cmp r3, #0x40
 *   0x081fa58c  bne #0x81fa5aa
 *   0x081fa58e  movs r3, #1
 *   0x081fa590  strb r3, [r4, #7]
 *   0x081fa592  mov r1, r5
 *   0x081fa594  movs r3, #0xa
 *   0x081fa596  mov r0, r5
 *   0x081fa598  str r3, [r4, #0x2c]
 *   0x081fa59a  bl #0x81fa0c8
 *   0x081fa59e  bl #0x81faf9c
 *   0x081fa5a2  mov r4, r0
 *   0x081fa5a4  b #0x81fa56c
 *   0x081fa5a6  ldr r4, [pc, #0x18]
 *   0x081fa5a8  b #0x81fa56c
 *   0x081fa5aa  ldr r4, [pc, #0x18]
 *   0x081fa5ac  b #0x81fa56c
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fa0c8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081faf9c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fdb00(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082832d0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082832ec(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08295e70(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309de0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_081fa540(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L081fa540;
L081fa540:
    *(uint32_t *)(_frame + 1000) = r0;
    *(uint32_t *)(_frame + 1004) = r1;
    *(uint32_t *)(_frame + 1008) = r2;
    *(uint32_t *)(_frame + 1012) = r4;
    *(uint32_t *)(_frame + 1016) = r5;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = 0x142318B0u;
    r0 = ext_082832d0(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 6));
    *(volatile uint32_t *)((_frame + 1004)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 8));
    *(volatile uint32_t *)((_frame + 1000)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 7));
    r1 = 0x0602711Bu;
    r0 = 0x08338D4Cu;
    r2 = 0x00000003u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = ext_081fdb00(r0, r1, r2, r3);
    r5 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 7));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 6)) = (uint8_t)r0;
    if (r5 != 0) goto L081fa5a6;
L081fa566:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 8));
    if (r0 != 0) goto L081fa576;
L081fa56a:
    r4 = 0xF8300002u;
L081fa56c:
    r0 = ext_082832ec(r0, r1, r2, r3);
    r0 = r4;
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    return r0;
L081fa576:
    r0 = ext_08295e70(r0, r1, r2, r3);
    r1 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081fa56a;
L081fa580:
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r4;
    r0 = ext_08309de0(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 6));
    { int64_t _d = (int64_t)(r3) - (0x00000040u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000040u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081fa5aa;
L081fa58e:
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 7)) = (uint8_t)r3;
    r1 = r5;
    r3 = 0x0000000Au;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r5;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 44)) = (uint32_t)r3;
    r0 = ext_081fa0c8(r0, r1, r2, r3);
    r0 = ext_081faf9c(r0, r1, r2, r3);
    r4 = r0;
    goto L081fa56c;
L081fa5a6:
    r4 = 0xF8300001u;
    goto L081fa56c;
L081fa5aa:
    r4 = 0xF8300000u;
    goto L081fa56c;
    return r0;
}

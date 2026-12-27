/*
 * fn_0824cec0 — S865 CM4 image, flash 0x0824CEC0, 172 bytes.
 * GENERATED candidate (tools/gen_band.py, sim backend) from
 * the original:
 *   0x0824cec0  push {r4, r5, r6, lr}
 *   0x0824cec2  mov r3, r1
 *   0x0824cec4  sub sp, #0x18
 *   0x0824cec6  ldr r5, [r0]
 *   0x0824cec8  add.w r2, sp, #0x17
 *   0x0824cecc  add.w r1, sp, #0x16
 *   0x0824ced0  mov r0, r3
 *   0x0824ced2  bl #0x8252500
 *   0x0824ced6  ldrb.w r6, [sp, #0x16]
 *   0x0824ceda  cmp r6, #3
 *   0x0824cedc  beq #0x824cee8
 *   0x0824cede  cmp r6, #4
 *   0x0824cee0  beq #0x824cf36
 *   0x0824cee2  movs r0, #0
 *   0x0824cee4  add sp, #0x18
 *   0x0824cee6  pop {r4, r5, r6, pc}
 *   0x0824cee8  ldrb.w r4, [sp, #0x17]
 *   0x0824ceec  cmp r4, #0
 *   0x0824ceee  bne #0x824cee2
 *   0x0824cef0  movs r2, #0x30
 *   0x0824cef2  mov r1, r4
 *   0x0824cef4  strb r4, [r5, #3]
 *   0x0824cef6  strb.w r4, [r5, #0x3c]
 *   0x0824cefa  add.w r0, r5, #0xc
 *   0x0824cefe  bl #0x82665c0
 *   0x0824cf02  ldr r3, [pc, #0x68]
 *   0x0824cf04  strb r4, [r5, #6]
 *   0x0824cf06  movs r6, #1
 *   0x0824cf08  strb r4, [r3]
 *   0x0824cf0a  strb r6, [r5, #1]
 *   0x0824cf0c  movs r3, #0x10
 *   0x0824cf0e  mov r2, r6
 *   0x0824cf10  movs r1, #4
 *   0x0824cf12  strd r4, r4, [sp, #8]
 *   0x0824cf16  strd r4, r4, [sp]
 *   0x0824cf1a  mov r0, r4
 *   0x0824cf1c  bl #0x824079c
 *   0x0824cf20  strd r4, r4, [sp, #8]
 *   0x0824cf24  strd r4, r4, [sp]
 *   0x0824cf28  movs r3, #0xf
 *   0x0824cf2a  mov r2, r6
 *   0x0824cf2c  movs r1, #4
 *   0x0824cf2e  mov r0, r4
 *   0x0824cf30  bl #0x824079c
 *   0x0824cf34  b #0x824cee2
 *   0x0824cf36  ldrb.w r4, [sp, #0x17]
 *   0x0824cf3a  cmp r4, #0
 *   0x0824cf3c  bne #0x824cee2
 *   0x0824cf3e  ldr r3, [pc, #0x2c]
 *   0x0824cf40  strb r4, [r5, #1]
 *   0x0824cf42  strb r4, [r3]
 *   0x0824cf44  strb r4, [r5, #3]
 *   0x0824cf46  strh r4, [r5, #6]
 *   0x0824cf48  movs r3, #0x10
 *   0x0824cf4a  movs r2, #1
 *   0x0824cf4c  mov r1, r6
 *   0x0824cf4e  strd r4, r4, [sp, #8]
 *   0x0824cf52  strd r4, r4, [sp]
 *   0x0824cf56  mov r0, r4
 *   0x0824cf58  bl #0x824079c
 *   0x0824cf5c  strd r4, r4, [sp, #8]
 *   0x0824cf60  strd r4, r4, [sp]
 *   0x0824cf64  movs r3, #0xf
 *   0x0824cf66  movs r2, #1
 *   0x0824cf68  mov r1, r6
 *   0x0824cf6a  b #0x824cf2e
 * Proof decides: this file converts nothing until the ae2_probe
 * ladder records C-byte or C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0824079c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08252500(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082665c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_0824cec0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0824cec0;
L0824cec0:
    *(uint32_t *)(_frame + 1008) = r4;
    *(uint32_t *)(_frame + 1012) = r5;
    *(uint32_t *)(_frame + 1016) = r6;
    *(uint32_t *)(_frame + 1020) = lr_;
    r3 = r1;
    r5 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0));
    r2 = (uint32_t)(uintptr_t)(_frame + 984) + 0x00000017u;
    r1 = (uint32_t)(uintptr_t)(_frame + 984) + 0x00000016u;
    r0 = r3;
    r0 = ext_08252500(r0, r1, r2, r3);
    r6 = *(volatile uint8_t *)((_frame + 1006));
    { int64_t _d = (int64_t)(r6) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000003u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0824cee8;
L0824cede:
    { int64_t _d = (int64_t)(r6) - (0x00000004u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000004u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0824cf36;
L0824cee2:
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = *(uint32_t *)(_frame + 1008);
    r5 = *(uint32_t *)(_frame + 1012);
    r6 = *(uint32_t *)(_frame + 1016);
    return r0;
L0824cee8:
    r4 = *(volatile uint8_t *)((_frame + 1007));
    { int64_t _d = (int64_t)(r4) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000000u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0824cee2;
L0824cef0:
    r2 = 0x00000030u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r4;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 3)) = (uint8_t)r4;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 60)) = (uint8_t)r4;
    r0 = r5 + 0x0000000Cu;
    r0 = ext_082665c0(r0, r1, r2, r3);
    r3 = 0x1423B008u;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 6)) = (uint8_t)r4;
    r6 = 0x00000001u;
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3)) = (uint8_t)r4;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 1)) = (uint8_t)r6;
    r3 = 0x00000010u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = r6;
    r1 = 0x00000004u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 992)) = r4;
    *(volatile uint32_t *)((uint8_t *)((_frame + 992)) + 4) = r4;
    *(volatile uint32_t *)((_frame + 984)) = r4;
    *(volatile uint32_t *)((uint8_t *)((_frame + 984)) + 4) = r4;
    r0 = r4;
    r0 = ext_0824079c(r0, r1, r2, r3);
    *(volatile uint32_t *)((_frame + 992)) = r4;
    *(volatile uint32_t *)((uint8_t *)((_frame + 992)) + 4) = r4;
    *(volatile uint32_t *)((_frame + 984)) = r4;
    *(volatile uint32_t *)((uint8_t *)((_frame + 984)) + 4) = r4;
    r3 = 0x0000000Fu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = r6;
    r1 = 0x00000004u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0824cf2e:
    r0 = r4;
    r0 = ext_0824079c(r0, r1, r2, r3);
    goto L0824cee2;
L0824cf36:
    r4 = *(volatile uint8_t *)((_frame + 1007));
    { int64_t _d = (int64_t)(r4) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000000u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0824cee2;
L0824cf3e:
    r3 = 0x1423B008u;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 1)) = (uint8_t)r4;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3)) = (uint8_t)r4;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 3)) = (uint8_t)r4;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 6)) = (uint16_t)r4;
    r3 = 0x00000010u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r6;
    *(volatile uint32_t *)((_frame + 992)) = r4;
    *(volatile uint32_t *)((uint8_t *)((_frame + 992)) + 4) = r4;
    *(volatile uint32_t *)((_frame + 984)) = r4;
    *(volatile uint32_t *)((uint8_t *)((_frame + 984)) + 4) = r4;
    r0 = r4;
    r0 = ext_0824079c(r0, r1, r2, r3);
    *(volatile uint32_t *)((_frame + 992)) = r4;
    *(volatile uint32_t *)((uint8_t *)((_frame + 992)) + 4) = r4;
    *(volatile uint32_t *)((_frame + 984)) = r4;
    *(volatile uint32_t *)((uint8_t *)((_frame + 984)) + 4) = r4;
    r3 = 0x0000000Fu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r6;
    goto L0824cf2e;
    return r0;
}

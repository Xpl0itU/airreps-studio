/*
 * func_08272dc8 — S865 CM4 image, flash 0x08272DC8, 112 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x08272dc8  push {r0, r1, r2, r3, r4, lr}
 *   0x08272dca  mov r3, r0
 *   0x08272dcc  strh.w r0, [sp, #6]
 *   0x08272dd0  ldr r1, [pc, #0x64]
 *   0x08272dd2  ldr r0, [pc, #0x68]
 *   0x08272dd4  movs r2, #1
 *   0x08272dd6  bl #0x81fc2e4
 *   0x08272dda  ldr r3, [pc, #0x64]
 *   0x08272ddc  ldrb.w r3, [r3, #0x15c]
 *   0x08272de0  cbz r3, #0x8272e34
 *   0x08272de2  bl #0x82832d0
 *   0x08272de6  ldrh.w r0, [sp, #6]
 *   0x08272dea  movs r1, #0
 *   0x08272dec  bl #0x8281984
 *   0x08272df0  movw r3, #0x206d
 *   0x08272df4  strh.w r3, [sp, #8]
 *   0x08272df8  movs r3, #2
 *   0x08272dfa  strb.w r3, [sp, #0xa]
 *   0x08272dfe  add.w r3, sp, #6
 *   0x08272e02  str.w r3, [sp, #0xb]
 *   0x08272e06  cbnz r0, #0x8272e22
 *   0x08272e08  ldrh.w r3, [sp, #6]
 *   0x08272e0c  ldr r1, [pc, #0x34]
 *   0x08272e0e  ldr r0, [pc, #0x2c]
 *   0x08272e10  ldr r4, [pc, #0x34]
 *   0x08272e12  movs r2, #1
 *   0x08272e14  bl #0x81fc310
 *   0x08272e18  bl #0x82832ec
 *   0x08272e1c  mov r0, r4
 *   0x08272e1e  add sp, #0x10
 *   0x08272e20  pop {r4, pc}
 *   0x08272e22  ldr r2, [pc, #0x28]
 *   0x08272e24  movs r1, #0
 *   0x08272e26  add r0, sp, #8
 *   0x08272e28  bl #0x826bfb0
 *   0x08272e2c  mov r4, r0
 *   0x08272e2e  bl #0x82832ec
 *   0x08272e32  b #0x8272e1c
 *   0x08272e34  ldr r4, [pc, #0x18]
 *   0x08272e36  b #0x8272e1c
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc2e4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fc310(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0826bfb0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08281984(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082832d0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082832ec(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_08272dc8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08272dc8;
L08272dc8:
    *(uint32_t *)(_frame + 1000) = r0;
    *(uint32_t *)(_frame + 1004) = r1;
    *(uint32_t *)(_frame + 1008) = r2;
    *(uint32_t *)(_frame + 1012) = r3;
    *(uint32_t *)(_frame + 1016) = r4;
    *(uint32_t *)(_frame + 1020) = lr_;
    r3 = r0;
    *(volatile uint16_t *)((_frame + 1006)) = (uint16_t)r0;
    r1 = 0x06045A7Cu;
    r0 = 0x0830F803u;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    r3 = 0x14241518u;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 348));
    if (r3 == 0) goto L08272e34;
L08272de2:
    r0 = ext_082832d0(r0, r1, r2, r3);
    r0 = *(volatile uint16_t *)((_frame + 1006));
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08281984(r0, r1, r2, r3);
    r3 = 0x206Du;
    *(volatile uint16_t *)((_frame + 1008)) = (uint16_t)r3;
    r3 = 0x00000002u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)((_frame + 1010)) = (uint8_t)r3;
    r3 = (uint32_t)(uintptr_t)(_frame + 1000) + 0x00000006u;
    *(volatile uint32_t *)((_frame + 1011)) = (uint32_t)r3;
    if (r0 != 0) goto L08272e22;
L08272e08:
    r3 = *(volatile uint16_t *)((_frame + 1006));
    r1 = 0x06049CC7u;
    r0 = 0x0830F803u;
    r4 = 0x03FFFFF1u;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc310(r0, r1, r2, r3);
    r0 = ext_082832ec(r0, r1, r2, r3);
L08272e1c:
    r0 = r4;
    r4 = *(uint32_t *)(_frame + 1016);
    return r0;
L08272e22:
    r2 = 0x08272E55u;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 1000) + 0x00000008u;
    r0 = ext_0826bfb0(r0, r1, r2, r3);
    r4 = r0;
    r0 = ext_082832ec(r0, r1, r2, r3);
    goto L08272e1c;
L08272e34:
    r4 = 0x03FFFFF5u;
    goto L08272e1c;
    return r0;
}

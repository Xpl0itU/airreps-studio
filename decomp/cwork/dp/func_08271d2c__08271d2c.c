/*
 * func_08271d2c — S865 CM4 image, flash 0x08271D2C, 92 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x08271d2c  push {r0, r1, r4, lr}
 *   0x08271d2e  mov r4, r0
 *   0x08271d30  bl #0x82832d0
 *   0x08271d34  movs r2, #0
 *   0x08271d36  ldr r1, [pc, #0x50]
 *   0x08271d38  ldr r0, [pc, #0x50]
 *   0x08271d3a  bl #0x81fc2e4
 *   0x08271d3e  ldrh r0, [r4]
 *   0x08271d40  movs r1, #0
 *   0x08271d42  bl #0x8281984
 *   0x08271d46  mov r2, r0
 *   0x08271d48  cbnz r0, #0x8271d5e
 *   0x08271d4a  ldr r1, [pc, #0x44]
 *   0x08271d4c  ldr r0, [pc, #0x3c]
 *   0x08271d4e  ldr r4, [pc, #0x44]
 *   0x08271d50  bl #0x81fc310
 *   0x08271d54  bl #0x82832ec
 *   0x08271d58  mov r0, r4
 *   0x08271d5a  add sp, #8
 *   0x08271d5c  pop {r4, pc}
 *   0x08271d5e  movs r0, #1
 *   0x08271d60  bl #0x8271178
 *   0x08271d64  movw r3, #0x406
 *   0x08271d68  strh.w r3, [sp]
 *   0x08271d6c  ldr r2, [pc, #0x28]
 *   0x08271d6e  str.w r4, [sp, #3]
 *   0x08271d72  movs r3, #3
 *   0x08271d74  movs r1, #0
 *   0x08271d76  mov r0, sp
 *   0x08271d78  strb.w r3, [sp, #2]
 *   0x08271d7c  bl #0x826bfb0
 *   0x08271d80  mov r4, r0
 *   0x08271d82  bl #0x82832ec
 *   0x08271d86  b #0x8271d58
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc2e4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fc310(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0826bfb0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08271178(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08281984(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082832d0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082832ec(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_08271d2c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08271d2c;
L08271d2c:
    *(uint32_t *)(_frame + 1008) = r0;
    *(uint32_t *)(_frame + 1012) = r1;
    *(uint32_t *)(_frame + 1016) = r4;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = r0;
    r0 = ext_082832d0(r0, r1, r2, r3);
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x0604A490u;
    r0 = 0x0830F803u;
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4));
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08281984(r0, r1, r2, r3);
    r2 = r0;
    if (r0 != 0) goto L08271d5e;
L08271d4a:
    r1 = 0x0604A437u;
    r0 = 0x0830F803u;
    r4 = 0x10000004u;
    r0 = ext_081fc310(r0, r1, r2, r3);
    r0 = ext_082832ec(r0, r1, r2, r3);
L08271d58:
    r0 = r4;
    r4 = *(uint32_t *)(_frame + 1016);
    return r0;
L08271d5e:
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08271178(r0, r1, r2, r3);
    r3 = 0x0406u;
    *(volatile uint16_t *)((_frame + 1008)) = (uint16_t)r3;
    r2 = 0x08272405u;
    *(volatile uint32_t *)((_frame + 1011)) = (uint32_t)r4;
    r3 = 0x00000003u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 1008);
    *(volatile uint8_t *)((_frame + 1010)) = (uint8_t)r3;
    r0 = ext_0826bfb0(r0, r1, r2, r3);
    r4 = r0;
    r0 = ext_082832ec(r0, r1, r2, r3);
    goto L08271d58;
    return r0;
}

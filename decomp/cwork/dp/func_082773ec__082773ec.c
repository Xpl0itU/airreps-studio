/*
 * func_082773ec — S865 CM4 image, flash 0x082773EC, 70 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x082773ec  push {r0, r1, r2, r3, r4, lr}
 *   0x082773ee  strb.w r0, [sp, #7]
 *   0x082773f2  bl #0x82832d0
 *   0x082773f6  ldrb.w r3, [sp, #7]
 *   0x082773fa  ldr r1, [pc, #0x38]
 *   0x082773fc  ldr r0, [pc, #0x38]
 *   0x082773fe  movs r2, #1
 *   0x08277400  bl #0x81fc2e4
 *   0x08277404  movw r3, #0xc1a
 *   0x08277408  strh.w r3, [sp, #8]
 *   0x0827740c  movs r3, #1
 *   0x0827740e  ldr r2, [pc, #0x2c]
 *   0x08277410  strb.w r3, [sp, #0xa]
 *   0x08277414  movs r1, #0
 *   0x08277416  add.w r3, sp, #7
 *   0x0827741a  add r0, sp, #8
 *   0x0827741c  str.w r3, [sp, #0xb]
 *   0x08277420  bl #0x826bfb0
 *   0x08277424  str r0, [sp]
 *   0x08277426  bl #0x82832ec
 *   0x0827742a  ldr r0, [sp]
 *   0x0827742c  add sp, #0x14
 *   0x0827742e  ldr pc, [sp], #4
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc2e4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0826bfb0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082832d0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082832ec(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_082773ec(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082773ec;
L082773ec:
    *(uint32_t *)(_frame + 1000) = r0;
    *(uint32_t *)(_frame + 1004) = r1;
    *(uint32_t *)(_frame + 1008) = r2;
    *(uint32_t *)(_frame + 1012) = r3;
    *(uint32_t *)(_frame + 1016) = r4;
    *(uint32_t *)(_frame + 1020) = lr_;
    *(volatile uint8_t *)((_frame + 1007)) = (uint8_t)r0;
    r0 = ext_082832d0(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)((_frame + 1007));
    r1 = 0x06047572u;
    r0 = 0x0830F803u;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    r3 = 0x0C1Au;
    *(volatile uint16_t *)((_frame + 1008)) = (uint16_t)r3;
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x08276C1Du;
    *(volatile uint8_t *)((_frame + 1010)) = (uint8_t)r3;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = (uint32_t)(uintptr_t)(_frame + 1000) + 0x00000007u;
    r0 = (uint32_t)(uintptr_t)(_frame + 1000) + 0x00000008u;
    *(volatile uint32_t *)((_frame + 1011)) = (uint32_t)r3;
    r0 = ext_0826bfb0(r0, r1, r2, r3);
    *(volatile uint32_t *)((_frame + 1000)) = (uint32_t)r0;
    r0 = ext_082832ec(r0, r1, r2, r3);
    r0 = *(volatile uint32_t *)((_frame + 1000));
    return r0; /* ldr pc, [sp..] */
    return r0;
}

/*
 * func_08272034 — S865 CM4 image, flash 0x08272034, 50 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x08272034  push {r0, r1, r2, r3, r4, lr}
 *   0x08272036  ldr r1, [pc, #0x30]
 *   0x08272038  str r0, [sp, #4]
 *   0x0827203a  movs r2, #0
 *   0x0827203c  ldr r0, [pc, #0x2c]
 *   0x0827203e  bl #0x81fc2e4
 *   0x08272042  movw r3, #0x2016
 *   0x08272046  strh.w r3, [sp, #8]
 *   0x0827204a  movs r2, #0
 *   0x0827204c  movs r3, #2
 *   0x0827204e  strb.w r3, [sp, #0xa]
 *   0x08272052  mov r1, r2
 *   0x08272054  add r3, sp, #4
 *   0x08272056  add r0, sp, #8
 *   0x08272058  str.w r3, [sp, #0xb]
 *   0x0827205c  bl #0x826bfb0
 *   0x08272060  add sp, #0x14
 *   0x08272062  ldr pc, [sp], #4
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc2e4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0826bfb0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_08272034(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08272034;
L08272034:
    *(uint32_t *)(_frame + 1000) = r0;
    *(uint32_t *)(_frame + 1004) = r1;
    *(uint32_t *)(_frame + 1008) = r2;
    *(uint32_t *)(_frame + 1012) = r3;
    *(uint32_t *)(_frame + 1016) = r4;
    *(uint32_t *)(_frame + 1020) = lr_;
    r1 = 0x06049DC9u;
    *(volatile uint32_t *)((_frame + 1004)) = (uint32_t)r0;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x0830F803u;
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    r3 = 0x2016u;
    *(volatile uint16_t *)((_frame + 1008)) = (uint16_t)r3;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = 0x00000002u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)((_frame + 1010)) = (uint8_t)r3;
    r1 = r2;
    r3 = (uint32_t)(uintptr_t)(_frame + 1000) + 0x00000004u;
    r0 = (uint32_t)(uintptr_t)(_frame + 1000) + 0x00000008u;
    *(volatile uint32_t *)((_frame + 1011)) = (uint32_t)r3;
    r0 = ext_0826bfb0(r0, r1, r2, r3);
    return r0; /* ldr pc, [sp..] */
    return r0;
}

/*
 * func_08277a68 — S865 CM4 image, flash 0x08277A68, 86 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x08277a68  push {r4, r5, r6, lr}
 *   0x08277a6a  sub sp, #0x20
 *   0x08277a6c  mov r5, r0
 *   0x08277a6e  mov r4, r1
 *   0x08277a70  mov r6, r2
 *   0x08277a72  bl #0x82832d0
 *   0x08277a76  mov r3, r5
 *   0x08277a78  ldr r1, [pc, #0x44]
 *   0x08277a7a  ldr r0, [pc, #0x48]
 *   0x08277a7c  str r4, [sp]
 *   0x08277a7e  movs r2, #2
 *   0x08277a80  bl #0x81fc2e4
 *   0x08277a84  ldr r3, [sp, #0x10]
 *   0x08277a86  ldr r2, [pc, #0x40]
 *   0x08277a88  strb.w r4, [sp, #0x14]
 *   0x08277a8c  bfi r3, r6, #0, #0x18
 *   0x08277a90  str r3, [sp, #0x10]
 *   0x08277a92  movw r3, #0x401
 *   0x08277a96  strh.w r3, [sp, #0x18]
 *   0x08277a9a  movs r3, #5
 *   0x08277a9c  strb.w r3, [sp, #0x1a]
 *   0x08277aa0  movs r1, #0
 *   0x08277aa2  add r3, sp, #0x10
 *   0x08277aa4  add r0, sp, #0x18
 *   0x08277aa6  str.w r3, [sp, #0x1b]
 *   0x08277aaa  strb.w r5, [sp, #0x13]
 *   0x08277aae  bl #0x826bfb0
 *   0x08277ab2  str r0, [sp, #0xc]
 *   0x08277ab4  bl #0x82832ec
 *   0x08277ab8  ldr r0, [sp, #0xc]
 *   0x08277aba  add sp, #0x20
 *   0x08277abc  pop {r4, r5, r6, pc}
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc2e4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0826bfb0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082832d0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082832ec(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_08277a68(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08277a68;
L08277a68:
    *(uint32_t *)(_frame + 1008) = r4;
    *(uint32_t *)(_frame + 1012) = r5;
    *(uint32_t *)(_frame + 1016) = r6;
    *(uint32_t *)(_frame + 1020) = lr_;
    r5 = r0;
    r4 = r1;
    r6 = r2;
    r0 = ext_082832d0(r0, r1, r2, r3);
    r3 = r5;
    r1 = 0x06046EF5u;
    r0 = 0x0830F803u;
    *(volatile uint32_t *)((_frame + 976)) = (uint32_t)r4;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)((_frame + 992));
    r2 = 0x08276C1Du;
    *(volatile uint8_t *)((_frame + 996)) = (uint8_t)r4;
    r3 = (r3 & ~0x00FFFFFFu) | ((r6 << 0) & 0x00FFFFFFu);
    *(volatile uint32_t *)((_frame + 992)) = (uint32_t)r3;
    r3 = 0x0401u;
    *(volatile uint16_t *)((_frame + 1000)) = (uint16_t)r3;
    r3 = 0x00000005u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)((_frame + 1002)) = (uint8_t)r3;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = (uint32_t)(uintptr_t)(_frame + 976) + 0x00000010u;
    r0 = (uint32_t)(uintptr_t)(_frame + 976) + 0x00000018u;
    *(volatile uint32_t *)((_frame + 1003)) = (uint32_t)r3;
    *(volatile uint8_t *)((_frame + 995)) = (uint8_t)r5;
    r0 = ext_0826bfb0(r0, r1, r2, r3);
    *(volatile uint32_t *)((_frame + 988)) = (uint32_t)r0;
    r0 = ext_082832ec(r0, r1, r2, r3);
    r0 = *(volatile uint32_t *)((_frame + 988));
    r4 = *(uint32_t *)(_frame + 1008);
    r5 = *(uint32_t *)(_frame + 1012);
    r6 = *(uint32_t *)(_frame + 1016);
    return r0;
    return r0;
}

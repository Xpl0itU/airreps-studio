/*
 * fn_08362458 — S865 CM4 image, flash 0x08362458, 42 bytes.
 * GENERATED candidate (tools/gen_band.py, sim backend) from
 * the original:
 *   0x08362458  ldr r3, [pc, #0x28]
 *   0x0836245a  movs r2, #2
 *   0x0836245c  push {lr}
 *   0x0836245e  str r2, [r3]
 *   0x08362460  ldr r3, [pc, #0x24]
 *   0x08362462  str.w lr, [r3]
 *   0x08362466  ldrh r3, [r0]
 *   0x08362468  add r3, r0
 *   0x0836246a  movs r1, #7
 *   0x0836246c  ldrb r2, [r3, #-0x2]
 *   0x08362470  strb r2, [r3, #-0x3]
 *   0x08362474  movs r2, #6
 *   0x08362476  strb r2, [r3, #-0x2]
 *   0x0836247a  ldr lr, [sp], #4
 *   0x0836247e  b.w #0x835ee90
 * Proof decides: this file converts nothing until the ae2_probe
 * ladder records C-byte or C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_08362458(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    uint32_t r4 = *(volatile uint32_t *)(uintptr_t)0x50000000u;
    uint32_t r5 = *(volatile uint32_t *)(uintptr_t)0x50000004u;
    uint32_t r6 = *(volatile uint32_t *)(uintptr_t)0x50000008u;
    uint32_t r7 = *(volatile uint32_t *)(uintptr_t)0x5000000cu;
    uint32_t r8 = *(volatile uint32_t *)(uintptr_t)0x50000010u;
    uint32_t r9 = *(volatile uint32_t *)(uintptr_t)0x50000014u;
    uint32_t r10 = *(volatile uint32_t *)(uintptr_t)0x50000018u;
    uint32_t r11 = *(volatile uint32_t *)(uintptr_t)0x5000001cu;
    uint32_t r12 = *(volatile uint32_t *)(uintptr_t)0x50000020u;
    uint32_t lr_ = *(volatile uint32_t *)(uintptr_t)0x50000024u, _res = 0;
    uintptr_t _ea = 0; (void)_ea;
    int fN = 0, fZ = 0, fC = 0, fV = 0;
    int fpN = 0, fpZ = 0, fpC = 0, fpV = 0;
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + 1024; _p++) *_p = 0;
    (void)_frame; (void)lr_;
    goto L08362458;
L08362458:
    r3 = 0x14246034u;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(uint32_t *)(_frame + 1020) = lr_;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3)) = (uint32_t)r2;
    r3 = 0x14246030u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3)) = (uint32_t)lr_;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0));
    r3 = r3 + r0;
    r1 = 0x00000007u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + -2));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + -3)) = (uint8_t)r2;
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + -2)) = (uint8_t)r2;
    lr_ = *(volatile uint32_t *)((_frame + 1020));
    return r0;
    return r0;
}

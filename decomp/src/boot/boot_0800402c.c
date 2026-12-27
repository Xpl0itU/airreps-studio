/*
 * boot_0800402c — boot region, flash 0x0800402C, entry of shared-body
 * unit span [0x0800402C, 0x0800406C).
 * GENERATED candidate (Task HO, gen_band.py sim backend with the
 * descent floor at the unit base) from the original:
 *   0x0800402c  push {r0, r1, r2, lr}
 *   0x0800402e  ldr r2, [pc, #0x30]
 *   0x08004030  movs r1, #0x80
 *   0x08004032  str.w r1, [r2, #0x80]
 *   0x08004036  add r0, sp, #4
 *   0x08004038  bl #0x800b818
 *   0x0800403c  ldr r3, [pc, #0x24]
 *   0x0800403e  movs r0, #1
 *   0x08004040  strb.w r0, [r3, #0x19d]
 *   0x08004044  ldr r0, [pc, #0x20]
 *   0x08004046  ldr r3, [r0]
 *   0x08004048  orr r3, r3, #0x10000
 *   0x0800404c  str r3, [r0]
 *   0x0800404e  str.w r1, [r2, #0x180]
 *   0x08004052  ldr r0, [sp, #4]
 *   0x08004054  bl #0x800b808
 *   0x08004058  str r1, [r2]
 *   0x0800405a  add sp, #0xc
 *   0x0800405c  ldr pc, [sp], #4
 * Proof decides: this file converts nothing until
 * bootregion_probe.py records C-semantic for the entry.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0800b808(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0800b818(uint32_t, uint32_t, uint32_t, uint32_t);
__attribute__((section(".text.func_0800402c"), used))
uint32_t boot_0800402c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0800402c;
L0800402c:
    *(uint32_t *)(_frame + 1008) = r0;
    *(uint32_t *)(_frame + 1012) = r1;
    *(uint32_t *)(_frame + 1016) = r2;
    *(uint32_t *)(_frame + 1020) = lr_;
    r2 = 0xE000E100u;
    r1 = 0x00000080u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 128)) = (uint32_t)r1;
    r0 = (uint32_t)(uintptr_t)(_frame + 1008) + 0x00000004u;
    r0 = ext_0800b818(r0, r1, r2, r3);
    r3 = 0x04015000u;
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 413)) = (uint8_t)r0;
    r0 = 0xA0020008u;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0));
    r3 = (r3 | 0x00010000u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0)) = (uint32_t)r3;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 384)) = (uint32_t)r1;
    r0 = *(volatile uint32_t *)((_frame + 1012));
    r0 = ext_0800b808(r0, r1, r2, r3);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2)) = (uint32_t)r1;
    return r0; /* ldr pc, [sp..] */
    return r0;
}

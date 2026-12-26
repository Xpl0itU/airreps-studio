/*
 * fn_08346810 — S865 CM4 image, flash 0x08346810, 18 bytes.
 * GENERATED candidate (tools/gen_band.py, sim backend) from
 * the original:
 *   0x08346810  push {r4, lr}
 *   0x08346812  ldr r0, [pc, #0x10]
 *   0x08346814  mov r4, lr
 *   0x08346816  bl #0x8346f84
 *   0x0834681a  cbz r0, #0x8346820
 *   0x0834681c  str r4, [r0, #-0x8]
 *   0x08346820  pop {r4, pc}
 * Proof decides: this file converts nothing until the ae2_probe
 * ladder records C-byte or C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08346f84(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_08346810(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08346810;
L08346810:
    *(uint32_t *)(_frame + 1016) = r4;
    *(uint32_t *)(_frame + 1020) = lr_;
    r0 = 0x14241AC0u;
    r4 = lr_;
    r0 = ext_08346f84(r0, r1, r2, r3);
    if (r0 == 0) goto L08346820;
L0834681c:
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + -8)) = (uint32_t)r4;
L08346820:
    r4 = *(uint32_t *)(_frame + 1016);
    return r0;
    return r0;
}

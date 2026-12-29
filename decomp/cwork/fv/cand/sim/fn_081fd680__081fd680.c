/*
 * fn_081fd680 — S865 CM4 image, flash 0x081FD680, 42 bytes.
 * GENERATED candidate (tools/gen_band.py, sim backend) from
 * the original:
 *   0x081fd680  push {r0, r1, r4, r5, r6, lr}
 *   0x081fd682  ldr r5, [pc, #0x28]
 *   0x081fd684  str r1, [sp, #4]
 *   0x081fd686  mov r4, r0
 *   0x081fd688  movs r0, #5
 *   0x081fd68a  ldr r6, [r5, #0x24]
 *   0x081fd68c  bl #0x81fd598
 *   0x081fd690  ldrb.w r3, [r5, #0x20]
 *   0x081fd694  ldr r1, [sp, #4]
 *   0x081fd696  cbz r3, #0x81fd6a4
 *   0x081fd698  mov r0, r4
 *   0x081fd69a  mov r3, r6
 *   0x081fd69c  add sp, #8
 *   0x081fd69e  pop.w {r4, r5, r6, lr}
 *   0x081fd6a2  bx r3
 *   0x081fd6a4  movs r0, #1
 *   0x081fd6a6  add sp, #8
 *   0x081fd6a8  pop {r4, r5, r6, pc}
 * Proof decides: this file converts nothing until the ae2_probe
 * ladder records C-byte or C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fd598(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_081fd680(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L081fd680;
L081fd680:
    *(uint32_t *)(_frame + 1000) = r0;
    *(uint32_t *)(_frame + 1004) = r1;
    *(uint32_t *)(_frame + 1008) = r4;
    *(uint32_t *)(_frame + 1012) = r5;
    *(uint32_t *)(_frame + 1016) = r6;
    *(uint32_t *)(_frame + 1020) = lr_;
    r5 = 0x14231E0Cu;
    *(volatile uint32_t *)((_frame + 1004)) = (uint32_t)r1;
    r4 = r0;
    r0 = 0x00000005u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 36));
    r0 = ext_081fd598(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 32));
    r1 = *(volatile uint32_t *)((_frame + 1004));
    if (r3 == 0) goto L081fd6a4;
L081fd698:
    r0 = r4;
    r3 = r6;
    r4 = *(uint32_t *)(_frame + 1008);
    r5 = *(uint32_t *)(_frame + 1012);
    r6 = *(uint32_t *)(_frame + 1016);
    lr_ = *(uint32_t *)(_frame + 1020);
    return r0;
L081fd6a4:
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = *(uint32_t *)(_frame + 1008);
    r5 = *(uint32_t *)(_frame + 1012);
    r6 = *(uint32_t *)(_frame + 1016);
    return r0;
    return r0;
}

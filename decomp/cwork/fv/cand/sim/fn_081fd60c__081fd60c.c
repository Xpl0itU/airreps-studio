/*
 * fn_081fd60c — S865 CM4 image, flash 0x081FD60C, 28 bytes.
 * GENERATED candidate (tools/gen_band.py, sim backend) from
 * the original:
 *   0x081fd60c  push {r4, r5, r6, lr}
 *   0x081fd60e  ldr r4, [pc, #0x18]
 *   0x081fd610  movs r0, #2
 *   0x081fd612  ldr r5, [r4, #0xc]
 *   0x081fd614  bl #0x81fd598
 *   0x081fd618  ldrb r3, [r4, #8]
 *   0x081fd61a  cbz r3, #0x81fd624
 *   0x081fd61c  mov r3, r5
 *   0x081fd61e  pop.w {r4, r5, r6, lr}
 *   0x081fd622  bx r3
 *   0x081fd624  ldr r0, [pc, #4]
 *   0x081fd626  pop {r4, r5, r6, pc}
 * Proof decides: this file converts nothing until the ae2_probe
 * ladder records C-byte or C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fd598(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_081fd60c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L081fd60c;
L081fd60c:
    *(uint32_t *)(_frame + 1008) = r4;
    *(uint32_t *)(_frame + 1012) = r5;
    *(uint32_t *)(_frame + 1016) = r6;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = 0x14231E0Cu;
    r0 = 0x00000002u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 12));
    r0 = ext_081fd598(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 8));
    if (r3 == 0) goto L081fd624;
L081fd61c:
    r3 = r5;
    r4 = *(uint32_t *)(_frame + 1008);
    r5 = *(uint32_t *)(_frame + 1012);
    r6 = *(uint32_t *)(_frame + 1016);
    lr_ = *(uint32_t *)(_frame + 1020);
    return r0;
L081fd624:
    r0 = 0x14207034u;
    r4 = *(uint32_t *)(_frame + 1008);
    r5 = *(uint32_t *)(_frame + 1012);
    r6 = *(uint32_t *)(_frame + 1016);
    return r0;
    return r0;
}

/*
 * fn_081fd6b0 — S865 CM4 image, flash 0x081FD6B0, 48 bytes.
 * GENERATED candidate (tools/gen_band.py, sim backend) from
 * the original:
 *   0x081fd6b0  push {r4, r5, r6, lr}
 *   0x081fd6b2  ldr r5, [pc, #0x2c]
 *   0x081fd6b4  mov r4, r0
 *   0x081fd6b6  movs r0, #8
 *   0x081fd6b8  ldr r6, [r5, #0x3c]
 *   0x081fd6ba  bl #0x81fd598
 *   0x081fd6be  ldrb.w r3, [r5, #0x38]
 *   0x081fd6c2  cbz r3, #0x81fd6ce
 *   0x081fd6c4  mov r0, r4
 *   0x081fd6c6  mov r3, r6
 *   0x081fd6c8  pop.w {r4, r5, r6, lr}
 *   0x081fd6cc  bx r3
 *   0x081fd6ce  ldr r1, [pc, #0x14]
 *   0x081fd6d0  movw r2, #0x12f
 *   0x081fd6d4  add.w r0, r1, #0x4f
 *   0x081fd6d8  bl #0x8267e20
 *   0x081fd6dc  ldr r0, [pc, #8]
 *   0x081fd6de  pop {r4, r5, r6, pc}
 * Proof decides: this file converts nothing until the ae2_probe
 * ladder records C-byte or C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fd598(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08267e20(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_081fd6b0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L081fd6b0;
L081fd6b0:
    *(uint32_t *)(_frame + 1008) = r4;
    *(uint32_t *)(_frame + 1012) = r5;
    *(uint32_t *)(_frame + 1016) = r6;
    *(uint32_t *)(_frame + 1020) = lr_;
    r5 = 0x14231E0Cu;
    r4 = r0;
    r0 = 0x00000008u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 60));
    r0 = ext_081fd598(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 56));
    if (r3 == 0) goto L081fd6ce;
L081fd6c4:
    r0 = r4;
    r3 = r6;
    r4 = *(uint32_t *)(_frame + 1008);
    r5 = *(uint32_t *)(_frame + 1012);
    r6 = *(uint32_t *)(_frame + 1016);
    lr_ = *(uint32_t *)(_frame + 1020);
    return r0;
L081fd6ce:
    r1 = 0x0605DACEu;
    r2 = 0x012Fu;
    r0 = r1 + 0x0000004Fu;
    r0 = ext_08267e20(r0, r1, r2, r3);
    r0 = 0x03FFFFF1u;
    r4 = *(uint32_t *)(_frame + 1008);
    r5 = *(uint32_t *)(_frame + 1012);
    r6 = *(uint32_t *)(_frame + 1016);
    return r0;
    return r0;
}

/*
 * fn_0829097a — S865 CM4 image, flash 0x0829097A, 382 bytes.
 * GENERATED candidate (tools/gen_band.py, sim backend) from
 * the original:
 *   0x0829097a  add.w r2, r6, #8
 *   0x0829097e  mov r0, r4
 *   0x08290980  bl #0x828fafc
 *   0x08290984  b #0x8290af4
 *   0x08290a6a  mov r0, r5
 *   0x08290a6c  add sp, #0x4c
 *   0x08290a6e  pop.w {r4, r5, r6, r7, r8, sb, sl, fp, pc}
 *   0x08290af4  mov r5, r0
 *   0x08290af6  b #0x8290a6a
 * Proof decides: this file converts nothing until the ae2_probe
 * ladder records C-byte or C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0828fafc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_0829097a(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0829097a;
L0829097a:
    r2 = r6 + 0x00000008u;
    r0 = r4;
    r0 = ext_0828fafc(r0, r1, r2, r3);
    goto L08290af4;
L08290a6a:
    r0 = r5;
    r4 = *(uint32_t *)(_frame + 1100);
    r5 = *(uint32_t *)(_frame + 1104);
    r6 = *(uint32_t *)(_frame + 1108);
    r7 = *(uint32_t *)(_frame + 1112);
    r8 = *(uint32_t *)(_frame + 1116);
    r9 = *(uint32_t *)(_frame + 1120);
    r10 = *(uint32_t *)(_frame + 1124);
    r11 = *(uint32_t *)(_frame + 1128);
    return r0;
L08290af4:
    r5 = r0;
    goto L08290a6a;
    return r0;
}

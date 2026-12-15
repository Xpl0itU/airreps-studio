/*
 * func_082176e0 — S865 CM4 image, flash 0x082176E0, 38 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x082176e0  push {r4, lr}
 *   0x082176e2  mov r4, r0
 *   0x082176e4  bl #0x820e51c
 *   0x082176e8  bl #0x82186b0
 *   0x082176ec  ldr r0, [r0, #4]
 *   0x082176ee  cbnz r0, #0x82176f8
 *   0x082176f0  mov r1, r0
 *   0x082176f2  mov r0, r4
 *   0x082176f4  bl #0x82174a8
 *   0x082176f8  movs r1, #0x45
 *   0x082176fa  bl #0x82175c0
 *   0x082176fe  pop.w {r4, lr}
 *   0x08217702  b.w #0x820e520
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0820e51c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082174a8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082175c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082186b0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_082176e0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082176e0;
L082176e0:
    *(uint32_t *)(_frame + 1016) = r4;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = r0;
    r0 = ext_0820e51c(r0, r1, r2, r3);
    r0 = ext_082186b0(r0, r1, r2, r3);
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 4));
    if (r0 != 0) goto L082176f8;
L082176f0:
    r1 = r0;
    r0 = r4;
    r0 = ext_082174a8(r0, r1, r2, r3);
L082176f8:
    r1 = 0x00000045u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082175c0(r0, r1, r2, r3);
    r4 = *(uint32_t *)(_frame + 1016);
    lr_ = *(uint32_t *)(_frame + 1020);
    return r0;
    return r0;
}

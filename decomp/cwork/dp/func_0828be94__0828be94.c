/*
 * func_0828be94 — S865 CM4 image, flash 0x0828BE94, 48 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x0828be94  push {r4, lr}
 *   0x0828be96  mov r3, r0
 *   0x0828be98  mov r4, r0
 *   0x0828be9a  ldr r1, [pc, #0x28]
 *   0x0828be9c  ldr r0, [pc, #0x28]
 *   0x0828be9e  movs r2, #1
 *   0x0828bea0  bl #0x81fc2e4
 *   0x0828bea4  cbz r4, #0x828bec2
 *   0x0828bea6  movs r2, #0x68
 *   0x0828bea8  movs r1, #0
 *   0x0828beaa  mov r0, r4
 *   0x0828beac  bl #0x828380c
 *   0x0828beb0  mov r1, r4
 *   0x0828beb2  ldr r2, [pc, #0x18]
 *   0x0828beb4  pop.w {r4, lr}
 *   0x0828beb8  mov.w r3, #0x144
 *   0x0828bebc  movs r0, #8
 *   0x0828bebe  b.w #0x828298c
 *   0x0828bec2  pop {r4, pc}
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc2e4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0828380c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_0828be94(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0828be94;
L0828be94:
    *(uint32_t *)(_frame + 1016) = r4;
    *(uint32_t *)(_frame + 1020) = lr_;
    r3 = r0;
    r4 = r0;
    r1 = 0x0602FDEDu;
    r0 = 0x0832D44Fu;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    if (r4 == 0) goto L0828bec2;
L0828bea6:
    r2 = 0x00000068u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r4;
    r0 = ext_0828380c(r0, r1, r2, r3);
    r1 = r4;
    r2 = 0x0832DAFBu;
    r4 = *(uint32_t *)(_frame + 1016);
    lr_ = *(uint32_t *)(_frame + 1020);
    r3 = 0x00000144u;
    r0 = 0x00000008u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    return r0;
L0828bec2:
    r4 = *(uint32_t *)(_frame + 1016);
    return r0;
    return r0;
}

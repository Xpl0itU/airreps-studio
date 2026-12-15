/*
 * func_08270a10 — S865 CM4 image, flash 0x08270A10, 24 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x08270a10  push {r0, r1, r2, r3, r4, lr}
 *   0x08270a12  bl #0x82706c4
 *   0x08270a16  cbz r0, #0x8270a22
 *   0x08270a18  str r0, [sp]
 *   0x08270a1a  mov r1, sp
 *   0x08270a1c  movs r0, #0x40
 *   0x08270a1e  bl #0x827cbd8
 *   0x08270a22  add sp, #0x14
 *   0x08270a24  ldr pc, [sp], #4
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082706c4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0827cbd8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_08270a10(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08270a10;
L08270a10:
    *(uint32_t *)(_frame + 1000) = r0;
    *(uint32_t *)(_frame + 1004) = r1;
    *(uint32_t *)(_frame + 1008) = r2;
    *(uint32_t *)(_frame + 1012) = r3;
    *(uint32_t *)(_frame + 1016) = r4;
    *(uint32_t *)(_frame + 1020) = lr_;
    r0 = ext_082706c4(r0, r1, r2, r3);
    if (r0 == 0) goto L08270a22;
L08270a18:
    *(volatile uint32_t *)((_frame + 1000)) = (uint32_t)r0;
    r1 = (uint32_t)(uintptr_t)(_frame + 1000);
    r0 = 0x00000040u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0827cbd8(r0, r1, r2, r3);
L08270a22:
    return r0; /* ldr pc, [sp..] */
    return r0;
}

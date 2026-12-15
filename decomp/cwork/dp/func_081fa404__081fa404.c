/*
 * func_081fa404 — S865 CM4 image, flash 0x081FA404, 54 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x081fa404  push {r0, r1, r2, r4, r5, lr}
 *   0x081fa406  ldr r4, [pc, #0x34]
 *   0x081fa408  ldr r1, [pc, #0x34]
 *   0x081fa40a  ldr r3, [r4, #0xc]
 *   0x081fa40c  str r3, [sp]
 *   0x081fa40e  mov r5, r0
 *   0x081fa410  mov r3, r0
 *   0x081fa412  movs r2, #2
 *   0x081fa414  ldr r0, [pc, #0x2c]
 *   0x081fa416  bl #0x8309260
 *   0x081fa41a  cbz r5, #0x81fa420
 *   0x081fa41c  bl #0x81fa298
 *   0x081fa420  movs r3, #0
 *   0x081fa422  mov r1, r5
 *   0x081fa424  movs r0, #2
 *   0x081fa426  strd r3, r3, [r4, #0x1c]
 *   0x081fa42a  strb r3, [r4, #7]
 *   0x081fa42c  str r3, [r4, #0xc]
 *   0x081fa42e  str r3, [r4, #0x2c]
 *   0x081fa430  add sp, #0xc
 *   0x081fa432  pop.w {r4, r5, lr}
 *   0x081fa436  b.w #0x81fa0c8
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fa298(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_081fa404(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L081fa404;
L081fa404:
    *(uint32_t *)(_frame + 1000) = r0;
    *(uint32_t *)(_frame + 1004) = r1;
    *(uint32_t *)(_frame + 1008) = r2;
    *(uint32_t *)(_frame + 1012) = r4;
    *(uint32_t *)(_frame + 1016) = r5;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = 0x142318B0u;
    r1 = 0x06026F9Au;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 12));
    *(volatile uint32_t *)((_frame + 1000)) = (uint32_t)r3;
    r5 = r0;
    r3 = r0;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x08338D4Cu;
    r0 = ext_08309260(r0, r1, r2, r3);
    if (r5 == 0) goto L081fa420;
L081fa41c:
    r0 = ext_081fa298(r0, r1, r2, r3);
L081fa420:
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r5;
    r0 = 0x00000002u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 28)) = r3;
    *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r4 + 28)) + 4) = r3;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 7)) = (uint8_t)r3;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 12)) = (uint32_t)r3;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 44)) = (uint32_t)r3;
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    lr_ = *(uint32_t *)(_frame + 1020);
    return r0;
    return r0;
}

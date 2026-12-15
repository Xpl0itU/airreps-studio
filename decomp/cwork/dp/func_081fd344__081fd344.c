/*
 * func_081fd344 — S865 CM4 image, flash 0x081FD344, 38 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x081fd344  push {r2, r3}
 *   0x081fd346  push {r0, r1, r2, r3, r4, lr}
 *   0x081fd348  add r4, sp, #0x18
 *   0x081fd34a  mov r2, r1
 *   0x081fd34c  ldr r3, [r4], #4
 *   0x081fd350  str r4, [sp]
 *   0x081fd352  str r4, [sp, #0xc]
 *   0x081fd354  ldr r4, [pc, #0x14]
 *   0x081fd356  movs r1, #1
 *   0x081fd358  ldr.w r0, [r4, r0, lsl #2]
 *   0x081fd35c  bl #0x8309560
 *   0x081fd360  add sp, #0x10
 *   0x081fd362  pop.w {r4, lr}
 *   0x081fd366  add sp, #8
 *   0x081fd368  bx lr
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08309560(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_081fd344(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L081fd344;
L081fd344:
    *(uint32_t *)(_frame + 1016) = r2;
    *(uint32_t *)(_frame + 1020) = r3;
    *(uint32_t *)(_frame + 992) = r0;
    *(uint32_t *)(_frame + 996) = r1;
    *(uint32_t *)(_frame + 1000) = r2;
    *(uint32_t *)(_frame + 1004) = r3;
    *(uint32_t *)(_frame + 1008) = r4;
    *(uint32_t *)(_frame + 1012) = lr_;
    r4 = (uint32_t)(uintptr_t)(_frame + 992) + 0x00000018u;
    r2 = r1;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4));
    r4 += 4;
    *(volatile uint32_t *)((_frame + 992)) = (uint32_t)r4;
    *(volatile uint32_t *)((_frame + 1004)) = (uint32_t)r4;
    r4 = 0x040243C0u;
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + (r0 << 2)));
    r0 = ext_08309560(r0, r1, r2, r3);
    r4 = *(uint32_t *)(_frame + 1008);
    lr_ = *(uint32_t *)(_frame + 1012);
    return r0;
    return r0;
}

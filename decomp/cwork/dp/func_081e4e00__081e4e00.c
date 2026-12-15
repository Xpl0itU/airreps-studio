/*
 * func_081e4e00 — S865 CM4 image, flash 0x081E4E00, 42 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x081e4e00  push {r0, r1, r2, r3}
 *   0x081e4e02  push {r0, r1, r2, r3, r4, lr}
 *   0x081e4e04  add r3, sp, #0x18
 *   0x081e4e06  ldr r1, [pc, #0x24]
 *   0x081e4e08  ldr r2, [r3], #4
 *   0x081e4e0c  str r3, [sp, #0xc]
 *   0x081e4e0e  strd r2, r3, [sp]
 *   0x081e4e12  ldr r0, [pc, #0x1c]
 *   0x081e4e14  movs r3, #1
 *   0x081e4e16  mov.w r2, #0x3f0
 *   0x081e4e1a  bl #0x8267af0
 *   0x081e4e1e  movs r0, #0
 *   0x081e4e20  add sp, #0x14
 *   0x081e4e22  ldr lr, [sp], #4
 *   0x081e4e26  add sp, #0x10
 *   0x081e4e28  bx lr
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08267af0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_081e4e00(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L081e4e00;
L081e4e00:
    *(uint32_t *)(_frame + 1008) = r0;
    *(uint32_t *)(_frame + 1012) = r1;
    *(uint32_t *)(_frame + 1016) = r2;
    *(uint32_t *)(_frame + 1020) = r3;
    *(uint32_t *)(_frame + 984) = r0;
    *(uint32_t *)(_frame + 988) = r1;
    *(uint32_t *)(_frame + 992) = r2;
    *(uint32_t *)(_frame + 996) = r3;
    *(uint32_t *)(_frame + 1000) = r4;
    *(uint32_t *)(_frame + 1004) = lr_;
    r3 = (uint32_t)(uintptr_t)(_frame + 984) + 0x00000018u;
    r1 = 0x0830E4C8u;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    r3 += 4;
    *(volatile uint32_t *)((_frame + 996)) = (uint32_t)r3;
    *(volatile uint32_t *)((_frame + 984)) = r2;
    *(volatile uint32_t *)((uint8_t *)((_frame + 984)) + 4) = r3;
    r0 = 0x083393C0u;
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x000003F0u;
    r0 = ext_08267af0(r0, r1, r2, r3);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    lr_ = *(volatile uint32_t *)((_frame + 1004));
    return r0;
    return r0;
}

/*
 * func_082756cc — S865 CM4 image, flash 0x082756CC, 50 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x082756cc  push {r4, lr}
 *   0x082756ce  ldrh r3, [r0, #0x14]
 *   0x082756d0  sub sp, #0x18
 *   0x082756d2  strd r3, r1, [sp]
 *   0x082756d6  add.w r2, r0, #0x23
 *   0x082756da  mov r4, r1
 *   0x082756dc  strh.w r3, [sp, #0x10]
 *   0x082756e0  str r0, [sp, #0xc]
 *   0x082756e2  ldrh r3, [r0, #0x16]
 *   0x082756e4  str r2, [sp, #0x14]
 *   0x082756e6  ldr r1, [pc, #0x18]
 *   0x082756e8  ldr r0, [pc, #0x18]
 *   0x082756ea  movs r2, #3
 *   0x082756ec  bl #0x81fc2e4
 *   0x082756f0  add r2, sp, #0xc
 *   0x082756f2  mov r1, r4
 *   0x082756f4  ldr r0, [pc, #0x10]
 *   0x082756f6  bl #0x8272104
 *   0x082756fa  add sp, #0x18
 *   0x082756fc  pop {r4, pc}
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc2e4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08272104(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_082756cc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082756cc;
L082756cc:
    *(uint32_t *)(_frame + 1016) = r4;
    *(uint32_t *)(_frame + 1020) = lr_;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0 + 20));
    *(volatile uint32_t *)((_frame + 992)) = r3;
    *(volatile uint32_t *)((uint8_t *)((_frame + 992)) + 4) = r1;
    r2 = r0 + 0x00000023u;
    r4 = r1;
    *(volatile uint16_t *)((_frame + 1008)) = (uint16_t)r3;
    *(volatile uint32_t *)((_frame + 1004)) = (uint32_t)r0;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0 + 22));
    *(volatile uint32_t *)((_frame + 1012)) = (uint32_t)r2;
    r1 = 0x0604BA42u;
    r0 = 0x0830F803u;
    r2 = 0x00000003u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    r2 = (uint32_t)(uintptr_t)(_frame + 992) + 0x0000000Cu;
    r1 = r4;
    r0 = 0x10000101u;
    r0 = ext_08272104(r0, r1, r2, r3);
    r4 = *(uint32_t *)(_frame + 1016);
    return r0;
    return r0;
}

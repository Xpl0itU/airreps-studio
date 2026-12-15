/*
 * func_08277240 — S865 CM4 image, flash 0x08277240, 86 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x08277240  push {r4, r5, lr}
 *   0x08277242  sub sp, #0x24
 *   0x08277244  mov r5, r0
 *   0x08277246  mov r4, r1
 *   0x08277248  bl #0x82832d0
 *   0x0827724c  mov r3, r5
 *   0x0827724e  ldr r1, [pc, #0x48]
 *   0x08277250  ldr r0, [pc, #0x48]
 *   0x08277252  str r4, [sp]
 *   0x08277254  movs r2, #2
 *   0x08277256  bl #0x81fc2e4
 *   0x0827725a  ldr r3, [sp, #0x10]
 *   0x0827725c  ldr r2, [pc, #0x40]
 *   0x0827725e  strb.w r4, [sp, #0x14]
 *   0x08277262  bfi r3, r2, #0, #0x18
 *   0x08277266  str r3, [sp, #0x10]
 *   0x08277268  movw r3, #0x401
 *   0x0827726c  strh.w r3, [sp, #0x18]
 *   0x08277270  movs r3, #5
 *   0x08277272  ldr r2, [pc, #0x30]
 *   0x08277274  strb.w r3, [sp, #0x1a]
 *   0x08277278  movs r1, #0
 *   0x0827727a  add r3, sp, #0x10
 *   0x0827727c  add r0, sp, #0x18
 *   0x0827727e  str.w r3, [sp, #0x1b]
 *   0x08277282  strb.w r5, [sp, #0x13]
 *   0x08277286  bl #0x826bfb0
 *   0x0827728a  str r0, [sp, #0xc]
 *   0x0827728c  bl #0x82832ec
 *   0x08277290  ldr r0, [sp, #0xc]
 *   0x08277292  add sp, #0x24
 *   0x08277294  pop {r4, r5, pc}
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc2e4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0826bfb0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082832d0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082832ec(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_08277240(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08277240;
L08277240:
    *(uint32_t *)(_frame + 1012) = r4;
    *(uint32_t *)(_frame + 1016) = r5;
    *(uint32_t *)(_frame + 1020) = lr_;
    r5 = r0;
    r4 = r1;
    r0 = ext_082832d0(r0, r1, r2, r3);
    r3 = r5;
    r1 = 0x060476C8u;
    r0 = 0x0830F803u;
    *(volatile uint32_t *)((_frame + 976)) = (uint32_t)r4;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)((_frame + 992));
    r2 = 0x009E8B33u;
    *(volatile uint8_t *)((_frame + 996)) = (uint8_t)r4;
    r3 = (r3 & ~0x00FFFFFFu) | ((r2 << 0) & 0x00FFFFFFu);
    *(volatile uint32_t *)((_frame + 992)) = (uint32_t)r3;
    r3 = 0x0401u;
    *(volatile uint16_t *)((_frame + 1000)) = (uint16_t)r3;
    r3 = 0x00000005u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x08276C1Du;
    *(volatile uint8_t *)((_frame + 1002)) = (uint8_t)r3;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = (uint32_t)(uintptr_t)(_frame + 976) + 0x00000010u;
    r0 = (uint32_t)(uintptr_t)(_frame + 976) + 0x00000018u;
    *(volatile uint32_t *)((_frame + 1003)) = (uint32_t)r3;
    *(volatile uint8_t *)((_frame + 995)) = (uint8_t)r5;
    r0 = ext_0826bfb0(r0, r1, r2, r3);
    *(volatile uint32_t *)((_frame + 988)) = (uint32_t)r0;
    r0 = ext_082832ec(r0, r1, r2, r3);
    r0 = *(volatile uint32_t *)((_frame + 988));
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    return r0;
    return r0;
}

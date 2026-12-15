/*
 * func_08291764 — S865 CM4 image, flash 0x08291764, 42 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x08291764  push {r0, r1, r4, lr}
 *   0x08291766  ldrb r3, [r0, #1]
 *   0x08291768  str r3, [sp]
 *   0x0829176a  mov r4, r0
 *   0x0829176c  ldrb r3, [r0]
 *   0x0829176e  ldr r1, [pc, #0x20]
 *   0x08291770  ldr r0, [pc, #0x20]
 *   0x08291772  movs r2, #2
 *   0x08291774  bl #0x81fc2e4
 *   0x08291778  ldr r3, [pc, #0x1c]
 *   0x0829177a  ldrb r2, [r4]
 *   0x0829177c  ldr r3, [r3]
 *   0x0829177e  str r2, [r3, #4]
 *   0x08291780  ldrb r1, [r4, #1]
 *   0x08291782  ldrb r2, [r3, #8]
 *   0x08291784  bfi r2, r1, #0, #1
 *   0x08291788  strb r2, [r3, #8]
 *   0x0829178a  add sp, #8
 *   0x0829178c  pop {r4, pc}
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc2e4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_08291764(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08291764;
L08291764:
    *(uint32_t *)(_frame + 1008) = r0;
    *(uint32_t *)(_frame + 1012) = r1;
    *(uint32_t *)(_frame + 1016) = r4;
    *(uint32_t *)(_frame + 1020) = lr_;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 1));
    *(volatile uint32_t *)((_frame + 1008)) = (uint32_t)r3;
    r4 = r0;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0));
    r1 = 0x06033D2Bu;
    r0 = 0x0830F7E3u;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    r3 = 0x142087A0u;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 4)) = (uint32_t)r2;
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1));
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 8));
    r2 = (r2 & ~0x00000001u) | ((r1 << 0) & 0x00000001u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 8)) = (uint8_t)r2;
    r4 = *(uint32_t *)(_frame + 1016);
    return r0;
    return r0;
}

/*
 * func_08274f34 — S865 CM4 image, flash 0x08274F34, 80 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x08274f34  push {r3, r4, r5, r6, r7, lr}
 *   0x08274f36  mov.w r2, #0x170
 *   0x08274f3a  mov r7, r0
 *   0x08274f3c  mov r5, r1
 *   0x08274f3e  movs r0, #2
 *   0x08274f40  ldr r1, [pc, #0x40]
 *   0x08274f42  bl #0x82828f4
 *   0x08274f46  mov r4, r0
 *   0x08274f48  cbz r0, #0x8274f80
 *   0x08274f4a  ldr r6, [pc, #0x3c]
 *   0x08274f4c  movs r2, #0x70
 *   0x08274f4e  movs r1, #0
 *   0x08274f50  bl #0x828380c
 *   0x08274f54  ldrb.w r3, [r6, #0x1c0]
 *   0x08274f58  and r3, r3, #1
 *   0x08274f5c  movs r2, #6
 *   0x08274f5e  mov r1, r7
 *   0x08274f60  strb.w r3, [r4, #0x42]
 *   0x08274f64  add.w r0, r4, #0x23
 *   0x08274f68  bl #0x8283798
 *   0x08274f6c  ldrb.w r1, [r6, #0x1c2]
 *   0x08274f70  orrs r5, r1
 *   0x08274f72  strb r5, [r4, #0x18]
 *   0x08274f74  movs r2, #0
 *   0x08274f76  mov r1, r4
 *   0x08274f78  add.w r0, r6, #0x170
 *   0x08274f7c  bl #0x8281ea4
 *   0x08274f80  mov r0, r4
 *   0x08274f82  pop {r3, r4, r5, r6, r7, pc}
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08281ea4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082828f4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08283798(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0828380c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_08274f34(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08274f34;
L08274f34:
    *(uint32_t *)(_frame + 1000) = r3;
    *(uint32_t *)(_frame + 1004) = r4;
    *(uint32_t *)(_frame + 1008) = r5;
    *(uint32_t *)(_frame + 1012) = r6;
    *(uint32_t *)(_frame + 1016) = r7;
    *(uint32_t *)(_frame + 1020) = lr_;
    r2 = 0x00000170u;
    r7 = r0;
    r5 = r1;
    r0 = 0x00000002u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x0832C5A9u;
    r0 = ext_082828f4(r0, r1, r2, r3);
    r4 = r0;
    if (r0 == 0) goto L08274f80;
L08274f4a:
    r6 = 0x14241518u;
    r2 = 0x00000070u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0828380c(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 448));
    r3 = (r3 & 0x00000001u);
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r7;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 66)) = (uint8_t)r3;
    r0 = r4 + 0x00000023u;
    r0 = ext_08283798(r0, r1, r2, r3);
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 450));
    r5 = (r5 | r1);
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 24)) = (uint8_t)r5;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r4;
    r0 = r6 + 0x00000170u;
    r0 = ext_08281ea4(r0, r1, r2, r3);
L08274f80:
    r0 = r4;
    r3 = *(uint32_t *)(_frame + 1000);
    r4 = *(uint32_t *)(_frame + 1004);
    r5 = *(uint32_t *)(_frame + 1008);
    r6 = *(uint32_t *)(_frame + 1012);
    r7 = *(uint32_t *)(_frame + 1016);
    return r0;
    return r0;
}

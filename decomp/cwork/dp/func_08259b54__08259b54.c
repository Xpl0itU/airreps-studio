/*
 * func_08259b54 — S865 CM4 image, flash 0x08259B54, 90 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x08259b54  push {r0, r1, r2, r3, r4, r5, r6, lr}
 *   0x08259b56  mov r4, r1
 *   0x08259b58  mov r5, r0
 *   0x08259b5a  cbz r0, #0x8259b5e
 *   0x08259b5c  cbnz r1, #0x8259b6e
 *   0x08259b5e  ldr r1, [pc, #0x50]
 *   0x08259b60  ldr r0, [pc, #0x50]
 *   0x08259b62  movs r2, #0
 *   0x08259b64  add sp, #0x10
 *   0x08259b66  pop.w {r4, r5, r6, lr}
 *   0x08259b6a  b.w #0x8309260
 *   0x08259b6e  mov r2, r1
 *   0x08259b70  mov r1, r0
 *   0x08259b72  movw r0, #0xf203
 *   0x08259b76  bl #0x81e640c
 *   0x08259b7a  str r0, [sp, #0xc]
 *   0x08259b7c  bl #0x82652f0
 *   0x08259b80  mov r6, r0
 *   0x08259b82  movs r2, #0
 *   0x08259b84  ldr r1, [pc, #0x30]
 *   0x08259b86  ldr r0, [pc, #0x2c]
 *   0x08259b88  bl #0x8309260
 *   0x08259b8c  ldrb r1, [r6, #0x1c]
 *   0x08259b8e  ldr r0, [r6, #0x18]
 *   0x08259b90  bl #0x827761c
 *   0x08259b94  mov r1, r4
 *   0x08259b96  mov r0, r5
 *   0x08259b98  bl #0x8277b4c
 *   0x08259b9c  ldr r3, [sp, #0xc]
 *   0x08259b9e  ldr r1, [pc, #0x1c]
 *   0x08259ba0  ldr r0, [pc, #0x10]
 *   0x08259ba2  str r4, [sp]
 *   0x08259ba4  movs r2, #2
 *   0x08259ba6  bl #0x8309260
 *   0x08259baa  add sp, #0x10
 *   0x08259bac  pop {r4, r5, r6, pc}
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081e640c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082652f0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0827761c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08277b4c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_08259b54(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08259b54;
L08259b54:
    *(uint32_t *)(_frame + 992) = r0;
    *(uint32_t *)(_frame + 996) = r1;
    *(uint32_t *)(_frame + 1000) = r2;
    *(uint32_t *)(_frame + 1004) = r3;
    *(uint32_t *)(_frame + 1008) = r4;
    *(uint32_t *)(_frame + 1012) = r5;
    *(uint32_t *)(_frame + 1016) = r6;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = r1;
    r5 = r0;
    if (r0 == 0) goto L08259b5e;
L08259b5c:
    if (r1 != 0) goto L08259b6e;
L08259b5e:
    r1 = 0x060B5EB3u;
    r0 = 0x08339008u;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = *(uint32_t *)(_frame + 1008);
    r5 = *(uint32_t *)(_frame + 1012);
    r6 = *(uint32_t *)(_frame + 1016);
    lr_ = *(uint32_t *)(_frame + 1020);
    return ext_08309260(r0, r1, r2, r3);
L08259b6e:
    r2 = r1;
    r1 = r0;
    r0 = 0xF203u;
    r0 = ext_081e640c(r0, r1, r2, r3);
    *(volatile uint32_t *)((_frame + 1004)) = (uint32_t)r0;
    r0 = ext_082652f0(r0, r1, r2, r3);
    r6 = r0;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x060B5EFCu;
    r0 = 0x08339008u;
    r0 = ext_08309260(r0, r1, r2, r3);
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 28));
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 24));
    r0 = ext_0827761c(r0, r1, r2, r3);
    r1 = r4;
    r0 = r5;
    r0 = ext_08277b4c(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)((_frame + 1004));
    r1 = 0x060B5F30u;
    r0 = 0x08339008u;
    *(volatile uint32_t *)((_frame + 992)) = (uint32_t)r4;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r4 = *(uint32_t *)(_frame + 1008);
    r5 = *(uint32_t *)(_frame + 1012);
    r6 = *(uint32_t *)(_frame + 1016);
    return r0;
    return r0;
}

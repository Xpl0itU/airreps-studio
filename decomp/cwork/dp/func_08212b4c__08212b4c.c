/*
 * func_08212b4c — S865 CM4 image, flash 0x08212B4C, 64 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x08212b4c  push {r4, lr}
 *   0x08212b4e  ldr r4, [pc, #0x3c]
 *   0x08212b50  ldr r3, [r4]
 *   0x08212b52  sub sp, #0x30
 *   0x08212b54  cbz r3, #0x8212b80
 *   0x08212b56  ldr r3, [r3, #4]
 *   0x08212b58  cbz r3, #0x8212b80
 *   0x08212b5a  cbz r0, #0x8212b80
 *   0x08212b5c  ldrb r3, [r0]
 *   0x08212b5e  ldr r2, [pc, #0x30]
 *   0x08212b60  movs r1, #0x30
 *   0x08212b62  mov r0, sp
 *   0x08212b64  bl #0x83062e0
 *   0x08212b68  ldr r3, [r4]
 *   0x08212b6a  mov r0, sp
 *   0x08212b6c  ldr r4, [r3, #4]
 *   0x08212b6e  bl #0x820e4b2
 *   0x08212b72  mov r1, sp
 *   0x08212b74  uxth r2, r0
 *   0x08212b76  mov r0, r4
 *   0x08212b78  bl #0x8288c94
 *   0x08212b7c  add sp, #0x30
 *   0x08212b7e  pop {r4, pc}
 *   0x08212b80  ldr r1, [pc, #0x10]
 *   0x08212b82  ldr r0, [pc, #0x14]
 *   0x08212b84  movs r2, #0
 *   0x08212b86  bl #0x8309260
 *   0x08212b8a  b #0x8212b7c
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0820e4b2(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08288c94(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083062e0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_08212b4c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08212b4c;
L08212b4c:
    *(uint32_t *)(_frame + 1016) = r4;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = 0x1423300Cu;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4));
    if (r3 == 0) goto L08212b80;
L08212b56:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 4));
    if (r3 == 0) goto L08212b80;
L08212b5a:
    if (r0 == 0) goto L08212b80;
L08212b5c:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0));
    r2 = 0x08310E7Fu;
    r1 = 0x00000030u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 968);
    r0 = ext_083062e0(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4));
    r0 = (uint32_t)(uintptr_t)(_frame + 968);
    r4 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 4));
    r0 = ext_0820e4b2(r0, r1, r2, r3);
    r1 = (uint32_t)(uintptr_t)(_frame + 968);
    r2 = r0 & 0xFFFFu;
    r0 = r4;
    r0 = ext_08288c94(r0, r1, r2, r3);
L08212b7c:
    r4 = *(uint32_t *)(_frame + 1016);
    return r0;
L08212b80:
    r1 = 0x06075EBEu;
    r0 = 0x08339484u;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    goto L08212b7c;
    return r0;
}

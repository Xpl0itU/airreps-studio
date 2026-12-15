/*
 * func_0827607c — S865 CM4 image, flash 0x0827607C, 30 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x0827607c  push {r4, lr}
 *   0x0827607e  mov r0, r2
 *   0x08276080  mov r4, r2
 *   0x08276082  bl #0x82757dc
 *   0x08276086  cbz r0, #0x827608e
 *   0x08276088  movs r1, #3
 *   0x0827608a  bl #0x82755bc
 *   0x0827608e  ldrh r0, [r4, #0x16]
 *   0x08276090  movs r1, #0x13
 *   0x08276092  bl #0x8275d80
 *   0x08276096  movs r0, #0
 *   0x08276098  pop {r4, pc}
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082755bc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082757dc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08275d80(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_0827607c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0827607c;
L0827607c:
    *(uint32_t *)(_frame + 1016) = r4;
    *(uint32_t *)(_frame + 1020) = lr_;
    r0 = r2;
    r4 = r2;
    r0 = ext_082757dc(r0, r1, r2, r3);
    if (r0 == 0) goto L0827608e;
L08276088:
    r1 = 0x00000003u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082755bc(r0, r1, r2, r3);
L0827608e:
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 22));
    r1 = 0x00000013u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08275d80(r0, r1, r2, r3);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = *(uint32_t *)(_frame + 1016);
    return r0;
    return r0;
}

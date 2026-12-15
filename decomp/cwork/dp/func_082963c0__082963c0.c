/*
 * func_082963c0 — S865 CM4 image, flash 0x082963C0, 48 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x082963c0  push {r3, r4, r5, lr}
 *   0x082963c2  bl #0x82752bc
 *   0x082963c6  mov r5, r0
 *   0x082963c8  bl #0x82953b0
 *   0x082963cc  mov r4, r0
 *   0x082963ce  cbnz r0, #0x82963de
 *   0x082963d0  mov r2, r0
 *   0x082963d2  ldr r1, [pc, #0x1c]
 *   0x082963d4  ldr r0, [pc, #0x1c]
 *   0x082963d6  bl #0x81fc310
 *   0x082963da  mov r0, r4
 *   0x082963dc  pop {r3, r4, r5, pc}
 *   0x082963de  movs r3, #0x40
 *   0x082963e0  str r5, [r0, #4]
 *   0x082963e2  strb r3, [r0, #0xc]
 *   0x082963e4  mov r1, r0
 *   0x082963e6  movs r2, #1
 *   0x082963e8  ldr r0, [pc, #0xc]
 *   0x082963ea  bl #0x8281ea4
 *   0x082963ee  b #0x82963da
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc310(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082752bc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08281ea4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082953b0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_082963c0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082963c0;
L082963c0:
    *(uint32_t *)(_frame + 1008) = r3;
    *(uint32_t *)(_frame + 1012) = r4;
    *(uint32_t *)(_frame + 1016) = r5;
    *(uint32_t *)(_frame + 1020) = lr_;
    r0 = ext_082752bc(r0, r1, r2, r3);
    r5 = r0;
    r0 = ext_082953b0(r0, r1, r2, r3);
    r4 = r0;
    if (r0 != 0) goto L082963de;
L082963d0:
    r2 = r0;
    r1 = 0x06031706u;
    r0 = 0x0832E2E4u;
    r0 = ext_081fc310(r0, r1, r2, r3);
L082963da:
    r0 = r4;
    r3 = *(uint32_t *)(_frame + 1008);
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    return r0;
L082963de:
    r3 = 0x00000040u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 4)) = (uint32_t)r5;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 12)) = (uint8_t)r3;
    r1 = r0;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x1424193Cu;
    r0 = ext_08281ea4(r0, r1, r2, r3);
    goto L082963da;
    return r0;
}

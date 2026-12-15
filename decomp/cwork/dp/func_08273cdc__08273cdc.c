/*
 * func_08273cdc — S865 CM4 image, flash 0x08273CDC, 84 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x08273cdc  push {r0, r1, r2, r3, r4, lr}
 *   0x08273cde  mov r4, r0
 *   0x08273ce0  bl #0x82832d0
 *   0x08273ce4  ldr r1, [pc, #0x48]
 *   0x08273ce6  ldr r0, [pc, #0x4c]
 *   0x08273ce8  movs r2, #0
 *   0x08273cea  bl #0x81fc2e4
 *   0x08273cee  cbnz r4, #0x8273cfe
 *   0x08273cf0  ldr r2, [pc, #0x44]
 *   0x08273cf2  movs r3, #0x8a
 *   0x08273cf4  add.w r1, r2, #0x4d
 *   0x08273cf8  mov r0, r4
 *   0x08273cfa  bl #0x81fc7fc
 *   0x08273cfe  mov r1, r4
 *   0x08273d00  movs r2, #6
 *   0x08273d02  ldr r0, [pc, #0x38]
 *   0x08273d04  bl #0x8283798
 *   0x08273d08  movw r3, #0x2005
 *   0x08273d0c  ldr r2, [pc, #0x30]
 *   0x08273d0e  strh.w r3, [sp, #8]
 *   0x08273d12  movs r1, #0
 *   0x08273d14  movs r3, #6
 *   0x08273d16  add r0, sp, #8
 *   0x08273d18  strb.w r3, [sp, #0xa]
 *   0x08273d1c  str.w r4, [sp, #0xb]
 *   0x08273d20  bl #0x826bfb0
 *   0x08273d24  str r0, [sp, #4]
 *   0x08273d26  bl #0x82832ec
 *   0x08273d2a  ldr r0, [sp, #4]
 *   0x08273d2c  add sp, #0x10
 *   0x08273d2e  pop {r4, pc}
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc2e4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fc7fc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0826bfb0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082832d0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082832ec(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08283798(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_08273cdc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08273cdc;
L08273cdc:
    *(uint32_t *)(_frame + 1000) = r0;
    *(uint32_t *)(_frame + 1004) = r1;
    *(uint32_t *)(_frame + 1008) = r2;
    *(uint32_t *)(_frame + 1012) = r3;
    *(uint32_t *)(_frame + 1016) = r4;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = r0;
    r0 = ext_082832d0(r0, r1, r2, r3);
    r1 = 0x06048F77u;
    r0 = 0x0830F803u;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    if (r4 != 0) goto L08273cfe;
L08273cf0:
    r2 = 0x060D715Eu;
    r3 = 0x0000008Au;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r2 + 0x0000004Du;
    r0 = r4;
    r0 = ext_081fc7fc(r0, r1, r2, r3);
L08273cfe:
    r1 = r4;
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x14241532u;
    r0 = ext_08283798(r0, r1, r2, r3);
    r3 = 0x2005u;
    r2 = 0x08273C09u;
    *(volatile uint16_t *)((_frame + 1008)) = (uint16_t)r3;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = 0x00000006u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 1000) + 0x00000008u;
    *(volatile uint8_t *)((_frame + 1010)) = (uint8_t)r3;
    *(volatile uint32_t *)((_frame + 1011)) = (uint32_t)r4;
    r0 = ext_0826bfb0(r0, r1, r2, r3);
    *(volatile uint32_t *)((_frame + 1004)) = (uint32_t)r0;
    r0 = ext_082832ec(r0, r1, r2, r3);
    r0 = *(volatile uint32_t *)((_frame + 1004));
    r4 = *(uint32_t *)(_frame + 1016);
    return r0;
    return r0;
}

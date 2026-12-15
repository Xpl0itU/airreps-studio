/*
 * func_0828bc24 — S865 CM4 image, flash 0x0828BC24, 34 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x0828bc24  push {r4, lr}
 *   0x0828bc26  mov r4, r0
 *   0x0828bc28  cbz r0, #0x828bc42
 *   0x0828bc2a  movs r2, #0x68
 *   0x0828bc2c  movs r1, #0
 *   0x0828bc2e  bl #0x828380c
 *   0x0828bc32  movs r0, #8
 *   0x0828bc34  ldr r2, [pc, #0x10]
 *   0x0828bc36  movs r3, #0x56
 *   0x0828bc38  mov r1, r4
 *   0x0828bc3a  bl #0x828298c
 *   0x0828bc3e  movs r0, #0
 *   0x0828bc40  pop {r4, pc}
 *   0x0828bc42  ldr r0, [pc, #8]
 *   0x0828bc44  b #0x828bc40
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0828298c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0828380c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_0828bc24(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0828bc24;
L0828bc24:
    *(uint32_t *)(_frame + 1016) = r4;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = r0;
    if (r0 == 0) goto L0828bc42;
L0828bc2a:
    r2 = 0x00000068u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0828380c(r0, r1, r2, r3);
    r0 = 0x00000008u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x0832DACAu;
    r3 = 0x00000056u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r4;
    r0 = ext_0828298c(r0, r1, r2, r3);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0828bc40:
    r4 = *(uint32_t *)(_frame + 1016);
    return r0;
L0828bc42:
    r0 = 0x03FFFFF1u;
    goto L0828bc40;
    return r0;
}

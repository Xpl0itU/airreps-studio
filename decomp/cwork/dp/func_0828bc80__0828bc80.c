/*
 * func_0828bc80 — S865 CM4 image, flash 0x0828BC80, 48 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x0828bc80  push {r4, lr}
 *   0x0828bc82  ldr r1, [pc, #0x2c]
 *   0x0828bc84  movs r2, #0x3f
 *   0x0828bc86  movs r0, #8
 *   0x0828bc88  bl #0x82828f4
 *   0x0828bc8c  ldr r1, [pc, #0x24]
 *   0x0828bc8e  mov r4, r0
 *   0x0828bc90  mov r3, r0
 *   0x0828bc92  movs r2, #1
 *   0x0828bc94  ldr r0, [pc, #0x20]
 *   0x0828bc96  bl #0x81fc2e4
 *   0x0828bc9a  cbz r4, #0x828bcac
 *   0x0828bc9c  movs r2, #0x68
 *   0x0828bc9e  movs r1, #0
 *   0x0828bca0  mov r0, r4
 *   0x0828bca2  bl #0x828380c
 *   0x0828bca6  mov r0, r4
 *   0x0828bca8  bl #0x828bc5c
 *   0x0828bcac  mov r0, r4
 *   0x0828bcae  pop {r4, pc}
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc2e4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082828f4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0828380c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0828bc5c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_0828bc80(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0828bc80;
L0828bc80:
    *(uint32_t *)(_frame + 1016) = r4;
    *(uint32_t *)(_frame + 1020) = lr_;
    r1 = 0x0832DAB0u;
    r2 = 0x0000003Fu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000008u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082828f4(r0, r1, r2, r3);
    r1 = 0x0602FF5Du;
    r4 = r0;
    r3 = r0;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x0832D44Fu;
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    if (r4 == 0) goto L0828bcac;
L0828bc9c:
    r2 = 0x00000068u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r4;
    r0 = ext_0828380c(r0, r1, r2, r3);
    r0 = r4;
    r0 = ext_0828bc5c(r0, r1, r2, r3);
L0828bcac:
    r0 = r4;
    r4 = *(uint32_t *)(_frame + 1016);
    return r0;
    return r0;
}

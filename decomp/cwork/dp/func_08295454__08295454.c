/*
 * func_08295454 — S865 CM4 image, flash 0x08295454, 50 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x08295454  push {r4, lr}
 *   0x08295456  mov r4, r0
 *   0x08295458  cbz r0, #0x8295484
 *   0x0829545a  ldrb r3, [r0, #0xd]
 *   0x0829545c  cmp r3, #1
 *   0x0829545e  bne #0x829546a
 *   0x08295460  ldr r0, [r0, #4]
 *   0x08295462  bl #0x827522c
 *   0x08295466  movs r3, #0
 *   0x08295468  strb r3, [r4, #0xd]
 *   0x0829546a  movs r2, #0x14
 *   0x0829546c  movs r1, #0
 *   0x0829546e  mov r0, r4
 *   0x08295470  bl #0x828380c
 *   0x08295474  mov r1, r4
 *   0x08295476  ldr r2, [pc, #0x10]
 *   0x08295478  pop.w {r4, lr}
 *   0x0829547c  movs r3, #0xb0
 *   0x0829547e  movs r0, #0xd
 *   0x08295480  b.w #0x828298c
 *   0x08295484  pop {r4, pc}
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0827522c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0828380c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_08295454(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08295454;
L08295454:
    *(uint32_t *)(_frame + 1016) = r4;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = r0;
    if (r0 == 0) goto L08295484;
L0829545a:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 13));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0829546a;
L08295460:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 4));
    r0 = ext_0827522c(r0, r1, r2, r3);
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 13)) = (uint8_t)r3;
L0829546a:
    r2 = 0x00000014u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r4;
    r0 = ext_0828380c(r0, r1, r2, r3);
    r1 = r4;
    r2 = 0x0832E30Au;
    r4 = *(uint32_t *)(_frame + 1016);
    lr_ = *(uint32_t *)(_frame + 1020);
    r3 = 0x000000B0u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x0000000Du;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    return r0;
L08295484:
    r4 = *(uint32_t *)(_frame + 1016);
    return r0;
    return r0;
}

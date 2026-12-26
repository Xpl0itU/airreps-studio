/*
 * fn_0820cd7c — S865 CM4 image, flash 0x0820CD7C, 50 bytes.
 * GENERATED candidate (tools/gen_band.py, sim backend) from
 * the original:
 *   0x0820cd7c  push {r3, r4, r5, lr}
 *   0x0820cd7e  ldr r3, [r0, #0x10]
 *   0x0820cd80  ldr r1, [pc, #0x2c]
 *   0x0820cd82  ldr.w r4, [r3, #1]
 *   0x0820cd86  ldrb r5, [r3]
 *   0x0820cd88  ldr r0, [pc, #0x28]
 *   0x0820cd8a  mov r3, r4
 *   0x0820cd8c  movs r2, #1
 *   0x0820cd8e  bl #0x8309260
 *   0x0820cd92  cbnz r5, #0x820cd9e
 *   0x0820cd94  movs r0, #1
 *   0x0820cd96  pop.w {r3, r4, r5, lr}
 *   0x0820cd9a  b.w #0x820cc20
 *   0x0820cd9e  ldr r3, [pc, #0x18]
 *   0x0820cda0  ldr r3, [r3]
 *   0x0820cda2  adds r4, #1
 *   0x0820cda4  cmp r4, r3
 *   0x0820cda6  bne #0x820cdac
 *   0x0820cda8  movs r0, #0
 *   0x0820cdaa  b #0x820cd96
 *   0x0820cdac  pop {r3, r4, r5, pc}
 * Proof decides: this file converts nothing until the ae2_probe
 * ladder records C-byte or C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_0820cd7c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    int fpN = 0, fpZ = 0, fpC = 0, fpV = 0;
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + 1024; _p++) *_p = 0;
    (void)_frame; (void)lr_;
    goto L0820cd7c;
L0820cd7c:
    *(uint32_t *)(_frame + 1008) = r3;
    *(uint32_t *)(_frame + 1012) = r4;
    *(uint32_t *)(_frame + 1016) = r5;
    *(uint32_t *)(_frame + 1020) = lr_;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 16));
    r1 = 0x060715DBu;
    r4 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 1));
    r5 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3));
    r0 = 0x08339484u;
    r3 = r4;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    if (r5 != 0) goto L0820cd9e;
L0820cd94:
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0820cd96:
    r3 = *(uint32_t *)(_frame + 1008);
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    lr_ = *(uint32_t *)(_frame + 1020);
    return r0;
L0820cd9e:
    r3 = 0x14232CD8u;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    { uint64_t _s = (uint64_t)(r4) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    { int64_t _d = (int64_t)(r4) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (r3)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0820cdac;
L0820cda8:
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0820cd96;
L0820cdac:
    r3 = *(uint32_t *)(_frame + 1008);
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    return r0;
    return r0;
}

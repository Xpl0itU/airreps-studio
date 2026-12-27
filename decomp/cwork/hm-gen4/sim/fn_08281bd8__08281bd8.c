/*
 * fn_08281bd8 — S865 CM4 image, flash 0x08281BD8, 6156 bytes.
 * GENERATED candidate (tools/gen_band.py, sim backend) from
 * the original:
 *   0x08281bd8  push {r4, lr}
 *   0x08281bda  mov r2, r0
 *   0x08281bdc  mov r4, r0
 *   0x08281bde  ldr r1, [pc, #0x1c]
 *   0x08281be0  ldr r0, [pc, #0x1c]
 *   0x08281be2  bl #0x8281ef2
 *   0x08281be6  cbnz r0, #0x8281bf2
 *   0x08281be8  ldr r0, [pc, #0x14]
 *   0x08281bea  movs r2, #1
 *   0x08281bec  mov r1, r4
 *   0x08281bee  bl #0x8281ea4
 *   0x08281bf2  pop.w {r4, lr}
 *   0x08281bf6  b.w #0x82833c0
 *   0x082833c0  push {r0, r1, r2, lr}
 *   0x082833c2  add r0, sp, #4
 *   0x082833c4  bl #0x81fc7c0
 *   0x082833c8  ldr r2, [pc, #0x18]
 *   0x082833ca  ldr r0, [sp, #4]
 *   0x082833cc  ldr r3, [r2]
 *   0x082833ce  orr r3, r3, #0x20
 *   0x082833d2  str r3, [r2]
 *   0x082833d4  bl #0x81fc7c4
 *   0x082833d8  movs r0, #0
 *   0x082833da  bl #0x81fca18
 *   0x082833de  add sp, #0xc
 *   0x082833e0  ldr pc, [sp], #4
 * Proof decides: this file converts nothing until the ae2_probe
 * ladder records C-byte or C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc7c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fc7c4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fca18(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08281ea4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08281ef2(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_08281bd8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08281bd8;
L08281bd8:
    *(uint32_t *)(_frame + 1016) = r4;
    *(uint32_t *)(_frame + 1020) = lr_;
    r2 = r0;
    r4 = r0;
    r1 = 0x08281EE9u;
    r0 = 0x142416E5u;
    r0 = ext_08281ef2(r0, r1, r2, r3);
    if (r0 != 0) goto L08281bf2;
L08281be8:
    r0 = 0x142416E5u;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r4;
    r0 = ext_08281ea4(r0, r1, r2, r3);
L08281bf2:
    r4 = *(uint32_t *)(_frame + 1016);
    lr_ = *(uint32_t *)(_frame + 1020);
    goto L082833c0;
L082833c0:
    *(uint32_t *)(_frame + 1008) = r0;
    *(uint32_t *)(_frame + 1012) = r1;
    *(uint32_t *)(_frame + 1016) = r2;
    *(uint32_t *)(_frame + 1020) = lr_;
    r0 = (uint32_t)(uintptr_t)(_frame + 1008) + 0x00000004u;
    r0 = ext_081fc7c0(r0, r1, r2, r3);
    r2 = 0x142418C4u;
    r0 = *(volatile uint32_t *)((_frame + 1012));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2));
    r3 = (r3 | 0x00000020u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2)) = (uint32_t)r3;
    r0 = ext_081fc7c4(r0, r1, r2, r3);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fca18(r0, r1, r2, r3);
    return r0; /* ldr pc, [sp..] */
    return r0;
}

/*
 * func_082751e4 — S865 CM4 image, flash 0x082751E4, 60 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x082751e4  push {r0, r1, r2, r4, r5, lr}
 *   0x082751e6  mov r4, r0
 *   0x082751e8  cbnz r0, #0x82751f8
 *   0x082751ea  ldr r2, [pc, #0x34]
 *   0x082751ec  movw r3, #0x299
 *   0x082751f0  add.w r1, r2, #0x51
 *   0x082751f4  bl #0x81fc7fc
 *   0x082751f8  ldrb r3, [r4, #0x1f]
 *   0x082751fa  ldr r1, [pc, #0x28]
 *   0x082751fc  ldr r0, [pc, #0x28]
 *   0x082751fe  str r4, [sp]
 *   0x08275200  movs r2, #2
 *   0x08275202  bl #0x81fc33c
 *   0x08275206  bl #0x82832d0
 *   0x0827520a  ldrb r3, [r4, #0x1f]
 *   0x0827520c  movs r5, #0
 *   0x0827520e  adds r3, #1
 *   0x08275210  strb r3, [r4, #0x1f]
 *   0x08275212  strb.w r5, [r4, #0x21]
 *   0x08275216  bl #0x82832ec
 *   0x0827521a  mov r0, r5
 *   0x0827521c  add sp, #0xc
 *   0x0827521e  pop {r4, r5, pc}
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc33c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fc7fc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082832d0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082832ec(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_082751e4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082751e4;
L082751e4:
    *(uint32_t *)(_frame + 1000) = r0;
    *(uint32_t *)(_frame + 1004) = r1;
    *(uint32_t *)(_frame + 1008) = r2;
    *(uint32_t *)(_frame + 1012) = r4;
    *(uint32_t *)(_frame + 1016) = r5;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = r0;
    if (r0 != 0) goto L082751f8;
L082751ea:
    r2 = 0x060D7625u;
    r3 = 0x0299u;
    r1 = r2 + 0x00000051u;
    r0 = ext_081fc7fc(r0, r1, r2, r3);
L082751f8:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 31));
    r1 = 0x06045055u;
    r0 = 0x0830F803u;
    *(volatile uint32_t *)((_frame + 1000)) = (uint32_t)r4;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc33c(r0, r1, r2, r3);
    r0 = ext_082832d0(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 31));
    r5 = 0x00000000u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 31)) = (uint8_t)r3;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 33)) = (uint8_t)r5;
    r0 = ext_082832ec(r0, r1, r2, r3);
    r0 = r5;
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    return r0;
    return r0;
}

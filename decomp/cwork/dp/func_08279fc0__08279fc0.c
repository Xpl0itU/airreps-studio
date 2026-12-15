/*
 * func_08279fc0 — S865 CM4 image, flash 0x08279FC0, 90 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x08279fc0  push {r3, r4, r5, r6, r7, lr}
 *   0x08279fc2  mov r7, r1
 *   0x08279fc4  mov r4, r2
 *   0x08279fc6  mov r5, r3
 *   0x08279fc8  mov r6, r0
 *   0x08279fca  cbnz r0, #0x8279fda
 *   0x08279fcc  ldr r2, [pc, #0x4c]
 *   0x08279fce  movw r3, #0x157
 *   0x08279fd2  add.w r1, r2, #0x4a
 *   0x08279fd6  bl #0x81fc7fc
 *   0x08279fda  cbnz r4, #0x8279fec
 *   0x08279fdc  ldr r2, [pc, #0x40]
 *   0x08279fde  mov.w r3, #0x158
 *   0x08279fe2  add.w r1, r2, #0x4a
 *   0x08279fe6  mov r0, r4
 *   0x08279fe8  bl #0x81fc7fc
 *   0x08279fec  cmp.w r5, #0x400
 *   0x08279ff0  bls #0x827a002
 *   0x08279ff2  ldr r2, [pc, #0x30]
 *   0x08279ff4  movw r3, #0x159
 *   0x08279ff8  add.w r1, r2, #0x4a
 *   0x08279ffc  movs r0, #0
 *   0x08279ffe  bl #0x81fc7fc
 *   0x0827a002  mov r1, r4
 *   0x0827a004  strh r7, [r4, #-0x2]
 *   0x0827a008  strh r5, [r1, #-0x4]!
 *   0x0827a00c  adds r2, r5, #4
 *   0x0827a00e  mov r0, r6
 *   0x0827a010  uxth r2, r2
 *   0x0827a012  pop.w {r3, r4, r5, r6, r7, lr}
 *   0x0827a016  b.w #0x826c468
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc7fc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_08279fc0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08279fc0;
L08279fc0:
    *(uint32_t *)(_frame + 1000) = r3;
    *(uint32_t *)(_frame + 1004) = r4;
    *(uint32_t *)(_frame + 1008) = r5;
    *(uint32_t *)(_frame + 1012) = r6;
    *(uint32_t *)(_frame + 1016) = r7;
    *(uint32_t *)(_frame + 1020) = lr_;
    r7 = r1;
    r4 = r2;
    r5 = r3;
    r6 = r0;
    if (r0 != 0) goto L08279fda;
L08279fcc:
    r2 = 0x060D981Eu;
    r3 = 0x0157u;
    r1 = r2 + 0x0000004Au;
    r0 = ext_081fc7fc(r0, r1, r2, r3);
L08279fda:
    if (r4 != 0) goto L08279fec;
L08279fdc:
    r2 = 0x060D9882u;
    r3 = 0x00000158u;
    r1 = r2 + 0x0000004Au;
    r0 = r4;
    r0 = ext_081fc7fc(r0, r1, r2, r3);
L08279fec:
    { int64_t _d = (int64_t)(r5) - (0x00000400u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000400u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L0827a002;
L08279ff2:
    r2 = 0x060D98E4u;
    r3 = 0x0159u;
    r1 = r2 + 0x0000004Au;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc7fc(r0, r1, r2, r3);
L0827a002:
    r1 = r4;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + -2)) = (uint16_t)r7;
    _ea = (uintptr_t)(((uint8_t *)(uintptr_t)r1 + -4));
    *(volatile uint16_t *)(((uint8_t *)_ea)) = (uint16_t)r5;
    r1 = (uint32_t)_ea;
    { uint64_t _s = (uint64_t)(r5) + (0x00000004u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000004u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    r0 = r6;
    r2 = r2 & 0xFFFFu;
    r3 = *(uint32_t *)(_frame + 1000);
    r4 = *(uint32_t *)(_frame + 1004);
    r5 = *(uint32_t *)(_frame + 1008);
    r6 = *(uint32_t *)(_frame + 1012);
    r7 = *(uint32_t *)(_frame + 1016);
    lr_ = *(uint32_t *)(_frame + 1020);
    return r0;
    return r0;
}

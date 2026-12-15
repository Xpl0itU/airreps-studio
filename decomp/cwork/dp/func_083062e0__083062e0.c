/*
 * func_083062e0 — S865 CM4 image, flash 0x083062E0, 98 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x083062e0  push {r2, r3}
 *   0x083062e2  push {r4, r5, lr}
 *   0x083062e4  ldr r3, [pc, #0x5c]
 *   0x083062e6  subs r4, r1, #0
 *   0x083062e8  ldr r5, [r3]
 *   0x083062ea  sub sp, #0x74
 *   0x083062ec  bge #0x8306300
 *   0x083062ee  movs r3, #0x8b
 *   0x083062f0  str r3, [r5]
 *   0x083062f2  mov.w r0, #-1
 *   0x083062f6  add sp, #0x74
 *   0x083062f8  pop.w {r4, r5, lr}
 *   0x083062fc  add sp, #8
 *   0x083062fe  bx lr
 *   0x08306300  mov.w r3, #0x208
 *   0x08306304  strh.w r3, [sp, #0x14]
 *   0x08306308  ite ne
 *   0x0830630a  add.w r3, r4, #-1
 *   0x0830630e  mov r3, r4
 *   0x08306310  str r3, [sp, #0x10]
 *   0x08306312  str r3, [sp, #0x1c]
 *   0x08306314  movw r3, #0xffff
 *   0x08306318  str r0, [sp, #8]
 *   0x0830631a  str r0, [sp, #0x18]
 *   0x0830631c  strh.w r3, [sp, #0x16]
 *   0x08306320  ldr r2, [sp, #0x80]
 *   0x08306322  add r3, sp, #0x84
 *   0x08306324  add r1, sp, #8
 *   0x08306326  mov r0, r5
 *   0x08306328  str r3, [sp, #4]
 *   0x0830632a  bl #0x8308220
 *   0x0830632e  adds r3, r0, #1
 *   0x08306330  itt lt
 *   0x08306332  movs r3, #0x8b
 *   0x08306334  str r3, [r5]
 *   0x08306336  cmp r4, #0
 *   0x08306338  beq #0x83062f6
 *   0x0830633a  ldr r3, [sp, #8]
 *   0x0830633c  movs r2, #0
 *   0x0830633e  strb r2, [r3]
 *   0x08306340  b #0x83062f6
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08308220(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_083062e0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L083062e0;
L083062e0:
    *(uint32_t *)(_frame + 1016) = r2;
    *(uint32_t *)(_frame + 1020) = r3;
    *(uint32_t *)(_frame + 1004) = r4;
    *(uint32_t *)(_frame + 1008) = r5;
    *(uint32_t *)(_frame + 1012) = lr_;
    r3 = 0x14208D8Cu;
    { int64_t _d = (int64_t)(r1) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000000u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    r5 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    if ((fN == fV)) goto L08306300;
L083062ee:
    r3 = 0x0000008Bu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5)) = (uint32_t)r3;
    r0 = 0xFFFFFFFFu;
L083062f6:
    r4 = *(uint32_t *)(_frame + 1004);
    r5 = *(uint32_t *)(_frame + 1008);
    lr_ = *(uint32_t *)(_frame + 1012);
    return r0;
L08306300:
    r3 = 0x00000208u;
    *(volatile uint16_t *)((_frame + 908)) = (uint16_t)r3;
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r3 = r4 + 0xFFFFFFFFu;
    }
    if (fZ) {
        r3 = r4;
    }
    *(volatile uint32_t *)((_frame + 904)) = (uint32_t)r3;
    *(volatile uint32_t *)((_frame + 916)) = (uint32_t)r3;
    r3 = 0xFFFFu;
    *(volatile uint32_t *)((_frame + 896)) = (uint32_t)r0;
    *(volatile uint32_t *)((_frame + 912)) = (uint32_t)r0;
    *(volatile uint16_t *)((_frame + 910)) = (uint16_t)r3;
    r2 = *(volatile uint32_t *)((_frame + 1016));
    r3 = (uint32_t)(uintptr_t)(_frame + 888) + 0x00000084u;
    r1 = (uint32_t)(uintptr_t)(_frame + 888) + 0x00000008u;
    r0 = r5;
    *(volatile uint32_t *)((_frame + 892)) = (uint32_t)r3;
    r0 = ext_08308220(r0, r1, r2, r3);
    { uint64_t _s = (uint64_t)(r0) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    /* itt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((fN != fV)) {
        r3 = 0x0000008Bu;
    }
    if ((fN != fV)) {
        *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5)) = (uint32_t)r3;
    }
    { int64_t _d = (int64_t)(r4) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000000u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L083062f6;
L0830633a:
    r3 = *(volatile uint32_t *)((_frame + 896));
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3)) = (uint8_t)r2;
    goto L083062f6;
    return r0;
}

/*
 * func_0821e0f4 — S865 CM4 image, flash 0x0821E0F4, 84 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x0821e0f4  push.w {r4, r5, r6, r7, r8, lr}
 *   0x0821e0f8  mov r4, r0
 *   0x0821e0fa  cbnz r0, #0x821e13e
 *   0x0821e0fc  mov r2, r0
 *   0x0821e0fe  ldr r1, [pc, #0x48]
 *   0x0821e100  ldr r0, [pc, #0x48]
 *   0x0821e102  bl #0x8309260
 *   0x0821e106  mov r0, r4
 *   0x0821e108  pop.w {r4, r5, r6, r7, r8, pc}
 *   0x0821e10c  mul r7, r8, r5
 *   0x0821e110  ldr r0, [r7, r6]
 *   0x0821e112  cbz r0, #0x821e134
 *   0x0821e114  bl #0x8295e70
 *   0x0821e118  movs r2, #6
 *   0x0821e11a  mov r1, r0
 *   0x0821e11c  mov r0, r4
 *   0x0821e11e  bl #0x820e4ae
 *   0x0821e122  cbnz r0, #0x821e134
 *   0x0821e124  adds r4, r6, r7
 *   0x0821e126  ldr r1, [pc, #0x28]
 *   0x0821e128  ldr r0, [pc, #0x20]
 *   0x0821e12a  mov r3, r4
 *   0x0821e12c  movs r2, #1
 *   0x0821e12e  bl #0x8309260
 *   0x0821e132  b #0x821e106
 *   0x0821e134  adds r5, #1
 *   0x0821e136  cmp r5, #6
 *   0x0821e138  bne #0x821e10c
 *   0x0821e13a  movs r4, #0
 *   0x0821e13c  b #0x821e126
 *   0x0821e13e  ldr r6, [pc, #0x14]
 *   0x0821e140  movs r5, #0
 *   0x0821e142  mov.w r8, #0x14
 *   0x0821e146  b #0x821e136
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0820e4ae(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08295e70(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_0821e0f4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0821e0f4;
L0821e0f4:
    *(uint32_t *)(_frame + 1000) = r4;
    *(uint32_t *)(_frame + 1004) = r5;
    *(uint32_t *)(_frame + 1008) = r6;
    *(uint32_t *)(_frame + 1012) = r7;
    *(uint32_t *)(_frame + 1016) = r8;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = r0;
    if (r0 != 0) goto L0821e13e;
L0821e0fc:
    r2 = r0;
    r1 = 0x0608140Bu;
    r0 = 0x08339484u;
    r0 = ext_08309260(r0, r1, r2, r3);
L0821e106:
    r0 = r4;
    r4 = *(uint32_t *)(_frame + 1000);
    r5 = *(uint32_t *)(_frame + 1004);
    r6 = *(uint32_t *)(_frame + 1008);
    r7 = *(uint32_t *)(_frame + 1012);
    r8 = *(uint32_t *)(_frame + 1016);
    return r0;
L0821e10c:
    r7 = r8 * r5;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + r6));
    if (r0 == 0) goto L0821e134;
L0821e114:
    r0 = ext_08295e70(r0, r1, r2, r3);
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r0;
    r0 = r4;
    r0 = ext_0820e4ae(r0, r1, r2, r3);
    if (r0 != 0) goto L0821e134;
L0821e124:
    { uint64_t _s = (uint64_t)(r6) + (r7);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r6) ^ _res) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
L0821e126:
    r1 = 0x0608145Fu;
    r0 = 0x08339484u;
    r3 = r4;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    goto L0821e106;
L0821e134:
    { uint64_t _s = (uint64_t)(r5) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
L0821e136:
    { int64_t _d = (int64_t)(r5) - (0x00000006u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000006u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0821e10c;
L0821e13a:
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0821e126;
L0821e13e:
    r6 = 0x142339C8u;
    r5 = 0x00000000u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r8 = 0x00000014u;
    goto L0821e136;
    return r0;
}

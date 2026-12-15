/*
 * func_08281ef2 — S865 CM4 image, flash 0x08281EF2, 32 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x08281ef2  push {r3, r4, r5, r6, r7, lr}
 *   0x08281ef4  mov r5, r0
 *   0x08281ef6  mov r6, r1
 *   0x08281ef8  mov r7, r2
 *   0x08281efa  mov r4, r0
 *   0x08281efc  cbz r4, #0x8281f0c
 *   0x08281efe  mov r1, r7
 *   0x08281f00  mov r0, r4
 *   0x08281f02  blx r6
 *   0x08281f04  cbnz r0, #0x8281f0e
 *   0x08281f06  ldr r4, [r4]
 *   0x08281f08  cmp r5, r4
 *   0x08281f0a  bne #0x8281efc
 *   0x08281f0c  movs r4, #0
 *   0x08281f0e  mov r0, r4
 *   0x08281f10  pop {r3, r4, r5, r6, r7, pc}
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t func_08281ef2(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08281ef2;
L08281ef2:
    *(uint32_t *)(_frame + 1000) = r3;
    *(uint32_t *)(_frame + 1004) = r4;
    *(uint32_t *)(_frame + 1008) = r5;
    *(uint32_t *)(_frame + 1012) = r6;
    *(uint32_t *)(_frame + 1016) = r7;
    *(uint32_t *)(_frame + 1020) = lr_;
    r5 = r0;
    r6 = r1;
    r7 = r2;
    r4 = r0;
L08281efc:
    if (r4 == 0) goto L08281f0c;
L08281efe:
    r1 = r7;
    r0 = r4;
    r0 = ((uint32_t (*)(uint32_t, uint32_t, uint32_t, uint32_t))(uintptr_t)r6)(r0, r1, r2, r3);
    if (r0 != 0) goto L08281f0e;
L08281f06:
    r4 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4));
    { int64_t _d = (int64_t)(r5) - (r4);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (r4)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08281efc;
L08281f0c:
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L08281f0e:
    r0 = r4;
    r3 = *(uint32_t *)(_frame + 1000);
    r4 = *(uint32_t *)(_frame + 1004);
    r5 = *(uint32_t *)(_frame + 1008);
    r6 = *(uint32_t *)(_frame + 1012);
    r7 = *(uint32_t *)(_frame + 1016);
    return r0;
    return r0;
}

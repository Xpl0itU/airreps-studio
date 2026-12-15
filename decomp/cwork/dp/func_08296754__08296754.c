/*
 * func_08296754 — S865 CM4 image, flash 0x08296754, 52 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x08296754  push.w {r4, r5, r6, r7, r8, lr}
 *   0x08296758  ldr r4, [pc, #0x2c]
 *   0x0829675a  mov r6, r0
 *   0x0829675c  mov r7, r1
 *   0x0829675e  bl #0x82832d0
 *   0x08296762  add.w r8, r4, #0x58
 *   0x08296766  movs r5, #0
 *   0x08296768  cmp r4, r8
 *   0x0829676a  bne #0x8296776
 *   0x0829676c  bl #0x82832ec
 *   0x08296770  mov r0, r5
 *   0x08296772  pop.w {r4, r5, r6, r7, r8, pc}
 *   0x08296776  ldr r3, [r4]
 *   0x08296778  cmp r3, r6
 *   0x0829677a  bne #0x8296784
 *   0x0829677c  ldr r3, [r4, #4]
 *   0x0829677e  mov r0, r7
 *   0x08296780  blx r3
 *   0x08296782  mov r5, r0
 *   0x08296784  adds r4, #8
 *   0x08296786  b #0x8296768
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082832d0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082832ec(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_08296754(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08296754;
L08296754:
    *(uint32_t *)(_frame + 1000) = r4;
    *(uint32_t *)(_frame + 1004) = r5;
    *(uint32_t *)(_frame + 1008) = r6;
    *(uint32_t *)(_frame + 1012) = r7;
    *(uint32_t *)(_frame + 1016) = r8;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = 0x0832E324u;
    r6 = r0;
    r7 = r1;
    r0 = ext_082832d0(r0, r1, r2, r3);
    r8 = r4 + 0x00000058u;
    r5 = 0x00000000u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L08296768:
    { int64_t _d = (int64_t)(r4) - (r8);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (r8)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08296776;
L0829676c:
    r0 = ext_082832ec(r0, r1, r2, r3);
    r0 = r5;
    r4 = *(uint32_t *)(_frame + 1000);
    r5 = *(uint32_t *)(_frame + 1004);
    r6 = *(uint32_t *)(_frame + 1008);
    r7 = *(uint32_t *)(_frame + 1012);
    r8 = *(uint32_t *)(_frame + 1016);
    return r0;
L08296776:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4));
    { int64_t _d = (int64_t)(r3) - (r6);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r6)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08296784;
L0829677c:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    r0 = r7;
    r0 = ((uint32_t (*)(uint32_t, uint32_t, uint32_t, uint32_t))(uintptr_t)r3)(r0, r1, r2, r3);
    r5 = r0;
L08296784:
    { uint64_t _s = (uint64_t)(r4) + (0x00000008u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000008u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    goto L08296768;
    return r0;
}

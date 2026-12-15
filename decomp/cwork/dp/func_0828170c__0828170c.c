/*
 * func_0828170c — S865 CM4 image, flash 0x0828170C, 78 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x0828170c  push {r0, r1, r2, r4, r5, lr}
 *   0x0828170e  ldr r4, [pc, #0x4c]
 *   0x08281710  ldr r3, [r4, #0x34]
 *   0x08281712  cmp r3, r0
 *   0x08281714  mov r5, r0
 *   0x08281716  bne #0x828173e
 *   0x08281718  ldr.w r3, [r4, #0x3e]
 *   0x0828171c  str r3, [sp]
 *   0x0828171e  ldrh r3, [r0, #4]
 *   0x08281720  ldr r1, [pc, #0x3c]
 *   0x08281722  ldr r0, [pc, #0x40]
 *   0x08281724  movs r2, #2
 *   0x08281726  bl #0x81fc2e4
 *   0x0828172a  ldr.w r0, [r4, #0x3e]
 *   0x0828172e  bl #0x8282b50
 *   0x08281732  movs r2, #0xef
 *   0x08281734  movs r1, #0
 *   0x08281736  add.w r0, r4, #0x34
 *   0x0828173a  bl #0x828380c
 *   0x0828173e  ldr.w r3, [r4, #0x164]
 *   0x08281742  cmp r3, r5
 *   0x08281744  bne #0x8281756
 *   0x08281746  ldr r0, [pc, #0x20]
 *   0x08281748  movs r2, #0xc
 *   0x0828174a  movs r1, #0
 *   0x0828174c  add sp, #0xc
 *   0x0828174e  pop.w {r4, r5, lr}
 *   0x08281752  b.w #0x828380c
 *   0x08281756  add sp, #0xc
 *   0x08281758  pop {r4, r5, pc}
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc2e4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08282b50(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0828380c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_0828170c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0828170c;
L0828170c:
    *(uint32_t *)(_frame + 1000) = r0;
    *(uint32_t *)(_frame + 1004) = r1;
    *(uint32_t *)(_frame + 1008) = r2;
    *(uint32_t *)(_frame + 1012) = r4;
    *(uint32_t *)(_frame + 1016) = r5;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = 0x14241518u;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 52));
    { int64_t _d = (int64_t)(r3) - (r0);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r0)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = r0;
    if (!fZ) goto L0828173e;
L08281718:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 62));
    *(volatile uint32_t *)((_frame + 1000)) = (uint32_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0 + 4));
    r1 = 0x060369B9u;
    r0 = 0x0830F840u;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 62));
    r0 = ext_08282b50(r0, r1, r2, r3);
    r2 = 0x000000EFu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r4 + 0x00000034u;
    r0 = ext_0828380c(r0, r1, r2, r3);
L0828173e:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 356));
    { int64_t _d = (int64_t)(r3) - (r5);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r5)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08281756;
L08281746:
    r0 = 0x1424167Cu;
    r2 = 0x0000000Cu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    lr_ = *(uint32_t *)(_frame + 1020);
    return ext_0828380c(r0, r1, r2, r3);
L08281756:
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    return r0;
    return r0;
}

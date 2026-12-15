/*
 * func_081faf9c — S865 CM4 image, flash 0x081FAF9C, 66 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x081faf9c  push {r4, r5, r6, lr}
 *   0x081faf9e  ldr r3, [pc, #0x40]
 *   0x081fafa0  ldr r6, [r3, #0x38]
 *   0x081fafa2  ldr r3, [r3, #0x28]
 *   0x081fafa4  cbz r3, #0x81fafd6
 *   0x081fafa6  cbz r6, #0x81fafd6
 *   0x081fafa8  ldr r5, [pc, #0x38]
 *   0x081fafaa  mov r0, r5
 *   0x081fafac  blx r3
 *   0x081fafae  ldr r3, [pc, #0x38]
 *   0x081fafb0  cmp r0, r3
 *   0x081fafb2  mov r4, r0
 *   0x081fafb4  bne #0x81fafce
 *   0x081fafb6  ldr r3, [r5, #0x18]
 *   0x081fafb8  orr r3, r3, #1
 *   0x081fafbc  str r3, [r5, #0x18]
 *   0x081fafbe  movs r2, #1
 *   0x081fafc0  movs r3, #0
 *   0x081fafc2  movs r1, #0x40
 *   0x081fafc4  mov r0, r5
 *   0x081fafc6  blx r6
 *   0x081fafc8  movs r4, #0
 *   0x081fafca  mov r0, r4
 *   0x081fafcc  pop {r4, r5, r6, pc}
 *   0x081fafce  cbz r0, #0x81fafd6
 *   0x081fafd0  bl #0x81fa404
 *   0x081fafd4  b #0x81fafca
 *   0x081fafd6  pop.w {r4, r5, r6, lr}
 *   0x081fafda  b.w #0x81fa608
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fa404(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_081faf9c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L081faf9c;
L081faf9c:
    *(uint32_t *)(_frame + 1008) = r4;
    *(uint32_t *)(_frame + 1012) = r5;
    *(uint32_t *)(_frame + 1016) = r6;
    *(uint32_t *)(_frame + 1020) = lr_;
    r3 = 0x142313B0u;
    r6 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 56));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 40));
    if (r3 == 0) goto L081fafd6;
L081fafa6:
    if (r6 == 0) goto L081fafd6;
L081fafa8:
    r5 = 0x142318B0u;
    r0 = r5;
    r0 = ((uint32_t (*)(uint32_t, uint32_t, uint32_t, uint32_t))(uintptr_t)r3)(r0, r1, r2, r3);
    r3 = 0x03FFFFF9u;
    { int64_t _d = (int64_t)(r0) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (r3)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = r0;
    if (!fZ) goto L081fafce;
L081fafb6:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 24));
    r3 = (r3 | 0x00000001u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 24)) = (uint32_t)r3;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000040u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r5;
    r0 = ((uint32_t (*)(uint32_t, uint32_t, uint32_t, uint32_t))(uintptr_t)r6)(r0, r1, r2, r3);
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L081fafca:
    r0 = r4;
    r4 = *(uint32_t *)(_frame + 1008);
    r5 = *(uint32_t *)(_frame + 1012);
    r6 = *(uint32_t *)(_frame + 1016);
    return r0;
L081fafce:
    if (r0 == 0) goto L081fafd6;
L081fafd0:
    r0 = ext_081fa404(r0, r1, r2, r3);
    goto L081fafca;
L081fafd6:
    r4 = *(uint32_t *)(_frame + 1008);
    r5 = *(uint32_t *)(_frame + 1012);
    r6 = *(uint32_t *)(_frame + 1016);
    lr_ = *(uint32_t *)(_frame + 1020);
    return r0;
    return r0;
}

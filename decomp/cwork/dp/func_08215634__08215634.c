/*
 * func_08215634 — S865 CM4 image, flash 0x08215634, 62 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x08215634  push {r4, r5, lr}
 *   0x08215636  ldr r5, [pc, #0x3c]
 *   0x08215638  ldr r1, [pc, #0x3c]
 *   0x0821563a  ldrb r3, [r5]
 *   0x0821563c  sub sp, #0x1c
 *   0x0821563e  mov r4, r0
 *   0x08215640  str r0, [sp]
 *   0x08215642  movs r2, #2
 *   0x08215644  ldr r0, [pc, #0x34]
 *   0x08215646  bl #0x8309260
 *   0x0821564a  ldrb r3, [r5]
 *   0x0821564c  cmp r3, r4
 *   0x0821564e  beq #0x821566e
 *   0x08215650  ldr r3, [pc, #0x2c]
 *   0x08215652  strb r4, [r5]
 *   0x08215654  ldrb r3, [r3]
 *   0x08215656  cbz r3, #0x821566e
 *   0x08215658  movs r2, #0x10
 *   0x0821565a  movs r1, #0
 *   0x0821565c  add r0, sp, #8
 *   0x0821565e  bl #0x82665c0
 *   0x08215662  add r0, sp, #8
 *   0x08215664  bl #0x82155ec
 *   0x08215668  add r0, sp, #8
 *   0x0821566a  bl #0x828d87c
 *   0x0821566e  add sp, #0x1c
 *   0x08215670  pop {r4, r5, pc}
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082155ec(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082665c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0828d87c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_08215634(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08215634;
L08215634:
    *(uint32_t *)(_frame + 1012) = r4;
    *(uint32_t *)(_frame + 1016) = r5;
    *(uint32_t *)(_frame + 1020) = lr_;
    r5 = 0x14207334u;
    r1 = 0x060789CFu;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5));
    r4 = r0;
    *(volatile uint32_t *)((_frame + 984)) = (uint32_t)r0;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x08339484u;
    r0 = ext_08309260(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5));
    { int64_t _d = (int64_t)(r3) - (r4);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r4)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0821566e;
L08215650:
    r3 = 0x1423315Cu;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5)) = (uint8_t)r4;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3));
    if (r3 == 0) goto L0821566e;
L08215658:
    r2 = 0x00000010u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 984) + 0x00000008u;
    r0 = ext_082665c0(r0, r1, r2, r3);
    r0 = (uint32_t)(uintptr_t)(_frame + 984) + 0x00000008u;
    r0 = ext_082155ec(r0, r1, r2, r3);
    r0 = (uint32_t)(uintptr_t)(_frame + 984) + 0x00000008u;
    r0 = ext_0828d87c(r0, r1, r2, r3);
L0821566e:
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    return r0;
    return r0;
}

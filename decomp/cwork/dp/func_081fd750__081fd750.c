/*
 * func_081fd750 — S865 CM4 image, flash 0x081FD750, 56 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x081fd750  push {r0, r1, r2, r3, r4, r5, r6, lr}
 *   0x081fd752  ldr r5, [pc, #0x34]
 *   0x081fd754  ldr r1, [pc, #0x34]
 *   0x081fd756  ldrb.w r3, [r5, #0x78]
 *   0x081fd75a  ldr r6, [r5, #0x7c]
 *   0x081fd75c  strd r1, r3, [sp, #4]
 *   0x081fd760  ldr r3, [pc, #0x2c]
 *   0x081fd762  str r3, [sp]
 *   0x081fd764  mov r4, r0
 *   0x081fd766  movs r3, #1
 *   0x081fd768  ldr r0, [pc, #0x28]
 *   0x081fd76a  movw r2, #0x155
 *   0x081fd76e  bl #0x8308db0
 *   0x081fd772  ldrb.w r0, [r5, #0x78]
 *   0x081fd776  cbz r0, #0x81fd784
 *   0x081fd778  mov r0, r4
 *   0x081fd77a  mov r3, r6
 *   0x081fd77c  add sp, #0x10
 *   0x081fd77e  pop.w {r4, r5, r6, lr}
 *   0x081fd782  bx r3
 *   0x081fd784  add sp, #0x10
 *   0x081fd786  pop {r4, r5, r6, pc}
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08308db0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_081fd750(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L081fd750;
L081fd750:
    *(uint32_t *)(_frame + 992) = r0;
    *(uint32_t *)(_frame + 996) = r1;
    *(uint32_t *)(_frame + 1000) = r2;
    *(uint32_t *)(_frame + 1004) = r3;
    *(uint32_t *)(_frame + 1008) = r4;
    *(uint32_t *)(_frame + 1012) = r5;
    *(uint32_t *)(_frame + 1016) = r6;
    *(uint32_t *)(_frame + 1020) = lr_;
    r5 = 0x14231E0Cu;
    r1 = 0x0830FADEu;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 120));
    r6 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 124));
    *(volatile uint32_t *)((_frame + 996)) = r1;
    *(volatile uint32_t *)((uint8_t *)((_frame + 996)) + 4) = r3;
    r3 = 0x0830FAC7u;
    *(volatile uint32_t *)((_frame + 992)) = (uint32_t)r3;
    r4 = r0;
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x08338C34u;
    r2 = 0x0155u;
    r0 = ext_08308db0(r0, r1, r2, r3);
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 120));
    if (r0 == 0) goto L081fd784;
L081fd778:
    r0 = r4;
    r3 = r6;
    r4 = *(uint32_t *)(_frame + 1008);
    r5 = *(uint32_t *)(_frame + 1012);
    r6 = *(uint32_t *)(_frame + 1016);
    lr_ = *(uint32_t *)(_frame + 1020);
    return r0;
L081fd784:
    r4 = *(uint32_t *)(_frame + 1008);
    r5 = *(uint32_t *)(_frame + 1012);
    r6 = *(uint32_t *)(_frame + 1016);
    return r0;
    return r0;
}

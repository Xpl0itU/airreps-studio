/*
 * func_08277e0c — S865 CM4 image, flash 0x08277E0C, 82 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x08277e0c  push {r4, r5, r6, lr}
 *   0x08277e0e  ldr r4, [pc, #0x50]
 *   0x08277e10  ldrd r6, r5, [r4, #0x18c]
 *   0x08277e14  cbz r6, #0x8277e18
 *   0x08277e16  cbnz r5, #0x8277e28
 *   0x08277e18  ldr r2, [pc, #0x48]
 *   0x08277e1a  movw r3, #0x1ff
 *   0x08277e1e  add.w r1, r2, #0x4b
 *   0x08277e22  movs r0, #0
 *   0x08277e24  bl #0x81fc7fc
 *   0x08277e28  ldrh.w r3, [r5, #1]
 *   0x08277e2c  ldr r1, [pc, #0x38]
 *   0x08277e2e  ldr r0, [pc, #0x3c]
 *   0x08277e30  movs r2, #1
 *   0x08277e32  bl #0x81fc2e4
 *   0x08277e36  ldr r3, [pc, #0x38]
 *   0x08277e38  ldrh.w r0, [r5, #1]
 *   0x08277e3c  mov r2, r6
 *   0x08277e3e  mov r1, r5
 *   0x08277e40  bl #0x826c668
 *   0x08277e44  cbz r0, #0x8277e56
 *   0x08277e46  ldr r2, [pc, #0x2c]
 *   0x08277e48  mov.w r3, #0x204
 *   0x08277e4c  sub.w r1, r5, #0x13
 *   0x08277e50  movs r0, #0
 *   0x08277e52  bl #0x82824b0
 *   0x08277e56  movs r3, #0
 *   0x08277e58  str.w r3, [r4, #0x190]
 *   0x08277e5c  pop {r4, r5, r6, pc}
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc2e4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fc7fc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0826c668(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082824b0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_08277e0c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08277e0c;
L08277e0c:
    *(uint32_t *)(_frame + 1008) = r4;
    *(uint32_t *)(_frame + 1012) = r5;
    *(uint32_t *)(_frame + 1016) = r6;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = 0x14241518u;
    r6 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 396));
    r5 = *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r4 + 396)) + 4);
    if (r6 == 0) goto L08277e18;
L08277e16:
    if (r5 != 0) goto L08277e28;
L08277e18:
    r2 = 0x060D827Au;
    r3 = 0x01FFu;
    r1 = r2 + 0x0000004Bu;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc7fc(r0, r1, r2, r3);
L08277e28:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 1));
    r1 = 0x0604CA2Cu;
    r0 = 0x0830F803u;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    r3 = 0x08278215u;
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 1));
    r2 = r6;
    r1 = r5;
    r0 = ext_0826c668(r0, r1, r2, r3);
    if (r0 == 0) goto L08277e56;
L08277e46:
    r2 = 0x0832C734u;
    r3 = 0x00000204u;
    r1 = r5 - 0x00000013u;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082824b0(r0, r1, r2, r3);
L08277e56:
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 400)) = (uint32_t)r3;
    r4 = *(uint32_t *)(_frame + 1008);
    r5 = *(uint32_t *)(_frame + 1012);
    r6 = *(uint32_t *)(_frame + 1016);
    return r0;
    return r0;
}

/*
 * func_082956ac — S865 CM4 image, flash 0x082956AC, 102 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x082956ac  push {r4, r5, lr}
 *   0x082956ae  ldr r3, [pc, #0x64]
 *   0x082956b0  ldr r1, [pc, #0x64]
 *   0x082956b2  sub sp, #0x14
 *   0x082956b4  mov r2, r0
 *   0x082956b6  mov r4, r0
 *   0x082956b8  ldr r0, [r3]
 *   0x082956ba  bl #0x8281ef2
 *   0x082956be  str r0, [sp, #0xc]
 *   0x082956c0  bl #0x82832d0
 *   0x082956c4  ldr r3, [sp, #0xc]
 *   0x082956c6  cbnz r3, #0x82956e0
 *   0x082956c8  ldr r1, [pc, #0x50]
 *   0x082956ca  ldr r0, [pc, #0x54]
 *   0x082956cc  str r4, [sp]
 *   0x082956ce  movs r2, #2
 *   0x082956d0  bl #0x81fc310
 *   0x082956d4  bl #0x82832ec
 *   0x082956d8  ldr r4, [pc, #0x48]
 *   0x082956da  mov r0, r4
 *   0x082956dc  add sp, #0x14
 *   0x082956de  pop {r4, r5, pc}
 *   0x082956e0  mov r1, r3
 *   0x082956e2  movs r0, #0xd
 *   0x082956e4  str r3, [sp, #0xc]
 *   0x082956e6  bl #0x8282898
 *   0x082956ea  ldr r3, [sp, #0xc]
 *   0x082956ec  cmp r0, #0
 *   0x082956ee  bne #0x82956c8
 *   0x082956f0  ldr r5, [r3, #4]
 *   0x082956f2  movs r1, #0x15
 *   0x082956f4  mov r0, r5
 *   0x082956f6  bl #0x8275ff8
 *   0x082956fa  ldr r3, [sp, #0xc]
 *   0x082956fc  ldr r1, [pc, #0x28]
 *   0x082956fe  strd r5, r0, [sp]
 *   0x08295702  mov r4, r0
 *   0x08295704  movs r2, #3
 *   0x08295706  ldr r0, [pc, #0x18]
 *   0x08295708  bl #0x81fc310
 *   0x0829570c  bl #0x82832ec
 *   0x08295710  b #0x82956da
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc310(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08275ff8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08281ef2(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08282898(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082832d0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082832ec(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_082956ac(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082956ac;
L082956ac:
    *(uint32_t *)(_frame + 1012) = r4;
    *(uint32_t *)(_frame + 1016) = r5;
    *(uint32_t *)(_frame + 1020) = lr_;
    r3 = 0x1424193Cu;
    r1 = 0x08281EE1u;
    r2 = r0;
    r4 = r0;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    r0 = ext_08281ef2(r0, r1, r2, r3);
    *(volatile uint32_t *)((_frame + 1004)) = (uint32_t)r0;
    r0 = ext_082832d0(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)((_frame + 1004));
    if (r3 != 0) goto L082956e0;
L082956c8:
    r1 = 0x06031600u;
    r0 = 0x0832E2E4u;
    *(volatile uint32_t *)((_frame + 992)) = (uint32_t)r4;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc310(r0, r1, r2, r3);
    r0 = ext_082832ec(r0, r1, r2, r3);
    r4 = 0x03FFFFF1u;
L082956da:
    r0 = r4;
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    return r0;
L082956e0:
    r1 = r3;
    r0 = 0x0000000Du;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 1004)) = (uint32_t)r3;
    r0 = ext_08282898(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)((_frame + 1004));
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082956c8;
L082956f0:
    r5 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 4));
    r1 = 0x00000015u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r5;
    r0 = ext_08275ff8(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)((_frame + 1004));
    r1 = 0x06031598u;
    *(volatile uint32_t *)((_frame + 992)) = r5;
    *(volatile uint32_t *)((uint8_t *)((_frame + 992)) + 4) = r0;
    r4 = r0;
    r2 = 0x00000003u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x0832E2E4u;
    r0 = ext_081fc310(r0, r1, r2, r3);
    r0 = ext_082832ec(r0, r1, r2, r3);
    goto L082956da;
    return r0;
}

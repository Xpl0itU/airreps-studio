/*
 * func_08295e70 — S865 CM4 image, flash 0x08295E70, 54 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x08295e70  push {r4, lr}
 *   0x08295e72  mov r4, r0
 *   0x08295e74  bl #0x82832d0
 *   0x08295e78  cbnz r4, #0x8295e90
 *   0x08295e7a  mov r3, r4
 *   0x08295e7c  ldr r1, [pc, #0x28]
 *   0x08295e7e  ldr r0, [pc, #0x2c]
 *   0x08295e80  movs r2, #1
 *   0x08295e82  bl #0x81fc310
 *   0x08295e86  bl #0x82832ec
 *   0x08295e8a  movs r4, #0
 *   0x08295e8c  mov r0, r4
 *   0x08295e8e  pop {r4, pc}
 *   0x08295e90  mov r1, r4
 *   0x08295e92  movs r0, #0xd
 *   0x08295e94  bl #0x8282898
 *   0x08295e98  cmp r0, #0
 *   0x08295e9a  bne #0x8295e7a
 *   0x08295e9c  ldr r4, [r4, #4]
 *   0x08295e9e  adds r4, #0x23
 *   0x08295ea0  bl #0x82832ec
 *   0x08295ea4  b #0x8295e8c
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc310(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08282898(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082832d0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082832ec(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_08295e70(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08295e70;
L08295e70:
    *(uint32_t *)(_frame + 1016) = r4;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = r0;
    r0 = ext_082832d0(r0, r1, r2, r3);
    if (r4 != 0) goto L08295e90;
L08295e7a:
    r3 = r4;
    r1 = 0x06031044u;
    r0 = 0x0832E2E4u;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc310(r0, r1, r2, r3);
    r0 = ext_082832ec(r0, r1, r2, r3);
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L08295e8c:
    r0 = r4;
    r4 = *(uint32_t *)(_frame + 1016);
    return r0;
L08295e90:
    r1 = r4;
    r0 = 0x0000000Du;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08282898(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08295e7a;
L08295e9c:
    r4 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    { uint64_t _s = (uint64_t)(r4) + (0x00000023u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000023u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    r0 = ext_082832ec(r0, r1, r2, r3);
    goto L08295e8c;
    return r0;
}

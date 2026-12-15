/*
 * func_08295d64 — S865 CM4 image, flash 0x08295D64, 124 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x08295d64  push.w {r0, r1, r2, r4, r5, r6, r7, r8, sb, lr}
 *   0x08295d68  ldr r6, [pc, #0x74]
 *   0x08295d6a  ldr.w sb, [r0, #4]
 *   0x08295d6e  ldrb r7, [r6, #8]
 *   0x08295d70  ldrb r5, [r6, #9]
 *   0x08295d72  mov r4, r0
 *   0x08295d74  mov r8, r1
 *   0x08295d76  bl #0x82832d0
 *   0x08295d7a  mov r1, r4
 *   0x08295d7c  movs r0, #0xd
 *   0x08295d7e  bl #0x8282898
 *   0x08295d82  cbnz r0, #0x8295d8a
 *   0x08295d84  cmp r7, #0x40
 *   0x08295d86  bne #0x8295d8a
 *   0x08295d88  cbz r5, #0x8295da6
 *   0x08295d8a  ldr r1, [pc, #0x58]
 *   0x08295d8c  ldr r0, [pc, #0x58]
 *   0x08295d8e  str r5, [sp]
 *   0x08295d90  mov r3, r7
 *   0x08295d92  movs r2, #2
 *   0x08295d94  bl #0x81fc33c
 *   0x08295d98  bl #0x82832ec
 *   0x08295d9c  ldr r4, [pc, #0x4c]
 *   0x08295d9e  mov r0, r4
 *   0x08295da0  add sp, #0xc
 *   0x08295da2  pop.w {r4, r5, r6, r7, r8, sb, pc}
 *   0x08295da6  movs r1, #1
 *   0x08295da8  mov r0, sb
 *   0x08295daa  strb r1, [r6, #9]
 *   0x08295dac  bl #0x82966b8
 *   0x08295db0  mov r4, r0
 *   0x08295db2  cbz r0, #0x8295dba
 *   0x08295db4  ldr r3, [pc, #0x38]
 *   0x08295db6  cmp r0, r3
 *   0x08295db8  bne #0x8295dca
 *   0x08295dba  ldr r0, [pc, #0x38]
 *   0x08295dbc  movs r2, #6
 *   0x08295dbe  mov r1, r8
 *   0x08295dc0  bl #0x8283798
 *   0x08295dc4  bl #0x82832ec
 *   0x08295dc8  b #0x8295d9e
 *   0x08295dca  ldr r3, [pc, #0x20]
 *   0x08295dcc  str r3, [sp]
 *   0x08295dce  mov r2, r5
 *   0x08295dd0  mov r3, r5
 *   0x08295dd2  add.w r1, sb, #0x23
 *   0x08295dd6  mov r0, r7
 *   0x08295dd8  bl #0x826e2f8
 *   0x08295ddc  strb r5, [r6, #9]
 *   0x08295dde  b #0x8295dc4
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc33c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0826e2f8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08282898(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082832d0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082832ec(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08283798(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082966b8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_08295d64(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08295d64;
L08295d64:
    *(uint32_t *)(_frame + 984) = r0;
    *(uint32_t *)(_frame + 988) = r1;
    *(uint32_t *)(_frame + 992) = r2;
    *(uint32_t *)(_frame + 996) = r4;
    *(uint32_t *)(_frame + 1000) = r5;
    *(uint32_t *)(_frame + 1004) = r6;
    *(uint32_t *)(_frame + 1008) = r7;
    *(uint32_t *)(_frame + 1012) = r8;
    *(uint32_t *)(_frame + 1016) = r9;
    *(uint32_t *)(_frame + 1020) = lr_;
    r6 = 0x1424193Cu;
    r9 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 4));
    r7 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 8));
    r5 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 9));
    r4 = r0;
    r8 = r1;
    r0 = ext_082832d0(r0, r1, r2, r3);
    r1 = r4;
    r0 = 0x0000000Du;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08282898(r0, r1, r2, r3);
    if (r0 != 0) goto L08295d8a;
L08295d84:
    { int64_t _d = (int64_t)(r7) - (0x00000040u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000040u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08295d8a;
L08295d88:
    if (r5 == 0) goto L08295da6;
L08295d8a:
    r1 = 0x0603119Au;
    r0 = 0x0832E2E4u;
    *(volatile uint32_t *)((_frame + 984)) = (uint32_t)r5;
    r3 = r7;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc33c(r0, r1, r2, r3);
    r0 = ext_082832ec(r0, r1, r2, r3);
    r4 = 0x03FFFFF1u;
L08295d9e:
    r0 = r4;
    r4 = *(uint32_t *)(_frame + 996);
    r5 = *(uint32_t *)(_frame + 1000);
    r6 = *(uint32_t *)(_frame + 1004);
    r7 = *(uint32_t *)(_frame + 1008);
    r8 = *(uint32_t *)(_frame + 1012);
    r9 = *(uint32_t *)(_frame + 1016);
    return r0;
L08295da6:
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r9;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 9)) = (uint8_t)r1;
    r0 = ext_082966b8(r0, r1, r2, r3);
    r4 = r0;
    if (r0 == 0) goto L08295dba;
L08295db4:
    r3 = 0x03FFFFF9u;
    { int64_t _d = (int64_t)(r0) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (r3)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08295dca;
L08295dba:
    r0 = 0x14241946u;
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r8;
    r0 = ext_08283798(r0, r1, r2, r3);
L08295dc4:
    r0 = ext_082832ec(r0, r1, r2, r3);
    goto L08295d9e;
L08295dca:
    r3 = 0x03FFFFF1u;
    *(volatile uint32_t *)((_frame + 984)) = (uint32_t)r3;
    r2 = r5;
    r3 = r5;
    r1 = r9 + 0x00000023u;
    r0 = r7;
    r0 = ext_0826e2f8(r0, r1, r2, r3);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 9)) = (uint8_t)r5;
    goto L08295dc4;
    return r0;
}

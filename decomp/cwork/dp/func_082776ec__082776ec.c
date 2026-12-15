/*
 * func_082776ec — S865 CM4 image, flash 0x082776EC, 98 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x082776ec  push {r0, r1, r2, r4, r5, lr}
 *   0x082776ee  mov r4, r0
 *   0x082776f0  bl #0x82832d0
 *   0x082776f4  cbnz r4, #0x827770e
 *   0x082776f6  mov r3, r4
 *   0x082776f8  ldr r1, [pc, #0x54]
 *   0x082776fa  ldr r0, [pc, #0x58]
 *   0x082776fc  ldr r4, [pc, #0x58]
 *   0x082776fe  movs r2, #1
 *   0x08277700  bl #0x81fc33c
 *   0x08277704  bl #0x82832ec
 *   0x08277708  mov r0, r4
 *   0x0827770a  add sp, #0xc
 *   0x0827770c  pop {r4, r5, pc}
 *   0x0827770e  ldrh r0, [r4, #0x16]
 *   0x08277710  bl #0x8275274
 *   0x08277714  cmp r0, r4
 *   0x08277716  mov r5, r0
 *   0x08277718  bne #0x82776f6
 *   0x0827771a  mov r4, r0
 *   0x0827771c  ldr r1, [pc, #0x3c]
 *   0x0827771e  ldrh r3, [r4, #0x16]!
 *   0x08277722  ldr r0, [pc, #0x30]
 *   0x08277724  movs r2, #1
 *   0x08277726  bl #0x81fc2e4
 *   0x0827772a  movw r3, #0x1405
 *   0x0827772e  strh.w r3, [sp]
 *   0x08277732  ldr r2, [pc, #0x2c]
 *   0x08277734  str.w r4, [sp, #3]
 *   0x08277738  movs r3, #2
 *   0x0827773a  mov r1, r5
 *   0x0827773c  mov r0, sp
 *   0x0827773e  strb.w r3, [sp, #2]
 *   0x08277742  bl #0x826bfb0
 *   0x08277746  mov r4, r0
 *   0x08277748  bl #0x82832ec
 *   0x0827774c  b #0x8277708
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc2e4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fc33c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0826bfb0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08275274(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082832d0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082832ec(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_082776ec(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082776ec;
L082776ec:
    *(uint32_t *)(_frame + 1000) = r0;
    *(uint32_t *)(_frame + 1004) = r1;
    *(uint32_t *)(_frame + 1008) = r2;
    *(uint32_t *)(_frame + 1012) = r4;
    *(uint32_t *)(_frame + 1016) = r5;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = r0;
    r0 = ext_082832d0(r0, r1, r2, r3);
    if (r4 != 0) goto L0827770e;
L082776f6:
    r3 = r4;
    r1 = 0x060473ABu;
    r0 = 0x0830F803u;
    r4 = 0x10000004u;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc33c(r0, r1, r2, r3);
    r0 = ext_082832ec(r0, r1, r2, r3);
L08277708:
    r0 = r4;
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    return r0;
L0827770e:
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 22));
    r0 = ext_08275274(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (r4);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (r4)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = r0;
    if (!fZ) goto L082776f6;
L0827771a:
    r4 = r0;
    r1 = 0x06047365u;
    _ea = (uintptr_t)(((uint8_t *)(uintptr_t)r4 + 22));
    r3 = *(volatile uint16_t *)(((uint8_t *)_ea));
    r4 = (uint32_t)_ea;
    r0 = 0x0830F803u;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    r3 = 0x1405u;
    *(volatile uint16_t *)((_frame + 1000)) = (uint16_t)r3;
    r2 = 0x08276C1Du;
    *(volatile uint32_t *)((_frame + 1003)) = (uint32_t)r4;
    r3 = 0x00000002u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r5;
    r0 = (uint32_t)(uintptr_t)(_frame + 1000);
    *(volatile uint8_t *)((_frame + 1002)) = (uint8_t)r3;
    r0 = ext_0826bfb0(r0, r1, r2, r3);
    r4 = r0;
    r0 = ext_082832ec(r0, r1, r2, r3);
    goto L08277708;
    return r0;
}

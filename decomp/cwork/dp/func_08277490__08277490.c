/*
 * func_08277490 — S865 CM4 image, flash 0x08277490, 112 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x08277490  push {r4, r5, r6, lr}
 *   0x08277492  sub sp, #0x18
 *   0x08277494  mov r4, r0
 *   0x08277496  mov r5, r1
 *   0x08277498  bl #0x82832d0
 *   0x0827749c  movw r3, #0x80b
 *   0x082774a0  strh.w r3, [sp, #0x10]
 *   0x082774a4  add r6, sp, #8
 *   0x082774a6  movs r3, #7
 *   0x082774a8  strb.w r3, [sp, #0x12]
 *   0x082774ac  str.w r6, [sp, #0x13]
 *   0x082774b0  cbnz r4, #0x82774f4
 *   0x082774b2  ldr r2, [pc, #0x4c]
 *   0x082774b4  mov.w r3, #0x104
 *   0x082774b8  add.w r1, r2, #0x4b
 *   0x082774bc  movs r0, #0
 *   0x082774be  bl #0x81fc7fc
 *   0x082774c2  ldrh r3, [r4, #0x16]
 *   0x082774c4  ldr r1, [pc, #0x3c]
 *   0x082774c6  ldr r0, [pc, #0x40]
 *   0x082774c8  movs r2, #1
 *   0x082774ca  bl #0x81fc2e4
 *   0x082774ce  add.w r1, r4, #0x23
 *   0x082774d2  movs r2, #6
 *   0x082774d4  mov r0, r6
 *   0x082774d6  bl #0x8283798
 *   0x082774da  ldr r2, [pc, #0x30]
 *   0x082774dc  strb.w r5, [sp, #0xe]
 *   0x082774e0  movs r1, #0
 *   0x082774e2  add r0, sp, #0x10
 *   0x082774e4  bl #0x826bfb0
 *   0x082774e8  str r0, [sp, #4]
 *   0x082774ea  bl #0x82832ec
 *   0x082774ee  ldr r0, [sp, #4]
 *   0x082774f0  add sp, #0x18
 *   0x082774f2  pop {r4, r5, r6, pc}
 *   0x082774f4  ldrh r0, [r4, #0x16]
 *   0x082774f6  bl #0x8275274
 *   0x082774fa  cmp r0, r4
 *   0x082774fc  bne #0x82774b2
 *   0x082774fe  b #0x82774c2
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc2e4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fc7fc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0826bfb0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08275274(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082832d0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082832ec(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08283798(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_08277490(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08277490;
L08277490:
    *(uint32_t *)(_frame + 1008) = r4;
    *(uint32_t *)(_frame + 1012) = r5;
    *(uint32_t *)(_frame + 1016) = r6;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = r0;
    r5 = r1;
    r0 = ext_082832d0(r0, r1, r2, r3);
    r3 = 0x080Bu;
    *(volatile uint16_t *)((_frame + 1000)) = (uint16_t)r3;
    r6 = (uint32_t)(uintptr_t)(_frame + 984) + 0x00000008u;
    r3 = 0x00000007u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)((_frame + 1002)) = (uint8_t)r3;
    *(volatile uint32_t *)((_frame + 1003)) = (uint32_t)r6;
    if (r4 != 0) goto L082774f4;
L082774b2:
    r2 = 0x060D7F29u;
    r3 = 0x00000104u;
    r1 = r2 + 0x0000004Bu;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc7fc(r0, r1, r2, r3);
L082774c2:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 22));
    r1 = 0x0604752Du;
    r0 = 0x0830F803u;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    r1 = r4 + 0x00000023u;
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r6;
    r0 = ext_08283798(r0, r1, r2, r3);
    r2 = 0x08276C1Du;
    *(volatile uint8_t *)((_frame + 998)) = (uint8_t)r5;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 984) + 0x00000010u;
    r0 = ext_0826bfb0(r0, r1, r2, r3);
    *(volatile uint32_t *)((_frame + 988)) = (uint32_t)r0;
    r0 = ext_082832ec(r0, r1, r2, r3);
    r0 = *(volatile uint32_t *)((_frame + 988));
    r4 = *(uint32_t *)(_frame + 1008);
    r5 = *(uint32_t *)(_frame + 1012);
    r6 = *(uint32_t *)(_frame + 1016);
    return r0;
L082774f4:
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 22));
    r0 = ext_08275274(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (r4);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (r4)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082774b2;
L082774fe:
    goto L082774c2;
    return r0;
}

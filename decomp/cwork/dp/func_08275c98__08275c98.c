/*
 * func_08275c98 — S865 CM4 image, flash 0x08275C98, 106 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x08275c98  push {r4, r5, r6, lr}
 *   0x08275c9a  ldr r6, [pc, #0x68]
 *   0x08275c9c  mov r5, r0
 *   0x08275c9e  bl #0x82832d0
 *   0x08275ca2  ldr r1, [pc, #0x64]
 *   0x08275ca4  ldr.w r0, [r6, #0x170]
 *   0x08275ca8  mov r2, r5
 *   0x08275caa  bl #0x8281ef2
 *   0x08275cae  mov r4, r0
 *   0x08275cb0  cbnz r0, #0x8275cfa
 *   0x08275cb2  mov r2, r0
 *   0x08275cb4  ldr r1, [pc, #0x54]
 *   0x08275cb6  ldr r0, [pc, #0x58]
 *   0x08275cb8  bl #0x81fc2e4
 *   0x08275cbc  mov r1, r4
 *   0x08275cbe  mov r0, r5
 *   0x08275cc0  bl #0x8274f34
 *   0x08275cc4  mov r4, r0
 *   0x08275cc6  cbz r0, #0x8275cfa
 *   0x08275cc8  movs r5, #1
 *   0x08275cca  strh r5, [r0, #0x14]
 *   0x08275ccc  strb r5, [r0, #0x19]
 *   0x08275cce  bl #0x82953fc
 *   0x08275cd2  cbnz r0, #0x8275ce4
 *   0x08275cd4  mov r0, r4
 *   0x08275cd6  bl #0x8295434
 *   0x08275cda  cbnz r0, #0x8275ce4
 *   0x08275cdc  strb.w r5, [r6, #0x1c1]
 *   0x08275ce0  bl #0x8271234
 *   0x08275ce4  bl #0x8275c34
 *   0x08275ce8  ldrh r3, [r4, #0x14]
 *   0x08275cea  cmp r3, #5
 *   0x08275cec  bne #0x8275cfa
 *   0x08275cee  movs r5, #0
 *   0x08275cf0  strh r5, [r4, #0x14]
 *   0x08275cf2  mov r0, r4
 *   0x08275cf4  bl #0x827502c
 *   0x08275cf8  mov r4, r5
 *   0x08275cfa  bl #0x82832ec
 *   0x08275cfe  mov r0, r4
 *   0x08275d00  pop {r4, r5, r6, pc}
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc2e4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08271234(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08274f34(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0827502c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08275c34(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08281ef2(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082832d0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082832ec(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082953fc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08295434(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_08275c98(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08275c98;
L08275c98:
    *(uint32_t *)(_frame + 1008) = r4;
    *(uint32_t *)(_frame + 1012) = r5;
    *(uint32_t *)(_frame + 1016) = r6;
    *(uint32_t *)(_frame + 1020) = lr_;
    r6 = 0x14241518u;
    r5 = r0;
    r0 = ext_082832d0(r0, r1, r2, r3);
    r1 = 0x08274F21u;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 368));
    r2 = r5;
    r0 = ext_08281ef2(r0, r1, r2, r3);
    r4 = r0;
    if (r0 != 0) goto L08275cfa;
L08275cb2:
    r2 = r0;
    r1 = 0x0604C32Eu;
    r0 = 0x0830F803u;
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    r1 = r4;
    r0 = r5;
    r0 = ext_08274f34(r0, r1, r2, r3);
    r4 = r0;
    if (r0 == 0) goto L08275cfa;
L08275cc8:
    r5 = 0x00000001u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0 + 20)) = (uint16_t)r5;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 25)) = (uint8_t)r5;
    r0 = ext_082953fc(r0, r1, r2, r3);
    if (r0 != 0) goto L08275ce4;
L08275cd4:
    r0 = r4;
    r0 = ext_08295434(r0, r1, r2, r3);
    if (r0 != 0) goto L08275ce4;
L08275cdc:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 449)) = (uint8_t)r5;
    r0 = ext_08271234(r0, r1, r2, r3);
L08275ce4:
    r0 = ext_08275c34(r0, r1, r2, r3);
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 20));
    { int64_t _d = (int64_t)(r3) - (0x00000005u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000005u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08275cfa;
L08275cee:
    r5 = 0x00000000u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 20)) = (uint16_t)r5;
    r0 = r4;
    r0 = ext_0827502c(r0, r1, r2, r3);
    r4 = r5;
L08275cfa:
    r0 = ext_082832ec(r0, r1, r2, r3);
    r0 = r4;
    r4 = *(uint32_t *)(_frame + 1008);
    r5 = *(uint32_t *)(_frame + 1012);
    r6 = *(uint32_t *)(_frame + 1016);
    return r0;
    return r0;
}

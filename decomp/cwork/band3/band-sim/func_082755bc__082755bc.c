/*
 * func_082755bc — S865 CM4 image, flash 0x082755BC, 144 bytes.
 * GENERATED candidate (tools/gen_band.py, sim backend:
 * register-file simulation) from the original:
 *   0x082755bc  push {r4, r5, lr}
 *   0x082755be  sub sp, #0x1c
 *   0x082755c0  ldrb r2, [r0, #6]
 *   0x082755c2  ldr r3, [r0]
 *   0x082755c4  strb.w r2, [sp, #0x12]
 *   0x082755c8  ldrb r2, [r0, #8]
 *   0x082755ca  strb.w r2, [sp, #0x13]
 *   0x082755ce  adds r3, #0x23
 *   0x082755d0  ldrb r2, [r0, #9]
 *   0x082755d2  str r3, [sp, #0xc]
 *   0x082755d4  mov r5, r0
 *   0x082755d6  ldrh r3, [r0, #4]
 *   0x082755d8  strb.w r2, [sp, #0x14]
 *   0x082755dc  ldr r0, [pc, #0x6c]
 *   0x082755de  str r1, [sp]
 *   0x082755e0  mov r4, r1
 *   0x082755e2  movs r2, #2
 *   0x082755e4  ldr r1, [pc, #0x68]
 *   0x082755e6  strh.w r3, [sp, #0x10]
 *   0x082755ea  bl #0x81fc2e4
 *   0x082755ee  bl #0x8296ef8
 *   0x082755f2  cbnz r0, #0x8275642
 *   0x082755f4  cmp r4, #1
 *   0x082755f6  bne #0x8275626
 *   0x082755f8  ldr r0, [r5]
 *   0x082755fa  strb.w r4, [sp, #8]
 *   0x082755fe  add r1, sp, #8
 *   0x08275600  bl #0x82754a0
 *   0x08275604  add r1, sp, #0xc
 *   0x08275606  movs r2, #0
 *   0x08275608  mov r0, r4
 *   0x0827560a  bl #0x828aed0
 *   0x0827560e  add r1, sp, #0xc
 *   0x08275610  movs r2, #0
 *   0x08275612  mov r0, r4
 *   0x08275614  bl #0x828d0dc
 *   0x08275618  movs r2, #0
 *   0x0827561a  add r1, sp, #0xc
 *   0x0827561c  mov r0, r4
 *   0x0827561e  bl #0x8295b50
 *   0x08275622  add sp, #0x1c
 *   0x08275624  pop {r4, r5, pc}
 *   0x08275626  cmp r4, #3
 *   0x08275628  bne #0x8275646
 *   0x0827562a  strb.w r0, [sp, #8]
 *   0x0827562e  add r1, sp, #8
 *   0x08275630  ldr r0, [r5]
 *   0x08275632  bl #0x82754a0
 *   0x08275636  movs r2, #0xc
 *   0x08275638  movs r1, #0
 *   0x0827563a  mov r0, r5
 *   0x0827563c  bl #0x828380c
 *   0x08275640  b #0x8275604
 *   0x08275642  cmp r4, #3
 *   0x08275644  beq #0x8275636
 *   0x08275646  cmp r4, #6
 *   0x08275648  bne #0x8275604
 *   0x0827564a  b #0x8275636
 * Proof decides: this file converts nothing until ae2_probe.py
 * records C-byte or C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc2e4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082754a0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0828380c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0828aed0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0828d0dc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08295b50(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08296ef8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_082755bc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082755bc;
L082755bc:
    *(uint32_t *)(_frame + 1012) = r4;
    *(uint32_t *)(_frame + 1016) = r5;
    *(uint32_t *)(_frame + 1020) = lr_;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 6));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0));
    *(volatile uint8_t *)((_frame + 1002)) = (uint8_t)r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 8));
    *(volatile uint8_t *)((_frame + 1003)) = (uint8_t)r2;
    { uint64_t _s = (uint64_t)(r3) + (0x00000023u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000023u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 9));
    *(volatile uint32_t *)((_frame + 996)) = (uint32_t)r3;
    r5 = r0;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0 + 4));
    *(volatile uint8_t *)((_frame + 1004)) = (uint8_t)r2;
    r0 = 0x0830F803u;
    *(volatile uint32_t *)((_frame + 984)) = (uint32_t)r1;
    r4 = r1;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x0604BC98u;
    *(volatile uint16_t *)((_frame + 1000)) = (uint16_t)r3;
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    r0 = ext_08296ef8(r0, r1, r2, r3);
    if (r0 != 0) goto L08275642;
L082755f4:
    { int64_t _d = (int64_t)(r4) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000001u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08275626;
L082755f8:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5));
    *(volatile uint8_t *)((_frame + 992)) = (uint8_t)r4;
    r1 = (uint32_t)(uintptr_t)(_frame + 984) + 0x00000008u;
    r0 = ext_082754a0(r0, r1, r2, r3);
L08275604:
    r1 = (uint32_t)(uintptr_t)(_frame + 984) + 0x0000000Cu;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r4;
    r0 = ext_0828aed0(r0, r1, r2, r3);
    r1 = (uint32_t)(uintptr_t)(_frame + 984) + 0x0000000Cu;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r4;
    r0 = ext_0828d0dc(r0, r1, r2, r3);
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (uint32_t)(uintptr_t)(_frame + 984) + 0x0000000Cu;
    r0 = r4;
    r0 = ext_08295b50(r0, r1, r2, r3);
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    return r0;
L08275626:
    { int64_t _d = (int64_t)(r4) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000003u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08275646;
L0827562a:
    *(volatile uint8_t *)((_frame + 992)) = (uint8_t)r0;
    r1 = (uint32_t)(uintptr_t)(_frame + 984) + 0x00000008u;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5));
    r0 = ext_082754a0(r0, r1, r2, r3);
L08275636:
    r2 = 0x0000000Cu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r5;
    r0 = ext_0828380c(r0, r1, r2, r3);
    goto L08275604;
L08275642:
    { int64_t _d = (int64_t)(r4) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000003u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08275636;
L08275646:
    { int64_t _d = (int64_t)(r4) - (0x00000006u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000006u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08275604;
L0827564a:
    goto L08275636;
    return r0;
}

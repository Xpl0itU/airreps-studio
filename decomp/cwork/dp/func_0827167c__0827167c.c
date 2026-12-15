/*
 * func_0827167c — S865 CM4 image, flash 0x0827167C, 110 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x0827167c  push {r3, r4, r5, r6, r7, lr}
 *   0x0827167e  ldr r5, [pc, #0x6c]
 *   0x08271680  mov r4, r5
 *   0x08271682  add.w r7, r5, #0x30
 *   0x08271686  ldr r6, [r5, #0x30]
 *   0x08271688  cbnz r6, #0x82716d0
 *   0x0827168a  ldr.w r1, [r5, #0x130]
 *   0x0827168e  cbz r1, #0x82716a0
 *   0x08271690  ldr r2, [pc, #0x5c]
 *   0x08271692  movw r3, #0x197
 *   0x08271696  mov r0, r6
 *   0x08271698  bl #0x82824b0
 *   0x0827169c  str.w r6, [r5, #0x130]
 *   0x082716a0  ldr.w r1, [r4, #0x124]
 *   0x082716a4  cbz r1, #0x82716bc
 *   0x082716a6  ldrb.w r0, [r4, #0x15c]
 *   0x082716aa  cbnz r0, #0x82716e2
 *   0x082716ac  ldr r2, [pc, #0x40]
 *   0x082716ae  movw r3, #0x19d
 *   0x082716b2  bl #0x82824b0
 *   0x082716b6  movs r3, #0
 *   0x082716b8  str.w r3, [r4, #0x124]
 *   0x082716bc  ldr.w r3, [r4, #0x128]
 *   0x082716c0  cbz r3, #0x82716ce
 *   0x082716c2  ldr r0, [pc, #0x30]
 *   0x082716c4  bl #0x8274398
 *   0x082716c8  movs r3, #0
 *   0x082716ca  str.w r3, [r4, #0x128]
 *   0x082716ce  pop {r3, r4, r5, r6, r7, pc}
 *   0x082716d0  movs r1, #0
 *   0x082716d2  mov r0, r7
 *   0x082716d4  bl #0x8281eba
 *   0x082716d8  cmp r0, #0
 *   0x082716da  beq #0x8271686
 *   0x082716dc  bl #0x827161c
 *   0x082716e0  b #0x8271686
 *   0x082716e2  ldr r0, [pc, #0x14]
 *   0x082716e4  bl #0x8274398
 *   0x082716e8  b #0x82716b6
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0827161c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08274398(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08281eba(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082824b0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_0827167c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0827167c;
L0827167c:
    *(uint32_t *)(_frame + 1000) = r3;
    *(uint32_t *)(_frame + 1004) = r4;
    *(uint32_t *)(_frame + 1008) = r5;
    *(uint32_t *)(_frame + 1012) = r6;
    *(uint32_t *)(_frame + 1016) = r7;
    *(uint32_t *)(_frame + 1020) = lr_;
    r5 = 0x14241518u;
    r4 = r5;
    r7 = r5 + 0x00000030u;
L08271686:
    r6 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 48));
    if (r6 != 0) goto L082716d0;
L0827168a:
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 304));
    if (r1 == 0) goto L082716a0;
L08271690:
    r2 = 0x0832C36Cu;
    r3 = 0x0197u;
    r0 = r6;
    r0 = ext_082824b0(r0, r1, r2, r3);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 304)) = (uint32_t)r6;
L082716a0:
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 292));
    if (r1 == 0) goto L082716bc;
L082716a6:
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 348));
    if (r0 != 0) goto L082716e2;
L082716ac:
    r2 = 0x0832C36Cu;
    r3 = 0x019Du;
    r0 = ext_082824b0(r0, r1, r2, r3);
L082716b6:
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 292)) = (uint32_t)r3;
L082716bc:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 296));
    if (r3 == 0) goto L082716ce;
L082716c2:
    r0 = 0x14241640u;
    r0 = ext_08274398(r0, r1, r2, r3);
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 296)) = (uint32_t)r3;
L082716ce:
    r3 = *(uint32_t *)(_frame + 1000);
    r4 = *(uint32_t *)(_frame + 1004);
    r5 = *(uint32_t *)(_frame + 1008);
    r6 = *(uint32_t *)(_frame + 1012);
    r7 = *(uint32_t *)(_frame + 1016);
    return r0;
L082716d0:
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r7;
    r0 = ext_08281eba(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08271686;
L082716dc:
    r0 = ext_0827161c(r0, r1, r2, r3);
    goto L08271686;
L082716e2:
    r0 = 0x1424163Cu;
    r0 = ext_08274398(r0, r1, r2, r3);
    goto L082716b6;
    return r0;
}

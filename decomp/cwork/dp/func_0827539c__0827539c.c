/*
 * func_0827539c — S865 CM4 image, flash 0x0827539C, 54 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x0827539c  push {r3, r4, r5, lr}
 *   0x0827539e  mov r4, r0
 *   0x082753a0  bl #0x82832d0
 *   0x082753a4  ldr r3, [pc, #0x2c]
 *   0x082753a6  ldr r5, [pc, #0x30]
 *   0x082753a8  ldr r3, [r3]
 *   0x082753aa  str r4, [r5]
 *   0x082753ac  cmp r3, #1
 *   0x082753ae  bne #0x82753ca
 *   0x082753b0  ldr r0, [pc, #0x28]
 *   0x082753b2  bl #0x8282c98
 *   0x082753b6  cbz r0, #0x82753ca
 *   0x082753b8  ldr r0, [pc, #0x20]
 *   0x082753ba  bl #0x8282b50
 *   0x082753be  ldr r3, [pc, #0x20]
 *   0x082753c0  ldr r2, [r5]
 *   0x082753c2  ldr r0, [pc, #0x18]
 *   0x082753c4  movs r1, #0
 *   0x082753c6  bl #0x8282cb4
 *   0x082753ca  bl #0x82832ec
 *   0x082753ce  movs r0, #0
 *   0x082753d0  pop {r3, r4, r5, pc}
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08282b50(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08282c98(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08282cb4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082832d0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082832ec(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_0827539c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0827539c;
L0827539c:
    *(uint32_t *)(_frame + 1008) = r3;
    *(uint32_t *)(_frame + 1012) = r4;
    *(uint32_t *)(_frame + 1016) = r5;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = r0;
    r0 = ext_082832d0(r0, r1, r2, r3);
    r3 = 0x1424142Cu;
    r5 = 0x142086B0u;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5)) = (uint32_t)r4;
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082753ca;
L082753b0:
    r0 = 0x1000FFFFu;
    r0 = ext_08282c98(r0, r1, r2, r3);
    if (r0 == 0) goto L082753ca;
L082753b8:
    r0 = 0x1000FFFFu;
    r0 = ext_08282b50(r0, r1, r2, r3);
    r3 = 0x08274F8Du;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5));
    r0 = 0x1000FFFFu;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08282cb4(r0, r1, r2, r3);
L082753ca:
    r0 = ext_082832ec(r0, r1, r2, r3);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = *(uint32_t *)(_frame + 1008);
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    return r0;
    return r0;
}

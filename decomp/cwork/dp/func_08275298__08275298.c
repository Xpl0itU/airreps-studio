/*
 * func_08275298 — S865 CM4 image, flash 0x08275298, 36 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x08275298  push {r3, r4, r5, lr}
 *   0x0827529a  mov r5, r0
 *   0x0827529c  bl #0x82832d0
 *   0x082752a0  cbnz r5, #0x82752ac
 *   0x082752a2  movs r4, #0
 *   0x082752a4  bl #0x82832ec
 *   0x082752a8  mov r0, r4
 *   0x082752aa  pop {r3, r4, r5, pc}
 *   0x082752ac  ldrh r0, [r5, #0x16]
 *   0x082752ae  bl #0x8275274
 *   0x082752b2  cmp r0, r5
 *   0x082752b4  mov r4, r0
 *   0x082752b6  bne #0x82752a2
 *   0x082752b8  adds r4, #0x23
 *   0x082752ba  b #0x82752a4
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08275274(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082832d0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082832ec(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_08275298(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08275298;
L08275298:
    *(uint32_t *)(_frame + 1008) = r3;
    *(uint32_t *)(_frame + 1012) = r4;
    *(uint32_t *)(_frame + 1016) = r5;
    *(uint32_t *)(_frame + 1020) = lr_;
    r5 = r0;
    r0 = ext_082832d0(r0, r1, r2, r3);
    if (r5 != 0) goto L082752ac;
L082752a2:
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082752a4:
    r0 = ext_082832ec(r0, r1, r2, r3);
    r0 = r4;
    r3 = *(uint32_t *)(_frame + 1008);
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    return r0;
L082752ac:
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 22));
    r0 = ext_08275274(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (r5);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (r5)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = r0;
    if (!fZ) goto L082752a2;
L082752b8:
    { uint64_t _s = (uint64_t)(r4) + (0x00000023u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000023u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    goto L082752a4;
    return r0;
}

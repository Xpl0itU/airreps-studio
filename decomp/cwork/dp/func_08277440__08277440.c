/*
 * func_08277440 — S865 CM4 image, flash 0x08277440, 58 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x08277440  push {r3, r4, r5, lr}
 *   0x08277442  mov r4, r0
 *   0x08277444  mov r5, r1
 *   0x08277446  bl #0x82832d0
 *   0x0827744a  cbnz r4, #0x8277454
 *   0x0827744c  bl #0x82832ec
 *   0x08277450  ldr r0, [pc, #0x28]
 *   0x08277452  pop {r3, r4, r5, pc}
 *   0x08277454  ldrh r0, [r4, #0x16]
 *   0x08277456  bl #0x8275274
 *   0x0827745a  cmp r0, r4
 *   0x0827745c  bne #0x827744c
 *   0x0827745e  cmp r5, #0
 *   0x08277460  beq #0x827744c
 *   0x08277462  ldrsh.w r3, [r0, #0x14]
 *   0x08277466  cmp r3, #0
 *   0x08277468  bge #0x827744c
 *   0x0827746a  ldrb r3, [r0, #0x18]
 *   0x0827746c  bic r3, r3, #0x7c
 *   0x08277470  strb r3, [r5]
 *   0x08277472  bl #0x82832ec
 *   0x08277476  movs r0, #0
 *   0x08277478  b #0x8277452
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08275274(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082832d0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082832ec(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_08277440(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08277440;
L08277440:
    *(uint32_t *)(_frame + 1008) = r3;
    *(uint32_t *)(_frame + 1012) = r4;
    *(uint32_t *)(_frame + 1016) = r5;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = r0;
    r5 = r1;
    r0 = ext_082832d0(r0, r1, r2, r3);
    if (r4 != 0) goto L08277454;
L0827744c:
    r0 = ext_082832ec(r0, r1, r2, r3);
    r0 = 0x10000004u;
L08277452:
    r3 = *(uint32_t *)(_frame + 1008);
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    return r0;
L08277454:
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 22));
    r0 = ext_08275274(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (r4);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (r4)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0827744c;
L0827745e:
    { int64_t _d = (int64_t)(r5) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000000u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0827744c;
L08277462:
    r3 = (uint32_t)(int32_t)(*(volatile int16_t *)(((uint8_t *)(uintptr_t)r0 + 20)));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fN == fV)) goto L0827744c;
L0827746a:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 24));
    r3 = (r3 & ~0x0000007Cu);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5)) = (uint8_t)r3;
    r0 = ext_082832ec(r0, r1, r2, r3);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08277452;
    return r0;
}

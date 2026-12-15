/*
 * func_08281eba — S865 CM4 image, flash 0x08281EBA, 38 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x08281eba  mov r3, r0
 *   0x08281ebc  ldr r0, [r0]
 *   0x08281ebe  cbz r0, #0x8281eda
 *   0x08281ec0  cmp r1, #1
 *   0x08281ec2  bne #0x8281ecc
 *   0x08281ec4  mov r2, r0
 *   0x08281ec6  ldr r0, [r0]
 *   0x08281ec8  cbnz r0, #0x8281edc
 *   0x08281eca  mov r0, r2
 *   0x08281ecc  ldr r2, [r0]
 *   0x08281ece  str r2, [r3]
 *   0x08281ed0  movs r3, #0
 *   0x08281ed2  strb r3, [r0]
 *   0x08281ed4  strb r3, [r0, #1]
 *   0x08281ed6  strb r3, [r0, #2]
 *   0x08281ed8  strb r3, [r0, #3]
 *   0x08281eda  bx lr
 *   0x08281edc  mov r3, r2
 *   0x08281ede  b #0x8281ec4
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t func_08281eba(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08281eba;
L08281eba:
    r3 = r0;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0));
    if (r0 == 0) goto L08281eda;
L08281ec0:
    { int64_t _d = (int64_t)(r1) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000001u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08281ecc;
L08281ec4:
    r2 = r0;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0));
    if (r0 != 0) goto L08281edc;
L08281eca:
    r0 = r2;
L08281ecc:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3)) = (uint32_t)r2;
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0)) = (uint8_t)r3;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 1)) = (uint8_t)r3;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 2)) = (uint8_t)r3;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 3)) = (uint8_t)r3;
L08281eda:
    return r0;
L08281edc:
    r3 = r2;
    goto L08281ec4;
    return r0;
}

/*
 * func_081e30ac — S865 CM4 image, flash 0x081E30AC, 16 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x081e30ac  cbz r1, #0x81e30b6
 *   0x081e30ae  ldr r3, [r0, #4]
 *   0x081e30b0  ldr r0, [r0, #0xc]
 *   0x081e30b2  subs r0, r3, r0
 *   0x081e30b4  bx lr
 *   0x081e30b6  ldr r3, [r0, #0x20]
 *   0x081e30b8  ldr r0, [r0, #0x28]
 *   0x081e30ba  b #0x81e30b2
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t func_081e30ac(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L081e30ac;
L081e30ac:
    if (r1 == 0) goto L081e30b6;
L081e30ae:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 4));
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 12));
L081e30b2:
    { int64_t _d = (int64_t)(r3) - (r0);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r0)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    return r0;
L081e30b6:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 32));
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 40));
    goto L081e30b2;
    return r0;
}

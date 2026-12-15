/*
 * func_081e998a — S865 CM4 image, flash 0x081E998A, 14 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x081e998a  ldr r3, [r0, #8]
 *   0x081e998c  movs r0, #0
 *   0x081e998e  cbnz r3, #0x81e9992
 *   0x081e9990  bx lr
 *   0x081e9992  ldr r3, [r3, #8]
 *   0x081e9994  adds r0, #1
 *   0x081e9996  b #0x81e998e
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t func_081e998a(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L081e998a;
L081e998a:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 8));
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L081e998e:
    if (r3 != 0) goto L081e9992;
L081e9990:
    return r0;
L081e9992:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 8));
    { uint64_t _s = (uint64_t)(r0) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    goto L081e998e;
    return r0;
}

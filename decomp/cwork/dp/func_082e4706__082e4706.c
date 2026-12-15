/*
 * func_082e4706 — S865 CM4 image, flash 0x082E4706, 26 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x082e4706  ldr r3, [r1, #0x44]
 *   0x082e4708  cbz r3, #0x82e4718
 *   0x082e470a  mov r2, r3
 *   0x082e470c  cmp r2, r0
 *   0x082e470e  beq #0x82e471c
 *   0x082e4710  ldr.w r2, [r2, #0x238]
 *   0x082e4714  cmp r3, r2
 *   0x082e4716  bne #0x82e470c
 *   0x082e4718  movs r0, #0
 *   0x082e471a  bx lr
 *   0x082e471c  movs r0, #1
 *   0x082e471e  bx lr
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t func_082e4706(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082e4706;
L082e4706:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 68));
    if (r3 == 0) goto L082e4718;
L082e470a:
    r2 = r3;
L082e470c:
    { int64_t _d = (int64_t)(r2) - (r0);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r0)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082e471c;
L082e4710:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 568));
    { int64_t _d = (int64_t)(r3) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r2)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082e470c;
L082e4718:
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    return r0;
L082e471c:
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    return r0;
    return r0;
}

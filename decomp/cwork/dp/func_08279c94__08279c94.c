/*
 * func_08279c94 — S865 CM4 image, flash 0x08279C94, 26 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x08279c94  mov r2, r0
 *   0x08279c96  cbz r0, #0x8279cac
 *   0x08279c98  movs r0, #0
 *   0x08279c9a  cbz r0, #0x8279c9e
 *   0x08279c9c  bx lr
 *   0x08279c9e  ldrb.w r3, [r2, #0x37]
 *   0x08279ca2  adds r3, #1
 *   0x08279ca4  uxtb r0, r3
 *   0x08279ca6  strb.w r0, [r2, #0x37]
 *   0x08279caa  b #0x8279c9a
 *   0x08279cac  bx lr
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t func_08279c94(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08279c94;
L08279c94:
    r2 = r0;
    if (r0 == 0) goto L08279cac;
L08279c98:
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L08279c9a:
    if (r0 == 0) goto L08279c9e;
L08279c9c:
    return r0;
L08279c9e:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 55));
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r0 = r3 & 0xFFu;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 55)) = (uint8_t)r0;
    goto L08279c9a;
L08279cac:
    return r0;
    return r0;
}

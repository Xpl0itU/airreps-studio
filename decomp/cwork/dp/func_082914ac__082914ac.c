/*
 * func_082914ac — S865 CM4 image, flash 0x082914AC, 12 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x082914ac  cbnz r1, #0x82914b4
 *   0x082914ae  movs r1, #0x17
 *   0x082914b0  b.w #0x827a440
 *   0x082914b4  movs r1, #0x1b
 *   0x082914b6  b #0x82914b0
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t func_082914ac(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082914ac;
L082914ac:
    if (r1 != 0) goto L082914b4;
L082914ae:
    r1 = 0x00000017u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082914b0:
    return r0;
L082914b4:
    r1 = 0x0000001Bu;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082914b0;
    return r0;
}

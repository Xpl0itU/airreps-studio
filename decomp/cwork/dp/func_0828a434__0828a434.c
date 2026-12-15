/*
 * func_0828a434 — S865 CM4 image, flash 0x0828A434, 10 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x0828a434  movs r4, #0
 *   0x0828a436  mov r0, r4
 *   0x0828a438  add sp, #0xd4
 *   0x0828a43a  pop.w {r4, r5, r6, r7, r8, sb, pc}
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t func_0828a434(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0828a434;
L0828a434:
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r4;
    r4 = *(uint32_t *)(_frame + 1236);
    r5 = *(uint32_t *)(_frame + 1240);
    r6 = *(uint32_t *)(_frame + 1244);
    r7 = *(uint32_t *)(_frame + 1248);
    r8 = *(uint32_t *)(_frame + 1252);
    r9 = *(uint32_t *)(_frame + 1256);
    return r0;
    return r0;
}

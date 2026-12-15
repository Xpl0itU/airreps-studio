/*
 * func_08281a08 — S865 CM4 image, flash 0x08281A08, 24 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x08281a08  push {r3, lr}
 *   0x08281a0a  mov r2, r1
 *   0x08281a0c  ldr r1, [pc, #0x10]
 *   0x08281a0e  bl #0x8281ef2
 *   0x08281a12  cbz r0, #0x8281a1e
 *   0x08281a14  pop.w {r3, lr}
 *   0x08281a18  movs r1, #0
 *   0x08281a1a  b.w #0x8281eba
 *   0x08281a1e  pop {r3, pc}
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08281ef2(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_08281a08(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08281a08;
L08281a08:
    *(uint32_t *)(_frame + 1016) = r3;
    *(uint32_t *)(_frame + 1020) = lr_;
    r2 = r1;
    r1 = 0x08281EE9u;
    r0 = ext_08281ef2(r0, r1, r2, r3);
    if (r0 == 0) goto L08281a1e;
L08281a14:
    r3 = *(uint32_t *)(_frame + 1016);
    lr_ = *(uint32_t *)(_frame + 1020);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    return r0;
L08281a1e:
    r3 = *(uint32_t *)(_frame + 1016);
    return r0;
    return r0;
}

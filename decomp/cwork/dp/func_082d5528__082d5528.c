/*
 * func_082d5528 — S865 CM4 image, flash 0x082D5528, 26 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x082d5528  push {r3, lr}
 *   0x082d552a  ldr r1, [pc, #0x18]
 *   0x082d552c  movs r2, #0
 *   0x082d552e  movs r0, #1
 *   0x082d5530  bl #0x81fd344
 *   0x082d5534  ldr r1, [pc, #0x10]
 *   0x082d5536  ldr r0, [pc, #0x14]
 *   0x082d5538  movs r2, #0xa6
 *   0x082d553a  bl #0x8267dd4
 *   0x082d553e  movs r0, #0
 *   0x082d5540  pop {r3, pc}
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fd344(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08267dd4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_082d5528(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082d5528;
L082d5528:
    *(uint32_t *)(_frame + 1016) = r3;
    *(uint32_t *)(_frame + 1020) = lr_;
    r1 = 0x08330EBAu;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fd344(r0, r1, r2, r3);
    r1 = 0x08330EFDu;
    r0 = 0x0832E881u;
    r2 = 0x000000A6u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08267dd4(r0, r1, r2, r3);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = *(uint32_t *)(_frame + 1016);
    return r0;
    return r0;
}

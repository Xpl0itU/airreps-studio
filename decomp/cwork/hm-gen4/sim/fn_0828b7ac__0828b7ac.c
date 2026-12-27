/*
 * fn_0828b7ac — S865 CM4 image, flash 0x0828B7AC, 1122 bytes.
 * GENERATED candidate (tools/gen_band.py, sim backend) from
 * the original:
 *   0x0828b7ac  movs r1, #0
 *   0x0828b7ae  cmp r3, #0xa
 *   0x0828b7b0  str r4, [sp, #0x70]
 *   0x0828b7b2  str r1, [sp, #0x74]
 *   0x0828b7b4  bne #0x828b720
 *   0x0828b7b6  add r2, sp, #0x70
 *   0x0828b7b8  ldr r0, [pc, #0x234]
 *   0x0828b7ba  bl #0x81fd558
 *   0x0828b7be  b #0x828b720
 * Proof decides: this file converts nothing until the ae2_probe
 * ladder records C-byte or C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fd558(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_0828b7ac(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    int fpN = 0, fpZ = 0, fpC = 0, fpV = 0;
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + 1024; _p++) *_p = 0;
    (void)_frame; (void)lr_;
    goto L0828b7ac;
L0828b7ac:
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { int64_t _d = (int64_t)(r3) - (0x0000000Au);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x0000000Au)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 1136)) = (uint32_t)r4;
    *(volatile uint32_t *)((_frame + 1140)) = (uint32_t)r1;
    if (!fZ) return r0;
L0828b7b6:
    r2 = (uint32_t)(uintptr_t)(_frame + 1024) + 0x00000070u;
    r0 = 0x30000019u;
    r0 = ext_081fd558(r0, r1, r2, r3);
    return r0;
    return r0;
}

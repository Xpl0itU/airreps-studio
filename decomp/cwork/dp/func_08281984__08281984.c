/*
 * func_08281984 — S865 CM4 image, flash 0x08281984, 30 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x08281984  push {r4, lr}
 *   0x08281986  ldr r4, [pc, #0x1c]
 *   0x08281988  mov r3, r0
 *   0x0828198a  mov r0, r4
 *   0x0828198c  ldr r4, [r4]
 *   0x0828198e  cbz r4, #0x828199e
 *   0x08281990  ldrh r2, [r4, #4]
 *   0x08281992  cmp r2, r3
 *   0x08281994  bne #0x828198a
 *   0x08281996  cbz r1, #0x828199e
 *   0x08281998  movs r1, #0
 *   0x0828199a  bl #0x8281eba
 *   0x0828199e  mov r0, r4
 *   0x082819a0  pop {r4, pc}
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08281eba(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_08281984(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08281984;
L08281984:
    *(uint32_t *)(_frame + 1016) = r4;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = 0x14241548u;
    r3 = r0;
L0828198a:
    r0 = r4;
    r4 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4));
    if (r4 == 0) goto L0828199e;
L08281990:
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    { int64_t _d = (int64_t)(r2) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r3)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0828198a;
L08281996:
    if (r1 == 0) goto L0828199e;
L08281998:
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08281eba(r0, r1, r2, r3);
L0828199e:
    r0 = r4;
    r4 = *(uint32_t *)(_frame + 1016);
    return r0;
    return r0;
}

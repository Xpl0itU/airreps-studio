/*
 * func_08274ef8 — S865 CM4 image, flash 0x08274EF8, 34 bytes.
 * GENERATED candidate (tools/gen_band.py, sim backend:
 * register-file simulation) from the original:
 *   0x08274ef8  ldr r3, [pc, #0x20]
 *   0x08274efa  ldrh.w r2, [r3, #0x178]
 *   0x08274efe  cmp r2, r0
 *   0x08274f00  beq #0x8274f14
 *   0x08274f02  ldrh.w r2, [r3, #0x184]
 *   0x08274f06  add.w r3, r3, #0x180
 *   0x08274f0a  cmp r2, r0
 *   0x08274f0c  ite eq
 *   0x08274f0e  mov r0, r3
 *   0x08274f10  movs r0, #0
 *   0x08274f12  bx lr
 *   0x08274f14  add.w r0, r3, #0x174
 *   0x08274f18  bx lr
 * Proof decides: this file converts nothing until ae2_probe.py
 * records C-byte or C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t func_08274ef8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    int _itfN = 0, _itfZ = 0, _itfC = 0, _itfV = 0;
    uint8_t _frame[2048];
    (void)_frame; (void)lr_;
    goto L08274ef8;
L08274ef8:
    r3 = 0x14241518u;
    r2 = *(uint16_t *)(((uint8_t *)(uintptr_t)r3 + 376));
    { int64_t _d = (int64_t)(r2) - (r0);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r0)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08274f14;
L08274f02:
    r2 = *(uint16_t *)(((uint8_t *)(uintptr_t)r3 + 388));
    r3 = r3 + 0x00000180u;
    { int64_t _d = (int64_t)(r2) - (r0);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r0)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    _itfN = fN; _itfZ = fZ; _itfC = fC; _itfV = fV;
    if (_itfZ) {
        r0 = r3;
    }
    if (!_itfZ) {
        r0 = 0x00000000u;
        _res = r0;
        fN = (int)(_res >> 31); fZ = (_res == 0);
    }
    return r0;
L08274f14:
    r0 = r3 + 0x00000174u;
    return r0;
    return r0;
}

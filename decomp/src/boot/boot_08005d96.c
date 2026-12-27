/*
 * boot_08005d96 — boot region, flash 0x08005D96, entry of shared-body
 * unit span [0x08005D96, 0x08005DC6).
 * GENERATED candidate (Task HO, gen_band.py sim backend with the
 * descent floor at the unit base) from the original:
 *   0x08005d96  push {r0, r1, r2, lr}
 *   0x08005d98  movs r2, #2
 *   0x08005d9a  strh.w r0, [sp, #6]
 *   0x08005d9e  add.w r1, sp, #6
 *   0x08005da2  movs r0, #1
 *   0x08005da4  bl #0x8005564
 *   0x08005da8  cmp r0, #0xfc
 *   0x08005daa  bne #0x8005dc0
 *   0x08005dac  movs r0, #1
 *   0x08005dae  bl #0x8005780
 *   0x08005db2  cbnz r0, #0x8005dc0
 *   0x08005db4  movs r2, #2
 *   0x08005db6  add.w r1, sp, #6
 *   0x08005dba  movs r0, #1
 *   0x08005dbc  bl #0x8005564
 *   0x08005dc0  add sp, #0xc
 *   0x08005dc2  ldr pc, [sp], #4
 * Proof decides: this file converts nothing until
 * bootregion_probe.py records C-semantic for the entry.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08005564(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08005780(uint32_t, uint32_t, uint32_t, uint32_t);
__attribute__((section(".text.func_08005d96"), used))
uint32_t boot_08005d96(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08005d96;
L08005d96:
    *(uint32_t *)(_frame + 1008) = r0;
    *(uint32_t *)(_frame + 1012) = r1;
    *(uint32_t *)(_frame + 1016) = r2;
    *(uint32_t *)(_frame + 1020) = lr_;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)((_frame + 1014)) = (uint16_t)r0;
    r1 = (uint32_t)(uintptr_t)(_frame + 1008) + 0x00000006u;
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08005564(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x000000FCu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x000000FCu)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08005dc0;
L08005dac:
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08005780(r0, r1, r2, r3);
    if (r0 != 0) goto L08005dc0;
L08005db4:
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (uint32_t)(uintptr_t)(_frame + 1008) + 0x00000006u;
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08005564(r0, r1, r2, r3);
L08005dc0:
    return r0; /* ldr pc, [sp..] */
    return r0;
}

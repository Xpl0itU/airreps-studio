/*
 * boot_08005954 — boot region, flash 0x08005954, entry of shared-body
 * unit span [0x08005954, 0x08005984).
 * GENERATED candidate (Task HO, gen_band.py sim backend with the
 * descent floor at the unit base) from the original:
 *   0x08005954  push {r0, r1, r2, lr}
 *   0x08005956  movw r3, #0x12f
 *   0x0800595a  movs r2, #2
 *   0x0800595c  add r1, sp, #4
 *   0x0800595e  movs r0, #0x10
 *   0x08005960  strh.w r3, [sp, #4]
 *   0x08005964  bl #0x8005564
 *   0x08005968  cmp r0, #0xfc
 *   0x0800596a  bne #0x800597e
 *   0x0800596c  movs r0, #0x10
 *   0x0800596e  bl #0x8005780
 *   0x08005972  cbnz r0, #0x800597e
 *   0x08005974  movs r2, #2
 *   0x08005976  add r1, sp, #4
 *   0x08005978  movs r0, #0x10
 *   0x0800597a  bl #0x8005564
 *   0x0800597e  add sp, #0xc
 *   0x08005980  ldr pc, [sp], #4
 * Proof decides: this file converts nothing until
 * bootregion_probe.py records C-semantic for the entry.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08005564(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08005780(uint32_t, uint32_t, uint32_t, uint32_t);
__attribute__((section(".text.func_08005954"), used))
uint32_t boot_08005954(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08005954;
L08005954:
    *(uint32_t *)(_frame + 1008) = r0;
    *(uint32_t *)(_frame + 1012) = r1;
    *(uint32_t *)(_frame + 1016) = r2;
    *(uint32_t *)(_frame + 1020) = lr_;
    r3 = 0x012Fu;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (uint32_t)(uintptr_t)(_frame + 1008) + 0x00000004u;
    r0 = 0x00000010u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)((_frame + 1012)) = (uint16_t)r3;
    r0 = ext_08005564(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x000000FCu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x000000FCu)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0800597e;
L0800596c:
    r0 = 0x00000010u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08005780(r0, r1, r2, r3);
    if (r0 != 0) goto L0800597e;
L08005974:
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (uint32_t)(uintptr_t)(_frame + 1008) + 0x00000004u;
    r0 = 0x00000010u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08005564(r0, r1, r2, r3);
L0800597e:
    return r0; /* ldr pc, [sp..] */
    return r0;
}

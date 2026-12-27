/*
 * boot_0800406c — boot region, flash 0x0800406C, entry of shared-body
 * unit span [0x0800406C, 0x080040A4).
 * GENERATED candidate (Task HO, gen_band.py sim backend with the
 * descent floor at the unit base) from the original:
 *   0x0800406c  push {r0, r1, r2, lr}
 *   0x0800406e  add r0, sp, #4
 *   0x08004070  bl #0x800b818
 *   0x08004074  ldr r3, [pc, #0x28]
 *   0x08004076  ldrsb.w r2, [r3, #0x19e]
 *   0x0800407a  cmp r2, #1
 *   0x0800407c  bne #0x800408e
 *   0x0800407e  ldr r0, [sp, #4]
 *   0x08004080  bl #0x800b808
 *   0x08004084  mvn r0, #0x63
 *   0x08004088  add sp, #0xc
 *   0x0800408a  ldr pc, [sp], #4
 *   0x0800408e  movs r2, #1
 *   0x08004090  ldr r0, [sp, #4]
 *   0x08004092  strb.w r2, [r3, #0x19e]
 *   0x08004096  bl #0x800b808
 *   0x0800409a  movs r0, #0
 *   0x0800409c  b #0x8004088
 * Proof decides: this file converts nothing until
 * bootregion_probe.py records C-semantic for the entry.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0800b808(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0800b818(uint32_t, uint32_t, uint32_t, uint32_t);
__attribute__((section(".text.func_0800406c"), used))
uint32_t boot_0800406c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0800406c;
L0800406c:
    *(uint32_t *)(_frame + 1008) = r0;
    *(uint32_t *)(_frame + 1012) = r1;
    *(uint32_t *)(_frame + 1016) = r2;
    *(uint32_t *)(_frame + 1020) = lr_;
    r0 = (uint32_t)(uintptr_t)(_frame + 1008) + 0x00000004u;
    r0 = ext_0800b818(r0, r1, r2, r3);
    r3 = 0x04015000u;
    r2 = (uint32_t)(int32_t)(*(volatile int8_t *)(((uint8_t *)(uintptr_t)r3 + 414)));
    { int64_t _d = (int64_t)(r2) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000001u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0800408e;
L0800407e:
    r0 = *(volatile uint32_t *)((_frame + 1012));
    r0 = ext_0800b808(r0, r1, r2, r3);
    r0 = ~0x00000063u;
L08004088:
    return r0; /* ldr pc, [sp..] */
L0800408e:
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = *(volatile uint32_t *)((_frame + 1012));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 414)) = (uint8_t)r2;
    r0 = ext_0800b808(r0, r1, r2, r3);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08004088;
    return r0;
}

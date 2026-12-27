/*
 * boot_0800b16c — boot region, flash 0x0800B16C, entry of shared-body
 * unit span [0x0800B16C, 0x0800B1AC).
 * GENERATED candidate (Task HO, gen_band.py sim backend with the
 * descent floor at the unit base) from the original:
 *   0x0800b16c  push {r3, r4, r5, lr}
 *   0x0800b16e  ldr r3, [r0]
 *   0x0800b170  ldr r2, [r0, #0x14]
 *   0x0800b172  mvns r3, r3
 *   0x0800b174  cmp r2, r3
 *   0x0800b176  mov r4, r0
 *   0x0800b178  beq #0x800b17c
 *   0x0800b17a  b #0x800b17a
 *   0x0800b17c  bl #0x800a348
 *   0x0800b180  mov r5, r0
 *   0x0800b182  mov r0, r4
 *   0x0800b184  bl #0x800a400
 *   0x0800b188  ldr.w r3, [r4, #0xb0]
 *   0x0800b18c  mov r0, r4
 *   0x0800b18e  ldrb r1, [r3, #0x18]
 *   0x0800b190  bl #0x800a3d0
 *   0x0800b194  mov r0, r5
 *   0x0800b196  bl #0x800b7b8
 *   0x0800b19a  movs r1, #0
 *   0x0800b19c  mov r0, r4
 *   0x0800b19e  bl #0x800aff8
 *   0x0800b1a2  adds r0, #0x79
 *   0x0800b1a4  beq #0x800b19a
 *   0x0800b1a6  movs r0, #0
 *   0x0800b1a8  pop {r3, r4, r5, pc}
 * Proof decides: this file converts nothing until
 * bootregion_probe.py records C-semantic for the entry.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0800a348(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0800a3d0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0800a400(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0800aff8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0800b7b8(uint32_t, uint32_t, uint32_t, uint32_t);
__attribute__((section(".text.func_0800b16c"), used))
uint32_t boot_0800b16c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0800b16c;
L0800b16c:
    *(uint32_t *)(_frame + 1008) = r3;
    *(uint32_t *)(_frame + 1012) = r4;
    *(uint32_t *)(_frame + 1016) = r5;
    *(uint32_t *)(_frame + 1020) = lr_;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 20));
    r3 = ~r3;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { int64_t _d = (int64_t)(r2) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r3)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = r0;
    if (fZ) goto L0800b17c;
L0800b17a:
    goto L0800b17a;
L0800b17c:
    r0 = ext_0800a348(r0, r1, r2, r3);
    r5 = r0;
    r0 = r4;
    r0 = ext_0800a400(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 176));
    r0 = r4;
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 24));
    r0 = ext_0800a3d0(r0, r1, r2, r3);
    r0 = r5;
    r0 = ext_0800b7b8(r0, r1, r2, r3);
L0800b19a:
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r4;
    r0 = ext_0800aff8(r0, r1, r2, r3);
    { uint64_t _s = (uint64_t)(r0) + (0x00000079u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000079u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    if (fZ) goto L0800b19a;
L0800b1a6:
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = *(uint32_t *)(_frame + 1008);
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    return r0;
    return r0;
}

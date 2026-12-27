/*
 * boot_0800b8d4 — boot region, flash 0x0800B8D4, entry of shared-body
 * unit span [0x0800B8D4, 0x0800B910).
 * GENERATED candidate (Task HO, gen_band.py sim backend with the
 * descent floor at the unit base) from the original:
 *   0x0800b8d4  push {r4, r5, r6, lr}
 *   0x0800b8d6  ldr r6, [pc, #0x30]
 *   0x0800b8d8  ldr r4, [pc, #0x30]
 *   0x0800b8da  ldrb r3, [r6, #1]
 *   0x0800b8dc  cmp r3, #1
 *   0x0800b8de  mov r5, r0
 *   0x0800b8e0  beq #0x800b8f4
 *   0x0800b8e2  bl #0x800b8c0
 *   0x0800b8e6  movs r3, #0xc
 *   0x0800b8e8  str r3, [r4, #8]
 *   0x0800b8ea  movw r3, #0x301
 *   0x0800b8ee  str r3, [r4]
 *   0x0800b8f0  movs r3, #1
 *   0x0800b8f2  strb r3, [r6, #1]
 *   0x0800b8f4  ldr r2, [r4, #0x18]
 *   0x0800b8f6  movs r3, #0
 *   0x0800b8f8  cmp r5, r3
 *   0x0800b8fa  bhs #0x800b900
 *   0x0800b8fc  movs r0, #0
 *   0x0800b8fe  pop {r4, r5, r6, pc}
 *   0x0800b900  ldr r3, [r4, #0x18]
 *   0x0800b902  subs r3, r3, r2
 *   0x0800b904  b #0x800b8f8
 * Proof decides: this file converts nothing until
 * bootregion_probe.py records C-semantic for the entry.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0800b8c0(uint32_t, uint32_t, uint32_t, uint32_t);
__attribute__((section(".text.func_0800b8d4"), used))
uint32_t boot_0800b8d4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0800b8d4;
L0800b8d4:
    *(uint32_t *)(_frame + 1008) = r4;
    *(uint32_t *)(_frame + 1012) = r5;
    *(uint32_t *)(_frame + 1016) = r6;
    *(uint32_t *)(_frame + 1020) = lr_;
    r6 = 0x04021D30u;
    r4 = 0xA2130200u;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 1));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = r0;
    if (fZ) goto L0800b8f4;
L0800b8e2:
    r0 = ext_0800b8c0(r0, r1, r2, r3);
    r3 = 0x0000000Cu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 8)) = (uint32_t)r3;
    r3 = 0x0301u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4)) = (uint32_t)r3;
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 1)) = (uint8_t)r3;
L0800b8f4:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 24));
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0800b8f8:
    { int64_t _d = (int64_t)(r5) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (r3)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fC) goto L0800b900;
L0800b8fc:
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = *(uint32_t *)(_frame + 1008);
    r5 = *(uint32_t *)(_frame + 1012);
    r6 = *(uint32_t *)(_frame + 1016);
    return r0;
L0800b900:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 24));
    { int64_t _d = (int64_t)(r3) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r2)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    goto L0800b8f8;
    return r0;
}

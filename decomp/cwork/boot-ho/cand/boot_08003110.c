/*
 * boot_08003110 — boot region, flash 0x08003110, entry of shared-body
 * unit span [0x08003110, 0x08003174).
 * GENERATED candidate (Task HO, gen_band.py sim backend with the
 * descent floor at the unit base) from the original:
 *   0x08003110  push {r4, lr}
 *   0x08003112  ldr r3, [pc, #0x5c]
 *   0x08003114  ldr.w r2, [r3, #0xac]
 *   0x08003118  movs r1, #2
 *   0x0800311a  strb r1, [r2, #1]
 *   0x0800311c  movs r0, #1
 *   0x0800311e  movs r1, #0x80
 *   0x08003120  movs r4, #0x3c
 *   0x08003122  strb r1, [r2, #2]
 *   0x08003124  strb r1, [r2, #3]
 *   0x08003126  strb r0, [r2]
 *   0x08003128  strb r1, [r2, #5]
 *   0x0800312a  strb r4, [r2, #4]
 *   0x0800312c  ldr.w r2, [r3, #0xb0]
 *   0x08003130  movs r1, #0x9f
 *   0x08003132  strb r1, [r2, #0xa]
 *   0x08003134  ldr.w r1, [r3, #0xb0]
 *   0x08003138  movs r2, #0x35
 *   0x0800313a  strb r2, [r1, #0xf]
 *   0x0800313c  ldr.w r1, [r3, #0xb0]
 *   0x08003140  strb r2, [r1, #0xd]
 *   0x08003142  ldr.w r2, [r3, #0xb0]
 *   0x08003146  movs r1, #5
 *   0x08003148  strb r1, [r2, #0xb]
 *   0x0800314a  ldr.w r2, [r3, #0xb0]
 *   0x0800314e  strb r0, [r2, #0xc]
 *   0x08003150  ldr.w r2, [r3, #0xb0]
 *   0x08003154  movs r1, #0x75
 *   0x08003156  strb r1, [r2, #2]
 *   0x08003158  ldr.w r2, [r3, #0xb0]
 *   0x0800315c  movs r1, #0x7a
 *   0x0800315e  strb r1, [r2, #3]
 *   0x08003160  movs r0, #0
 *   0x08003162  movs r2, #0x1e
 *   0x08003164  strb.w r2, [r3, #0xc0]
 *   0x08003168  str.w r0, [r3, #0xd4]
 *   0x0800316c  pop {r4, pc}
 * Proof decides: this file converts nothing until
 * bootregion_probe.py records C-semantic for the entry.
 */
#include <stdint.h>
#include <stddef.h>

__attribute__((section(".text.func_08003110"), used))
uint32_t boot_08003110(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08003110;
L08003110:
    *(uint32_t *)(_frame + 1016) = r4;
    *(uint32_t *)(_frame + 1020) = lr_;
    r3 = 0x04015000u;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 172));
    r1 = 0x00000002u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 1)) = (uint8_t)r1;
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000080u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = 0x0000003Cu;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 2)) = (uint8_t)r1;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 3)) = (uint8_t)r1;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2)) = (uint8_t)r0;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 5)) = (uint8_t)r1;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 4)) = (uint8_t)r4;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 176));
    r1 = 0x0000009Fu;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 10)) = (uint8_t)r1;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 176));
    r2 = 0x00000035u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + 15)) = (uint8_t)r2;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 176));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + 13)) = (uint8_t)r2;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 176));
    r1 = 0x00000005u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 11)) = (uint8_t)r1;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 176));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 12)) = (uint8_t)r0;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 176));
    r1 = 0x00000075u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 2)) = (uint8_t)r1;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 176));
    r1 = 0x0000007Au;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 3)) = (uint8_t)r1;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x0000001Eu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 192)) = (uint8_t)r2;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 212)) = (uint32_t)r0;
    r4 = *(uint32_t *)(_frame + 1016);
    return r0;
    return r0;
}

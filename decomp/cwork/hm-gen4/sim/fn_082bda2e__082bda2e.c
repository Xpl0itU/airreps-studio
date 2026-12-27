/*
 * fn_082bda2e — S865 CM4 image, flash 0x082BDA2E, 624 bytes.
 * GENERATED candidate (tools/gen_band.py, sim backend) from
 * the original:
 *   0x082bda2e  ldrb.w r2, [r6, #0xce]
 *   0x082bda32  cbnz r2, #0x82bda46
 *   0x082bda34  ldrb r3, [r6, #5]
 *   0x082bda36  str r3, [sp]
 *   0x082bda38  mov r1, r5
 *   0x082bda3a  movs r3, #9
 *   0x082bda3c  mov r0, r8
 *   0x082bda3e  bl #0x82d31c8
 *   0x082bda42  movs r3, #0x10
 *   0x082bda44  b #0x82bd90e
 *   0x082bda46  strb.w r2, [r6, #0xc0]
 *   0x082bda4a  movs r3, #0x16
 *   0x082bda4c  b #0x82bd836
 * Proof decides: this file converts nothing until the ae2_probe
 * ladder records C-byte or C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082d31c8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082bda2e(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082bda2e;
L082bda2e:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 206));
    if (r2 != 0) goto L082bda46;
L082bda34:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 5));
    *(volatile uint32_t *)((_frame + 1024)) = (uint32_t)r3;
    r1 = r5;
    r3 = 0x00000009u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r8;
    r0 = ext_082d31c8(r0, r1, r2, r3);
    r3 = 0x00000010u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    return r0;
L082bda46:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 192)) = (uint8_t)r2;
    r3 = 0x00000016u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    return r0;
    return r0;
}

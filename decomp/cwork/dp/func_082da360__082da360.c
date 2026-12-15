/*
 * func_082da360 — S865 CM4 image, flash 0x082DA360, 106 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x082da360  ldr r3, [pc, #0x68]
 *   0x082da362  ldr r0, [pc, #0x6c]
 *   0x082da364  push {r4, r5, r6, r7, lr}
 *   0x082da366  movs r4, #0x33
 *   0x082da368  movs r2, #0
 *   0x082da36a  movs r1, #0x14
 *   0x082da36c  strb r4, [r3, #0x10]
 *   0x082da36e  movs r5, #2
 *   0x082da370  movs r4, #8
 *   0x082da372  movs r6, #0x2f
 *   0x082da374  movs r7, #3
 *   0x082da376  strb r1, [r3]
 *   0x082da378  strb r1, [r3, #0x12]
 *   0x082da37a  strb r4, [r3, #0x16]
 *   0x082da37c  strb r2, [r3, #1]
 *   0x082da37e  strb r2, [r3, #0x13]
 *   0x082da380  strb r2, [r3, #0x11]
 *   0x082da382  strb r2, [r3, #9]
 *   0x082da384  strb r2, [r3, #8]
 *   0x082da386  strb r5, [r3, #0xc]
 *   0x082da388  strb r6, [r3, #0x14]
 *   0x082da38a  strb r2, [r3, #0x15]
 *   0x082da38c  strb r2, [r3, #0x17]
 *   0x082da38e  strb r7, [r3, #0x18]
 *   0x082da390  strb r6, [r3, #0x1a]
 *   0x082da392  strb r2, [r3, #0x1b]
 *   0x082da394  str.w r3, [r0, #0x2e0]
 *   0x082da398  ldr r3, [pc, #0x38]
 *   0x082da39a  str.w r2, [r0, #0x2b8]
 *   0x082da39e  strb r1, [r3]
 *   0x082da3a0  strb r1, [r3, #0x12]
 *   0x082da3a2  movs r1, #0x16
 *   0x082da3a4  strb r1, [r3, #0x10]
 *   0x082da3a6  strb r4, [r3, #0x16]
 *   0x082da3a8  movs r1, #0x12
 *   0x082da3aa  movs r4, #0x17
 *   0x082da3ac  strb r2, [r3, #1]
 *   0x082da3ae  strb r2, [r3, #0x13]
 *   0x082da3b0  strb r2, [r3, #0x11]
 *   0x082da3b2  strb r2, [r3, #9]
 *   0x082da3b4  strb r2, [r3, #8]
 *   0x082da3b6  strb r5, [r3, #0xc]
 *   0x082da3b8  strb r1, [r3, #0x14]
 *   0x082da3ba  strb r2, [r3, #0x15]
 *   0x082da3bc  strb r2, [r3, #0x17]
 *   0x082da3be  strb r4, [r3, #0x18]
 *   0x082da3c0  strb r1, [r3, #0x1a]
 *   0x082da3c2  strb r2, [r3, #0x1b]
 *   0x082da3c4  str.w r3, [r0, #0x2e4]
 *   0x082da3c8  pop {r4, r5, r6, r7, pc}
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t func_082da360(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082da360;
L082da360:
    r3 = 0x042984C8u;
    r0 = 0x04025B98u;
    *(uint32_t *)(_frame + 1004) = r4;
    *(uint32_t *)(_frame + 1008) = r5;
    *(uint32_t *)(_frame + 1012) = r6;
    *(uint32_t *)(_frame + 1016) = r7;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = 0x00000033u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000014u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 16)) = (uint8_t)r4;
    r5 = 0x00000002u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = 0x00000008u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = 0x0000002Fu;
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = 0x00000003u;
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3)) = (uint8_t)r1;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 18)) = (uint8_t)r1;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 22)) = (uint8_t)r4;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 1)) = (uint8_t)r2;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 19)) = (uint8_t)r2;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 17)) = (uint8_t)r2;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 9)) = (uint8_t)r2;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 8)) = (uint8_t)r2;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 12)) = (uint8_t)r5;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 20)) = (uint8_t)r6;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 21)) = (uint8_t)r2;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 23)) = (uint8_t)r2;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 24)) = (uint8_t)r7;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 26)) = (uint8_t)r6;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 27)) = (uint8_t)r2;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 736)) = (uint32_t)r3;
    r3 = 0x04298510u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 696)) = (uint32_t)r2;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3)) = (uint8_t)r1;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 18)) = (uint8_t)r1;
    r1 = 0x00000016u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 16)) = (uint8_t)r1;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 22)) = (uint8_t)r4;
    r1 = 0x00000012u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = 0x00000017u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 1)) = (uint8_t)r2;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 19)) = (uint8_t)r2;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 17)) = (uint8_t)r2;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 9)) = (uint8_t)r2;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 8)) = (uint8_t)r2;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 12)) = (uint8_t)r5;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 20)) = (uint8_t)r1;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 21)) = (uint8_t)r2;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 23)) = (uint8_t)r2;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 24)) = (uint8_t)r4;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 26)) = (uint8_t)r1;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 27)) = (uint8_t)r2;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 740)) = (uint32_t)r3;
    r4 = *(uint32_t *)(_frame + 1004);
    r5 = *(uint32_t *)(_frame + 1008);
    r6 = *(uint32_t *)(_frame + 1012);
    r7 = *(uint32_t *)(_frame + 1016);
    return r0;
    return r0;
}

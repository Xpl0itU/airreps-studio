/*
 * func_082717c8 — S865 CM4 image, flash 0x082717C8, 126 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x082717c8  push {r0, r1, r4, r5, r6, lr}
 *   0x082717ca  ldr r5, [pc, #0x7c]
 *   0x082717cc  bl #0x82832d0
 *   0x082717d0  ldr r3, [r5]
 *   0x082717d2  ldr r1, [pc, #0x78]
 *   0x082717d4  ldr r0, [pc, #0x78]
 *   0x082717d6  movs r2, #1
 *   0x082717d8  bl #0x81fc2e4
 *   0x082717dc  ldr r6, [r5]
 *   0x082717de  cmp r6, #1
 *   0x082717e0  beq #0x82717ec
 *   0x082717e2  bl #0x82832ec
 *   0x082717e6  ldr r0, [pc, #0x6c]
 *   0x082717e8  add sp, #8
 *   0x082717ea  pop {r4, r5, r6, pc}
 *   0x082717ec  movs r3, #2
 *   0x082717ee  str r3, [r5]
 *   0x082717f0  bl #0x827167c
 *   0x082717f4  bl #0x8275ee0
 *   0x082717f8  bl #0x8273e20
 *   0x082717fc  bl #0x8297290
 *   0x08271800  mov r4, r0
 *   0x08271802  cbz r0, #0x8271832
 *   0x08271804  movs r1, #0
 *   0x08271806  movw r3, #0xc03
 *   0x0827180a  ldr r2, [pc, #0x4c]
 *   0x0827180c  strh.w r3, [sp]
 *   0x08271810  mov r0, sp
 *   0x08271812  strb.w r1, [sp, #2]
 *   0x08271816  strb.w r1, [sp, #3]
 *   0x0827181a  strb.w r1, [sp, #4]
 *   0x0827181e  strb.w r1, [sp, #5]
 *   0x08271822  strb.w r1, [sp, #6]
 *   0x08271826  bl #0x826bfb0
 *   0x0827182a  bl #0x82832ec
 *   0x0827182e  movs r0, #0
 *   0x08271830  b #0x82717e8
 *   0x08271832  bl #0x8283310
 *   0x08271836  mov r1, r4
 *   0x08271838  mov r0, r6
 *   0x0827183a  str r4, [r5]
 *   0x0827183c  bl #0x827117c
 *   0x08271840  bl #0x8283398
 *   0x08271844  b #0x827182a
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc2e4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0826bfb0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0827117c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0827167c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08273e20(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08275ee0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082832d0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082832ec(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08283310(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08283398(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08297290(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_082717c8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082717c8;
L082717c8:
    *(uint32_t *)(_frame + 1000) = r0;
    *(uint32_t *)(_frame + 1004) = r1;
    *(uint32_t *)(_frame + 1008) = r4;
    *(uint32_t *)(_frame + 1012) = r5;
    *(uint32_t *)(_frame + 1016) = r6;
    *(uint32_t *)(_frame + 1020) = lr_;
    r5 = 0x1424142Cu;
    r0 = ext_082832d0(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5));
    r1 = 0x0604AB35u;
    r0 = 0x0830F803u;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    r6 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5));
    { int64_t _d = (int64_t)(r6) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000001u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082717ec;
L082717e2:
    r0 = ext_082832ec(r0, r1, r2, r3);
    r0 = 0x03FFFFF1u;
L082717e8:
    r4 = *(uint32_t *)(_frame + 1008);
    r5 = *(uint32_t *)(_frame + 1012);
    r6 = *(uint32_t *)(_frame + 1016);
    return r0;
L082717ec:
    r3 = 0x00000002u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5)) = (uint32_t)r3;
    r0 = ext_0827167c(r0, r1, r2, r3);
    r0 = ext_08275ee0(r0, r1, r2, r3);
    r0 = ext_08273e20(r0, r1, r2, r3);
    r0 = ext_08297290(r0, r1, r2, r3);
    r4 = r0;
    if (r0 == 0) goto L08271832;
L08271804:
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = 0x0C03u;
    r2 = 0x0827212Du;
    *(volatile uint16_t *)((_frame + 1000)) = (uint16_t)r3;
    r0 = (uint32_t)(uintptr_t)(_frame + 1000);
    *(volatile uint8_t *)((_frame + 1002)) = (uint8_t)r1;
    *(volatile uint8_t *)((_frame + 1003)) = (uint8_t)r1;
    *(volatile uint8_t *)((_frame + 1004)) = (uint8_t)r1;
    *(volatile uint8_t *)((_frame + 1005)) = (uint8_t)r1;
    *(volatile uint8_t *)((_frame + 1006)) = (uint8_t)r1;
    r0 = ext_0826bfb0(r0, r1, r2, r3);
L0827182a:
    r0 = ext_082832ec(r0, r1, r2, r3);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082717e8;
L08271832:
    r0 = ext_08283310(r0, r1, r2, r3);
    r1 = r4;
    r0 = r6;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5)) = (uint32_t)r4;
    r0 = ext_0827117c(r0, r1, r2, r3);
    r0 = ext_08283398(r0, r1, r2, r3);
    goto L0827182a;
    return r0;
}

/*
 * func_082953b0 — S865 CM4 image, flash 0x082953B0, 52 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x082953b0  push {r4, lr}
 *   0x082953b2  ldr r1, [pc, #0x30]
 *   0x082953b4  movs r2, #0x66
 *   0x082953b6  movs r0, #0xd
 *   0x082953b8  bl #0x82828f4
 *   0x082953bc  ldr r1, [pc, #0x28]
 *   0x082953be  mov r4, r0
 *   0x082953c0  mov r3, r0
 *   0x082953c2  movs r2, #1
 *   0x082953c4  ldr r0, [pc, #0x24]
 *   0x082953c6  bl #0x81fc310
 *   0x082953ca  cbz r4, #0x82953e0
 *   0x082953cc  movs r2, #0x14
 *   0x082953ce  movs r1, #0
 *   0x082953d0  mov r0, r4
 *   0x082953d2  bl #0x828380c
 *   0x082953d6  ldrb r3, [r4, #0xf]
 *   0x082953d8  movs r2, #7
 *   0x082953da  bfi r3, r2, #0, #4
 *   0x082953de  strb r3, [r4, #0xf]
 *   0x082953e0  mov r0, r4
 *   0x082953e2  pop {r4, pc}
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc310(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082828f4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0828380c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_082953b0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082953b0;
L082953b0:
    *(uint32_t *)(_frame + 1016) = r4;
    *(uint32_t *)(_frame + 1020) = lr_;
    r1 = 0x0832E2EEu;
    r2 = 0x00000066u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x0000000Du;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082828f4(r0, r1, r2, r3);
    r1 = 0x060319C7u;
    r4 = r0;
    r3 = r0;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x0832E2E4u;
    r0 = ext_081fc310(r0, r1, r2, r3);
    if (r4 == 0) goto L082953e0;
L082953cc:
    r2 = 0x00000014u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r4;
    r0 = ext_0828380c(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 15));
    r2 = 0x00000007u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = (r3 & ~0x0000000Fu) | ((r2 << 0) & 0x0000000Fu);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 15)) = (uint8_t)r3;
L082953e0:
    r0 = r4;
    r4 = *(uint32_t *)(_frame + 1016);
    return r0;
    return r0;
}

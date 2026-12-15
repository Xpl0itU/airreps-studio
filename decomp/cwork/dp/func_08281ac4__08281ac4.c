/*
 * func_08281ac4 — S865 CM4 image, flash 0x08281AC4, 40 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x08281ac4  push {r4, lr}
 *   0x08281ac6  add.w r4, r0, #0x13
 *   0x08281aca  ldr r2, [pc, #0x20]
 *   0x08281acc  mov.w r3, #0x13e
 *   0x08281ad0  mov r1, r4
 *   0x08281ad2  movs r0, #1
 *   0x08281ad4  bl #0x82822e4
 *   0x08281ad8  cbz r0, #0x8281aea
 *   0x08281ada  movs r3, #1
 *   0x08281adc  movs r2, #0
 *   0x08281ade  strh r4, [r0, #4]
 *   0x08281ae0  strb r3, [r0, #0x10]
 *   0x08281ae2  strb r2, [r0, #6]
 *   0x08281ae4  strb r2, [r0, #7]
 *   0x08281ae6  strb r3, [r0, #0x11]
 *   0x08281ae8  adds r0, #0x13
 *   0x08281aea  pop {r4, pc}
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082822e4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_08281ac4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08281ac4;
L08281ac4:
    *(uint32_t *)(_frame + 1016) = r4;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = r0 + 0x00000013u;
    r2 = 0x0832D055u;
    r3 = 0x0000013Eu;
    r1 = r4;
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082822e4(r0, r1, r2, r3);
    if (r0 == 0) goto L08281aea;
L08281ada:
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0 + 4)) = (uint16_t)r4;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 16)) = (uint8_t)r3;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 6)) = (uint8_t)r2;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 7)) = (uint8_t)r2;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 17)) = (uint8_t)r3;
    { uint64_t _s = (uint64_t)(r0) + (0x00000013u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000013u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
L08281aea:
    r4 = *(uint32_t *)(_frame + 1016);
    return r0;
    return r0;
}

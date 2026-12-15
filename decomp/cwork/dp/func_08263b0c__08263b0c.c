/*
 * func_08263b0c — S865 CM4 image, flash 0x08263B0C, 70 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x08263b0c  push {r0, r1, r4, r5, r6, lr}
 *   0x08263b0e  ldr r4, [pc, #0x44]
 *   0x08263b10  ldrb r3, [r4]
 *   0x08263b12  cmp r3, #0xff
 *   0x08263b14  beq #0x8263b20
 *   0x08263b16  movs r3, #0
 *   0x08263b18  strb r3, [r4]
 *   0x08263b1a  movs r0, #0
 *   0x08263b1c  add sp, #8
 *   0x08263b1e  pop {r4, r5, r6, pc}
 *   0x08263b20  movs r6, #1
 *   0x08263b22  add r2, sp, #4
 *   0x08263b24  mov r1, r4
 *   0x08263b26  movw r0, #0xfc04
 *   0x08263b2a  str r6, [sp, #4]
 *   0x08263b2c  bl #0x81e63e0
 *   0x08263b30  mov r5, r0
 *   0x08263b32  cbnz r0, #0x8263b44
 *   0x08263b34  ldrb r3, [r4]
 *   0x08263b36  ldr r1, [pc, #0x20]
 *   0x08263b38  ldr r0, [pc, #0x20]
 *   0x08263b3a  mov r2, r6
 *   0x08263b3c  bl #0x8309260
 *   0x08263b40  strb r5, [r4]
 *   0x08263b42  b #0x8263b1a
 *   0x08263b44  movs r2, #0
 *   0x08263b46  ldr r1, [pc, #0x18]
 *   0x08263b48  ldr r0, [pc, #0x10]
 *   0x08263b4a  strb r2, [r4]
 *   0x08263b4c  bl #0x8309260
 *   0x08263b50  b #0x8263b1a
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081e63e0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_08263b0c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08263b0c;
L08263b0c:
    *(uint32_t *)(_frame + 1000) = r0;
    *(uint32_t *)(_frame + 1004) = r1;
    *(uint32_t *)(_frame + 1008) = r4;
    *(uint32_t *)(_frame + 1012) = r5;
    *(uint32_t *)(_frame + 1016) = r6;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = 0x142082F0u;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4));
    { int64_t _d = (int64_t)(r3) - (0x000000FFu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x000000FFu)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08263b20;
L08263b16:
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4)) = (uint8_t)r3;
L08263b1a:
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = *(uint32_t *)(_frame + 1008);
    r5 = *(uint32_t *)(_frame + 1012);
    r6 = *(uint32_t *)(_frame + 1016);
    return r0;
L08263b20:
    r6 = 0x00000001u;
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = (uint32_t)(uintptr_t)(_frame + 1000) + 0x00000004u;
    r1 = r4;
    r0 = 0xFC04u;
    *(volatile uint32_t *)((_frame + 1004)) = (uint32_t)r6;
    r0 = ext_081e63e0(r0, r1, r2, r3);
    r5 = r0;
    if (r0 != 0) goto L08263b44;
L08263b34:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4));
    r1 = 0x060C02D2u;
    r0 = 0x08338C18u;
    r2 = r6;
    r0 = ext_08309260(r0, r1, r2, r3);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4)) = (uint8_t)r5;
    goto L08263b1a;
L08263b44:
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x060C0307u;
    r0 = 0x08338C18u;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4)) = (uint8_t)r2;
    r0 = ext_08309260(r0, r1, r2, r3);
    goto L08263b1a;
    return r0;
}

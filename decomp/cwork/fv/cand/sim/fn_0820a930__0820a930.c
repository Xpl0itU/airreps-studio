/*
 * fn_0820a930 — S865 CM4 image, flash 0x0820A930, 108 bytes.
 * GENERATED candidate (tools/gen_band.py, sim backend) from
 * the original:
 *   0x0820a930  push.w {r4, r5, r6, r7, r8, lr}
 *   0x0820a934  ldr r6, [pc, #0x64]
 *   0x0820a936  mov r7, r0
 *   0x0820a938  bl #0x820c178
 *   0x0820a93c  ldr r3, [pc, #0x60]
 *   0x0820a93e  ldr r1, [r6]
 *   0x0820a940  ldrb r2, [r3]
 *   0x0820a942  movs r4, #0
 *   0x0820a944  mov.w r8, #0x34
 *   0x0820a948  cmp r4, r2
 *   0x0820a94a  blo #0x820a958
 *   0x0820a94c  ldr r1, [pc, #0x54]
 *   0x0820a94e  ldr r0, [pc, #0x58]
 *   0x0820a950  movs r2, #0
 *   0x0820a952  bl #0x8309260
 *   0x0820a956  b #0x820a972
 *   0x0820a958  mul r3, r8, r4
 *   0x0820a95c  adds r4, #1
 *   0x0820a95e  ldrb r5, [r1, r3]
 *   0x0820a960  cmp r5, #0
 *   0x0820a962  bne #0x820a948
 *   0x0820a964  ldr r1, [pc, #0x44]
 *   0x0820a966  ldr r0, [pc, #0x40]
 *   0x0820a968  mov r3, r4
 *   0x0820a96a  movs r2, #1
 *   0x0820a96c  bl #0x8309260
 *   0x0820a970  cbnz r4, #0x820a984
 *   0x0820a972  ldr r0, [pc, #0x34]
 *   0x0820a974  ldr r1, [pc, #0x38]
 *   0x0820a976  movs r2, #0
 *   0x0820a978  bl #0x8309260
 *   0x0820a97c  bl #0x820c17c
 *   0x0820a980  movs r0, #1
 *   0x0820a982  b #0x820a998
 *   0x0820a984  ldr r3, [r6]
 *   0x0820a986  uxtb r2, r4
 *   0x0820a988  mla r4, r8, r4, r3
 *   0x0820a98c  strb r2, [r7]
 *   0x0820a98e  strb r2, [r4, #-0x34]
 *   0x0820a992  bl #0x820c17c
 *   0x0820a996  mov r0, r5
 *   0x0820a998  pop.w {r4, r5, r6, r7, r8, pc}
 * Proof decides: this file converts nothing until the ae2_probe
 * ladder records C-byte or C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0820c178(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820c17c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_0820a930(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0820a930;
L0820a930:
    *(uint32_t *)(_frame + 1000) = r4;
    *(uint32_t *)(_frame + 1004) = r5;
    *(uint32_t *)(_frame + 1008) = r6;
    *(uint32_t *)(_frame + 1012) = r7;
    *(uint32_t *)(_frame + 1016) = r8;
    *(uint32_t *)(_frame + 1020) = lr_;
    r6 = 0x142329CCu;
    r7 = r0;
    r0 = ext_0820c178(r0, r1, r2, r3);
    r3 = 0x142329D0u;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3));
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r8 = 0x00000034u;
L0820a948:
    { int64_t _d = (int64_t)(r4) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (r2)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fC) goto L0820a958;
L0820a94c:
    r1 = 0x0606DC03u;
    r0 = 0x08338CA4u;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    goto L0820a972;
L0820a958:
    r3 = r8 * r4;
    { uint64_t _s = (uint64_t)(r4) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    r5 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + r3));
    { int64_t _d = (int64_t)(r5) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000000u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0820a948;
L0820a964:
    r1 = 0x0606DBB7u;
    r0 = 0x08338CA4u;
    r3 = r4;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    if (r4 != 0) goto L0820a984;
L0820a972:
    r0 = 0x08338CA4u;
    r1 = 0x0606DC50u;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = ext_0820c17c(r0, r1, r2, r3);
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0820a998;
L0820a984:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    r2 = r4 & 0xFFu;
    r4 = r8 * r4 + r3;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7)) = (uint8_t)r2;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + -52)) = (uint8_t)r2;
    r0 = ext_0820c17c(r0, r1, r2, r3);
    r0 = r5;
L0820a998:
    r4 = *(uint32_t *)(_frame + 1000);
    r5 = *(uint32_t *)(_frame + 1004);
    r6 = *(uint32_t *)(_frame + 1008);
    r7 = *(uint32_t *)(_frame + 1012);
    r8 = *(uint32_t *)(_frame + 1016);
    return r0;
    return r0;
}

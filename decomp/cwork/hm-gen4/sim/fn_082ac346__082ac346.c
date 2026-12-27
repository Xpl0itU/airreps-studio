/*
 * fn_082ac346 — S865 CM4 image, flash 0x082AC346, 7584 bytes.
 * GENERATED candidate (tools/gen_band.py, sim backend) from
 * the original:
 *   0x082ac346  mov r0, r4
 *   0x082ac348  pop.w {r3, r4, r5, lr}
 *   0x082ac34c  b.w #0x82ae088
 *   0x082ae088  push {r4, r5, r6, lr}
 *   0x082ae08a  ldrh r3, [r0]
 *   0x082ae08c  add r3, r0
 *   0x082ae08e  mov r5, r0
 *   0x082ae090  ldrh.w r0, [r3, #3]
 *   0x082ae094  bl #0x82d0d34
 *   0x082ae098  movs r1, #1
 *   0x082ae09a  mov r6, r0
 *   0x082ae09c  movw r0, #0xfdc4
 *   0x082ae0a0  bl #0x82abdb2
 *   0x082ae0a4  mov r4, r0
 *   0x082ae0a6  cbz r0, #0x82ae0e2
 *   0x082ae0a8  cbnz r6, #0x82ae0c2
 *   0x082ae0aa  ldrh r3, [r0]
 *   0x082ae0ac  add r3, r0
 *   0x082ae0ae  movs r2, #0xc
 *   0x082ae0b0  strb r2, [r3, #5]
 *   0x082ae0b2  mov r0, r5
 *   0x082ae0b4  bl #0x8309150
 *   0x082ae0b8  mov r0, r4
 *   0x082ae0ba  bl #0x82abc2c
 *   0x082ae0be  movs r0, #0
 *   0x082ae0c0  pop {r4, r5, r6, pc}
 *   0x082ae0c2  ldr r3, [pc, #0x24]
 *   0x082ae0c4  ldrb r2, [r3]
 *   0x082ae0c6  cmp r2, #0
 *   0x082ae0c8  bne #0x82ae0b2
 *   0x082ae0ca  mov r0, r2
 *   0x082ae0cc  ldr r1, [pc, #0x1c]
 *   0x082ae0ce  bl #0x81fd344
 *   0x082ae0d2  ldr r2, [pc, #0x1c]
 *   0x082ae0d4  movs r3, #1
 *   0x082ae0d6  strb r3, [r2]
 *   0x082ae0d8  ldr r2, [pc, #0x18]
 *   0x082ae0da  strb r3, [r2]
 *   0x082ae0dc  bl #0x82d57d4
 *   0x082ae0e0  b #0x82ae0b2
 *   0x082ae0e2  movs r0, #1
 *   0x082ae0e4  b #0x82ae0c0
 * Proof decides: this file converts nothing until the ae2_probe
 * ladder records C-byte or C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fd344(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082abc2c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082abdb2(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d0d34(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d57d4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309150(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082ac346(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082ac346;
L082ac346:
    r0 = r4;
    r3 = *(uint32_t *)(_frame + 1024);
    r4 = *(uint32_t *)(_frame + 1028);
    r5 = *(uint32_t *)(_frame + 1032);
    lr_ = *(uint32_t *)(_frame + 1036);
    goto L082ae088;
L082ae088:
    *(uint32_t *)(_frame + 1024) = r4;
    *(uint32_t *)(_frame + 1028) = r5;
    *(uint32_t *)(_frame + 1032) = r6;
    *(uint32_t *)(_frame + 1036) = lr_;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0));
    r3 = r3 + r0;
    r5 = r0;
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 3));
    r0 = ext_082d0d34(r0, r1, r2, r3);
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = r0;
    r0 = 0xFDC4u;
    r0 = ext_082abdb2(r0, r1, r2, r3);
    r4 = r0;
    if (r0 == 0) goto L082ae0e2;
L082ae0a8:
    if (r6 != 0) goto L082ae0c2;
L082ae0aa:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0));
    r3 = r3 + r0;
    r2 = 0x0000000Cu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 5)) = (uint8_t)r2;
L082ae0b2:
    r0 = r5;
    r0 = ext_08309150(r0, r1, r2, r3);
    r0 = r4;
    r0 = ext_082abc2c(r0, r1, r2, r3);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082ae0c0:
    r4 = *(uint32_t *)(_frame + 1024);
    r5 = *(uint32_t *)(_frame + 1028);
    r6 = *(uint32_t *)(_frame + 1032);
    return r0;
L082ae0c2:
    r3 = 0x142423F5u;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3));
    { int64_t _d = (int64_t)(r2) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000000u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082ae0b2;
L082ae0ca:
    r0 = r2;
    r1 = 0x0605B4F2u;
    r0 = ext_081fd344(r0, r1, r2, r3);
    r2 = 0x142423F3u;
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2)) = (uint8_t)r3;
    r2 = 0x142423F0u;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2)) = (uint8_t)r3;
    r0 = ext_082d57d4(r0, r1, r2, r3);
    goto L082ae0b2;
L082ae0e2:
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082ae0c0;
    return r0;
}

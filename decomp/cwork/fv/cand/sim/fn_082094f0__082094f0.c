/*
 * fn_082094f0 — S865 CM4 image, flash 0x082094F0, 92 bytes.
 * GENERATED candidate (tools/gen_band.py, sim backend) from
 * the original:
 *   0x082094f0  push {r0, r1, r4, lr}
 *   0x082094f2  ldr r3, [pc, #0x58]
 *   0x082094f4  ldrb r0, [r3]
 *   0x082094f6  ldr r3, [pc, #0x58]
 *   0x082094f8  ldr r2, [r3]
 *   0x082094fa  movs r3, #0
 *   0x082094fc  adds r2, #3
 *   0x082094fe  cmp r0, r3
 *   0x08209500  bhi #0x8209518
 *   0x08209502  ldr r3, [pc, #0x50]
 *   0x08209504  ldrb r3, [r3, #4]
 *   0x08209506  ands r4, r3, #0xfb
 *   0x0820950a  beq #0x820953c
 *   0x0820950c  ldr r1, [pc, #0x48]
 *   0x0820950e  movs r2, #1
 *   0x08209510  ldr r0, [pc, #0x48]
 *   0x08209512  bl #0x8309260
 *   0x08209516  b #0x8209530
 *   0x08209518  ldrb r1, [r2, #-0x3]
 *   0x0820951c  cbz r1, #0x8209536
 *   0x0820951e  ldrb r1, [r2]
 *   0x08209520  cmp r1, #2
 *   0x08209522  bls #0x8209536
 *   0x08209524  str r1, [sp]
 *   0x08209526  ldr r0, [pc, #0x34]
 *   0x08209528  ldr r1, [pc, #0x34]
 *   0x0820952a  movs r2, #2
 *   0x0820952c  bl #0x8309260
 *   0x08209530  movs r0, #0
 *   0x08209532  add sp, #8
 *   0x08209534  pop {r4, pc}
 *   0x08209536  adds r3, #1
 *   0x08209538  adds r2, #0x34
 *   0x0820953a  b #0x82094fe
 *   0x0820953c  ldr r3, [pc, #0x24]
 *   0x0820953e  ldrb r3, [r3]
 *   0x08209540  cbz r3, #0x8209548
 *   0x08209542  ldr r1, [pc, #0x24]
 *   0x08209544  movs r2, #1
 *   0x08209546  b #0x8209510
 *   0x08209548  movs r0, #1
 *   0x0820954a  b #0x8209532
 * Proof decides: this file converts nothing until the ae2_probe
 * ladder records C-byte or C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082094f0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082094f0;
L082094f0:
    *(uint32_t *)(_frame + 1008) = r0;
    *(uint32_t *)(_frame + 1012) = r1;
    *(uint32_t *)(_frame + 1016) = r4;
    *(uint32_t *)(_frame + 1020) = lr_;
    r3 = 0x142329D0u;
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3));
    r3 = 0x142329CCu;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { uint64_t _s = (uint64_t)(r2) + (0x00000003u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r2) ^ _res) & ((0x00000003u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
L082094fe:
    { int64_t _d = (int64_t)(r0) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (r3)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L08209518;
L08209502:
    r3 = 0x14232A18u;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 4));
    r4 = (r3 & 0x000000FBu);
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0820953c;
L0820950c:
    r1 = 0x0606B75Du;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L08209510:
    r0 = 0x08338CA4u;
    r0 = ext_08309260(r0, r1, r2, r3);
    goto L08209530;
L08209518:
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + -3));
    if (r1 == 0) goto L08209536;
L0820951e:
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2));
    { int64_t _d = (int64_t)(r1) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000002u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L08209536;
L08209524:
    *(volatile uint32_t *)((_frame + 1008)) = (uint32_t)r1;
    r0 = 0x08338CA4u;
    r1 = 0x0606B70Au;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
L08209530:
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L08209532:
    r4 = *(uint32_t *)(_frame + 1016);
    return r0;
L08209536:
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    { uint64_t _s = (uint64_t)(r2) + (0x00000034u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r2) ^ _res) & ((0x00000034u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    goto L082094fe;
L0820953c:
    r3 = 0x14232998u;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3));
    if (r3 == 0) goto L08209548;
L08209542:
    r1 = 0x0606B7AEu;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08209510;
L08209548:
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08209532;
    return r0;
}

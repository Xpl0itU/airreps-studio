/*
 * fn_081f91ec — S865 CM4 image, flash 0x081F91EC, 146 bytes.
 * GENERATED candidate (tools/gen_band.py, sim backend) from
 * the original:
 *   0x081f91ec  movs r1, #1
 *   0x081f91ee  movs r0, #1
 *   0x081f91f0  bl #0x81f901c
 *   0x081f91f4  mov r4, r0
 *   0x081f91f6  cmp r0, #0
 *   0x081f91f8  bne #0x81f9178
 *   0x081f91fa  ldr r3, [pc, #0xe4]
 *   0x081f91fc  str r3, [sp]
 *   0x081f91fe  mov r2, r0
 *   0x081f9200  mov r3, r0
 *   0x081f9202  ldrh.w r1, [r8, #2]
 *   0x081f9206  ldr r0, [pc, #0xdc]
 *   0x081f9208  bl #0x8309920
 *   0x081f920c  ldr r3, [pc, #0xd8]
 *   0x081f920e  str.w r0, [r8, #0x14]
 *   0x081f9212  str r3, [sp]
 *   0x081f9214  ldrh.w r1, [r8, #4]
 *   0x081f9218  ldr r0, [pc, #0xd0]
 *   0x081f921a  mov r3, r4
 *   0x081f921c  movs r2, #1
 *   0x081f921e  bl #0x8309920
 *   0x081f9222  ldr.w r3, [r8, #0x14]
 *   0x081f9226  str.w r0, [r8, #0x18]
 *   0x081f922a  cmp r3, #0
 *   0x081f922c  beq #0x81f9176
 *   0x081f922e  cmp r0, #0
 *   0x081f9230  beq #0x81f9176
 *   0x081f9232  strd r3, r0, [sp]
 *   0x081f9236  ldr r1, [pc, #0xb8]
 *   0x081f9238  ldrb r3, [r5, #6]
 *   0x081f923a  ldr r0, [pc, #0xa0]
 *   0x081f923c  movs r2, #3
 *   0x081f923e  bl #0x8309260
 *   0x081f9242  ldr.w sb, [r8, #0x14]
 *   0x081f9246  bl #0x8309ea0
 *   0x081f924a  str r4, [sp]
 *   0x081f924c  mov r2, r0
 *   0x081f924e  mov r3, r4
 *   0x081f9250  mov r0, sb
 *   0x081f9252  movs r1, #1
 *   0x081f9254  bl #0x8309850
 *   0x081f9258  cmp r0, #1
 *   0x081f925a  mov sb, r0
 *   0x081f925c  bne #0x81f9176
 *   0x081f925e  ldr.w r8, [r8, #0x18]
 *   0x081f9262  bl #0x8309ea0
 *   0x081f9266  str r4, [sp]
 *   0x081f9268  mov r2, r0
 *   0x081f926a  mov r3, r4
 *   0x081f926c  mov r1, sb
 *   0x081f926e  mov r0, r8
 *   0x081f9270  bl #0x8309850
 *   0x081f9274  cmp r0, #1
 *   0x081f9276  ite ne
 *   0x081f9278  movs r4, #0xff
 *   0x081f927a  movs r4, #0
 *   0x081f927c  b #0x81f9178
 * Proof decides: this file converts nothing until the ae2_probe
 * ladder records C-byte or C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081f901c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309850(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309920(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309ea0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_081f91ec(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L081f91ec;
L081f91ec:
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081f901c(r0, r1, r2, r3);
    r4 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) return r0;
L081f91fa:
    r3 = 0x081F8FC5u;
    *(volatile uint32_t *)((_frame + 1024)) = (uint32_t)r3;
    r2 = r0;
    r3 = r0;
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r8 + 2));
    r0 = 0x0830F520u;
    r0 = ext_08309920(r0, r1, r2, r3);
    r3 = 0x081F9111u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8 + 20)) = (uint32_t)r0;
    *(volatile uint32_t *)((_frame + 1024)) = (uint32_t)r3;
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r8 + 4));
    r0 = 0x0830F53Eu;
    r3 = r4;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309920(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8 + 20));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8 + 24)) = (uint32_t)r0;
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) return r0;
L081f922e:
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) return r0;
L081f9232:
    *(volatile uint32_t *)((_frame + 1024)) = r3;
    *(volatile uint32_t *)((uint8_t *)((_frame + 1024)) + 4) = r0;
    r1 = 0x060265BAu;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 6));
    r0 = 0x083393DCu;
    r2 = 0x00000003u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r9 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8 + 20));
    r0 = ext_08309ea0(r0, r1, r2, r3);
    *(volatile uint32_t *)((_frame + 1024)) = (uint32_t)r4;
    r2 = r0;
    r3 = r4;
    r0 = r9;
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309850(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000001u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r9 = r0;
    if (!fZ) return r0;
L081f925e:
    r8 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8 + 24));
    r0 = ext_08309ea0(r0, r1, r2, r3);
    *(volatile uint32_t *)((_frame + 1024)) = (uint32_t)r4;
    r2 = r0;
    r3 = r4;
    r1 = r9;
    r0 = r8;
    r0 = ext_08309850(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000001u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r4 = 0x000000FFu;
    }
    if (fZ) {
        r4 = 0x00000000u;
    }
    return r0;
    return r0;
}

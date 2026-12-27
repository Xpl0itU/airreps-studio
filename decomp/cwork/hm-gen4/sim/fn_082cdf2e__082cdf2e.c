/*
 * fn_082cdf2e — S865 CM4 image, flash 0x082CDF2E, 602 bytes.
 * GENERATED candidate (tools/gen_band.py, sim backend) from
 * the original:
 *   0x082cdf2e  ldr r0, [r5]
 *   0x082cdf30  movs r2, #6
 *   0x082cdf32  movs r1, #0x33
 *   0x082cdf34  add.w r0, r0, #0x334
 *   0x082cdf38  bl #0x82d287c
 *   0x082cdf3c  mov r6, r0
 *   0x082cdf3e  cmp r0, #0
 *   0x082cdf40  beq #0x82cde72
 *   0x082cdf42  ldrh.w sb, [r0]
 *   0x082cdf46  ldr r1, [pc, #0x170]
 *   0x082cdf48  movs r2, #0
 *   0x082cdf4a  add sb, r0
 *   0x082cdf4c  mov r0, r2
 *   0x082cdf4e  bl #0x81fd344
 *   0x082cdf52  ldrb.w r3, [sb, #1]
 *   0x082cdf56  sub.w r2, r3, #8
 *   0x082cdf5a  cmp r2, #1
 *   0x082cdf5c  bhi #0x82cdf7c
 *   0x082cdf5e  add.w r0, r4, #0x10
 *   0x082cdf62  bl #0x82d198a
 *   0x082cdf66  movs r3, #3
 *   0x082cdf68  strb r3, [r4]
 *   0x082cdf6a  mov.w sb, #1
 *   0x082cdf6e  movs r3, #0xff
 *   0x082cdf70  mov r0, r6
 *   0x082cdf72  strb.w r3, [r5, #0x58]
 *   0x082cdf76  bl #0x8309150
 *   0x082cdf7a  b #0x82cddf2
 *   0x082cdf7c  add.w sb, r4, #0x18
 *   0x082cdf80  cbz r3, #0x82cdfa0
 *   0x082cdf82  ldr r0, [r5]
 *   0x082cdf84  movs r2, #0xc
 *   0x082cdf86  movs r1, #8
 *   0x082cdf88  add.w r0, r0, #0x334
 *   0x082cdf8c  bl #0x82d2918
 *   0x082cdf90  cbz r0, #0x82cdf96
 *   0x082cdf92  bl #0x8309150
 *   0x082cdf96  mov r0, sb
 *   0x082cdf98  bl #0x82d1942
 *   0x082cdf9c  movs r3, #7
 *   0x082cdf9e  b #0x82cdf68
 *   0x082cdfa0  mov r0, sb
 *   0x082cdfa2  str r3, [sp, #4]
 *   0x082cdfa4  bl #0x82d1942
 *   0x082cdfa8  mov r0, r4
 *   0x082cdfaa  bl #0x82d2e18
 *   0x082cdfae  bl #0x8309150
 *   0x082cdfb2  ldr r3, [sp, #4]
 *   0x082cdfb4  mov.w sl, #2
 *   0x082cdfb8  mov sb, r3
 *   0x082cdfba  b #0x82cdf6e
 * Proof decides: this file converts nothing until the ae2_probe
 * ladder records C-byte or C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fd344(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d1942(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d198a(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d287c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d2918(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d2e18(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309150(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082cdf2e(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082cdf2e;
L082cdf2e:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5));
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000033u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r0 + 0x00000334u;
    r0 = ext_082d287c(r0, r1, r2, r3);
    r6 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) return r0;
L082cdf42:
    r9 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0));
    r1 = 0x0605C784u;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r9 = r9 + r0;
    r0 = r2;
    r0 = ext_081fd344(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r9 + 1));
    r2 = r3 - 0x00000008u;
    { int64_t _d = (int64_t)(r2) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000001u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L082cdf7c;
L082cdf5e:
    r0 = r4 + 0x00000010u;
    r0 = ext_082d198a(r0, r1, r2, r3);
    r3 = 0x00000003u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082cdf68:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4)) = (uint8_t)r3;
    r9 = 0x00000001u;
L082cdf6e:
    r3 = 0x000000FFu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r6;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 88)) = (uint8_t)r3;
    r0 = ext_08309150(r0, r1, r2, r3);
    return r0;
L082cdf7c:
    r9 = r4 + 0x00000018u;
    if (r3 == 0) goto L082cdfa0;
L082cdf82:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5));
    r2 = 0x0000000Cu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000008u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r0 + 0x00000334u;
    r0 = ext_082d2918(r0, r1, r2, r3);
    if (r0 == 0) goto L082cdf96;
L082cdf92:
    r0 = ext_08309150(r0, r1, r2, r3);
L082cdf96:
    r0 = r9;
    r0 = ext_082d1942(r0, r1, r2, r3);
    r3 = 0x00000007u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082cdf68;
L082cdfa0:
    r0 = r9;
    *(volatile uint32_t *)((_frame + 1028)) = (uint32_t)r3;
    r0 = ext_082d1942(r0, r1, r2, r3);
    r0 = r4;
    r0 = ext_082d2e18(r0, r1, r2, r3);
    r0 = ext_08309150(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)((_frame + 1028));
    r10 = 0x00000002u;
    r9 = r3;
    goto L082cdf6e;
    return r0;
}

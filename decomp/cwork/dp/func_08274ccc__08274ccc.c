/*
 * func_08274ccc — S865 CM4 image, flash 0x08274CCC, 86 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x08274ccc  push {r4, r5, r6, r7, lr}
 *   0x08274cce  mov r4, r0
 *   0x08274cd0  sub sp, #0x14
 *   0x08274cd2  ldr r0, [pc, #0x50]
 *   0x08274cd4  mov r5, r1
 *   0x08274cd6  mov r6, r2
 *   0x08274cd8  ldr r1, [pc, #0x4c]
 *   0x08274cda  movs r2, #0
 *   0x08274cdc  mov r7, r3
 *   0x08274cde  bl #0x81fc2e4
 *   0x08274ce2  ldr r3, [pc, #0x48]
 *   0x08274ce4  ldrb.w r3, [r3, #0x15c]
 *   0x08274ce8  cbz r3, #0x8274d1e
 *   0x08274cea  subs r3, r4, #1
 *   0x08274cec  uxtb r3, r3
 *   0x08274cee  cmp r3, #0xee
 *   0x08274cf0  bls #0x8274d08
 *   0x08274cf2  movs r3, #0xef
 *   0x08274cf4  ldr r0, [pc, #0x2c]
 *   0x08274cf6  str r3, [sp]
 *   0x08274cf8  ldr r1, [pc, #0x34]
 *   0x08274cfa  movs r3, #1
 *   0x08274cfc  movs r2, #2
 *   0x08274cfe  bl #0x81fc310
 *   0x08274d02  ldr r0, [pc, #0x30]
 *   0x08274d04  add sp, #0x14
 *   0x08274d06  pop {r4, r5, r6, r7, pc}
 *   0x08274d08  ldr r3, [sp, #0x28]
 *   0x08274d0a  str r6, [sp]
 *   0x08274d0c  movs r2, #3
 *   0x08274d0e  strd r7, r3, [sp, #4]
 *   0x08274d12  mov r1, r2
 *   0x08274d14  mov r3, r5
 *   0x08274d16  mov r0, r4
 *   0x08274d18  bl #0x8274788
 *   0x08274d1c  b #0x8274d04
 *   0x08274d1e  ldr r0, [pc, #0x18]
 *   0x08274d20  b #0x8274d04
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc2e4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fc310(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08274788(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_08274ccc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08274ccc;
L08274ccc:
    *(uint32_t *)(_frame + 1004) = r4;
    *(uint32_t *)(_frame + 1008) = r5;
    *(uint32_t *)(_frame + 1012) = r6;
    *(uint32_t *)(_frame + 1016) = r7;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = r0;
    r0 = 0x0830F803u;
    r5 = r1;
    r6 = r2;
    r1 = 0x06047D79u;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = r3;
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    r3 = 0x14241518u;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 348));
    if (r3 == 0) goto L08274d1e;
L08274cea:
    { int64_t _d = (int64_t)(r4) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000001u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r3 = r3 & 0xFFu;
    { int64_t _d = (int64_t)(r3) - (0x000000EEu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x000000EEu)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L08274d08;
L08274cf2:
    r3 = 0x000000EFu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x0830F803u;
    *(volatile uint32_t *)((_frame + 984)) = (uint32_t)r3;
    r1 = 0x06047D12u;
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc310(r0, r1, r2, r3);
    r0 = 0x03FFFFF1u;
L08274d04:
    r4 = *(uint32_t *)(_frame + 1004);
    r5 = *(uint32_t *)(_frame + 1008);
    r6 = *(uint32_t *)(_frame + 1012);
    r7 = *(uint32_t *)(_frame + 1016);
    return r0;
L08274d08:
    r3 = *(volatile uint32_t *)((_frame + 1024));
    *(volatile uint32_t *)((_frame + 984)) = (uint32_t)r6;
    r2 = 0x00000003u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 988)) = r7;
    *(volatile uint32_t *)((uint8_t *)((_frame + 988)) + 4) = r3;
    r1 = r2;
    r3 = r5;
    r0 = r4;
    r0 = ext_08274788(r0, r1, r2, r3);
    goto L08274d04;
L08274d1e:
    r0 = 0x03FFFFF5u;
    goto L08274d04;
    return r0;
}

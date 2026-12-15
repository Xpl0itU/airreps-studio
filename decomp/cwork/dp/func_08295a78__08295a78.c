/*
 * func_08295a78 — S865 CM4 image, flash 0x08295A78, 188 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x08295a78  push.w {r4, r5, r6, r7, r8, sb, sl, lr}
 *   0x08295a7c  mov r3, r0
 *   0x08295a7e  ldrh.w sl, [r1, #6]
 *   0x08295a82  ldr r0, [pc, #0xb0]
 *   0x08295a84  ldrh.w r8, [r1, #4]
 *   0x08295a88  ldrb r6, [r0, #8]
 *   0x08295a8a  ldr r0, [r0]
 *   0x08295a8c  sub sp, #0x20
 *   0x08295a8e  mov r2, r3
 *   0x08295a90  mov r7, r1
 *   0x08295a92  add.w r4, r1, sl
 *   0x08295a96  ldr r1, [pc, #0xa0]
 *   0x08295a98  str r3, [sp, #0xc]
 *   0x08295a9a  bl #0x8281ef2
 *   0x08295a9e  ldr r3, [sp, #0xc]
 *   0x08295aa0  mov r5, r0
 *   0x08295aa2  cbz r6, #0x8295aa6
 *   0x08295aa4  cbnz r0, #0x8295aba
 *   0x08295aa6  ldr r1, [pc, #0x94]
 *   0x08295aa8  ldr r0, [pc, #0x94]
 *   0x08295aaa  str r6, [sp]
 *   0x08295aac  movs r2, #2
 *   0x08295aae  bl #0x81fc310
 *   0x08295ab2  ldr r0, [pc, #0x90]
 *   0x08295ab4  add sp, #0x20
 *   0x08295ab6  pop.w {r4, r5, r6, r7, r8, sb, sl, pc}
 *   0x08295aba  cmp r6, #0x40
 *   0x08295abc  bne #0x8295ac4
 *   0x08295abe  mov r0, r3
 *   0x08295ac0  bl #0x82753e4
 *   0x08295ac4  mov r1, r4
 *   0x08295ac6  mov r0, r5
 *   0x08295ac8  bl #0x829598c
 *   0x08295acc  cmp r0, #0
 *   0x08295ace  bne #0x8295ab2
 *   0x08295ad0  add.w sb, r7, r8
 *   0x08295ad4  sub.w r8, r8, sl
 *   0x08295ad8  ldr.w sl, [pc, #0x70]
 *   0x08295adc  uxth.w r8, r8
 *   0x08295ae0  cmp r4, sb
 *   0x08295ae2  bhs #0x8295b14
 *   0x08295ae4  ldrsb.w r2, [r4]
 *   0x08295ae8  ldrb r3, [r4]
 *   0x08295aea  cmp r2, #0
 *   0x08295aec  bge #0x8295b14
 *   0x08295aee  cmp r3, #0x87
 *   0x08295af0  bne #0x8295b18
 *   0x08295af2  ands r0, r6, #0x20
 *   0x08295af6  bne #0x8295b06
 *   0x08295af8  ldr r2, [pc, #0x4c]
 *   0x08295afa  mov.w r3, #0x26c
 *   0x08295afe  add.w r1, r2, #0x5e
 *   0x08295b02  bl #0x81fc7fc
 *   0x08295b06  mov r0, r5
 *   0x08295b08  mov r1, r7
 *   0x08295b0a  bl #0x8296238
 *   0x08295b0e  ldr r0, [r5, #4]
 *   0x08295b10  bl #0x8296654
 *   0x08295b14  movs r0, #0
 *   0x08295b16  b #0x8295ab4
 *   0x08295b18  mov r2, r4
 *   0x08295b1a  add r1, sp, #0x18
 *   0x08295b1c  mov r3, r8
 *   0x08295b1e  mov r0, r5
 *   0x08295b20  bl #0x8295a08
 *   0x08295b24  add r2, sp, #0x14
 *   0x08295b26  mov r4, r0
 *   0x08295b28  movs r1, #0
 *   0x08295b2a  mov r0, sl
 *   0x08295b2c  str r5, [sp, #0x14]
 *   0x08295b2e  bl #0x81fd558
 *   0x08295b32  b #0x8295ae0
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc310(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fc7fc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fd558(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082753e4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08281ef2(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0829598c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08295a08(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08296238(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08296654(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_08295a78(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08295a78;
L08295a78:
    *(uint32_t *)(_frame + 992) = r4;
    *(uint32_t *)(_frame + 996) = r5;
    *(uint32_t *)(_frame + 1000) = r6;
    *(uint32_t *)(_frame + 1004) = r7;
    *(uint32_t *)(_frame + 1008) = r8;
    *(uint32_t *)(_frame + 1012) = r9;
    *(uint32_t *)(_frame + 1016) = r10;
    *(uint32_t *)(_frame + 1020) = lr_;
    r3 = r0;
    r10 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r1 + 6));
    r0 = 0x1424193Cu;
    r8 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r1 + 4));
    r6 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 8));
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0));
    r2 = r3;
    r7 = r1;
    r4 = r1 + r10;
    r1 = 0x082950E9u;
    *(volatile uint32_t *)((_frame + 972)) = (uint32_t)r3;
    r0 = ext_08281ef2(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)((_frame + 972));
    r5 = r0;
    if (r6 == 0) goto L08295aa6;
L08295aa4:
    if (r0 != 0) goto L08295aba;
L08295aa6:
    r1 = 0x0603138Bu;
    r0 = 0x0832E2E4u;
    *(volatile uint32_t *)((_frame + 960)) = (uint32_t)r6;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc310(r0, r1, r2, r3);
L08295ab2:
    r0 = 0x03FFFFF1u;
L08295ab4:
    r4 = *(uint32_t *)(_frame + 992);
    r5 = *(uint32_t *)(_frame + 996);
    r6 = *(uint32_t *)(_frame + 1000);
    r7 = *(uint32_t *)(_frame + 1004);
    r8 = *(uint32_t *)(_frame + 1008);
    r9 = *(uint32_t *)(_frame + 1012);
    r10 = *(uint32_t *)(_frame + 1016);
    return r0;
L08295aba:
    { int64_t _d = (int64_t)(r6) - (0x00000040u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000040u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08295ac4;
L08295abe:
    r0 = r3;
    r0 = ext_082753e4(r0, r1, r2, r3);
L08295ac4:
    r1 = r4;
    r0 = r5;
    r0 = ext_0829598c(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08295ab2;
L08295ad0:
    r9 = r7 + r8;
    r8 = r8 - r10;
    r10 = 0x50000005u;
    r8 = r8 & 0xFFFFu;
L08295ae0:
    { int64_t _d = (int64_t)(r4) - (r9);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (r9)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fC) goto L08295b14;
L08295ae4:
    r2 = (uint32_t)(int32_t)(*(volatile int8_t *)(((uint8_t *)(uintptr_t)r4)));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4));
    { int64_t _d = (int64_t)(r2) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000000u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fN == fV)) goto L08295b14;
L08295aee:
    { int64_t _d = (int64_t)(r3) - (0x00000087u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000087u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08295b18;
L08295af2:
    r0 = (r6 & 0x00000020u);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08295b06;
L08295af8:
    r2 = 0x060E2F86u;
    r3 = 0x0000026Cu;
    r1 = r2 + 0x0000005Eu;
    r0 = ext_081fc7fc(r0, r1, r2, r3);
L08295b06:
    r0 = r5;
    r1 = r7;
    r0 = ext_08296238(r0, r1, r2, r3);
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    r0 = ext_08296654(r0, r1, r2, r3);
L08295b14:
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08295ab4;
L08295b18:
    r2 = r4;
    r1 = (uint32_t)(uintptr_t)(_frame + 960) + 0x00000018u;
    r3 = r8;
    r0 = r5;
    r0 = ext_08295a08(r0, r1, r2, r3);
    r2 = (uint32_t)(uintptr_t)(_frame + 960) + 0x00000014u;
    r4 = r0;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r10;
    *(volatile uint32_t *)((_frame + 980)) = (uint32_t)r5;
    r0 = ext_081fd558(r0, r1, r2, r3);
    goto L08295ae0;
    return r0;
}

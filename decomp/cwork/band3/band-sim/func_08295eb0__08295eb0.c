/*
 * func_08295eb0 — S865 CM4 image, flash 0x08295EB0, 136 bytes.
 * GENERATED candidate (tools/gen_band.py, sim backend:
 * register-file simulation) from the original:
 *   0x08295eb0  push {r4, r5, r6, r7, lr}
 *   0x08295eb2  sub sp, #0x1c
 *   0x08295eb4  mov r4, r2
 *   0x08295eb6  mov r5, r0
 *   0x08295eb8  mov r6, r1
 *   0x08295eba  bl #0x82832d0
 *   0x08295ebe  ldr r3, [pc, #0x78]
 *   0x08295ec0  ldrb r7, [r3, #8]
 *   0x08295ec2  ldrb r3, [r3, #0x10]
 *   0x08295ec4  cmp r3, r4
 *   0x08295ec6  bne #0x8295ed4
 *   0x08295ec8  bl #0x82832ec
 *   0x08295ecc  ldr r4, [pc, #0x6c]
 *   0x08295ece  mov r0, r4
 *   0x08295ed0  add sp, #0x1c
 *   0x08295ed2  pop {r4, r5, r6, r7, pc}
 *   0x08295ed4  mov r0, r4
 *   0x08295ed6  bl #0x82954b4
 *   0x08295eda  cmp r7, #0x38
 *   0x08295edc  beq #0x8295ee2
 *   0x08295ede  cmp r7, #0x34
 *   0x08295ee0  bne #0x8295eea
 *   0x08295ee2  bl #0x82832ec
 *   0x08295ee6  movs r4, #0
 *   0x08295ee8  b #0x8295ece
 *   0x08295eea  ldrb r3, [r5, #0xc]
 *   0x08295eec  ldr r2, [r5, #4]
 *   0x08295eee  orn r3, r3, #0x7f
 *   0x08295ef2  cmp r7, #0x40
 *   0x08295ef4  strb r3, [r5, #0xc]
 *   0x08295ef6  bne #0x8295f34
 *   0x08295ef8  movw r3, #0xfc86
 *   0x08295efc  strh.w r3, [sp, #4]
 *   0x08295f00  movs r3, #9
 *   0x08295f02  strb.w r3, [sp, #6]
 *   0x08295f06  add r3, sp, #0xc
 *   0x08295f08  str.w r3, [sp, #7]
 *   0x08295f0c  mov r1, r6
 *   0x08295f0e  ldrh r3, [r2, #0x16]
 *   0x08295f10  strh.w r3, [sp, #0xc]
 *   0x08295f14  movs r2, #6
 *   0x08295f16  add.w r0, sp, #0xf
 *   0x08295f1a  strb.w r4, [sp, #0xe]
 *   0x08295f1e  bl #0x8283798
 *   0x08295f22  ldr r2, [pc, #0x1c]
 *   0x08295f24  movs r1, #0
 *   0x08295f26  add r0, sp, #4
 *   0x08295f28  bl #0x826bfb0
 *   0x08295f2c  mov r4, r0
 *   0x08295f2e  bl #0x82832ec
 *   0x08295f32  b #0x8295ece
 *   0x08295f34  movs r4, #0
 *   0x08295f36  b #0x8295f2e
 * Proof decides: this file converts nothing until ae2_probe.py
 * records C-byte or C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0826bfb0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082832d0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082832ec(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08283798(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082954b4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_08295eb0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08295eb0;
L08295eb0:
    *(uint32_t *)(_frame + 1004) = r4;
    *(uint32_t *)(_frame + 1008) = r5;
    *(uint32_t *)(_frame + 1012) = r6;
    *(uint32_t *)(_frame + 1016) = r7;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = r2;
    r5 = r0;
    r6 = r1;
    r0 = ext_082832d0(r0, r1, r2, r3);
    r3 = 0x1424193Cu;
    r7 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 8));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 16));
    { int64_t _d = (int64_t)(r3) - (r4);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r4)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08295ed4;
L08295ec8:
    r0 = ext_082832ec(r0, r1, r2, r3);
    r4 = 0x03FFFFF1u;
L08295ece:
    r0 = r4;
    r4 = *(uint32_t *)(_frame + 1004);
    r5 = *(uint32_t *)(_frame + 1008);
    r6 = *(uint32_t *)(_frame + 1012);
    r7 = *(uint32_t *)(_frame + 1016);
    return r0;
L08295ed4:
    r0 = r4;
    r0 = ext_082954b4(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r7) - (0x00000038u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000038u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08295ee2;
L08295ede:
    { int64_t _d = (int64_t)(r7) - (0x00000034u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000034u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08295eea;
L08295ee2:
    r0 = ext_082832ec(r0, r1, r2, r3);
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08295ece;
L08295eea:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 12));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    r3 = (r3 | ~0x0000007Fu);
    { int64_t _d = (int64_t)(r7) - (0x00000040u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000040u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 12)) = (uint8_t)r3;
    if (!fZ) goto L08295f34;
L08295ef8:
    r3 = 0xFC86u;
    *(volatile uint16_t *)((_frame + 980)) = (uint16_t)r3;
    r3 = 0x00000009u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)((_frame + 982)) = (uint8_t)r3;
    r3 = (uint32_t)(uintptr_t)(_frame + 976) + 0x0000000Cu;
    *(volatile uint32_t *)((_frame + 983)) = (uint32_t)r3;
    r1 = r6;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2 + 22));
    *(volatile uint16_t *)((_frame + 988)) = (uint16_t)r3;
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 976) + 0x0000000Fu;
    *(volatile uint8_t *)((_frame + 990)) = (uint8_t)r4;
    r0 = ext_08283798(r0, r1, r2, r3);
    r2 = 0x08295159u;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 976) + 0x00000004u;
    r0 = ext_0826bfb0(r0, r1, r2, r3);
    r4 = r0;
L08295f2e:
    r0 = ext_082832ec(r0, r1, r2, r3);
    goto L08295ece;
L08295f34:
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08295f2e;
    return r0;
}

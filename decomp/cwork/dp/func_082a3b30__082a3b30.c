/*
 * func_082a3b30 — S865 CM4 image, flash 0x082A3B30, 594 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x082a3b30  push.w {r3, r4, r5, r6, r7, r8, sb, sl, fp, lr}
 *   0x082a3b34  mov r5, r0
 *   0x082a3b36  ldrh.w fp, [r0]
 *   0x082a3b3a  movw r0, #0x406
 *   0x082a3b3e  bl #0x82abde0
 *   0x082a3b42  mov r7, r0
 *   0x082a3b44  cmp r0, #0
 *   0x082a3b46  beq #0x82a3c16
 *   0x082a3b48  ldrh.w r8, [r0]
 *   0x082a3b4c  add fp, r5
 *   0x082a3b4e  add r8, r0
 *   0x082a3b50  ldrh.w r0, [fp, #3]
 *   0x082a3b54  bl #0x82d0d34
 *   0x082a3b58  mov r4, r0
 *   0x082a3b5a  cmp r0, #0
 *   0x082a3b5c  beq.w #0x82a3d7e
 *   0x082a3b60  ldrb r3, [r0]
 *   0x082a3b62  cmp r3, #5
 *   0x082a3b64  beq.w #0x82a3d7e
 *   0x082a3b68  ldr.w sb, [pc, #0x224]
 *   0x082a3b6c  ldr.w r6, [sb, #0x38]
 *   0x082a3b70  cmp r6, r0
 *   0x082a3b72  mov sl, sb
 *   0x082a3b74  bne #0x82a3c50
 *   0x082a3b76  ldrb r3, [r6, #5]
 *   0x082a3b78  and r2, r3, #0xf0
 *   0x082a3b7c  cmp r2, #0x40
 *   0x082a3b7e  bne #0x82a3bbe
 *   0x082a3b80  ldr.w r3, [r6, #0x2a8]
 *   0x082a3b84  movs r1, #0x16
 *   0x082a3b86  ldrh r0, [r3]
 *   0x082a3b88  bl #0x82abf4c
 *   0x082a3b8c  mov r8, r0
 *   0x082a3b8e  cmp r0, #0
 *   0x082a3b90  beq #0x82a3c10
 *   0x082a3b92  ldr.w r0, [r6, #0x2a8]
 *   0x082a3b96  bl #0x82d1650
 *   0x082a3b9a  mov r0, r6
 *   0x082a3b9c  bl #0x82d07a0
 *   0x082a3ba0  movs r4, #0
 *   0x082a3ba2  mov r0, r7
 *   0x082a3ba4  str.w r4, [sb, #0x38]
 *   0x082a3ba8  bl #0x82abc2c
 *   0x082a3bac  mov r0, r8
 *   0x082a3bae  bl #0x82abc2c
 *   0x082a3bb2  mov r0, r5
 *   0x082a3bb4  bl #0x8309150
 *   0x082a3bb8  movs r0, #0
 *   0x082a3bba  pop.w {r3, r4, r5, r6, r7, r8, sb, sl, fp, pc}
 *   0x082a3bbe  cmp r2, #0x60
 *   0x082a3bc0  beq #0x82a3bc6
 *   0x082a3bc2  cmp r2, #0x50
 *   0x082a3bc4  bne #0x82a3c20
 *   0x082a3bc6  ldrb r0, [r6, #4]
 *   0x082a3bc8  movs r3, #1
 *   0x082a3bca  movs r2, #0
 *   0x082a3bcc  movs r1, #0x15
 *   0x082a3bce  bl #0x82d487c
 *   0x082a3bd2  mov r6, r0
 *   0x082a3bd4  cbz r0, #0x82a3c10
 *   0x082a3bd6  ldrb.w r8, [sl, #0x3c]
 *   0x082a3bda  cmp.w r8, #0
 *   0x082a3bde  bne #0x82a3c1a
 *   0x082a3be0  ldr r1, [pc, #0x1a0]
 *   0x082a3be2  mov r2, r8
 *   0x082a3be4  mov r0, r8
 *   0x082a3be6  bl #0x81fd344
 *   0x082a3bea  mov r2, r6
 *   0x082a3bec  mov r1, r8
 *   0x082a3bee  mov r0, r4
 *   0x082a3bf0  bl #0x82d4a8c
 *   0x082a3bf4  cbz r0, #0x82a3c0a
 *   0x082a3bf6  ldrb.w r3, [sl, #0x3c]
 *   0x082a3bfa  orr r3, r3, #0x10
 *   0x082a3bfe  strb.w r3, [sl, #0x3c]
 *   0x082a3c02  mov r0, r5
 *   0x082a3c04  bl #0x8309150
 *   0x082a3c08  b #0x82a3ca0
 *   0x082a3c0a  mov r0, r6
 *   0x082a3c0c  bl #0x8309150
 *   0x082a3c10  mov r0, r7
 *   0x082a3c12  bl #0x8309150
 *   0x082a3c16  movs r0, #1
 *   0x082a3c18  b #0x82a3bba
 *   0x082a3c1a  bl #0x8309150
 *   0x082a3c1e  b #0x82a3bf6
 *   0x082a3c20  and r3, r3, #0xd0
 *   0x082a3c24  cmp r3, #0x10
 *   0x082a3c26  bne #0x82a3c48
 *   0x082a3c28  movs r1, #8
 *   0x082a3c2a  ldrb r0, [r6, #4]
 *   0x082a3c2c  movs r3, #1
 *   0x082a3c2e  movs r2, #0
 *   0x082a3c30  bl #0x82d487c
 *   0x082a3c34  mov r1, r0
 *   0x082a3c36  cmp r0, #0
 *   0x082a3c38  beq #0x82a3c10
 *   0x082a3c3a  movs r3, #1
 *   0x082a3c3c  movs r0, #0xd
 *   0x082a3c3e  strb.w r3, [sb, #0x81]
 *   0x082a3c42  bl #0x82d48d6
 *   0x082a3c46  b #0x82a3c02
 *   0x082a3c48  movs r3, #0x12
 *   0x082a3c4a  strb.w r3, [r8, #2]
 *   0x082a3c4e  b #0x82a3c02
 *   0x082a3c50  cmp r3, #1
 *   0x082a3c52  bne #0x82a3c6e
 *   0x082a3c54  ldrb.w r3, [fp, #5]
 *   0x082a3c58  cmp r3, #0x16
 *   0x082a3c5a  itt eq
 *   0x082a3c5c  movs r3, #0x13
 *   0x082a3c5e  strb.w r3, [fp, #5]
 *   0x082a3c62  mov r2, r5
 *   0x082a3c64  movs r1, #0x2e
 *   0x082a3c66  mov r0, r4
 *   0x082a3c68  bl #0x82d0d90
 *   0x082a3c6c  b #0x82a3ca0
 *   0x082a3c6e  cbnz r3, #0x82a3ca8
 *   0x082a3c70  bl #0x82bb808
 *   0x082a3c74  cbnz r0, #0x82a3c7c
 *   0x082a3c76  mov r0, r4
 *   0x082a3c78  bl #0x82bb9c2
 *   0x082a3c7c  mov r0, r4
 *   0x082a3c7e  bl #0x82bb9d0
 *   0x082a3c82  add.w r1, r4, #0x2b0
 *   0x082a3c86  movs r0, #0x32
 *   0x082a3c88  bl #0x82d2fdc
 *   0x082a3c8c  cmp r0, #0
 *   0x082a3c8e  bne #0x82a3c02
 *   0x082a3c90  mov r2, r5
 *   0x082a3c92  movs r1, #0x1b
 *   0x082a3c94  mov r0, r4
 *   0x082a3c96  bl #0x82d0d90
 *   0x082a3c9a  movs r3, #1
 *   0x082a3c9c  strb.w r3, [r4, #0x252]
 *   0x082a3ca0  mov r0, r7
 *   0x082a3ca2  bl #0x82abc2c
 *   0x082a3ca6  b #0x82a3bb8
 *   0x082a3ca8  subs r2, r3, #2
 *   0x082a3caa  cmp r2, #1
 *   0x082a3cac  bhi #0x82a3d16
 *   0x082a3cae  ldr r4, [r0, #4]
 *   0x082a3cb0  cmp r6, r4
 *   0x082a3cb2  bne #0x82a3cf4
 *   0x082a3cb4  ldrb r2, [r6, #5]
 *   0x082a3cb6  and r2, r2, #0xf0
 *   0x082a3cba  cmp r2, #0x30
 *   0x082a3cbc  bne #0x82a3cf4
 *   0x082a3cbe  movs r4, #0
 *   0x082a3cc0  mov r0, r7
 *   0x082a3cc2  strb.w r4, [r8, #2]
 *   0x082a3cc6  bl #0x82abc2c
 *   0x082a3cca  movs r1, #0x16
 *   0x082a3ccc  mov r0, r6
 *   0x082a3cce  bl #0x82d4340
 *   0x082a3cd2  mov r0, r5
 *   0x082a3cd4  bl #0x8309150
 *   0x082a3cd8  ldr.w r0, [r6, #0x2ac]
 *   0x082a3cdc  bl #0x82d06d8
 *   0x082a3ce0  ldr.w r3, [sb, #0x38]
 *   0x082a3ce4  str.w r4, [r6, #0x2ac]
 *   0x082a3ce8  ldrb r0, [r3, #4]
 *   0x082a3cea  movs r2, #0x13
 *   0x082a3cec  mov r1, r4
 *   0x082a3cee  bl #0x829b564
 *   0x082a3cf2  b #0x82a3bb8
 *   0x082a3cf4  cmp r3, #2
 *   0x082a3cf6  bne #0x82a3cfe
 *   0x082a3cf8  mov r2, r5
 *   0x082a3cfa  movs r1, #0x1d
 *   0x082a3cfc  b #0x82a3c66
 *   0x082a3cfe  cbz r4, #0x82a3d12
 *   0x082a3d00  add.w r1, r4, #0x2b0
 *   0x082a3d04  movs r0, #0x1c
 *   0x082a3d06  bl #0x82d2fdc
 *   0x082a3d0a  cbnz r0, #0x82a3d12
 *   0x082a3d0c  mov r2, r5
 *   0x082a3d0e  movs r1, #0x1c
 *   0x082a3d10  b #0x82a3c66
 *   0x082a3d12  movs r3, #0xc
 *   0x082a3d14  b #0x82a3c4a
 *   0x082a3d16  cmp r3, #4
 *   0x082a3d18  bne #0x82a3d70
 *   0x082a3d1a  ldr r3, [r0, #0x58]
 *   0x082a3d1c  ldrb r1, [r3, #1]
 *   0x082a3d1e  cmp r1, #1
 *   0x082a3d20  bne #0x82a3d3a
 *   0x082a3d22  ldrb r3, [r0, #0xc]
 *   0x082a3d24  cmp r3, #5
 *   0x082a3d26  bne #0x82a3d46
 *   0x082a3d28  ldr r0, [r4, #0x14]
 *   0x082a3d2a  mov r2, r5
 *   0x082a3d2c  cbnz r1, #0x82a3d6c
 *   0x082a3d2e  ldrb r3, [r4, #0xc]
 *   0x082a3d30  cmp r3, #2
 *   0x082a3d32  bne #0x82a3d6c
 *   0x082a3d34  bl #0x82d0d90
 *   0x082a3d38  b #0x82a3d52
 *   0x082a3d3a  cmp r1, #0
 *   0x082a3d3c  bne #0x82a3d28
 *   0x082a3d3e  ldrb r3, [r0, #0xc]
 *   0x082a3d40  subs r3, #2
 *   0x082a3d42  cmp r3, #3
 *   0x082a3d44  bls #0x82a3d28
 *   0x082a3d46  movs r3, #0xc
 *   0x082a3d48  strb.w r3, [r8, #2]
 *   0x082a3d4c  mov r0, r5
 *   0x082a3d4e  bl #0x8309150
 *   0x082a3d52  ldrb.w r2, [r8, #2]
 *   0x082a3d56  cmp r2, #0
 *   0x082a3d58  bne #0x82a3ca0
 *   0x082a3d5a  movs r3, #0xff
 *   0x082a3d5c  strb r3, [r4, #5]
 *   0x082a3d5e  strb r3, [r4, #6]
 *   0x082a3d60  movw r1, #0x406
 *   0x082a3d64  mov r0, r4
 *   0x082a3d66  bl #0x829d2a8
 *   0x082a3d6a  b #0x82a3ca0
 *   0x082a3d6c  movs r1, #0x32
 *   0x082a3d6e  b #0x82a3d34
 *   0x082a3d70  ldr r1, [pc, #0x14]
 *   0x082a3d72  ldr r0, [pc, #0x18]
 *   0x082a3d74  movw r2, #0x2bd
 *   0x082a3d78  bl #0x8267dd4
 *   0x082a3d7c  b #0x82a3ca0
 *   0x082a3d7e  movs r3, #2
 *   0x082a3d80  b #0x82a3c4a
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fd344(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08267dd4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0829b564(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0829d2a8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082abc2c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082abde0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082abf4c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082bb808(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082bb9c2(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082bb9d0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d06d8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d07a0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d0d34(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d0d90(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d1650(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d2fdc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d4340(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d487c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d48d6(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d4a8c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309150(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_082a3b30(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082a3b30;
L082a3b30:
    *(uint32_t *)(_frame + 984) = r3;
    *(uint32_t *)(_frame + 988) = r4;
    *(uint32_t *)(_frame + 992) = r5;
    *(uint32_t *)(_frame + 996) = r6;
    *(uint32_t *)(_frame + 1000) = r7;
    *(uint32_t *)(_frame + 1004) = r8;
    *(uint32_t *)(_frame + 1008) = r9;
    *(uint32_t *)(_frame + 1012) = r10;
    *(uint32_t *)(_frame + 1016) = r11;
    *(uint32_t *)(_frame + 1020) = lr_;
    r5 = r0;
    r11 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0));
    r0 = 0x0406u;
    r0 = ext_082abde0(r0, r1, r2, r3);
    r7 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082a3c16;
L082a3b48:
    r8 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0));
    r11 = r11 + r5;
    r8 = r8 + r0;
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r11 + 3));
    r0 = ext_082d0d34(r0, r1, r2, r3);
    r4 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082a3d7e;
L082a3b60:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0));
    { int64_t _d = (int64_t)(r3) - (0x00000005u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000005u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082a3d7e;
L082a3b68:
    r9 = 0x14242DCCu;
    r6 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r9 + 56));
    { int64_t _d = (int64_t)(r6) - (r0);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (r0)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r10 = r9;
    if (!fZ) goto L082a3c50;
L082a3b76:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 5));
    r2 = (r3 & 0x000000F0u);
    { int64_t _d = (int64_t)(r2) - (0x00000040u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000040u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082a3bbe;
L082a3b80:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 680));
    r1 = 0x00000016u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3));
    r0 = ext_082abf4c(r0, r1, r2, r3);
    r8 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082a3c10;
L082a3b92:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 680));
    r0 = ext_082d1650(r0, r1, r2, r3);
    r0 = r6;
    r0 = ext_082d07a0(r0, r1, r2, r3);
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r7;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r9 + 56)) = (uint32_t)r4;
    r0 = ext_082abc2c(r0, r1, r2, r3);
    r0 = r8;
    r0 = ext_082abc2c(r0, r1, r2, r3);
    r0 = r5;
    r0 = ext_08309150(r0, r1, r2, r3);
L082a3bb8:
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082a3bba:
    r3 = *(uint32_t *)(_frame + 984);
    r4 = *(uint32_t *)(_frame + 988);
    r5 = *(uint32_t *)(_frame + 992);
    r6 = *(uint32_t *)(_frame + 996);
    r7 = *(uint32_t *)(_frame + 1000);
    r8 = *(uint32_t *)(_frame + 1004);
    r9 = *(uint32_t *)(_frame + 1008);
    r10 = *(uint32_t *)(_frame + 1012);
    r11 = *(uint32_t *)(_frame + 1016);
    return r0;
L082a3bbe:
    { int64_t _d = (int64_t)(r2) - (0x00000060u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000060u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082a3bc6;
L082a3bc2:
    { int64_t _d = (int64_t)(r2) - (0x00000050u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000050u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082a3c20;
L082a3bc6:
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 4));
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000015u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082d487c(r0, r1, r2, r3);
    r6 = r0;
    if (r0 == 0) goto L082a3c10;
L082a3bd6:
    r8 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r10 + 60));
    { int64_t _d = (int64_t)(r8) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (0x00000000u)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082a3c1a;
L082a3be0:
    r1 = 0x0605CF42u;
    r2 = r8;
    r0 = r8;
    r0 = ext_081fd344(r0, r1, r2, r3);
    r2 = r6;
    r1 = r8;
    r0 = r4;
    r0 = ext_082d4a8c(r0, r1, r2, r3);
    if (r0 == 0) goto L082a3c0a;
L082a3bf6:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r10 + 60));
    r3 = (r3 | 0x00000010u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r10 + 60)) = (uint8_t)r3;
L082a3c02:
    r0 = r5;
    r0 = ext_08309150(r0, r1, r2, r3);
    goto L082a3ca0;
L082a3c0a:
    r0 = r6;
    r0 = ext_08309150(r0, r1, r2, r3);
L082a3c10:
    r0 = r7;
    r0 = ext_08309150(r0, r1, r2, r3);
L082a3c16:
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082a3bba;
L082a3c1a:
    r0 = ext_08309150(r0, r1, r2, r3);
    goto L082a3bf6;
L082a3c20:
    r3 = (r3 & 0x000000D0u);
    { int64_t _d = (int64_t)(r3) - (0x00000010u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000010u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082a3c48;
L082a3c28:
    r1 = 0x00000008u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 4));
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082d487c(r0, r1, r2, r3);
    r1 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082a3c10;
L082a3c3a:
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x0000000Du;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r9 + 129)) = (uint8_t)r3;
    r0 = ext_082d48d6(r0, r1, r2, r3);
    goto L082a3c02;
L082a3c48:
    r3 = 0x00000012u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082a3c4a:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + 2)) = (uint8_t)r3;
    goto L082a3c02;
L082a3c50:
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082a3c6e;
L082a3c54:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r11 + 5));
    { int64_t _d = (int64_t)(r3) - (0x00000016u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000016u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* itt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r3 = 0x00000013u;
    }
    if (fZ) {
        *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r11 + 5)) = (uint8_t)r3;
    }
    r2 = r5;
    r1 = 0x0000002Eu;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082a3c66:
    r0 = r4;
    r0 = ext_082d0d90(r0, r1, r2, r3);
    goto L082a3ca0;
L082a3c6e:
    if (r3 != 0) goto L082a3ca8;
L082a3c70:
    r0 = ext_082bb808(r0, r1, r2, r3);
    if (r0 != 0) goto L082a3c7c;
L082a3c76:
    r0 = r4;
    r0 = ext_082bb9c2(r0, r1, r2, r3);
L082a3c7c:
    r0 = r4;
    r0 = ext_082bb9d0(r0, r1, r2, r3);
    r1 = r4 + 0x000002B0u;
    r0 = 0x00000032u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082d2fdc(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082a3c02;
L082a3c90:
    r2 = r5;
    r1 = 0x0000001Bu;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r4;
    r0 = ext_082d0d90(r0, r1, r2, r3);
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 594)) = (uint8_t)r3;
L082a3ca0:
    r0 = r7;
    r0 = ext_082abc2c(r0, r1, r2, r3);
    goto L082a3bb8;
L082a3ca8:
    { int64_t _d = (int64_t)(r3) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000002u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    { int64_t _d = (int64_t)(r2) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000001u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L082a3d16;
L082a3cae:
    r4 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 4));
    { int64_t _d = (int64_t)(r6) - (r4);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (r4)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082a3cf4;
L082a3cb4:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 5));
    r2 = (r2 & 0x000000F0u);
    { int64_t _d = (int64_t)(r2) - (0x00000030u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000030u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082a3cf4;
L082a3cbe:
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r7;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + 2)) = (uint8_t)r4;
    r0 = ext_082abc2c(r0, r1, r2, r3);
    r1 = 0x00000016u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r6;
    r0 = ext_082d4340(r0, r1, r2, r3);
    r0 = r5;
    r0 = ext_08309150(r0, r1, r2, r3);
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 684));
    r0 = ext_082d06d8(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r9 + 56));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 684)) = (uint32_t)r4;
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 4));
    r2 = 0x00000013u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r4;
    r0 = ext_0829b564(r0, r1, r2, r3);
    goto L082a3bb8;
L082a3cf4:
    { int64_t _d = (int64_t)(r3) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000002u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082a3cfe;
L082a3cf8:
    r2 = r5;
    r1 = 0x0000001Du;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082a3c66;
L082a3cfe:
    if (r4 == 0) goto L082a3d12;
L082a3d00:
    r1 = r4 + 0x000002B0u;
    r0 = 0x0000001Cu;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082d2fdc(r0, r1, r2, r3);
    if (r0 != 0) goto L082a3d12;
L082a3d0c:
    r2 = r5;
    r1 = 0x0000001Cu;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082a3c66;
L082a3d12:
    r3 = 0x0000000Cu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082a3c4a;
L082a3d16:
    { int64_t _d = (int64_t)(r3) - (0x00000004u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000004u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082a3d70;
L082a3d1a:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 88));
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 1));
    { int64_t _d = (int64_t)(r1) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000001u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082a3d3a;
L082a3d22:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 12));
    { int64_t _d = (int64_t)(r3) - (0x00000005u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000005u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082a3d46;
L082a3d28:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 20));
    r2 = r5;
    if (r1 != 0) goto L082a3d6c;
L082a3d2e:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 12));
    { int64_t _d = (int64_t)(r3) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000002u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082a3d6c;
L082a3d34:
    r0 = ext_082d0d90(r0, r1, r2, r3);
    goto L082a3d52;
L082a3d3a:
    { int64_t _d = (int64_t)(r1) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000000u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082a3d28;
L082a3d3e:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 12));
    { int64_t _d = (int64_t)(r3) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000002u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    { int64_t _d = (int64_t)(r3) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000003u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L082a3d28;
L082a3d46:
    r3 = 0x0000000Cu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + 2)) = (uint8_t)r3;
    r0 = r5;
    r0 = ext_08309150(r0, r1, r2, r3);
L082a3d52:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + 2));
    { int64_t _d = (int64_t)(r2) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000000u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082a3ca0;
L082a3d5a:
    r3 = 0x000000FFu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 5)) = (uint8_t)r3;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 6)) = (uint8_t)r3;
    r1 = 0x0406u;
    r0 = r4;
    r0 = ext_0829d2a8(r0, r1, r2, r3);
    goto L082a3ca0;
L082a3d6c:
    r1 = 0x00000032u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082a3d34;
L082a3d70:
    r1 = 0x0832F094u;
    r0 = 0x0832E881u;
    r2 = 0x02BDu;
    r0 = ext_08267dd4(r0, r1, r2, r3);
    goto L082a3ca0;
L082a3d7e:
    r3 = 0x00000002u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082a3c4a;
    return r0;
}

/*
 * func_08263b64 — S865 CM4 image, flash 0x08263B64, 720 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x08263b64  push.w {r4, r5, r6, r7, r8, sb, sl, fp, lr}
 *   0x08263b68  ldr r3, [pc, #0x2c8]
 *   0x08263b6a  sub sp, #0x74
 *   0x08263b6c  ldrh r3, [r3]
 *   0x08263b6e  strh.w r3, [sp, #0x44]
 *   0x08263b72  bl #0x8204fc4
 *   0x08263b76  bl #0x82082d0
 *   0x08263b7a  add r0, sp, #0x44
 *   0x08263b7c  bl #0x820a7b0
 *   0x08263b80  bl #0x8209324
 *   0x08263b84  bl #0x82664e4
 *   0x08263b88  bl #0x82630c0
 *   0x08263b8c  movw r0, #0x941
 *   0x08263b90  bl #0x8206be8
 *   0x08263b94  movs r0, #0
 *   0x08263b96  bl #0x8206c04
 *   0x08263b9a  ldr r3, [pc, #0x29c]
 *   0x08263b9c  add r2, sp, #0x4c
 *   0x08263b9e  add.w r5, r3, #0x10
 *   0x08263ba2  mov r8, r2
 *   0x08263ba4  ldr r0, [r3]
 *   0x08263ba6  ldr r1, [r3, #4]
 *   0x08263ba8  mov r4, r2
 *   0x08263baa  stm r4!, {r0, r1}
 *   0x08263bac  adds r3, #8
 *   0x08263bae  cmp r3, r5
 *   0x08263bb0  mov r2, r4
 *   0x08263bb2  bne #0x8263ba4
 *   0x08263bb4  movs r4, #0x10
 *   0x08263bb6  movs r3, #0
 *   0x08263bb8  ldr r0, [pc, #0x280]
 *   0x08263bba  str r4, [sp, #0x48]
 *   0x08263bbc  mov r2, r4
 *   0x08263bbe  mov r1, r8
 *   0x08263bc0  strd r3, r3, [sp, #0x5c]
 *   0x08263bc4  strd r3, r3, [sp, #0x64]
 *   0x08263bc8  bl #0x83056a8
 *   0x08263bcc  cmp r0, #0
 *   0x08263bce  bne #0x8263c54
 *   0x08263bd0  add r2, sp, #0x48
 *   0x08263bd2  add r1, sp, #0x5c
 *   0x08263bd4  movw r0, #0xf32c
 *   0x08263bd8  bl #0x81e63e0
 *   0x08263bdc  cmp r0, #0
 *   0x08263bde  bne.w #0x8263d30
 *   0x08263be2  ldr r2, [sp, #0x48]
 *   0x08263be4  ldr r0, [pc, #0x254]
 *   0x08263be6  add r1, sp, #0x5c
 *   0x08263be8  bl #0x8309de0
 *   0x08263bec  ldrb.w r3, [sp, #0x6b]
 *   0x08263bf0  str r3, [sp, #0x38]
 *   0x08263bf2  ldrb.w r3, [sp, #0x6a]
 *   0x08263bf6  str r3, [sp, #0x34]
 *   0x08263bf8  ldrb.w r3, [sp, #0x69]
 *   0x08263bfc  str r3, [sp, #0x30]
 *   0x08263bfe  ldrb.w r3, [sp, #0x68]
 *   0x08263c02  str r3, [sp, #0x2c]
 *   0x08263c04  ldrb.w r3, [sp, #0x67]
 *   0x08263c08  str r3, [sp, #0x28]
 *   0x08263c0a  ldrb.w r3, [sp, #0x66]
 *   0x08263c0e  str r3, [sp, #0x24]
 *   0x08263c10  ldrb.w r3, [sp, #0x65]
 *   0x08263c14  str r3, [sp, #0x20]
 *   0x08263c16  ldrb.w r3, [sp, #0x64]
 *   0x08263c1a  str r3, [sp, #0x1c]
 *   0x08263c1c  ldrb.w r3, [sp, #0x63]
 *   0x08263c20  str r3, [sp, #0x18]
 *   0x08263c22  ldrb.w r3, [sp, #0x62]
 *   0x08263c26  str r3, [sp, #0x14]
 *   0x08263c28  ldrb.w r3, [sp, #0x61]
 *   0x08263c2c  str r3, [sp, #0x10]
 *   0x08263c2e  ldrb.w r3, [sp, #0x60]
 *   0x08263c32  str r3, [sp, #0xc]
 *   0x08263c34  ldrb.w r3, [sp, #0x5f]
 *   0x08263c38  str r3, [sp, #8]
 *   0x08263c3a  ldrb.w r3, [sp, #0x5e]
 *   0x08263c3e  str r3, [sp, #4]
 *   0x08263c40  ldrb.w r3, [sp, #0x5d]
 *   0x08263c44  str r3, [sp]
 *   0x08263c46  ldr r1, [pc, #0x1f8]
 *   0x08263c48  ldrb.w r3, [sp, #0x5c]
 *   0x08263c4c  ldr r0, [pc, #0x1f4]
 *   0x08263c4e  movs r2, #0x10
 *   0x08263c50  bl #0x8309260
 *   0x08263c54  ldr.w sb, [pc, #0x23c]
 *   0x08263c58  ldr r5, [pc, #0x1ec]
 *   0x08263c5a  ldr r7, [pc, #0x1e8]
 *   0x08263c5c  movs r4, #0
 *   0x08263c5e  sub.w sl, sb, #0x5c
 *   0x08263c62  cmp r4, #2
 *   0x08263c64  bne #0x8263d50
 *   0x08263c66  movs r1, #0
 *   0x08263c68  ldr r0, [pc, #0x1e0]
 *   0x08263c6a  bl #0x8205100
 *   0x08263c6e  bl #0x8263b0c
 *   0x08263c72  movs r2, #1
 *   0x08263c74  ldr r1, [pc, #0x1d8]
 *   0x08263c76  mov r4, r0
 *   0x08263c78  ldr r0, [pc, #0x1c8]
 *   0x08263c7a  bl #0x8309260
 *   0x08263c7e  ldr r3, [pc, #0x1d4]
 *   0x08263c80  str r3, [sp, #0x5c]
 *   0x08263c82  ldr r3, [pc, #0x1d4]
 *   0x08263c84  str r3, [sp, #0x60]
 *   0x08263c86  ldr r3, [pc, #0x1d4]
 *   0x08263c88  str r3, [sp, #0x64]
 *   0x08263c8a  ldr r3, [pc, #0x1d4]
 *   0x08263c8c  str r3, [sp, #0x68]
 *   0x08263c8e  add r1, sp, #0x5c
 *   0x08263c90  ldr r3, [pc, #0x1d0]
 *   0x08263c92  str r3, [sp, #0x6c]
 *   0x08263c94  movs r0, #0x23
 *   0x08263c96  bl #0x81fa474
 *   0x08263c9a  ldr r1, [pc, #0x1cc]
 *   0x08263c9c  movs r0, #0x54
 *   0x08263c9e  bl #0x820c770
 *   0x08263ca2  ldr r2, [pc, #0x1c8]
 *   0x08263ca4  mov.w r1, #0x210
 *   0x08263ca8  movs r0, #0
 *   0x08263caa  bl #0x81fd440
 *   0x08263cae  ldr r2, [pc, #0x1c0]
 *   0x08263cb0  movs r1, #0
 *   0x08263cb2  movs r0, #8
 *   0x08263cb4  bl #0x81fd440
 *   0x08263cb8  ldr r2, [pc, #0x1b8]
 *   0x08263cba  movs r1, #0
 *   0x08263cbc  movs r0, #0x10
 *   0x08263cbe  bl #0x81fd440
 *   0x08263cc2  ldr r0, [pc, #0x1b4]
 *   0x08263cc4  bl #0x81fd87c
 *   0x08263cc8  cmp r4, #0
 *   0x08263cca  beq.w #0x8263e30
 *   0x08263cce  ldr r0, [pc, #0x1ac]
 *   0x08263cd0  bl #0x81fd87c
 *   0x08263cd4  ldr r0, [pc, #0x1a8]
 *   0x08263cd6  bl #0x8205fec
 *   0x08263cda  cbz r4, #0x8263ce0
 *   0x08263cdc  bl #0x8265658
 *   0x08263ce0  bl #0x8265088
 *   0x08263ce4  ldr r1, [pc, #0x19c]
 *   0x08263ce6  ldr r0, [pc, #0x15c]
 *   0x08263ce8  movs r2, #0
 *   0x08263cea  bl #0x8309260
 *   0x08263cee  bl #0x820c73c
 *   0x08263cf2  bl #0x82652f0
 *   0x08263cf6  bl #0x8200d40
 *   0x08263cfa  bl #0x8203010
 *   0x08263cfe  bl #0x8265340
 *   0x08263d02  ldr r1, [pc, #0x184]
 *   0x08263d04  ldr r3, [r0]
 *   0x08263d06  ldr r0, [pc, #0x13c]
 *   0x08263d08  movs r2, #1
 *   0x08263d0a  bl #0x8309260
 *   0x08263d0e  bl #0x8265340
 *   0x08263d12  bl #0x820cbac
 *   0x08263d16  bl #0x8221858
 *   0x08263d1a  bl #0x81ead48
 *   0x08263d1e  bl #0x81e98ec
 *   0x08263d22  bl #0x8206c30
 *   0x08263d26  bl #0x8265868
 *   0x08263d2a  add sp, #0x74
 *   0x08263d2c  pop.w {r4, r5, r6, r7, r8, sb, sl, fp, pc}
 *   0x08263d30  mov r1, r4
 *   0x08263d32  add r0, sp, #0x5c
 *   0x08263d34  str r4, [sp, #0x48]
 *   0x08263d36  bl #0x8262d04
 *   0x08263d3a  add r1, sp, #0x5c
 *   0x08263d3c  ldr r2, [sp, #0x48]
 *   0x08263d3e  ldr r0, [pc, #0xfc]
 *   0x08263d40  bl #0x8309de0
 *   0x08263d44  ldrb.w r1, [sp, #0x48]
 *   0x08263d48  add r0, sp, #0x5c
 *   0x08263d4a  bl #0x8262d9c
 *   0x08263d4e  b #0x8263bec
 *   0x08263d50  movs r6, #0x10
 *   0x08263d52  mov r2, r6
 *   0x08263d54  mov r1, r8
 *   0x08263d56  mov r0, r5
 *   0x08263d58  str r6, [sp, #0x48]
 *   0x08263d5a  bl #0x83056a8
 *   0x08263d5e  cmp r0, #0
 *   0x08263d60  bne #0x8263dee
 *   0x08263d62  subw fp, r4, #0xcc2
 *   0x08263d66  uxth.w fp, fp
 *   0x08263d6a  add r2, sp, #0x48
 *   0x08263d6c  add r1, sp, #0x5c
 *   0x08263d6e  mov r0, fp
 *   0x08263d70  bl #0x81e63e0
 *   0x08263d74  cmp r0, #0
 *   0x08263d76  bne #0x8263df4
 *   0x08263d78  ldr r2, [sp, #0x48]
 *   0x08263d7a  add r1, sp, #0x5c
 *   0x08263d7c  mov r0, r5
 *   0x08263d7e  bl #0x8309de0
 *   0x08263d82  ldrb.w r3, [sp, #0x6b]
 *   0x08263d86  str r3, [sp, #0x3c]
 *   0x08263d88  ldrb.w r3, [sp, #0x6a]
 *   0x08263d8c  str r3, [sp, #0x38]
 *   0x08263d8e  ldrb.w r3, [sp, #0x69]
 *   0x08263d92  str r3, [sp, #0x34]
 *   0x08263d94  ldrb.w r3, [sp, #0x68]
 *   0x08263d98  str r3, [sp, #0x30]
 *   0x08263d9a  ldrb.w r3, [sp, #0x67]
 *   0x08263d9e  str r3, [sp, #0x2c]
 *   0x08263da0  ldrb.w r3, [sp, #0x66]
 *   0x08263da4  str r3, [sp, #0x28]
 *   0x08263da6  ldrb.w r3, [sp, #0x65]
 *   0x08263daa  str r3, [sp, #0x24]
 *   0x08263dac  ldrb.w r3, [sp, #0x64]
 *   0x08263db0  str r3, [sp, #0x20]
 *   0x08263db2  ldrb.w r3, [sp, #0x63]
 *   0x08263db6  str r3, [sp, #0x1c]
 *   0x08263db8  ldrb.w r3, [sp, #0x62]
 *   0x08263dbc  str r3, [sp, #0x18]
 *   0x08263dbe  ldrb.w r3, [sp, #0x61]
 *   0x08263dc2  str r3, [sp, #0x14]
 *   0x08263dc4  ldrb.w r3, [sp, #0x60]
 *   0x08263dc8  str r3, [sp, #0x10]
 *   0x08263dca  ldrb.w r3, [sp, #0x5f]
 *   0x08263dce  str r3, [sp, #0xc]
 *   0x08263dd0  ldrb.w r3, [sp, #0x5e]
 *   0x08263dd4  str r3, [sp, #8]
 *   0x08263dd6  ldrb.w r3, [sp, #0x5d]
 *   0x08263dda  str r3, [sp, #4]
 *   0x08263ddc  ldrb.w r3, [sp, #0x5c]
 *   0x08263de0  str r3, [sp]
 *   0x08263de2  movs r2, #0x11
 *   0x08263de4  mov r3, r4
 *   0x08263de6  mov r1, sb
 *   0x08263de8  mov r0, r7
 *   0x08263dea  bl #0x8309260
 *   0x08263dee  adds r4, #1
 *   0x08263df0  adds r5, #0x3c
 *   0x08263df2  b #0x8263c62
 *   0x08263df4  mov r1, r6
 *   0x08263df6  add r0, sp, #0x5c
 *   0x08263df8  bl #0x8262d04
 *   0x08263dfc  mov r2, r6
 *   0x08263dfe  add r1, sp, #0x5c
 *   0x08263e00  mov r0, r5
 *   0x08263e02  bl #0x8309de0
 *   0x08263e06  mov r2, r6
 *   0x08263e08  add r1, sp, #0x5c
 *   0x08263e0a  mov r0, fp
 *   0x08263e0c  bl #0x81e640c
 *   0x08263e10  cbz r0, #0x8263e22
 *   0x08263e12  str r0, [sp]
 *   0x08263e14  ldr r1, [pc, #0x74]
 *   0x08263e16  mov r3, r4
 *   0x08263e18  movs r2, #2
 *   0x08263e1a  mov r0, r7
 *   0x08263e1c  bl #0x8309260
 *   0x08263e20  b #0x8263d82
 *   0x08263e22  mov r3, r4
 *   0x08263e24  movs r2, #1
 *   0x08263e26  mov r1, sl
 *   0x08263e28  mov r0, r7
 *   0x08263e2a  bl #0x8309260
 *   0x08263e2e  b #0x8263d82
 *   0x08263e30  ldr r0, [pc, #0x5c]
 *   0x08263e32  b #0x8263cd0
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081e63e0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081e640c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081e98ec(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081ead48(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fa474(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fd440(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fd87c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08200d40(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08203010(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08204fc4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08205100(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08205fec(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08206be8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08206c04(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08206c30(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082082d0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08209324(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820a7b0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820c73c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820c770(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820cbac(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08221858(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08262d04(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08262d9c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082630c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08263b0c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08265088(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082652f0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08265340(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08265658(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08265868(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082664e4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083056a8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309de0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_08263b64(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08263b64;
L08263b64:
    *(uint32_t *)(_frame + 988) = r4;
    *(uint32_t *)(_frame + 992) = r5;
    *(uint32_t *)(_frame + 996) = r6;
    *(uint32_t *)(_frame + 1000) = r7;
    *(uint32_t *)(_frame + 1004) = r8;
    *(uint32_t *)(_frame + 1008) = r9;
    *(uint32_t *)(_frame + 1012) = r10;
    *(uint32_t *)(_frame + 1016) = r11;
    *(uint32_t *)(_frame + 1020) = lr_;
    r3 = 0x0830B159u;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3));
    *(volatile uint16_t *)((_frame + 940)) = (uint16_t)r3;
    r0 = ext_08204fc4(r0, r1, r2, r3);
    r0 = ext_082082d0(r0, r1, r2, r3);
    r0 = (uint32_t)(uintptr_t)(_frame + 872) + 0x00000044u;
    r0 = ext_0820a7b0(r0, r1, r2, r3);
    r0 = ext_08209324(r0, r1, r2, r3);
    r0 = ext_082664e4(r0, r1, r2, r3);
    r0 = ext_082630c0(r0, r1, r2, r3);
    r0 = 0x0941u;
    r0 = ext_08206be8(r0, r1, r2, r3);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08206c04(r0, r1, r2, r3);
    r3 = 0x0832920Fu;
    r2 = (uint32_t)(uintptr_t)(_frame + 872) + 0x0000004Cu;
    r5 = r3 + 0x00000010u;
    r8 = r2;
L08263ba4:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 4));
    r4 = r2;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)r4 + 0) = r0;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)r4 + 4) = r1;
    r4 += 8;
    { uint64_t _s = (uint64_t)(r3) + (0x00000008u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000008u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    { int64_t _d = (int64_t)(r3) - (r5);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r5)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = r4;
    if (!fZ) goto L08263ba4;
L08263bb4:
    r4 = 0x00000010u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x142082CAu;
    *(volatile uint32_t *)((_frame + 944)) = (uint32_t)r4;
    r2 = r4;
    r1 = r8;
    *(volatile uint32_t *)((_frame + 964)) = r3;
    *(volatile uint32_t *)((uint8_t *)((_frame + 964)) + 4) = r3;
    *(volatile uint32_t *)((_frame + 972)) = r3;
    *(volatile uint32_t *)((uint8_t *)((_frame + 972)) + 4) = r3;
    r0 = ext_083056a8(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08263c54;
L08263bd0:
    r2 = (uint32_t)(uintptr_t)(_frame + 872) + 0x00000048u;
    r1 = (uint32_t)(uintptr_t)(_frame + 872) + 0x0000005Cu;
    r0 = 0xF32Cu;
    r0 = ext_081e63e0(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08263d30;
L08263be2:
    r2 = *(volatile uint32_t *)((_frame + 944));
    r0 = 0x142082CAu;
    r1 = (uint32_t)(uintptr_t)(_frame + 872) + 0x0000005Cu;
    r0 = ext_08309de0(r0, r1, r2, r3);
L08263bec:
    r3 = *(volatile uint8_t *)((_frame + 979));
    *(volatile uint32_t *)((_frame + 928)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)((_frame + 978));
    *(volatile uint32_t *)((_frame + 924)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)((_frame + 977));
    *(volatile uint32_t *)((_frame + 920)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)((_frame + 976));
    *(volatile uint32_t *)((_frame + 916)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)((_frame + 975));
    *(volatile uint32_t *)((_frame + 912)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)((_frame + 974));
    *(volatile uint32_t *)((_frame + 908)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)((_frame + 973));
    *(volatile uint32_t *)((_frame + 904)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)((_frame + 972));
    *(volatile uint32_t *)((_frame + 900)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)((_frame + 971));
    *(volatile uint32_t *)((_frame + 896)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)((_frame + 970));
    *(volatile uint32_t *)((_frame + 892)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)((_frame + 969));
    *(volatile uint32_t *)((_frame + 888)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)((_frame + 968));
    *(volatile uint32_t *)((_frame + 884)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)((_frame + 967));
    *(volatile uint32_t *)((_frame + 880)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)((_frame + 966));
    *(volatile uint32_t *)((_frame + 876)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)((_frame + 965));
    *(volatile uint32_t *)((_frame + 872)) = (uint32_t)r3;
    r1 = 0x060C03FBu;
    r3 = *(volatile uint8_t *)((_frame + 964));
    r0 = 0x08338C18u;
    r2 = 0x00000010u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
L08263c54:
    r9 = 0x060C0503u;
    r5 = 0x14208254u;
    r7 = 0x08338C18u;
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r10 = r9 - 0x0000005Cu;
L08263c62:
    { int64_t _d = (int64_t)(r4) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000002u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08263d50;
L08263c66:
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x142082B0u;
    r0 = ext_08205100(r0, r1, r2, r3);
    r0 = ext_08263b0c(r0, r1, r2, r3);
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x060C058Fu;
    r4 = r0;
    r0 = 0x08338C18u;
    r0 = ext_08309260(r0, r1, r2, r3);
    r3 = 0x08262BA5u;
    *(volatile uint32_t *)((_frame + 964)) = (uint32_t)r3;
    r3 = 0x08262925u;
    *(volatile uint32_t *)((_frame + 968)) = (uint32_t)r3;
    r3 = 0x08262939u;
    *(volatile uint32_t *)((_frame + 972)) = (uint32_t)r3;
    r3 = 0x08262AB5u;
    *(volatile uint32_t *)((_frame + 976)) = (uint32_t)r3;
    r1 = (uint32_t)(uintptr_t)(_frame + 872) + 0x0000005Cu;
    r3 = 0x0826378Du;
    *(volatile uint32_t *)((_frame + 980)) = (uint32_t)r3;
    r0 = 0x00000023u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fa474(r0, r1, r2, r3);
    r1 = 0x08262E35u;
    r0 = 0x00000054u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0820c770(r0, r1, r2, r3);
    r2 = 0x08263EC5u;
    r1 = 0x00000210u;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fd440(r0, r1, r2, r3);
    r2 = 0x08262A69u;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000008u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fd440(r0, r1, r2, r3);
    r2 = 0x08262A19u;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000010u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fd440(r0, r1, r2, r3);
    r0 = 0x083293E0u;
    r0 = ext_081fd87c(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r4) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000000u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08263e30;
L08263cce:
    r0 = 0x08329360u;
L08263cd0:
    r0 = ext_081fd87c(r0, r1, r2, r3);
    r0 = 0x08262955u;
    r0 = ext_08205fec(r0, r1, r2, r3);
    if (r4 == 0) goto L08263ce0;
L08263cdc:
    r0 = ext_08265658(r0, r1, r2, r3);
L08263ce0:
    r0 = ext_08265088(r0, r1, r2, r3);
    r1 = 0x060C05D8u;
    r0 = 0x08338C18u;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = ext_0820c73c(r0, r1, r2, r3);
    r0 = ext_082652f0(r0, r1, r2, r3);
    r0 = ext_08200d40(r0, r1, r2, r3);
    r0 = ext_08203010(r0, r1, r2, r3);
    r0 = ext_08265340(r0, r1, r2, r3);
    r1 = 0x060C0604u;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0));
    r0 = 0x08338C18u;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = ext_08265340(r0, r1, r2, r3);
    r0 = ext_0820cbac(r0, r1, r2, r3);
    r0 = ext_08221858(r0, r1, r2, r3);
    r0 = ext_081ead48(r0, r1, r2, r3);
    r0 = ext_081e98ec(r0, r1, r2, r3);
    r0 = ext_08206c30(r0, r1, r2, r3);
    r0 = ext_08265868(r0, r1, r2, r3);
    r4 = *(uint32_t *)(_frame + 988);
    r5 = *(uint32_t *)(_frame + 992);
    r6 = *(uint32_t *)(_frame + 996);
    r7 = *(uint32_t *)(_frame + 1000);
    r8 = *(uint32_t *)(_frame + 1004);
    r9 = *(uint32_t *)(_frame + 1008);
    r10 = *(uint32_t *)(_frame + 1012);
    r11 = *(uint32_t *)(_frame + 1016);
    return r0;
L08263d30:
    r1 = r4;
    r0 = (uint32_t)(uintptr_t)(_frame + 872) + 0x0000005Cu;
    *(volatile uint32_t *)((_frame + 944)) = (uint32_t)r4;
    r0 = ext_08262d04(r0, r1, r2, r3);
    r1 = (uint32_t)(uintptr_t)(_frame + 872) + 0x0000005Cu;
    r2 = *(volatile uint32_t *)((_frame + 944));
    r0 = 0x142082CAu;
    r0 = ext_08309de0(r0, r1, r2, r3);
    r1 = *(volatile uint8_t *)((_frame + 944));
    r0 = (uint32_t)(uintptr_t)(_frame + 872) + 0x0000005Cu;
    r0 = ext_08262d9c(r0, r1, r2, r3);
    goto L08263bec;
L08263d50:
    r6 = 0x00000010u;
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = r6;
    r1 = r8;
    r0 = r5;
    *(volatile uint32_t *)((_frame + 944)) = (uint32_t)r6;
    r0 = ext_083056a8(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08263dee;
L08263d62:
    r11 = r4 - 0x00000CC2u;
    r11 = r11 & 0xFFFFu;
    r2 = (uint32_t)(uintptr_t)(_frame + 872) + 0x00000048u;
    r1 = (uint32_t)(uintptr_t)(_frame + 872) + 0x0000005Cu;
    r0 = r11;
    r0 = ext_081e63e0(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08263df4;
L08263d78:
    r2 = *(volatile uint32_t *)((_frame + 944));
    r1 = (uint32_t)(uintptr_t)(_frame + 872) + 0x0000005Cu;
    r0 = r5;
    r0 = ext_08309de0(r0, r1, r2, r3);
L08263d82:
    r3 = *(volatile uint8_t *)((_frame + 979));
    *(volatile uint32_t *)((_frame + 932)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)((_frame + 978));
    *(volatile uint32_t *)((_frame + 928)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)((_frame + 977));
    *(volatile uint32_t *)((_frame + 924)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)((_frame + 976));
    *(volatile uint32_t *)((_frame + 920)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)((_frame + 975));
    *(volatile uint32_t *)((_frame + 916)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)((_frame + 974));
    *(volatile uint32_t *)((_frame + 912)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)((_frame + 973));
    *(volatile uint32_t *)((_frame + 908)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)((_frame + 972));
    *(volatile uint32_t *)((_frame + 904)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)((_frame + 971));
    *(volatile uint32_t *)((_frame + 900)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)((_frame + 970));
    *(volatile uint32_t *)((_frame + 896)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)((_frame + 969));
    *(volatile uint32_t *)((_frame + 892)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)((_frame + 968));
    *(volatile uint32_t *)((_frame + 888)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)((_frame + 967));
    *(volatile uint32_t *)((_frame + 884)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)((_frame + 966));
    *(volatile uint32_t *)((_frame + 880)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)((_frame + 965));
    *(volatile uint32_t *)((_frame + 876)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)((_frame + 964));
    *(volatile uint32_t *)((_frame + 872)) = (uint32_t)r3;
    r2 = 0x00000011u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r4;
    r1 = r9;
    r0 = r7;
    r0 = ext_08309260(r0, r1, r2, r3);
L08263dee:
    { uint64_t _s = (uint64_t)(r4) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    { uint64_t _s = (uint64_t)(r5) + (0x0000003Cu);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x0000003Cu) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    goto L08263c62;
L08263df4:
    r1 = r6;
    r0 = (uint32_t)(uintptr_t)(_frame + 872) + 0x0000005Cu;
    r0 = ext_08262d04(r0, r1, r2, r3);
    r2 = r6;
    r1 = (uint32_t)(uintptr_t)(_frame + 872) + 0x0000005Cu;
    r0 = r5;
    r0 = ext_08309de0(r0, r1, r2, r3);
    r2 = r6;
    r1 = (uint32_t)(uintptr_t)(_frame + 872) + 0x0000005Cu;
    r0 = r11;
    r0 = ext_081e640c(r0, r1, r2, r3);
    if (r0 == 0) goto L08263e22;
L08263e12:
    *(volatile uint32_t *)((_frame + 872)) = (uint32_t)r0;
    r1 = 0x060C0447u;
    r3 = r4;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r7;
    r0 = ext_08309260(r0, r1, r2, r3);
    goto L08263d82;
L08263e22:
    r3 = r4;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r10;
    r0 = r7;
    r0 = ext_08309260(r0, r1, r2, r3);
    goto L08263d82;
L08263e30:
    r0 = 0x08329358u;
    goto L08263cd0;
    return r0;
}

/*
 * func_082e4de0 — S865 CM4 image, flash 0x082E4DE0, 680 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x082e4de0  push.w {r4, r5, r6, r7, r8, lr}
 *   0x082e4de4  mov r4, r1
 *   0x082e4de6  ldr r1, [r0, #4]
 *   0x082e4de8  ldrb r3, [r1, #8]
 *   0x082e4dea  strb r3, [r4]
 *   0x082e4dec  mov r8, r2
 *   0x082e4dee  ldrb r3, [r4, #1]
 *   0x082e4df0  ldrb r2, [r1, #9]
 *   0x082e4df2  bfi r3, r2, #0, #3
 *   0x082e4df6  strb r3, [r4, #1]
 *   0x082e4df8  ldrb r2, [r1, #0xa]
 *   0x082e4dfa  ldrb r3, [r4, #2]
 *   0x082e4dfc  bfi r3, r2, #0, #4
 *   0x082e4e00  strb r3, [r4, #2]
 *   0x082e4e02  ldrb r2, [r1, #0xb]
 *   0x082e4e04  ldrb r3, [r4, #3]
 *   0x082e4e06  bfi r3, r2, #0, #4
 *   0x082e4e0a  strb r3, [r4, #3]
 *   0x082e4e0c  ldrb r3, [r1, #0xc]
 *   0x082e4e0e  strb r3, [r4, #4]
 *   0x082e4e10  ldrb r3, [r1, #0xe]
 *   0x082e4e12  strb r3, [r4, #5]
 *   0x082e4e14  ldrb r3, [r1, #0xf]
 *   0x082e4e16  strb r3, [r4, #6]
 *   0x082e4e18  ldrb r3, [r1, #0x10]
 *   0x082e4e1a  strb r3, [r4, #7]
 *   0x082e4e1c  ldrb r3, [r1, #0xd]
 *   0x082e4e1e  strb r3, [r4, #8]
 *   0x082e4e20  ldrb r3, [r1, #0x11]
 *   0x082e4e22  strb r3, [r4, #9]
 *   0x082e4e24  ldrb.w r3, [r0, #0xf2]
 *   0x082e4e28  strb.w r3, [r4, #0x57]
 *   0x082e4e2c  ldrb.w r3, [r0, #0x102]
 *   0x082e4e30  strb.w r3, [r4, #0x58]
 *   0x082e4e34  ldrb.w r3, [r0, #0x103]
 *   0x082e4e38  strb.w r3, [r4, #0x59]
 *   0x082e4e3c  ldrb.w r3, [r0, #0x104]
 *   0x082e4e40  strb.w r3, [r4, #0x5a]
 *   0x082e4e44  ldrb.w r3, [r0, #0x105]
 *   0x082e4e48  strb.w r3, [r4, #0x5b]
 *   0x082e4e4c  ldrb.w r3, [r0, #0x106]
 *   0x082e4e50  strb.w r3, [r4, #0x5c]
 *   0x082e4e54  mov r5, r0
 *   0x082e4e56  ldrb.w r3, [r0, #0x107]
 *   0x082e4e5a  strb.w r3, [r4, #0x5d]
 *   0x082e4e5e  sub sp, #0x18
 *   0x082e4e60  add.w r1, r0, #0x108
 *   0x082e4e64  movs r2, #0xc
 *   0x082e4e66  add.w r0, r4, #0x5e
 *   0x082e4e6a  bl #0x8309de0
 *   0x082e4e6e  ldrh.w r3, [r5, #0x114]
 *   0x082e4e72  strh.w r3, [r4, #0x6a]
 *   0x082e4e76  ldrh.w r3, [r5, #0x116]
 *   0x082e4e7a  strh.w r3, [r4, #0x6c]
 *   0x082e4e7e  ldr.w r3, [r5, #0xb0]
 *   0x082e4e82  str.w r3, [r4, #0x6e]
 *   0x082e4e86  ldrh.w r3, [r5, #0xbc]
 *   0x082e4e8a  strh.w r3, [r4, #0x72]
 *   0x082e4e8e  ldrh.w r3, [r5, #0xbe]
 *   0x082e4e92  strh.w r3, [r4, #0x74]
 *   0x082e4e96  ldrh.w r3, [r5, #0xc0]
 *   0x082e4e9a  strh.w r3, [r4, #0x76]
 *   0x082e4e9e  ldr r6, [r5, #0xc]
 *   0x082e4ea0  movs r2, #5
 *   0x082e4ea2  mov r1, r6
 *   0x082e4ea4  add.w r0, r4, #0xa
 *   0x082e4ea8  bl #0x8309de0
 *   0x082e4eac  add.w r7, r4, #0x10
 *   0x082e4eb0  movs r2, #6
 *   0x082e4eb2  adds r1, r6, r2
 *   0x082e4eb4  mov r0, r7
 *   0x082e4eb6  bl #0x8309de0
 *   0x082e4eba  movs r2, #0x10
 *   0x082e4ebc  add.w r1, r6, #0x14
 *   0x082e4ec0  add.w r0, r4, #0x16
 *   0x082e4ec4  bl #0x8309de0
 *   0x082e4ec8  movs r2, #0xa
 *   0x082e4eca  add.w r1, r6, #0x26
 *   0x082e4ece  add.w r0, r4, #0x26
 *   0x082e4ed2  bl #0x8309de0
 *   0x082e4ed6  ldrb r3, [r6, #5]
 *   0x082e4ed8  strb r3, [r4, #0xf]
 *   0x082e4eda  ldr r3, [r6, #0x4c]
 *   0x082e4edc  str r3, [r4, #0x34]
 *   0x082e4ede  ldrh.w r3, [r6, #0x48]
 *   0x082e4ee2  strh r3, [r4, #0x30]
 *   0x082e4ee4  ldr r3, [r6, #0x50]
 *   0x082e4ee6  str r3, [r4, #0x38]
 *   0x082e4ee8  ldr r3, [r6, #0x5c]
 *   0x082e4eea  str r3, [r4, #0x3c]
 *   0x082e4eec  ldr r3, [r6, #0x60]
 *   0x082e4eee  str r3, [r4, #0x40]
 *   0x082e4ef0  ldr r3, [r6, #0x30]
 *   0x082e4ef2  str r3, [r4, #0x44]
 *   0x082e4ef4  ldrb.w r3, [r6, #0x34]
 *   0x082e4ef8  strb.w r3, [r4, #0x48]
 *   0x082e4efc  ldr r3, [r6, #0x38]
 *   0x082e4efe  str.w r3, [r4, #0x49]
 *   0x082e4f02  ldrb.w r3, [r6, #0x3c]
 *   0x082e4f06  strb.w r3, [r4, #0x4d]
 *   0x082e4f0a  ldrb.w r3, [r6, #0x24]
 *   0x082e4f0e  strb.w r3, [r4, #0x4e]
 *   0x082e4f12  movs r2, #8
 *   0x082e4f14  add.w r1, r6, #0xc
 *   0x082e4f18  add.w r0, r4, #0x4f
 *   0x082e4f1c  bl #0x8309de0
 *   0x082e4f20  cmp.w r8, #0
 *   0x082e4f24  beq #0x82e4f9e
 *   0x082e4f26  ldr r3, [r4, #0x44]
 *   0x082e4f28  adds r3, #1
 *   0x082e4f2a  str r3, [r4, #0x44]
 *   0x082e4f2c  cbnz r3, #0x82e4f3c
 *   0x082e4f2e  ldrb.w r3, [r4, #0x48]
 *   0x082e4f32  adds r3, #1
 *   0x082e4f34  and r3, r3, #0xf
 *   0x082e4f38  strb.w r3, [r4, #0x48]
 *   0x082e4f3c  ldr.w r3, [r4, #0x49]
 *   0x082e4f40  adds r3, #1
 *   0x082e4f42  str.w r3, [r4, #0x49]
 *   0x082e4f46  cbnz r3, #0x82e4f56
 *   0x082e4f48  ldrb.w r3, [r4, #0x4d]
 *   0x082e4f4c  adds r3, #1
 *   0x082e4f4e  and r3, r3, #0xf
 *   0x082e4f52  strb.w r3, [r4, #0x4d]
 *   0x082e4f56  ldr r0, [r6, #0x30]
 *   0x082e4f58  adds r0, #1
 *   0x082e4f5a  str r0, [r6, #0x30]
 *   0x082e4f5c  cbnz r0, #0x82e4f6c
 *   0x082e4f5e  ldrb.w r3, [r6, #0x34]
 *   0x082e4f62  adds r3, #1
 *   0x082e4f64  and r3, r3, #0xf
 *   0x082e4f68  strb.w r3, [r6, #0x34]
 *   0x082e4f6c  ldr r1, [r6, #0x38]
 *   0x082e4f6e  adds r1, #1
 *   0x082e4f70  str r1, [r6, #0x38]
 *   0x082e4f72  cbnz r1, #0x82e4f82
 *   0x082e4f74  ldrb.w r3, [r6, #0x3c]
 *   0x082e4f78  adds r3, #1
 *   0x082e4f7a  and r3, r3, #0xf
 *   0x082e4f7e  strb.w r3, [r6, #0x3c]
 *   0x082e4f82  ldrb.w r3, [r6, #0x34]
 *   0x082e4f86  strd r0, r3, [sp, #8]
 *   0x082e4f8a  ldrb.w r3, [r6, #0x3c]
 *   0x082e4f8e  movs r2, #5
 *   0x082e4f90  strd r1, r3, [sp]
 *   0x082e4f94  movs r0, #1
 *   0x082e4f96  ldr r1, [pc, #0xf0]
 *   0x082e4f98  mov r3, r8
 *   0x082e4f9a  bl #0x81fd344
 *   0x082e4f9e  ldrb.w r3, [r5, #0x64]
 *   0x082e4fa2  strb.w r3, [r4, #0x78]
 *   0x082e4fa6  ldrb.w r3, [r5, #0x65]
 *   0x082e4faa  strb.w r3, [r4, #0x79]
 *   0x082e4fae  ldr r3, [r5, #0x68]
 *   0x082e4fb0  str r3, [r4, #0x7c]
 *   0x082e4fb2  movs r2, #0xa
 *   0x082e4fb4  add.w r1, r5, #0x6c
 *   0x082e4fb8  add.w r6, r4, #0x8c
 *   0x082e4fbc  add.w r0, r4, #0x80
 *   0x082e4fc0  bl #0x8309de0
 *   0x082e4fc4  movs r2, #6
 *   0x082e4fc6  add.w r1, r5, #0x150
 *   0x082e4fca  mov r0, r6
 *   0x082e4fcc  bl #0x8309de0
 *   0x082e4fd0  ldr r3, [r5, #0x58]
 *   0x082e4fd2  str.w r3, [r4, #0x92]
 *   0x082e4fd6  ldrb.w r3, [r5, #0x1a6]
 *   0x082e4fda  strb.w r3, [r4, #0x98]
 *   0x082e4fde  ldrh.w r3, [r5, #0x1a4]
 *   0x082e4fe2  strh.w r3, [r4, #0x96]
 *   0x082e4fe6  ldrb.w r3, [r5, #0x19c]
 *   0x082e4fea  strb.w r3, [r4, #0xa1]
 *   0x082e4fee  ldrb.w r3, [r5, #0x1a0]
 *   0x082e4ff2  strb.w r3, [r4, #0x9c]
 *   0x082e4ff6  ldrb.w r3, [r5, #0x19f]
 *   0x082e4ffa  strb.w r3, [r4, #0x9b]
 *   0x082e4ffe  ldrb.w r3, [r5, #0x194]
 *   0x082e5002  strb.w r3, [r4, #0x9a]
 *   0x082e5006  ldrb.w r3, [r5, #0x193]
 *   0x082e500a  strb.w r3, [r4, #0x99]
 *   0x082e500e  ldr.w r3, [r5, #0x198]
 *   0x082e5012  str.w r3, [r4, #0x9d]
 *   0x082e5016  ldr r2, [r5, #0xc]
 *   0x082e5018  ldrb r1, [r2, #0xb]
 *   0x082e501a  ldrb r3, [r2, #6]
 *   0x082e501c  str r1, [sp, #0x10]
 *   0x082e501e  ldrb r1, [r2, #0xa]
 *   0x082e5020  str r1, [sp, #0xc]
 *   0x082e5022  ldrb r1, [r2, #9]
 *   0x082e5024  str r1, [sp, #8]
 *   0x082e5026  ldrb r1, [r2, #8]
 *   0x082e5028  str r1, [sp, #4]
 *   0x082e502a  ldrb r2, [r2, #7]
 *   0x082e502c  ldr r1, [pc, #0x5c]
 *   0x082e502e  str r2, [sp]
 *   0x082e5030  movs r0, #0
 *   0x082e5032  movs r2, #6
 *   0x082e5034  bl #0x81fd344
 *   0x082e5038  ldrb.w r3, [r5, #0x155]
 *   0x082e503c  str r3, [sp, #0x10]
 *   0x082e503e  ldrb.w r3, [r5, #0x154]
 *   0x082e5042  str r3, [sp, #0xc]
 *   0x082e5044  ldrb.w r3, [r5, #0x153]
 *   0x082e5048  str r3, [sp, #8]
 *   0x082e504a  ldrb.w r3, [r5, #0x152]
 *   0x082e504e  str r3, [sp, #4]
 *   0x082e5050  ldrb.w r3, [r5, #0x151]
 *   0x082e5054  ldr r1, [pc, #0x38]
 *   0x082e5056  str r3, [sp]
 *   0x082e5058  movs r2, #6
 *   0x082e505a  movs r0, #0
 *   0x082e505c  ldrb.w r3, [r5, #0x150]
 *   0x082e5060  bl #0x81fd344
 *   0x082e5064  movs r2, #6
 *   0x082e5066  mov r1, r6
 *   0x082e5068  mov r0, r7
 *   0x082e506a  bl #0x83056a8
 *   0x082e506e  cbz r0, #0x82e5082
 *   0x082e5070  ldr r1, [pc, #0x20]
 *   0x082e5072  ldr r0, [pc, #0x24]
 *   0x082e5074  movw r2, #0x696
 *   0x082e5078  add sp, #0x18
 *   0x082e507a  pop.w {r4, r5, r6, r7, r8, lr}
 *   0x082e507e  b.w #0x8267dd4
 *   0x082e5082  add sp, #0x18
 *   0x082e5084  pop.w {r4, r5, r6, r7, r8, pc}
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fd344(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083056a8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309de0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_082e4de0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082e4de0;
L082e4de0:
    *(uint32_t *)(_frame + 1000) = r4;
    *(uint32_t *)(_frame + 1004) = r5;
    *(uint32_t *)(_frame + 1008) = r6;
    *(uint32_t *)(_frame + 1012) = r7;
    *(uint32_t *)(_frame + 1016) = r8;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = r1;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 4));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + 8));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4)) = (uint8_t)r3;
    r8 = r2;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1));
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + 9));
    r3 = (r3 & ~0x00000007u) | ((r2 << 0) & 0x00000007u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1)) = (uint8_t)r3;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + 10));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 2));
    r3 = (r3 & ~0x0000000Fu) | ((r2 << 0) & 0x0000000Fu);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 2)) = (uint8_t)r3;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + 11));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 3));
    r3 = (r3 & ~0x0000000Fu) | ((r2 << 0) & 0x0000000Fu);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 3)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + 12));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 4)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + 14));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 5)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + 15));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 6)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + 16));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 7)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + 13));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 8)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + 17));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 9)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 242));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 87)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 258));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 88)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 259));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 89)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 260));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 90)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 261));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 91)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 262));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 92)) = (uint8_t)r3;
    r5 = r0;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 263));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 93)) = (uint8_t)r3;
    r1 = r0 + 0x00000108u;
    r2 = 0x0000000Cu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r4 + 0x0000005Eu;
    r0 = ext_08309de0(r0, r1, r2, r3);
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 276));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 106)) = (uint16_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 278));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 108)) = (uint16_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 176));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 110)) = (uint32_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 188));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 114)) = (uint16_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 190));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 116)) = (uint16_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 192));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 118)) = (uint16_t)r3;
    r6 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 12));
    r2 = 0x00000005u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r6;
    r0 = r4 + 0x0000000Au;
    r0 = ext_08309de0(r0, r1, r2, r3);
    r7 = r4 + 0x00000010u;
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { uint64_t _s = (uint64_t)(r6) + (r2);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r6) ^ _res) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    r0 = r7;
    r0 = ext_08309de0(r0, r1, r2, r3);
    r2 = 0x00000010u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r6 + 0x00000014u;
    r0 = r4 + 0x00000016u;
    r0 = ext_08309de0(r0, r1, r2, r3);
    r2 = 0x0000000Au;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r6 + 0x00000026u;
    r0 = r4 + 0x00000026u;
    r0 = ext_08309de0(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 5));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 15)) = (uint8_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 76));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 52)) = (uint32_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6 + 72));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 48)) = (uint16_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 80));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 56)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 92));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 60)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 96));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 64)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 48));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 68)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 52));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 72)) = (uint8_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 56));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 73)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 60));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 77)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 36));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 78)) = (uint8_t)r3;
    r2 = 0x00000008u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r6 + 0x0000000Cu;
    r0 = r4 + 0x0000004Fu;
    r0 = ext_08309de0(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r8) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (0x00000000u)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082e4f9e;
L082e4f26:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 68));
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 68)) = (uint32_t)r3;
    if (r3 != 0) goto L082e4f3c;
L082e4f2e:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 72));
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r3 = (r3 & 0x0000000Fu);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 72)) = (uint8_t)r3;
L082e4f3c:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 73));
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 73)) = (uint32_t)r3;
    if (r3 != 0) goto L082e4f56;
L082e4f48:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 77));
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r3 = (r3 & 0x0000000Fu);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 77)) = (uint8_t)r3;
L082e4f56:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 48));
    { uint64_t _s = (uint64_t)(r0) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 48)) = (uint32_t)r0;
    if (r0 != 0) goto L082e4f6c;
L082e4f5e:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 52));
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r3 = (r3 & 0x0000000Fu);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 52)) = (uint8_t)r3;
L082e4f6c:
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 56));
    { uint64_t _s = (uint64_t)(r1) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r1) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 56)) = (uint32_t)r1;
    if (r1 != 0) goto L082e4f82;
L082e4f74:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 60));
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r3 = (r3 & 0x0000000Fu);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 60)) = (uint8_t)r3;
L082e4f82:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 52));
    *(volatile uint32_t *)((_frame + 984)) = r0;
    *(volatile uint32_t *)((uint8_t *)((_frame + 984)) + 4) = r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 60));
    r2 = 0x00000005u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 976)) = r1;
    *(volatile uint32_t *)((uint8_t *)((_frame + 976)) + 4) = r3;
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x060D2526u;
    r3 = r8;
    r0 = ext_081fd344(r0, r1, r2, r3);
L082e4f9e:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 100));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 120)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 101));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 121)) = (uint8_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 104));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 124)) = (uint32_t)r3;
    r2 = 0x0000000Au;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r5 + 0x0000006Cu;
    r6 = r4 + 0x0000008Cu;
    r0 = r4 + 0x00000080u;
    r0 = ext_08309de0(r0, r1, r2, r3);
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r5 + 0x00000150u;
    r0 = r6;
    r0 = ext_08309de0(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 88));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 146)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 422));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 152)) = (uint8_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 420));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 150)) = (uint16_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 412));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 161)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 416));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 156)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 415));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 155)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 404));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 154)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 403));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 153)) = (uint8_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 408));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 157)) = (uint32_t)r3;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 12));
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 11));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 6));
    *(volatile uint32_t *)((_frame + 992)) = (uint32_t)r1;
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 10));
    *(volatile uint32_t *)((_frame + 988)) = (uint32_t)r1;
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 9));
    *(volatile uint32_t *)((_frame + 984)) = (uint32_t)r1;
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 8));
    *(volatile uint32_t *)((_frame + 980)) = (uint32_t)r1;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 7));
    r1 = 0x060D2580u;
    *(volatile uint32_t *)((_frame + 976)) = (uint32_t)r2;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fd344(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 341));
    *(volatile uint32_t *)((_frame + 992)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 340));
    *(volatile uint32_t *)((_frame + 988)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 339));
    *(volatile uint32_t *)((_frame + 984)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 338));
    *(volatile uint32_t *)((_frame + 980)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 337));
    r1 = 0x060D25DCu;
    *(volatile uint32_t *)((_frame + 976)) = (uint32_t)r3;
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 336));
    r0 = ext_081fd344(r0, r1, r2, r3);
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r6;
    r0 = r7;
    r0 = ext_083056a8(r0, r1, r2, r3);
    if (r0 == 0) goto L082e5082;
L082e5070:
    r1 = 0x0833158Eu;
    r0 = 0x0832E881u;
    r2 = 0x0696u;
    r4 = *(uint32_t *)(_frame + 1000);
    r5 = *(uint32_t *)(_frame + 1004);
    r6 = *(uint32_t *)(_frame + 1008);
    r7 = *(uint32_t *)(_frame + 1012);
    r8 = *(uint32_t *)(_frame + 1016);
    lr_ = *(uint32_t *)(_frame + 1020);
    return r0;
L082e5082:
    r4 = *(uint32_t *)(_frame + 1000);
    r5 = *(uint32_t *)(_frame + 1004);
    r6 = *(uint32_t *)(_frame + 1008);
    r7 = *(uint32_t *)(_frame + 1012);
    r8 = *(uint32_t *)(_frame + 1016);
    return r0;
    return r0;
}

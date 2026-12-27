/*
 * func_082e1c4c — S865 CM4 image, flash 0x082E1C4C, 1974 bytes.
 * GENERATED candidate (tools/gen_band.py, sim backend) from
 * the original:
 *   0x082e1c4c  push.w {r4, r5, r6, r7, r8, sb, sl, fp, lr}
 *   0x082e1c50  vpush {d8}
 *   0x082e1c54  ldrh.w sb, [r0]
 *   0x082e1c58  ldr r6, [pc, #0x1d0]
 *   0x082e1c5a  add sb, r0
 *   0x082e1c5c  movw r2, #0x14b4
 *   0x082e1c60  ldrb.w r8, [sb, #4]
 *   0x082e1c64  ldr.w r4, [sb, #0x1c]
 *   0x082e1c68  rsb r3, r8, r8, lsl #4
 *   0x082e1c6c  sub sp, #0x6c
 *   0x082e1c6e  lsl.w fp, r3, #3
 *   0x082e1c72  add.w r3, r2, r3, lsl #3
 *   0x082e1c76  add r3, r6
 *   0x082e1c78  str r3, [sp, #0x20]
 *   0x082e1c7a  ldr r0, [sp, #0x20]
 *   0x082e1c7c  ldrb.w r3, [sb, #2]
 *   0x082e1c80  str r3, [sp, #0x18]
 *   0x082e1c82  bl #0x8309a60
 *   0x082e1c86  movs r0, #0x78
 *   0x082e1c88  mul r0, r0, r8
 *   0x082e1c8c  adds r5, r6, r0
 *   0x082e1c8e  movw ip, #0x14b5
 *   0x082e1c92  ldrb.w r3, [sb, #5]
 *   0x082e1c96  strb.w r3, [r5, ip]
 *   0x082e1c9a  movw r3, #0x14b6
 *   0x082e1c9e  movs r2, #1
 *   0x082e1ca0  strb r2, [r5, r3]
 *   0x082e1ca2  movw r3, #0x14b8
 *   0x082e1ca6  ldrb.w r1, [sb, #3]
 *   0x082e1caa  strb r1, [r5, r3]
 *   0x082e1cac  movw r3, #0x14b7
 *   0x082e1cb0  ldrb.w r1, [sb, #4]
 *   0x082e1cb4  strb r1, [r5, r3]
 *   0x082e1cb6  movw r1, #0x14fc
 *   0x082e1cba  ldr.w r3, [sb, #0x2c]
 *   0x082e1cbe  str r3, [r5, r1]
 *   0x082e1cc0  add.w r1, r5, #0x1500
 *   0x082e1cc4  ldr.w r3, [sb, #0x28]
 *   0x082e1cc8  str r3, [r1]
 *   0x082e1cca  movw r3, #0x14b9
 *   0x082e1cce  ldrb r1, [r4, #2]
 *   0x082e1cd0  strb r1, [r5, r3]
 *   0x082e1cd2  movw r3, #0x14bb
 *   0x082e1cd6  ldrb r1, [r4]
 *   0x082e1cd8  strb r1, [r5, r3]
 *   0x082e1cda  movw r3, #0x14ec
 *   0x082e1cde  ldr r7, [r4, #0x78]
 *   0x082e1ce0  ldr r1, [r5, r3]
 *   0x082e1ce2  str r7, [r1]
 *   0x082e1ce4  ldr r1, [r5, r3]
 *   0x082e1ce6  ldrb.w lr, [r4, #0x75]
 *   0x082e1cea  strb.w lr, [r1, #4]
 *   0x082e1cee  ldr r1, [r5, r3]
 *   0x082e1cf0  ldrb.w lr, [r4, #0x76]
 *   0x082e1cf4  strb.w lr, [r1, #5]
 *   0x082e1cf8  ldr r1, [r5, r3]
 *   0x082e1cfa  ldrb.w lr, [r4, #0x77]
 *   0x082e1cfe  strb.w lr, [r1, #6]
 *   0x082e1d02  ldr r1, [r5, r3]
 *   0x082e1d04  ldrb.w sl, [sb, #5]
 *   0x082e1d08  ldrb.w lr, [r1, #7]
 *   0x082e1d0c  bfi lr, sl, #0, #4
 *   0x082e1d10  strb.w lr, [r1, #7]
 *   0x082e1d14  ldr r1, [r5, r3]
 *   0x082e1d16  ldrb.w lr, [r1, #7]
 *   0x082e1d1a  bfc lr, #4, #1
 *   0x082e1d1e  strb.w lr, [r1, #7]
 *   0x082e1d22  ldr r1, [r5, r3]
 *   0x082e1d24  strb r2, [r1, #0x11]
 *   0x082e1d26  ldr r3, [r5, r3]
 *   0x082e1d28  movs r1, #8
 *   0x082e1d2a  strh r1, [r3, #0x3c]
 *   0x082e1d2c  ldr r3, [pc, #0x100]
 *   0x082e1d2e  add r0, r3
 *   0x082e1d30  movw r3, #0xffff
 *   0x082e1d34  str r3, [r0, #4]
 *   0x082e1d36  ldrh r1, [r4, #0x14]
 *   0x082e1d38  ldr r3, [r4, #0x30]
 *   0x082e1d3a  add r3, r1
 *   0x082e1d3c  movw r1, #0x14c4
 *   0x082e1d40  str r3, [r5, r1]
 *   0x082e1d42  ldrb.w r3, [r5, ip]
 *   0x082e1d46  add.w ip, sp, #0x58
 *   0x082e1d4a  cmp r3, #0
 *   0x082e1d4c  bne #0x82e1e02
 *   0x082e1d4e  ldrh r0, [r4, #0x14]
 *   0x082e1d50  ldrb.w r3, [sb, #4]
 *   0x082e1d54  ldr r1, [r4, #0x30]
 *   0x082e1d56  str r2, [sp, #8]
 *   0x082e1d58  mov.w r2, #-1
 *   0x082e1d5c  str r2, [sp, #4]
 *   0x082e1d5e  ldrh r2, [r4, #0xe]
 *   0x082e1d60  str r2, [sp]
 *   0x082e1d62  add r1, r0
 *   0x082e1d64  adds r3, #0xe
 *   0x082e1d66  uxth r2, r1
 *   0x082e1d68  uxtb r3, r3
 *   0x082e1d6a  mov r1, ip
 *   0x082e1d6c  add r0, sp, #0x60
 *   0x082e1d6e  bl #0x8309230
 *   0x082e1d72  ldr r1, [pc, #0xc0]
 *   0x082e1d74  ldr r3, [sp, #0x18]
 *   0x082e1d76  movs r2, #0x70
 *   0x082e1d78  mla r2, r2, r3, r1
 *   0x082e1d7c  add.w r5, r5, #0x1500
 *   0x082e1d80  add.w r3, r2, #0xa
 *   0x082e1d84  adds r5, #0x10
 *   0x082e1d86  add.w ip, r2, #0x1a
 *   0x082e1d8a  mov lr, r1
 *   0x082e1d8c  ldr r0, [r3]
 *   0x082e1d8e  ldr r1, [r3, #4]
 *   0x082e1d90  mov r2, r5
 *   0x082e1d92  stm r2!, {r0, r1}
 *   0x082e1d94  adds r3, #8
 *   0x082e1d96  cmp r3, ip
 *   0x082e1d98  mov r5, r2
 *   0x082e1d9a  bne #0x82e1d8c
 *   0x082e1d9c  ldrh r3, [r3]
 *   0x082e1d9e  strh r3, [r2]
 *   0x082e1da0  ldr r1, [sp, #0x18]
 *   0x082e1da2  ldr.w r2, [sb, #0x18]
 *   0x082e1da6  movs r3, #0x70
 *   0x082e1da8  mla lr, r3, r1, lr
 *   0x082e1dac  str.w r2, [lr, #0x60]
 *   0x082e1db0  add.w r7, fp, #0x1500
 *   0x082e1db4  adds r7, #4
 *   0x082e1db6  adds r3, r6, r7
 *   0x082e1db8  vmov s17, r3
 *   0x082e1dbc  movs r3, #0
 *   0x082e1dbe  str r3, [sp, #0x28]
 *   0x082e1dc0  mov fp, r3
 *   0x082e1dc2  movs r3, #0x78
 *   0x082e1dc4  mul r3, r3, r8
 *   0x082e1dc8  ldr r6, [pc, #0x60]
 *   0x082e1dca  str r3, [sp, #0x24]
 *   0x082e1dcc  ldrb r2, [r4]
 *   0x082e1dce  ldrb.w r3, [sp, #0x28]
 *   0x082e1dd2  cmp r2, r3
 *   0x082e1dd4  bhi #0x82e1e38
 *   0x082e1dd6  ldr.w r3, [fp, #0x234]
 *   0x082e1dda  ldr r3, [r3, #0x44]
 *   0x082e1ddc  ldr.w r0, [r3, #0x23c]
 *   0x082e1de0  bl #0x8308c30
 *   0x082e1de4  ldrb.w r3, [sb, #5]
 *   0x082e1de8  cbnz r3, #0x82e1df8
 *   0x082e1dea  ldr r3, [pc, #0x48]
 *   0x082e1dec  ldr r1, [sp, #0x18]
 *   0x082e1dee  movs r2, #0x70
 *   0x082e1df0  mla r3, r2, r1, r3
 *   0x082e1df4  ldr r2, [sp, #0x20]
 *   0x082e1df6  str r2, [r3, #0x64]
 *   0x082e1df8  add sp, #0x6c
 *   0x082e1dfa  vpop {d8}
 *   0x082e1dfe  pop.w {r4, r5, r6, r7, r8, sb, sl, fp, pc}
 *   0x082e1e02  ldr r1, [sp, #0x18]
 *   0x082e1e04  mov.w r3, #0x134
 *   0x082e1e08  mla r3, r3, r1, r6
 *   0x082e1e0c  ldr.w r3, [r3, #0x2d8]
 *   0x082e1e10  ldr r1, [r3, #0x18]
 *   0x082e1e12  str r1, [sp, #0x64]
 *   0x082e1e14  ldrh r3, [r3, #0x14]
 *   0x082e1e16  strh.w r3, [sp, #0x60]
 *   0x082e1e1a  ldrd r0, r1, [sb, #0x38]
 *   0x082e1e1e  movw r3, #0x14c2
 *   0x082e1e22  stm.w ip, {r0, r1}
 *   0x082e1e26  strb r2, [r5, r3]
 *   0x082e1e28  b #0x82e1db0
 *   0x082e1e38  add.w r2, sb, r3
 *   0x082e1e3c  str r2, [sp, #0x34]
 *   0x082e1e3e  ldrb r2, [r2, #0xb]
 *   0x082e1e40  str r2, [sp, #0x1c]
 *   0x082e1e42  ldr r1, [sp, #0x1c]
 *   0x082e1e44  mov.w r2, #0x24c
 *   0x082e1e48  mul r8, r2, r1
 *   0x082e1e4c  addw r1, r8, #0xb84
 *   0x082e1e50  adds r3, #8
 *   0x082e1e52  add.w fp, r1, r6
 *   0x082e1e56  ldr.w r3, [sb, r3, lsl #2]
 *   0x082e1e5a  str r3, [sp, #0x14]
 *   0x082e1e5c  movs r1, #0
 *   0x082e1e5e  mov r0, fp
 *   0x082e1e60  bl #0x82665c0
 *   0x082e1e64  ldr r3, [sp, #0x34]
 *   0x082e1e66  ldrb r3, [r3, #0xb]
 *   0x082e1e68  add.w r5, r6, r8
 *   0x082e1e6c  adds r3, #0x1a
 *   0x082e1e6e  strb.w r3, [r5, #0xb87]
 *   0x082e1e72  mov r0, fp
 *   0x082e1e74  bl #0x8308f20
 *   0x082e1e78  ldr.w r3, [r5, #0xc58]
 *   0x082e1e7c  str r3, [sp, #0x10]
 *   0x082e1e7e  ldrh r3, [r4, #0xe]
 *   0x082e1e80  strh.w r3, [r5, #0xbdc]
 *   0x082e1e84  rsb r2, r3, r3, lsl #5
 *   0x082e1e88  add.w r3, r3, r2, lsl #2
 *   0x082e1e8c  ldr r2, [sp, #0x24]
 *   0x082e1e8e  ldr.w r7, [r5, #0xc5c]
 *   0x082e1e92  add.w sl, r6, r2
 *   0x082e1e96  movw r2, #0x14c4
 *   0x082e1e9a  add.w r3, r3, r3, lsl #2
 *   0x082e1e9e  ldr.w r2, [sl, r2]
 *   0x082e1ea2  rsb r3, r2, r3, lsl #1
 *   0x082e1ea6  strh.w r3, [r5, #0xbde]
 *   0x082e1eaa  ldr r3, [r4, #0x20]
 *   0x082e1eac  str.w r3, [r5, #0xbe0]
 *   0x082e1eb0  movs r2, #1
 *   0x082e1eb2  ldr r3, [sp, #0x14]
 *   0x082e1eb4  strb.w r2, [r5, #0xb94]
 *   0x082e1eb8  ldr r3, [r3, #4]
 *   0x082e1eba  str.w r3, [r5, #0xbfc]
 *   0x082e1ebe  ldrb r3, [r4, #9]
 *   0x082e1ec0  strb.w r3, [r5, #0xbe8]
 *   0x082e1ec4  ldrb r3, [r4, #5]
 *   0x082e1ec6  strb.w r3, [r5, #0xc6e]
 *   0x082e1eca  ldrb r3, [r4, #7]
 *   0x082e1ecc  strb.w r3, [r5, #0xc6f]
 *   0x082e1ed0  ldrh r3, [r4, #0xc]
 *   0x082e1ed2  strh.w r3, [r5, #0xc6c]
 *   0x082e1ed6  ldr r3, [r4, #0x24]
 *   0x082e1ed8  str.w r3, [r5, #0xc74]
 *   0x082e1edc  ldr r3, [sp, #0x14]
 *   0x082e1ede  ldrb r3, [r3]
 *   0x082e1ee0  strb.w r3, [r5, #0xc78]
 *   0x082e1ee4  ldr r3, [r4, #0x1c]
 *   0x082e1ee6  str.w r3, [r5, #0xbe4]
 *   0x082e1eea  sub.w r3, r3, #0x12c
 *   0x082e1eee  str.w r3, [r5, #0xc00]
 *   0x082e1ef2  ldrb r3, [r4, #4]
 *   0x082e1ef4  strb.w r3, [r5, #0xbe9]
 *   0x082e1ef8  movs r3, #0
 *   0x082e1efa  strb.w r2, [r5, #0xbef]
 *   0x082e1efe  str.w r3, [r5, #0xb88]
 *   0x082e1f02  ldr r3, [sp, #0x20]
 *   0x082e1f04  str.w r3, [r5, #0xdb8]
 *   0x082e1f08  mov r1, r3
 *   0x082e1f0a  mov r0, fp
 *   0x082e1f0c  str.w fp, [r5, #0xdbc]
 *   0x082e1f10  str.w fp, [r5, #0xdc0]
 *   0x082e1f14  bl #0x8309f30
 *   0x082e1f18  ldrb.w r0, [r5, #0xc78]
 *   0x082e1f1c  ldr.w r3, [r5, #0xc74]
 *   0x082e1f20  subs r0, #1
 *   0x082e1f22  muls r0, r3, r0
 *   0x082e1f24  ldr r3, [r4, #0x34]
 *   0x082e1f26  subs r3, r3, r0
 *   0x082e1f28  str.w r3, [r5, #0xc70]
 *   0x082e1f2c  addw r3, r8, #0xc04
 *   0x082e1f30  add r3, r6
 *   0x082e1f32  mov r2, r3
 *   0x082e1f34  add r1, sp, #0x58
 *   0x082e1f36  vmov s16, r3
 *   0x082e1f3a  bl #0x8309500
 *   0x082e1f3e  add.w r1, r8, #0xba0
 *   0x082e1f42  add r1, r6
 *   0x082e1f44  str r1, [sp, #0x30]
 *   0x082e1f46  addw r1, r8, #0xba8
 *   0x082e1f4a  add r1, r6
 *   0x082e1f4c  str r1, [sp, #0x38]
 *   0x082e1f4e  add.w r1, r8, #0xbc0
 *   0x082e1f52  add r1, r6
 *   0x082e1f54  str r1, [sp, #0x3c]
 *   0x082e1f56  addw r1, r8, #0xbb8
 *   0x082e1f5a  add r1, r6
 *   0x082e1f5c  str r1, [sp, #0x40]
 *   0x082e1f5e  add.w r1, r8, #0xbd0
 *   0x082e1f62  add r1, r6
 *   0x082e1f64  ldr.w r2, [r5, #0xc04]
 *   0x082e1f68  ldrh.w r3, [r5, #0xc08]
 *   0x082e1f6c  str r1, [sp, #0x44]
 *   0x082e1f6e  addw r1, r8, #0xbd1
 *   0x082e1f72  add r1, r6
 *   0x082e1f74  str.w r2, [r5, #0xc0c]
 *   0x082e1f78  strh.w r3, [r5, #0xc10]
 *   0x082e1f7c  str r1, [sp, #0x48]
 *   0x082e1f7e  add.w r0, sl, #0x14e0
 *   0x082e1f82  ldrb.w r1, [sb, #5]
 *   0x082e1f86  adds r0, #0xc
 *   0x082e1f88  str r0, [sp, #0x2c]
 *   0x082e1f8a  cmp r1, #0
 *   0x082e1f8c  bne.w #0x82e22e0
 *   0x082e1f90  strh.w r3, [r5, #0xc18]
 *   0x082e1f94  strh.w r3, [r5, #0xc20]
 *   0x082e1f98  ldr r3, [sp, #0x30]
 *   0x082e1f9a  str.w r3, [r5, #0xbb0]
 *   0x082e1f9e  ldr r3, [sp, #0x38]
 *   0x082e1fa0  str.w r3, [r5, #0xbb4]
 *   0x082e1fa4  ldr r3, [sp, #0x40]
 *   0x082e1fa6  str.w r3, [r5, #0xbc8]
 *   0x082e1faa  ldr r3, [sp, #0x3c]
 *   0x082e1fac  str.w r3, [r5, #0xbcc]
 *   0x082e1fb0  ldr r3, [sp, #0x44]
 *   0x082e1fb2  str.w r3, [r5, #0xbd4]
 *   0x082e1fb6  ldr r3, [sp, #0x48]
 *   0x082e1fb8  str.w r3, [r5, #0xbd8]
 *   0x082e1fbc  ldrb.w r3, [r5, #0xbea]
 *   0x082e1fc0  strb.w r3, [r5, #0xbec]
 *   0x082e1fc4  movs r0, #6
 *   0x082e1fc6  ldrb.w r3, [r5, #0xbef]
 *   0x082e1fca  strb.w r0, [r5, #0xb84]
 *   0x082e1fce  strb.w r3, [r5, #0xbf1]
 *   0x082e1fd2  ldrb.w r0, [r5, #0xbe9]
 *   0x082e1fd6  ldrb.w r3, [r5, #0xbf0]
 *   0x082e1fda  str.w r0, [r5, #0xba0]
 *   0x082e1fde  strb.w r0, [r5, #0xbeb]
 *   0x082e1fe2  str.w r2, [r5, #0xc14]
 *   0x082e1fe6  str.w r2, [r5, #0xc1c]
 *   0x082e1fea  strb.w r3, [r5, #0xbf2]
 *   0x082e1fee  ldrh r3, [r4, #0x12]
 *   0x082e1ff0  strh.w r3, [r5, #0xbf8]
 *   0x082e1ff4  ldrh r3, [r4, #0x10]
 *   0x082e1ff6  strh.w r3, [r5, #0xbf4]
 *   0x082e1ffa  ldrb r2, [r4, #1]
 *   0x082e1ffc  subs r3, r2, #2
 *   0x082e1ffe  rsbs r2, r3, #0
 *   0x082e2000  adcs r2, r3
 *   0x082e2002  ldr r3, [sp, #0x10]
 *   0x082e2004  ldrb r3, [r3, #8]
 *   0x082e2006  bfi r3, r2, #0, #1
 *   0x082e200a  bfi r3, r2, #1, #1
 *   0x082e200e  ldr r2, [sp, #0x10]
 *   0x082e2010  strb r3, [r2, #8]
 *   0x082e2012  ldr.w r3, [sb, #0x18]
 *   0x082e2016  ldr.w r3, [r3, #0x17]
 *   0x082e201a  str r3, [r7, #0xc]
 *   0x082e201c  ldr.w r3, [sb, #0x18]
 *   0x082e2020  ldrb r3, [r3, #0x1b]
 *   0x082e2022  ubfx r3, r3, #0, #5
 *   0x082e2026  strb r3, [r7, #0x10]
 *   0x082e2028  ldrb r2, [r4, #0xb]
 *   0x082e202a  ldrb r3, [r7, #0x13]
 *   0x082e202c  bfi r3, r2, #0, #1
 *   0x082e2030  strb r3, [r7, #0x13]
 *   0x082e2032  ldr r3, [sp, #0x2c]
 *   0x082e2034  ldrb r0, [r4, #0xb]
 *   0x082e2036  ldr r3, [r3]
 *   0x082e2038  ldrb r2, [r3, #0x13]
 *   0x082e203a  bfi r2, r0, #0, #1
 *   0x082e203e  strb r2, [r3, #0x13]
 *   0x082e2040  strh r1, [r7, #0xa]
 *   0x082e2042  ldrb r2, [r4, #1]
 *   0x082e2044  mov r0, fp
 *   0x082e2046  mov r1, r2
 *   0x082e2048  bl #0x82e48ac
 *   0x082e204c  ldr r3, [sp, #0x10]
 *   0x082e204e  ldrb r0, [r3, #8]
 *   0x082e2050  and r0, r0, #1
 *   0x082e2054  bl #0x82d4d8c
 *   0x082e2058  ldr r3, [sp, #0x1c]
 *   0x082e205a  mov.w sl, #0x24c
 *   0x082e205e  mla sl, sl, r3, r6
 *   0x082e2062  ldr r3, [sp, #0x10]
 *   0x082e2064  strb.w r0, [sl, #0xdc5]
 *   0x082e2068  ldrb r0, [r3, #8]
 *   0x082e206a  ubfx r0, r0, #1, #1
 *   0x082e206e  bl #0x82d4d8c
 *   0x082e2072  addw r3, r8, #0xc84
 *   0x082e2076  add r3, r6
 *   0x082e2078  strb.w r0, [sl, #0xdc6]
 *   0x082e207c  str.w r3, [sl, #0xcb4]
 *   0x082e2080  ldr r3, [r4, #0x28]
 *   0x082e2082  ldrh.w r1, [sl, #0xbf4]
 *   0x082e2086  movw r0, #0x4e2
 *   0x082e208a  udiv r3, r3, r0
 *   0x082e208e  strh.w r3, [sl, #0xcc4]
 *   0x082e2092  ldr r2, [r4, #0x28]
 *   0x082e2094  udiv r2, r2, r0
 *   0x082e2098  strh.w r2, [sl, #0xcc6]
 *   0x082e209c  ldrh.w r2, [sl, #0xbf6]
 *   0x082e20a0  adds r2, #0x1f
 *   0x082e20a2  bic r2, r2, #3
 *   0x082e20a6  strh.w r2, [sl, #0xccc]
 *   0x082e20aa  ldrb.w r2, [sl, #0xb84]
 *   0x082e20ae  adds r1, #0x1f
 *   0x082e20b0  bic r1, r1, #3
 *   0x082e20b4  cmp r2, #6
 *   0x082e20b6  strh.w r1, [sl, #0xcca]
 *   0x082e20ba  bne #0x82e213e
 *   0x082e20bc  ldr r2, [sp, #0x24]
 *   0x082e20be  adds r2, r6, r2
 *   0x082e20c0  str r2, [sp, #0x2c]
 *   0x082e20c2  ldr r1, [sp, #0x2c]
 *   0x082e20c4  movw r2, #0x14ba
 *   0x082e20c8  ldrb r2, [r1, r2]
 *   0x082e20ca  cmp r2, #1
 *   0x082e20cc  bne #0x82e213e
 *   0x082e20ce  ldr r5, [pc, #0x334]
 *   0x082e20d0  ldr r2, [sp, #0x20]
 *   0x082e20d2  str r2, [r5]
 *   0x082e20d4  ldrh.w r2, [sl, #0xbdc]
 *   0x082e20d8  uxth r3, r3
 *   0x082e20da  subs r3, r2, r3
 *   0x082e20dc  muls r0, r3, r0
 *   0x082e20de  vmov r2, s16
 *   0x082e20e2  vmov r1, s17
 *   0x082e20e6  addw r0, r0, #0x9c4
 *   0x082e20ea  bl #0x83095d0
 *   0x082e20ee  movw r3, #0x150c
 *   0x082e20f2  ldr r1, [sp, #0x2c]
 *   0x082e20f4  movs r2, #0
 *   0x082e20f6  strh r2, [r1, r3]
 *   0x082e20f8  ldr r3, [r5, #8]
 *   0x082e20fa  ldr r3, [r3, #0x14]
 *   0x082e20fc  cbnz r3, #0x82e210a
 *   0x082e20fe  ldr r1, [pc, #0x308]
 *   0x082e2100  ldr r0, [pc, #0x308]
 *   0x082e2102  movw r2, #0x57f
 *   0x082e2106  bl #0x8267dd4
 *   0x082e210a  ldr r0, [pc, #0x304]
 *   0x082e210c  ldr r1, [sp, #0x1c]
 *   0x082e210e  ldr r5, [r0]
 *   0x082e2110  ldr r3, [sp, #0x24]
 *   0x082e2112  ldr r0, [r0, #0x10]
 *   0x082e2114  mov.w r2, #0x24c
 *   0x082e2118  mla r2, r2, r1, r6
 *   0x082e211c  adds r3, r6, r3
 *   0x082e211e  ldr r1, [r5, #0x14]
 *   0x082e2120  ldrh.w ip, [r2, #0xcca]
 *   0x082e2124  udiv r1, r1, ip
 *   0x082e2128  movw r5, #0x150e
 *   0x082e212c  strb r1, [r3, r5]
 *   0x082e212e  ldrh.w r1, [r2, #0xccc]
 *   0x082e2132  ldr r2, [r0, #0x14]
 *   0x082e2134  udiv r2, r2, r1
 *   0x082e2138  movw r1, #0x150f
 *   0x082e213c  strb r2, [r3, r1]
 *   0x082e213e  ldr r3, [sp, #0x1c]
 *   0x082e2140  mov.w r5, #0x24c
 *   0x082e2144  mla r5, r5, r3, r6
 *   0x082e2148  mov.w sl, #1
 *   0x082e214c  ldrb.w r1, [r5, #0xc6e]
 *   0x082e2150  ldrb.w r3, [r5, #0xbe9]
 *   0x082e2154  ldrb.w r2, [r5, #0xbe8]
 *   0x082e2158  udiv r2, r2, r3
 *   0x082e215c  subs r2, r2, r1
 *   0x082e215e  mla r3, r2, r3, r3
 *   0x082e2162  strb.w r3, [r5, #0xc79]
 *   0x082e2166  ldr r3, [sp, #0x10]
 *   0x082e2168  mov r0, r7
 *   0x082e216a  strh.w sl, [r3, #0xc]
 *   0x082e216e  strb.w sl, [r3, #0xe]
 *   0x082e2172  ldr r3, [sp, #0x64]
 *   0x082e2174  str r3, [r7, #0x70]
 *   0x082e2176  ldrh.w r3, [sp, #0x60]
 *   0x082e217a  strh r3, [r0, #0x6c]!
 *   0x082e217e  add r1, sp, #0x50
 *   0x082e2180  bl #0x8309e20
 *   0x082e2184  add r1, sp, #0x50
 *   0x082e2186  mov r0, fp
 *   0x082e2188  bl #0x83099d0
 *   0x082e218c  ldrb.w r0, [r5, #0xbe8]
 *   0x082e2190  ldr.w r3, [r5, #0xbe0]
 *   0x082e2194  addw r2, r8, #0xc24
 *   0x082e2198  subs r0, #1
 *   0x082e219a  muls r0, r3, r0
 *   0x082e219c  vmov r1, s16
 *   0x082e21a0  add r2, r6
 *   0x082e21a2  bl #0x8309500
 *   0x082e21a6  ldrh.w r3, [r5, #0xbdc]
 *   0x082e21aa  addw r2, r8, #0xc34
 *   0x082e21ae  movw r0, #0x30d4
 *   0x082e21b2  add r2, r6
 *   0x082e21b4  muls r0, r3, r0
 *   0x082e21b6  vmov r1, s16
 *   0x082e21ba  bl #0x8309500
 *   0x082e21be  ldr r3, [sp, #0x14]
 *   0x082e21c0  ldr r3, [r3, #8]
 *   0x082e21c2  str r3, [r7]
 *   0x082e21c4  ldr r3, [sp, #0x14]
 *   0x082e21c6  ldrb r3, [r3, #1]
 *   0x082e21c8  strb r3, [r7, #4]
 *   0x082e21ca  ldr r3, [sp, #0x14]
 *   0x082e21cc  ldrb r3, [r3, #2]
 *   0x082e21ce  strb r3, [r7, #5]
 *   0x082e21d0  ldr r3, [sp, #0x14]
 *   0x082e21d2  ldrb r3, [r3, #3]
 *   0x082e21d4  strb r3, [r7, #6]
 *   0x082e21d6  ldrb.w r2, [sb, #5]
 *   0x082e21da  ldrb r3, [r7, #7]
 *   0x082e21dc  bfi r3, r2, #0, #4
 *   0x082e21e0  strb r3, [r7, #7]
 *   0x082e21e2  ldr.w r3, [r5, #0xc5c]
 *   0x082e21e6  strb.w sl, [r3, #0x11]
 *   0x082e21ea  ldrb r3, [r4, #0xb]
 *   0x082e21ec  cbz r3, #0x82e222c
 *   0x082e21ee  ldr r3, [sp, #0x14]
 *   0x082e21f0  ldrd r2, r3, [r3, #0xc]
 *   0x082e21f4  add.w r1, r4, #0x64
 *   0x082e21f8  strd r2, r3, [r7, #0x14]
 *   0x082e21fc  add.w r0, r7, #0x1c
 *   0x082e2200  movs r2, #0x10
 *   0x082e2202  str r1, [sp, #0x10]
 *   0x082e2204  bl #0x8309de0
 *   0x082e2208  ldr r3, [sp, #0x24]
 *   0x082e220a  ldr r1, [sp, #0x10]
 *   0x082e220c  add.w ip, r6, r3
 *   0x082e2210  movw r5, #0x14ec
 *   0x082e2214  ldrd r2, r3, [r4, #0x7c]
 *   0x082e2218  ldr.w r0, [ip, r5]
 *   0x082e221c  strd r2, r3, [r0, #0x14]
 *   0x082e2220  ldr.w r0, [ip, r5]
 *   0x082e2224  movs r2, #0x10
 *   0x082e2226  adds r0, #0x1c
 *   0x082e2228  bl #0x8309de0
 *   0x082e222c  ldr r3, [sp, #0x24]
 *   0x082e222e  movw r2, #0x14e8
 *   0x082e2232  adds r3, r6, r3
 *   0x082e2234  movs r5, #1
 *   0x082e2236  ldr r1, [r3, r2]
 *   0x082e2238  strb r5, [r1, #0xc]
 *   0x082e223a  ldr r1, [r3, r2]
 *   0x082e223c  mov.w r8, #0
 *   0x082e2240  strb.w r8, [r1, #0xd]
 *   0x082e2244  ldr r1, [r3, r2]
 *   0x082e2246  strb r5, [r1, #0xe]
 *   0x082e2248  ldrb r1, [r4, #1]
 *   0x082e224a  ldr r0, [r3, r2]
 *   0x082e224c  sub.w ip, r1, #2
 *   0x082e2250  rsbs.w r1, ip, #0
 *   0x082e2254  adc.w r1, r1, ip
 *   0x082e2258  ldrb.w ip, [r0, #8]
 *   0x082e225c  bfi ip, r1, #1, #1
 *   0x082e2260  strb.w ip, [r0, #8]
 *   0x082e2264  ldr r1, [r3, r2]
 *   0x082e2266  ldrb r2, [r4, #1]
 *   0x082e2268  ldrb r0, [r1, #8]
 *   0x082e226a  sub.w lr, r2, #2
 *   0x082e226e  rsbs.w r2, lr, #0
 *   0x082e2272  adc.w r2, r2, lr
 *   0x082e2276  bfi r0, r2, #0, #1
 *   0x082e227a  movw r2, #0x14ec
 *   0x082e227e  strb r0, [r1, #8]
 *   0x082e2280  ldr r0, [r3, r2]
 *   0x082e2282  add.w r1, r7, #0xc
 *   0x082e2286  movs r2, #5
 *   0x082e2288  adds r0, #0xc
 *   0x082e228a  bl #0x8309de0
 *   0x082e228e  ldr r2, [sp, #0x1c]
 *   0x082e2290  mov.w r3, #0x24c
 *   0x082e2294  mla r3, r3, r2, r6
 *   0x082e2298  mov r0, r5
 *   0x082e229a  ldr.w r2, [r3, #0xc5c]
 *   0x082e229e  ldrh.w r1, [r3, #0xbfa]
 *   0x082e22a2  strh r1, [r2, #0x3c]
 *   0x082e22a4  movs r2, #0xff
 *   0x082e22a6  strb.w r2, [r3, #0xcc8]
 *   0x082e22aa  strb.w r2, [r3, #0xcc9]
 *   0x082e22ae  ldr.w r2, [r3, #0xc34]
 *   0x082e22b2  strb.w r8, [r3, #0xc50]
 *   0x082e22b6  strb.w r8, [r3, #0xc68]
 *   0x082e22ba  str r2, [sp, #0xc]
 *   0x082e22bc  ldr.w r2, [r3, #0xc04]
 *   0x082e22c0  str r2, [sp, #8]
 *   0x082e22c2  ldr.w r3, [r3, #0xb8c]
 *   0x082e22c6  str r3, [sp, #4]
 *   0x082e22c8  ldr r3, [r7]
 *   0x082e22ca  str r3, [sp]
 *   0x082e22cc  ldr r3, [sp, #0x34]
 *   0x082e22ce  ldr r1, [pc, #0x144]
 *   0x082e22d0  ldrb r3, [r3, #0xb]
 *   0x082e22d2  movs r2, #5
 *   0x082e22d4  bl #0x81fd344
 *   0x082e22d8  ldr r3, [sp, #0x28]
 *   0x082e22da  add r3, r5
 *   0x082e22dc  str r3, [sp, #0x28]
 *   0x082e22de  b #0x82e1dcc
 *   0x082e22e0  ldr r2, [sp, #0x18]
 *   0x082e22e2  movs r3, #0xa
 *   0x082e22e4  strb.w r3, [r5, #0xb84]
 *   0x082e22e8  mov.w r3, #0x134
 *   0x082e22ec  mla r3, r3, r2, r6
 *   0x082e22f0  addw sl, r8, #0xb98
 *   0x082e22f4  ldrh.w r3, [r3, #0x3a8]
 *   0x082e22f8  strb.w r3, [r5, #0xc4e]
 *   0x082e22fc  ldr.w r3, [sb, #0x30]
 *   0x082e2300  str.w r3, [r5, #0xc2c]
 *   0x082e2304  ldrh.w r3, [sb, #0x34]
 *   0x082e2308  strh.w r3, [r5, #0xc30]
 *   0x082e230c  add sl, r6
 *   0x082e230e  ldrh.w r3, [sb, #0xe]
 *   0x082e2312  strh.w r3, [r5, #0xc4c]
 *   0x082e2316  movs r2, #8
 *   0x082e2318  add.w r1, sb, #0x10
 *   0x082e231c  mov r0, sl
 *   0x082e231e  bl #0x8309de0
 *   0x082e2322  ldr r3, [pc, #0xf4]
 *   0x082e2324  ldrb.w r2, [r5, #0xbe9]
 *   0x082e2328  add r3, r8
 *   0x082e232a  ldrd r0, r1, [sl]
 *   0x082e232e  str r3, [sp, #0x4c]
 *   0x082e2330  movs r3, #0
 *   0x082e2332  bl #0x81cae38
 *   0x082e2336  ldr r3, [sp, #0x4c]
 *   0x082e2338  strd r0, r1, [r3]
 *   0x082e233c  ldr.w r3, [r5, #0xb90]
 *   0x082e2340  ldr.w r2, [r5, #0xb8c]
 *   0x082e2344  ldrb.w r1, [r5, #0xbe9]
 *   0x082e2348  str.w r3, [r5, #0xc80]
 *   0x082e234c  str.w r3, [r5, #0xcb0]
 *   0x082e2350  mov r0, sl
 *   0x082e2352  str.w r2, [r5, #0xc7c]
 *   0x082e2356  str.w r2, [r5, #0xcac]
 *   0x082e235a  ldr r2, [sp, #0x30]
 *   0x082e235c  bl #0x8309490
 *   0x082e2360  mov r0, fp
 *   0x082e2362  bl #0x830a140
 *   0x082e2366  ldr r3, [sp, #0x38]
 *   0x082e2368  str.w r3, [r5, #0xbb0]
 *   0x082e236c  ldr r3, [sp, #0x30]
 *   0x082e236e  str.w r3, [r5, #0xbb4]
 *   0x082e2372  ldr r3, [sp, #0x3c]
 *   0x082e2374  str.w r3, [r5, #0xbc8]
 *   0x082e2378  ldr r3, [sp, #0x40]
 *   0x082e237a  str.w r3, [r5, #0xbcc]
 *   0x082e237e  ldr r3, [sp, #0x44]
 *   0x082e2380  str.w r3, [r5, #0xbd4]
 *   0x082e2384  ldr r3, [sp, #0x48]
 *   0x082e2386  str.w r3, [r5, #0xbd8]
 *   0x082e238a  ldrb.w r3, [r5, #0xbea]
 *   0x082e238e  strb.w r3, [r5, #0xbeb]
 *   0x082e2392  ldrb.w r3, [r5, #0xbe9]
 *   0x082e2396  strb.w r3, [r5, #0xbec]
 *   0x082e239a  ldrb.w r3, [r5, #0xbf0]
 *   0x082e239e  strb.w r3, [r5, #0xbf1]
 *   0x082e23a2  ldrb.w r3, [r5, #0xbef]
 *   0x082e23a6  strb.w r3, [r5, #0xbf2]
 *   0x082e23aa  ldrh r3, [r4, #0x12]
 *   0x082e23ac  strh.w r3, [r5, #0xbfa]
 *   0x082e23b0  ldrh r3, [r4, #0x10]
 *   0x082e23b2  strh.w r3, [r5, #0xbf6]
 *   0x082e23b6  ldrb r2, [r4, #1]
 *   0x082e23b8  ldr r3, [sp, #0x10]
 *   0x082e23ba  sub.w sl, r2, #2
 *   0x082e23be  ldrb r3, [r3, #8]
 *   0x082e23c0  rsbs.w r2, sl, #0
 *   0x082e23c4  adc.w r2, r2, sl
 *   0x082e23c8  bfi r3, r2, #1, #1
 *   0x082e23cc  bfi r3, r2, #0, #1
 *   0x082e23d0  ldr r2, [sp, #0x10]
 *   0x082e23d2  add.w r1, sb, #6
 *   0x082e23d6  strb r3, [r2, #8]
 *   0x082e23d8  add.w r0, r7, #0xc
 *   0x082e23dc  movs r2, #5
 *   0x082e23de  bl #0x8309de0
 *   0x082e23e2  ldrb r2, [r4, #0xb]
 *   0x082e23e4  ldrb r3, [r7, #0x12]
 *   0x082e23e6  bfi r3, r2, #0, #1
 *   0x082e23ea  strb r3, [r7, #0x12]
 *   0x082e23ec  ldr r3, [sp, #0x2c]
 *   0x082e23ee  ldrb r1, [r4, #0xb]
 *   0x082e23f0  ldr r3, [r3]
 *   0x082e23f2  ldrb r2, [r3, #0x12]
 *   0x082e23f4  bfi r2, r1, #0, #1
 *   0x082e23f8  strb r2, [r3, #0x12]
 *   0x082e23fa  ldr.w r3, [r5, #0xb8c]
 *   0x082e23fe  strh r3, [r7, #0xa]
 *   0x082e2400  b #0x82e2042
 * Proof decides: this file converts nothing until the ae2_probe
 * ladder records C-byte or C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081cae38(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fd344(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082665c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08267dd4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d4d8c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082e48ac(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08308c30(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08308f20(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309230(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309490(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309500(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083095d0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083099d0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309a60(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309de0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309e20(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309f30(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0830a140(uint32_t, uint32_t, uint32_t, uint32_t);

static int _shc;
static inline __attribute__((always_inline)) uint32_t sh_lsl(uint32_t v, uint32_t n)
{   n &= 0xFFu;
    if (n == 0) { _shc = -1; return v; }
    if (n < 32) { _shc = (int)((v >> (32 - n)) & 1u); return v << n; }
    if (n == 32) { _shc = (int)(v & 1u); return 0; }
    _shc = 0; return 0; }
static inline __attribute__((always_inline)) uint32_t sh_lsr(uint32_t v, uint32_t n)
{   n &= 0xFFu;
    if (n == 0) { _shc = -1; return v; }
    if (n < 32) { _shc = (int)((v >> (n - 1)) & 1u); return v >> n; }
    if (n == 32) { _shc = (int)((v >> 31) & 1u); return 0; }
    _shc = 0; return 0; }
static inline __attribute__((always_inline)) uint32_t sh_asr(uint32_t v, uint32_t n)
{   n &= 0xFFu;
    if (n == 0) { _shc = -1; return (uint32_t)(int32_t)v; }
    if (n < 32) { _shc = (int)(((int32_t)v >> (n - 1)) & 1); return (uint32_t)((int32_t)v >> n); }
    _shc = (int)((v >> 31) & 1u); return (uint32_t)((int32_t)v >> 31); }
static inline __attribute__((always_inline)) uint32_t sh_rrx(uint32_t v, uint32_t c)
{   _shc = (int)(v & 1u); return (c << 31) | (v >> 1); }
static inline __attribute__((always_inline)) uint32_t sh_ror(uint32_t v, uint32_t n)
{   uint32_t m;
    n &= 0xFFu;
    if (n == 0) { _shc = -1; return v; }
    m = n & 31u;
    if (m == 0) { _shc = (int)((v >> 31) & 1u); return v; }
    v = (v >> m) | (v << (32 - m)); _shc = (int)((v >> 31) & 1u); return v; }
uint32_t func_082e1c4c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    uint32_t s16 = 0;
    uint32_t s17 = 0;
    uint32_t lr_ = 0, _res = 0;
    uintptr_t _ea = 0; (void)_ea;
    int fN = 0, fZ = 0, fC = 0, fV = 0;
    int fpN = 0, fpZ = 0, fpC = 0, fpV = 0;
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + 1024; _p++) *_p = 0;
    (void)_frame; (void)lr_;
    goto L082e1c4c;
L082e1c4c:
    *(uint32_t *)(_frame + 988) = r4;
    *(uint32_t *)(_frame + 992) = r5;
    *(uint32_t *)(_frame + 996) = r6;
    *(uint32_t *)(_frame + 1000) = r7;
    *(uint32_t *)(_frame + 1004) = r8;
    *(uint32_t *)(_frame + 1008) = r9;
    *(uint32_t *)(_frame + 1012) = r10;
    *(uint32_t *)(_frame + 1016) = r11;
    *(uint32_t *)(_frame + 1020) = lr_;
    *(uint32_t *)(_frame + 980) = s16;
    *(uint32_t *)(_frame + 984) = s17;
    r9 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0));
    r6 = 0x04026C30u;
    r9 = r9 + r0;
    r2 = 0x14B4u;
    r8 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r9 + 4));
    r4 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r9 + 28));
    r3 = sh_lsl(r8, 4u) - r8;
    r11 = r3 << (0x00000003u & 0xFFu);
    r3 = r2 + sh_lsl(r3, 3u);
    r3 = r3 + r6;
    *(volatile uint32_t *)((_frame + 904)) = (uint32_t)r3;
    r0 = *(volatile uint32_t *)((_frame + 904));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r9 + 2));
    *(volatile uint32_t *)((_frame + 896)) = (uint32_t)r3;
    r0 = ext_08309a60(r0, r1, r2, r3);
    r0 = 0x00000078u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r0 * r8;
    { uint64_t _s = (uint64_t)(r6) + (r0);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r6) ^ _res) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    r12 = 0x14B5u;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r9 + 5));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + r12)) = (uint8_t)r3;
    r3 = 0x14B6u;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + r3)) = (uint8_t)r2;
    r3 = 0x14B8u;
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r9 + 3));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + r3)) = (uint8_t)r1;
    r3 = 0x14B7u;
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r9 + 4));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + r3)) = (uint8_t)r1;
    r1 = 0x14FCu;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r9 + 44));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + r1)) = (uint32_t)r3;
    r1 = r5 + 0x00001500u;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r9 + 40));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1)) = (uint32_t)r3;
    r3 = 0x14B9u;
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 2));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + r3)) = (uint8_t)r1;
    r3 = 0x14BBu;
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + r3)) = (uint8_t)r1;
    r3 = 0x14ECu;
    r7 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 120));
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + r3));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1)) = (uint32_t)r7;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + r3));
    lr_ = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 117));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + 4)) = (uint8_t)lr_;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + r3));
    lr_ = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 118));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + 5)) = (uint8_t)lr_;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + r3));
    lr_ = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 119));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + 6)) = (uint8_t)lr_;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + r3));
    r10 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r9 + 5));
    lr_ = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + 7));
    lr_ = (lr_ & ~0x0000000Fu) | ((r10 << 0) & 0x0000000Fu);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + 7)) = (uint8_t)lr_;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + r3));
    lr_ = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + 7));
    lr_ &= ~0x00000010u;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + 7)) = (uint8_t)lr_;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + r3));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + 17)) = (uint8_t)r2;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + r3));
    r1 = 0x00000008u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 60)) = (uint16_t)r1;
    r3 = 0x040280E8u;
    r0 = r0 + r3;
    r3 = 0xFFFFu;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 4)) = (uint32_t)r3;
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 20));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 48));
    r3 = r3 + r1;
    r1 = 0x14C4u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + r1)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + r12));
    r12 = (uint32_t)(uintptr_t)(_frame + 872) + 0x00000058u;
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082e1e02;
L082e1d4e:
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 20));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r9 + 4));
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 48));
    *(volatile uint32_t *)((_frame + 880)) = (uint32_t)r2;
    r2 = 0xFFFFFFFFu;
    *(volatile uint32_t *)((_frame + 876)) = (uint32_t)r2;
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 14));
    *(volatile uint32_t *)((_frame + 872)) = (uint32_t)r2;
    r1 = r1 + r0;
    { uint64_t _s = (uint64_t)(r3) + (0x0000000Eu);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x0000000Eu) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r2 = r1 & 0xFFFFu;
    r3 = r3 & 0xFFu;
    r1 = r12;
    r0 = (uint32_t)(uintptr_t)(_frame + 872) + 0x00000060u;
    r0 = ext_08309230(r0, r1, r2, r3);
    r1 = 0x142464E0u;
    r3 = *(volatile uint32_t *)((_frame + 896));
    r2 = 0x00000070u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = r2 * r3 + r1;
    r5 = r5 + 0x00001500u;
    r3 = r2 + 0x0000000Au;
    { uint64_t _s = (uint64_t)(r5) + (0x00000010u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000010u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    r12 = r2 + 0x0000001Au;
    lr_ = r1;
L082e1d8c:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 4));
    r2 = r5;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)r2 + 0) = r0;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)r2 + 4) = r1;
    r2 += 8;
    { uint64_t _s = (uint64_t)(r3) + (0x00000008u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000008u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    { int64_t _d = (int64_t)(r3) - (r12);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r12)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = r2;
    if (!fZ) goto L082e1d8c;
L082e1d9c:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2)) = (uint16_t)r3;
    r1 = *(volatile uint32_t *)((_frame + 896));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r9 + 24));
    r3 = 0x00000070u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    lr_ = r3 * r1 + lr_;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)lr_ + 96)) = (uint32_t)r2;
L082e1db0:
    r7 = r11 + 0x00001500u;
    { uint64_t _s = (uint64_t)(r7) + (0x00000004u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r7) ^ _res) & ((0x00000004u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = _res;
    { uint64_t _s = (uint64_t)(r6) + (r7);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r6) ^ _res) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    s17 = r3;
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 912)) = (uint32_t)r3;
    r11 = r3;
    r3 = 0x00000078u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r3 * r8;
    r6 = 0x04026C30u;
    *(volatile uint32_t *)((_frame + 908)) = (uint32_t)r3;
L082e1dcc:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4));
    r3 = *(volatile uint8_t *)((_frame + 912));
    { int64_t _d = (int64_t)(r2) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r3)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L082e1e38;
L082e1dd6:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r11 + 564));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 68));
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 572));
    r0 = ext_08308c30(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r9 + 5));
    if (r3 != 0) goto L082e1df8;
L082e1dea:
    r3 = 0x142464E0u;
    r1 = *(volatile uint32_t *)((_frame + 896));
    r2 = 0x00000070u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r2 * r1 + r3;
    r2 = *(volatile uint32_t *)((_frame + 904));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 100)) = (uint32_t)r2;
L082e1df8:
    s16 = *(uint32_t *)(_frame + 980);
    s17 = *(uint32_t *)(_frame + 984);
    r4 = *(uint32_t *)(_frame + 988);
    r5 = *(uint32_t *)(_frame + 992);
    r6 = *(uint32_t *)(_frame + 996);
    r7 = *(uint32_t *)(_frame + 1000);
    r8 = *(uint32_t *)(_frame + 1004);
    r9 = *(uint32_t *)(_frame + 1008);
    r10 = *(uint32_t *)(_frame + 1012);
    r11 = *(uint32_t *)(_frame + 1016);
    return r0;
L082e1e02:
    r1 = *(volatile uint32_t *)((_frame + 896));
    r3 = 0x00000134u;
    r3 = r3 * r1 + r6;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 728));
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 24));
    *(volatile uint32_t *)((_frame + 972)) = (uint32_t)r1;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 20));
    *(volatile uint16_t *)((_frame + 968)) = (uint16_t)r3;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r9 + 56));
    r1 = *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r9 + 56)) + 4);
    r3 = 0x14C2u;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)r12 + 0) = r0;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)r12 + 4) = r1;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + r3)) = (uint8_t)r2;
    goto L082e1db0;
L082e1e38:
    r2 = r9 + r3;
    *(volatile uint32_t *)((_frame + 924)) = (uint32_t)r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 11));
    *(volatile uint32_t *)((_frame + 900)) = (uint32_t)r2;
    r1 = *(volatile uint32_t *)((_frame + 900));
    r2 = 0x0000024Cu;
    r8 = r2 * r1;
    r1 = r8 + 0x00000B84u;
    { uint64_t _s = (uint64_t)(r3) + (0x00000008u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000008u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r11 = r1 + r6;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r9 + (r3 << 2)));
    *(volatile uint32_t *)((_frame + 892)) = (uint32_t)r3;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r11;
    r0 = ext_082665c0(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)((_frame + 924));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 11));
    r5 = r6 + r8;
    { uint64_t _s = (uint64_t)(r3) + (0x0000001Au);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x0000001Au) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 2951)) = (uint8_t)r3;
    r0 = r11;
    r0 = ext_08308f20(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 3160));
    *(volatile uint32_t *)((_frame + 888)) = (uint32_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 14));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 3036)) = (uint16_t)r3;
    r2 = sh_lsl(r3, 5u) - r3;
    r3 = r3 + sh_lsl(r2, 2u);
    r2 = *(volatile uint32_t *)((_frame + 908));
    r7 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 3164));
    r10 = r6 + r2;
    r2 = 0x14C4u;
    r3 = r3 + sh_lsl(r3, 2u);
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r10 + r2));
    r3 = sh_lsl(r3, 1u) - r2;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 3038)) = (uint16_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 32));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 3040)) = (uint32_t)r3;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = *(volatile uint32_t *)((_frame + 892));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 2964)) = (uint8_t)r2;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 4));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 3068)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 9));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 3048)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 5));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 3182)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 7));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 3183)) = (uint8_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 12));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 3180)) = (uint16_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 36));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 3188)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)((_frame + 892));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 3192)) = (uint8_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 28));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 3044)) = (uint32_t)r3;
    r3 = r3 - 0x0000012Cu;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 3072)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 3049)) = (uint8_t)r3;
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 3055)) = (uint8_t)r2;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 2952)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)((_frame + 904));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 3512)) = (uint32_t)r3;
    r1 = r3;
    r0 = r11;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 3516)) = (uint32_t)r11;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 3520)) = (uint32_t)r11;
    r0 = ext_08309f30(r0, r1, r2, r3);
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 3192));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 3188));
    { int64_t _d = (int64_t)(r0) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000001u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r0 = r3 * r0;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 52));
    { int64_t _d = (int64_t)(r3) - (r0);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r0)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 3184)) = (uint32_t)r3;
    r3 = r8 + 0x00000C04u;
    r3 = r3 + r6;
    r2 = r3;
    r1 = (uint32_t)(uintptr_t)(_frame + 872) + 0x00000058u;
    s16 = r3;
    r0 = ext_08309500(r0, r1, r2, r3);
    r1 = r8 + 0x00000BA0u;
    r1 = r1 + r6;
    *(volatile uint32_t *)((_frame + 920)) = (uint32_t)r1;
    r1 = r8 + 0x00000BA8u;
    r1 = r1 + r6;
    *(volatile uint32_t *)((_frame + 928)) = (uint32_t)r1;
    r1 = r8 + 0x00000BC0u;
    r1 = r1 + r6;
    *(volatile uint32_t *)((_frame + 932)) = (uint32_t)r1;
    r1 = r8 + 0x00000BB8u;
    r1 = r1 + r6;
    *(volatile uint32_t *)((_frame + 936)) = (uint32_t)r1;
    r1 = r8 + 0x00000BD0u;
    r1 = r1 + r6;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 3076));
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 3080));
    *(volatile uint32_t *)((_frame + 940)) = (uint32_t)r1;
    r1 = r8 + 0x00000BD1u;
    r1 = r1 + r6;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 3084)) = (uint32_t)r2;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 3088)) = (uint16_t)r3;
    *(volatile uint32_t *)((_frame + 944)) = (uint32_t)r1;
    r0 = r10 + 0x000014E0u;
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r9 + 5));
    { uint64_t _s = (uint64_t)(r0) + (0x0000000Cu);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x0000000Cu) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    *(volatile uint32_t *)((_frame + 916)) = (uint32_t)r0;
    { int64_t _d = (int64_t)(r1) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000000u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082e22e0;
L082e1f90:
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 3096)) = (uint16_t)r3;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 3104)) = (uint16_t)r3;
    r3 = *(volatile uint32_t *)((_frame + 920));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 2992)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)((_frame + 928));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 2996)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)((_frame + 936));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 3016)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)((_frame + 932));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 3020)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)((_frame + 940));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 3028)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)((_frame + 944));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 3032)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 3050));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 3052)) = (uint8_t)r3;
    r0 = 0x00000006u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 3055));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 2948)) = (uint8_t)r0;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 3057)) = (uint8_t)r3;
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 3049));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 3056));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 2976)) = (uint32_t)r0;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 3051)) = (uint8_t)r0;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 3092)) = (uint32_t)r2;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 3100)) = (uint32_t)r2;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 3058)) = (uint8_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 18));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 3064)) = (uint16_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 16));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 3060)) = (uint16_t)r3;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1));
    { int64_t _d = (int64_t)(r2) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000002u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    { int64_t _d = (int64_t)(0x00000000u) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((0x00000000u) ^ (r3)) & ((0x00000000u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    { uint64_t _s = (uint64_t)(r2) + (r3) + fC;
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r2) ^ _res) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    r3 = *(volatile uint32_t *)((_frame + 888));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 8));
    r3 = (r3 & ~0x00000001u) | ((r2 << 0) & 0x00000001u);
    r3 = (r3 & ~0x00000002u) | ((r2 << 1) & 0x00000002u);
    r2 = *(volatile uint32_t *)((_frame + 888));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 8)) = (uint8_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r9 + 24));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 23));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 12)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r9 + 24));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 27));
    r3 = (r3 >> 0) & 0x0000001Fu;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 16)) = (uint8_t)r3;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 11));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 19));
    r3 = (r3 & ~0x00000001u) | ((r2 << 0) & 0x00000001u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 19)) = (uint8_t)r3;
    r3 = *(volatile uint32_t *)((_frame + 916));
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 11));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 19));
    r2 = (r2 & ~0x00000001u) | ((r0 << 0) & 0x00000001u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 19)) = (uint8_t)r2;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r7 + 10)) = (uint16_t)r1;
L082e2042:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1));
    r0 = r11;
    r1 = r2;
    r0 = ext_082e48ac(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)((_frame + 888));
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 8));
    r0 = (r0 & 0x00000001u);
    r0 = ext_082d4d8c(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)((_frame + 900));
    r10 = 0x0000024Cu;
    r10 = r10 * r3 + r6;
    r3 = *(volatile uint32_t *)((_frame + 888));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r10 + 3525)) = (uint8_t)r0;
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 8));
    r0 = (r0 >> 1) & 0x00000001u;
    r0 = ext_082d4d8c(r0, r1, r2, r3);
    r3 = r8 + 0x00000C84u;
    r3 = r3 + r6;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r10 + 3526)) = (uint8_t)r0;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r10 + 3252)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 40));
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r10 + 3060));
    r0 = 0x04E2u;
    r3 = r0 ? (r3 / r0) : 0;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r10 + 3268)) = (uint16_t)r3;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 40));
    r2 = r0 ? (r2 / r0) : 0;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r10 + 3270)) = (uint16_t)r2;
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r10 + 3062));
    { uint64_t _s = (uint64_t)(r2) + (0x0000001Fu);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r2) ^ _res) & ((0x0000001Fu) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    r2 = (r2 & ~0x00000003u);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r10 + 3276)) = (uint16_t)r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r10 + 2948));
    { uint64_t _s = (uint64_t)(r1) + (0x0000001Fu);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r1) ^ _res) & ((0x0000001Fu) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    r1 = (r1 & ~0x00000003u);
    { int64_t _d = (int64_t)(r2) - (0x00000006u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000006u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r10 + 3274)) = (uint16_t)r1;
    if (!fZ) goto L082e213e;
L082e20bc:
    r2 = *(volatile uint32_t *)((_frame + 908));
    { uint64_t _s = (uint64_t)(r6) + (r2);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r6) ^ _res) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    *(volatile uint32_t *)((_frame + 916)) = (uint32_t)r2;
    r1 = *(volatile uint32_t *)((_frame + 916));
    r2 = 0x14BAu;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + r2));
    { int64_t _d = (int64_t)(r2) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000001u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082e213e;
L082e20ce:
    r5 = 0x040281D4u;
    r2 = *(volatile uint32_t *)((_frame + 904));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5)) = (uint32_t)r2;
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r10 + 3036));
    r3 = r3 & 0xFFFFu;
    { int64_t _d = (int64_t)(r2) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r3)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r0 = r3 * r0;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = s16;
    r1 = s17;
    r0 = r0 + 0x000009C4u;
    r0 = ext_083095d0(r0, r1, r2, r3);
    r3 = 0x150Cu;
    r1 = *(volatile uint32_t *)((_frame + 916));
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r1 + r3)) = (uint16_t)r2;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 8));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 20));
    if (r3 != 0) goto L082e210a;
L082e20fe:
    r1 = 0x08331528u;
    r0 = 0x0832E881u;
    r2 = 0x057Fu;
    r0 = ext_08267dd4(r0, r1, r2, r3);
L082e210a:
    r0 = 0x040281DCu;
    r1 = *(volatile uint32_t *)((_frame + 900));
    r5 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0));
    r3 = *(volatile uint32_t *)((_frame + 908));
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 16));
    r2 = 0x0000024Cu;
    r2 = r2 * r1 + r6;
    { uint64_t _s = (uint64_t)(r6) + (r3);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r6) ^ _res) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 20));
    r12 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2 + 3274));
    r1 = r12 ? (r1 / r12) : 0;
    r5 = 0x150Eu;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + r5)) = (uint8_t)r1;
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2 + 3276));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 20));
    r2 = r1 ? (r2 / r1) : 0;
    r1 = 0x150Fu;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + r1)) = (uint8_t)r2;
L082e213e:
    r3 = *(volatile uint32_t *)((_frame + 900));
    r5 = 0x0000024Cu;
    r5 = r5 * r3 + r6;
    r10 = 0x00000001u;
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 3182));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 3049));
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 3048));
    r2 = r3 ? (r2 / r3) : 0;
    { int64_t _d = (int64_t)(r2) - (r1);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r1)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    r3 = r2 * r3 + r3;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 3193)) = (uint8_t)r3;
    r3 = *(volatile uint32_t *)((_frame + 888));
    r0 = r7;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 12)) = (uint16_t)r10;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 14)) = (uint8_t)r10;
    r3 = *(volatile uint32_t *)((_frame + 972));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 112)) = (uint32_t)r3;
    r3 = *(volatile uint16_t *)((_frame + 968));
    _ea = (uintptr_t)(((uint8_t *)(uintptr_t)r0 + 108));
    *(volatile uint16_t *)(((uint8_t *)_ea)) = (uint16_t)r3;
    r0 = (uint32_t)_ea;
    r1 = (uint32_t)(uintptr_t)(_frame + 872) + 0x00000050u;
    r0 = ext_08309e20(r0, r1, r2, r3);
    r1 = (uint32_t)(uintptr_t)(_frame + 872) + 0x00000050u;
    r0 = r11;
    r0 = ext_083099d0(r0, r1, r2, r3);
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 3048));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 3040));
    r2 = r8 + 0x00000C24u;
    { int64_t _d = (int64_t)(r0) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000001u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r0 = r3 * r0;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = s16;
    r2 = r2 + r6;
    r0 = ext_08309500(r0, r1, r2, r3);
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 3036));
    r2 = r8 + 0x00000C34u;
    r0 = 0x30D4u;
    r2 = r2 + r6;
    r0 = r3 * r0;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = s16;
    r0 = ext_08309500(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)((_frame + 892));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 8));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)((_frame + 892));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 1));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 4)) = (uint8_t)r3;
    r3 = *(volatile uint32_t *)((_frame + 892));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 2));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 5)) = (uint8_t)r3;
    r3 = *(volatile uint32_t *)((_frame + 892));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 3));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 6)) = (uint8_t)r3;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r9 + 5));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 7));
    r3 = (r3 & ~0x0000000Fu) | ((r2 << 0) & 0x0000000Fu);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 7)) = (uint8_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 3164));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 17)) = (uint8_t)r10;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 11));
    if (r3 == 0) goto L082e222c;
L082e21ee:
    r3 = *(volatile uint32_t *)((_frame + 892));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 12));
    r3 = *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r3 + 12)) + 4);
    r1 = r4 + 0x00000064u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 20)) = r2;
    *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r7 + 20)) + 4) = r3;
    r0 = r7 + 0x0000001Cu;
    r2 = 0x00000010u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 888)) = (uint32_t)r1;
    r0 = ext_08309de0(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)((_frame + 908));
    r1 = *(volatile uint32_t *)((_frame + 888));
    r12 = r6 + r3;
    r5 = 0x14ECu;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 124));
    r3 = *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r4 + 124)) + 4);
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r12 + r5));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 20)) = r2;
    *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r0 + 20)) + 4) = r3;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r12 + r5));
    r2 = 0x00000010u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { uint64_t _s = (uint64_t)(r0) + (0x0000001Cu);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x0000001Cu) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r0 = ext_08309de0(r0, r1, r2, r3);
L082e222c:
    r3 = *(volatile uint32_t *)((_frame + 908));
    r2 = 0x14E8u;
    { uint64_t _s = (uint64_t)(r6) + (r3);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r6) ^ _res) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r5 = 0x00000001u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + r2));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + 12)) = (uint8_t)r5;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + r2));
    r8 = 0x00000000u;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + 13)) = (uint8_t)r8;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + r2));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + 14)) = (uint8_t)r5;
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1));
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + r2));
    r12 = r1 - 0x00000002u;
    { int64_t _d = (int64_t)(0x00000000u) - (r12);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((0x00000000u) ^ (r12)) & ((0x00000000u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    { uint64_t _s = (uint64_t)(r1) + (r12) + fC;
      _res = (uint32_t)_s; }
    r1 = _res;
    r12 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 8));
    r12 = (r12 & ~0x00000002u) | ((r1 << 1) & 0x00000002u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 8)) = (uint8_t)r12;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + r2));
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1));
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + 8));
    lr_ = r2 - 0x00000002u;
    { int64_t _d = (int64_t)(0x00000000u) - (lr_);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((0x00000000u) ^ (lr_)) & ((0x00000000u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    { uint64_t _s = (uint64_t)(r2) + (lr_) + fC;
      _res = (uint32_t)_s; }
    r2 = _res;
    r0 = (r0 & ~0x00000001u) | ((r2 << 0) & 0x00000001u);
    r2 = 0x14ECu;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + 8)) = (uint8_t)r0;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + r2));
    r1 = r7 + 0x0000000Cu;
    r2 = 0x00000005u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { uint64_t _s = (uint64_t)(r0) + (0x0000000Cu);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x0000000Cu) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r0 = ext_08309de0(r0, r1, r2, r3);
    r2 = *(volatile uint32_t *)((_frame + 900));
    r3 = 0x0000024Cu;
    r3 = r3 * r2 + r6;
    r0 = r5;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 3164));
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 3066));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2 + 60)) = (uint16_t)r1;
    r2 = 0x000000FFu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 3272)) = (uint8_t)r2;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 3273)) = (uint8_t)r2;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 3124));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 3152)) = (uint8_t)r8;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 3176)) = (uint8_t)r8;
    *(volatile uint32_t *)((_frame + 884)) = (uint32_t)r2;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 3076));
    *(volatile uint32_t *)((_frame + 880)) = (uint32_t)r2;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 2956));
    *(volatile uint32_t *)((_frame + 876)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7));
    *(volatile uint32_t *)((_frame + 872)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)((_frame + 924));
    r1 = 0x060D19C1u;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 11));
    r2 = 0x00000005u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fd344(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)((_frame + 912));
    r3 = r3 + r5;
    *(volatile uint32_t *)((_frame + 912)) = (uint32_t)r3;
    goto L082e1dcc;
L082e22e0:
    r2 = *(volatile uint32_t *)((_frame + 896));
    r3 = 0x0000000Au;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 2948)) = (uint8_t)r3;
    r3 = 0x00000134u;
    r3 = r3 * r2 + r6;
    r10 = r8 + 0x00000B98u;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 936));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 3150)) = (uint8_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r9 + 48));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 3116)) = (uint32_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r9 + 52));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 3120)) = (uint16_t)r3;
    r10 = r10 + r6;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r9 + 14));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 3148)) = (uint16_t)r3;
    r2 = 0x00000008u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r9 + 0x00000010u;
    r0 = r10;
    r0 = ext_08309de0(r0, r1, r2, r3);
    r3 = 0x040277BCu;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 3049));
    r3 = r3 + r8;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r10));
    r1 = *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r10)) + 4);
    *(volatile uint32_t *)((_frame + 948)) = (uint32_t)r3;
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081cae38(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)((_frame + 948));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3)) = r0;
    *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r3)) + 4) = r1;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 2960));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 2956));
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 3049));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 3200)) = (uint32_t)r3;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 3248)) = (uint32_t)r3;
    r0 = r10;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 3196)) = (uint32_t)r2;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 3244)) = (uint32_t)r2;
    r2 = *(volatile uint32_t *)((_frame + 920));
    r0 = ext_08309490(r0, r1, r2, r3);
    r0 = r11;
    r0 = ext_0830a140(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)((_frame + 928));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 2992)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)((_frame + 920));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 2996)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)((_frame + 932));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 3016)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)((_frame + 936));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 3020)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)((_frame + 940));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 3028)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)((_frame + 944));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 3032)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 3050));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 3051)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 3049));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 3052)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 3056));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 3057)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 3055));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 3058)) = (uint8_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 18));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 3066)) = (uint16_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 16));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 3062)) = (uint16_t)r3;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1));
    r3 = *(volatile uint32_t *)((_frame + 888));
    r10 = r2 - 0x00000002u;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 8));
    { int64_t _d = (int64_t)(0x00000000u) - (r10);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((0x00000000u) ^ (r10)) & ((0x00000000u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    { uint64_t _s = (uint64_t)(r2) + (r10) + fC;
      _res = (uint32_t)_s; }
    r2 = _res;
    r3 = (r3 & ~0x00000002u) | ((r2 << 1) & 0x00000002u);
    r3 = (r3 & ~0x00000001u) | ((r2 << 0) & 0x00000001u);
    r2 = *(volatile uint32_t *)((_frame + 888));
    r1 = r9 + 0x00000006u;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 8)) = (uint8_t)r3;
    r0 = r7 + 0x0000000Cu;
    r2 = 0x00000005u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309de0(r0, r1, r2, r3);
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 11));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 18));
    r3 = (r3 & ~0x00000001u) | ((r2 << 0) & 0x00000001u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 18)) = (uint8_t)r3;
    r3 = *(volatile uint32_t *)((_frame + 916));
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 11));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 18));
    r2 = (r2 & ~0x00000001u) | ((r1 << 0) & 0x00000001u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 18)) = (uint8_t)r2;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 2956));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r7 + 10)) = (uint16_t)r3;
    goto L082e2042;
    return r0;
}

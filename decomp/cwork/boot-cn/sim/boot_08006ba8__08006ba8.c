/*
 * boot_08006ba8 — boot region, flash 0x08006BA8, 6412 bytes.
 * GENERATED candidate (Task CN, gen_bootregion_ce.py / gen_band.py sim backend:
 * register-file simulation) from the original:
 *   0x08006ba8  push.w {r4, r5, r6, r7, r8, sb, sl, fp, lr}
 *   0x08006bac  vpush {d8}
 *   0x08006bb0  ldr r4, [pc, #0x354]
 *   0x08006bb2  ldr r1, [pc, #0x358]
 *   0x08006bb4  sub sp, #0x134
 *   0x08006bb6  movs r3, #1
 *   0x08006bb8  movs r2, #0x6c
 *   0x08006bba  add r0, sp, #0xb0
 *   0x08006bbc  strb.w r3, [r4, #0x450]
 *   0x08006bc0  strb.w r3, [r4, #0x451]
 *   0x08006bc4  strb.w r3, [r4, #0x452]
 *   0x08006bc8  strb.w r3, [r4, #0x453]
 *   0x08006bcc  strb.w r3, [r4, #0x454]
 *   0x08006bd0  bl #0x8008b1c
 *   0x08006bd4  add r6, sp, #0xb0
 *   0x08006bd6  movs r5, #0x37
 *   0x08006bd8  subs r5, #1
 *   0x08006bda  ands r5, r5, #0xff
 *   0x08006bde  add.w r6, r6, #2
 *   0x08006be2  bne.w #0x8006e7c
 *   0x08006be6  ldr r3, [pc, #0x328]
 *   0x08006be8  ldr.w r2, [r3, #0x280]
 *   0x08006bec  orr r2, r2, #0x100
 *   0x08006bf0  str.w r2, [r3, #0x280]
 *   0x08006bf4  ldr.w r2, [r3, #0x288]
 *   0x08006bf8  orr r2, r2, #1
 *   0x08006bfc  str.w r2, [r3, #0x288]
 *   0x08006c00  ldr.w r2, [r3, #0x288]
 *   0x08006c04  orr r2, r2, #0x100
 *   0x08006c08  str.w r2, [r3, #0x288]
 *   0x08006c0c  ldr.w r2, [r3, #0x288]
 *   0x08006c10  orr r2, r2, #0x10000
 *   0x08006c14  str.w r2, [r3, #0x288]
 *   0x08006c18  ldr.w r2, [r3, #0x280]
 *   0x08006c1c  orr r2, r2, #1
 *   0x08006c20  str.w r2, [r3, #0x280]
 *   0x08006c24  ldr.w r2, [r3, #0x284]
 *   0x08006c28  orr r2, r2, #1
 *   0x08006c2c  str.w r2, [r3, #0x284]
 *   0x08006c30  ldr.w r2, [r3, #0x284]
 *   0x08006c34  orr r2, r2, #0x100
 *   0x08006c38  str.w r2, [r3, #0x284]
 *   0x08006c3c  ldr.w r2, [r3, #0x284]
 *   0x08006c40  orr r2, r2, #0x10000
 *   0x08006c44  str.w r2, [r3, #0x284]
 *   0x08006c48  bl #0x8004ea0
 *   0x08006c4c  movs r1, #2
 *   0x08006c4e  mov r0, r5
 *   0x08006c50  bl #0x800bb28
 *   0x08006c54  movs r1, #2
 *   0x08006c56  movs r0, #1
 *   0x08006c58  bl #0x800bb28
 *   0x08006c5c  movs r1, #2
 *   0x08006c5e  mov r0, r1
 *   0x08006c60  bl #0x800bb28
 *   0x08006c64  movs r1, #4
 *   0x08006c66  movs r0, #6
 *   0x08006c68  bl #0x800bb28
 *   0x08006c6c  movs r1, #2
 *   0x08006c6e  movs r0, #7
 *   0x08006c70  bl #0x800bb28
 *   0x08006c74  ldr r5, [pc, #0x29c]
 *   0x08006c76  movs r1, #2
 *   0x08006c78  movs r0, #8
 *   0x08006c7a  bl #0x800bb28
 *   0x08006c7e  movs r1, #2
 *   0x08006c80  movs r0, #9
 *   0x08006c82  bl #0x800bb28
 *   0x08006c86  ldr.w r3, [r5, #0x200]
 *   0x08006c8a  lsls r1, r3, #0x1f
 *   0x08006c8c  bmi #0x8006c92
 *   0x08006c8e  bl #0x8004ea0
 *   0x08006c92  movs r0, #0x5a
 *   0x08006c94  bl #0x800b84c
 *   0x08006c98  ldr r3, [r5]
 *   0x08006c9a  bfc r3, #0, #1
 *   0x08006c9e  str r3, [r5]
 *   0x08006ca0  ldr r3, [r5, #8]
 *   0x08006ca2  bfc r3, #0, #1
 *   0x08006ca6  str r3, [r5, #8]
 *   0x08006ca8  ldr r3, [pc, #0x264]
 *   0x08006caa  ldr.w r2, [r3, #0x140]
 *   0x08006cae  orr r2, r2, #0xff00
 *   0x08006cb2  str.w r2, [r3, #0x140]
 *   0x08006cb6  ldr.w r2, [r3, #0x140]
 *   0x08006cba  orr r2, r2, #0x10000
 *   0x08006cbe  str.w r2, [r3, #0x140]
 *   0x08006cc2  ldr.w r2, [r3, #0x144]
 *   0x08006cc6  orr r2, r2, #1
 *   0x08006cca  str.w r2, [r3, #0x144]
 *   0x08006cce  ldr.w r2, [r3, #0x140]
 *   0x08006cd2  movs r1, #6
 *   0x08006cd4  bfi r2, r1, #0x18, #5
 *   0x08006cd8  str.w r2, [r3, #0x140]
 *   0x08006cdc  ldr.w r2, [r3, #0x144]
 *   0x08006ce0  ldr.w r1, [r3, #0x144]
 *   0x08006ce4  ubfx r2, r2, #0x18, #1
 *   0x08006ce8  eor r2, r2, #1
 *   0x08006cec  bfi r1, r2, #0x18, #1
 *   0x08006cf0  str.w r1, [r3, #0x144]
 *   0x08006cf4  add.w r3, r3, #0x200000
 *   0x08006cf8  movs r1, #2
 *   0x08006cfa  ldr.w r2, [r3, #0x130]
 *   0x08006cfe  bfc r2, #0, #6
 *   0x08006d02  str.w r2, [r3, #0x130]
 *   0x08006d06  ldr.w r2, [r3, #0x134]
 *   0x08006d0a  orr r2, r2, #0x100
 *   0x08006d0e  str.w r2, [r3, #0x134]
 *   0x08006d12  ldr.w r2, [r3, #0x134]
 *   0x08006d16  orr r2, r2, #1
 *   0x08006d1a  str.w r2, [r3, #0x134]
 *   0x08006d1e  ldr.w r2, [r3, #0x130]
 *   0x08006d22  orr r2, r2, #0x1000000
 *   0x08006d26  str.w r2, [r3, #0x130]
 *   0x08006d2a  ldr.w r2, [r3, #0x120]
 *   0x08006d2e  bfc r2, #0, #6
 *   0x08006d32  str.w r2, [r3, #0x120]
 *   0x08006d36  ldr.w r2, [r3, #0x124]
 *   0x08006d3a  orr r2, r2, #0x100
 *   0x08006d3e  str.w r2, [r3, #0x124]
 *   0x08006d42  ldr.w r2, [r3, #0x120]
 *   0x08006d46  orr r2, r2, #0x1000000
 *   0x08006d4a  str.w r2, [r3, #0x120]
 *   0x08006d4e  ldr r2, [pc, #0x1c8]
 *   0x08006d50  ldr.w r0, [r2, #0xc00]
 *   0x08006d54  bfi r0, r1, #0, #6
 *   0x08006d58  str.w r0, [r2, #0xc00]
 *   0x08006d5c  ldr.w r0, [r2, #0xc00]
 *   0x08006d60  bfi r0, r1, #8, #5
 *   0x08006d64  str.w r0, [r2, #0xc00]
 *   0x08006d68  ldr.w r0, [r2, #0xc00]
 *   0x08006d6c  orr r0, r0, #0x10000
 *   0x08006d70  str.w r0, [r2, #0xc00]
 *   0x08006d74  ldr.w r0, [r2, #0xc04]
 *   0x08006d78  orr r0, r0, #0x100
 *   0x08006d7c  str.w r0, [r2, #0xc04]
 *   0x08006d80  ldr.w r0, [r2, #0xc04]
 *   0x08006d84  orr r0, r0, #1
 *   0x08006d88  str.w r0, [r2, #0xc04]
 *   0x08006d8c  ldr.w r0, [r2, #0xc00]
 *   0x08006d90  orr r0, r0, #0x1000000
 *   0x08006d94  str.w r0, [r2, #0xc00]
 *   0x08006d98  ldr.w r2, [r3, #0x100]
 *   0x08006d9c  bfc r2, #0, #6
 *   0x08006da0  str.w r2, [r3, #0x100]
 *   0x08006da4  ldr.w r2, [r3, #0x100]
 *   0x08006da8  bfi r2, r1, #8, #5
 *   0x08006dac  str.w r2, [r3, #0x100]
 *   0x08006db0  ldr.w r2, [r3, #0x100]
 *   0x08006db4  orr r2, r2, #0x10000
 *   0x08006db8  str.w r2, [r3, #0x100]
 *   0x08006dbc  ldr.w r2, [r3, #0x104]
 *   0x08006dc0  orr r2, r2, #0x100
 *   0x08006dc4  str.w r2, [r3, #0x104]
 *   0x08006dc8  ldr.w r2, [r3, #0x104]
 *   0x08006dcc  orr r2, r2, #1
 *   0x08006dd0  str.w r2, [r3, #0x104]
 *   0x08006dd4  ldr.w r2, [r3, #0x100]
 *   0x08006dd8  orr r2, r2, #0x1000000
 *   0x08006ddc  str.w r2, [r3, #0x100]
 *   0x08006de0  ldr.w r2, [r3, #0x110]
 *   0x08006de4  bfc r2, #0, #6
 *   0x08006de8  str.w r2, [r3, #0x110]
 *   0x08006dec  ldr.w r2, [r3, #0x114]
 *   0x08006df0  orr r2, r2, #0x100
 *   0x08006df4  str.w r2, [r3, #0x114]
 *   0x08006df8  ldr.w r2, [r3, #0x110]
 *   0x08006dfc  orr r2, r2, #0x1000000
 *   0x08006e00  str.w r2, [r3, #0x110]
 *   0x08006e04  add r0, sp, #0xb0
 *   0x08006e06  bl #0x800b818
 *   0x08006e0a  ldrb.w r3, [r4, #0x446]
 *   0x08006e0e  cmp r3, #0
 *   0x08006e10  beq #0x8006e8a
 *   0x08006e12  ldr r0, [sp, #0xb0]
 *   0x08006e14  bl #0x800b808
 *   0x08006e18  movs r7, #0
 *   0x08006e1a  ldr r1, [pc, #0x100]
 *   0x08006e1c  strb.w r7, [r4, #0x445]
 *   0x08006e20  mov r0, r7
 *   0x08006e22  bl #0x80045e0
 *   0x08006e26  ldr r3, [pc, #0xf8]
 *   0x08006e28  ldr r2, [pc, #0xf8]
 *   0x08006e2a  str r2, [r3]
 *   0x08006e2c  ldr r2, [pc, #0xf8]
 *   0x08006e2e  ldr r6, [pc, #0xfc]
 *   0x08006e30  ldr r3, [r2]
 *   0x08006e32  orr r3, r3, #0x10
 *   0x08006e36  str r3, [r2]
 *   0x08006e38  ldrsh.w r5, [r6, #0x1c]
 *   0x08006e3c  cmp r5, r7
 *   0x08006e3e  bge.w #0x8006fd6
 *   0x08006e42  movs r3, #0xaf
 *   0x08006e44  strb.w r3, [sp, #0x70]
 *   0x08006e48  movs r3, #3
 *   0x08006e4a  str r3, [sp]
 *   0x08006e4c  add r2, sp, #0x90
 *   0x08006e4e  movs r3, #1
 *   0x08006e50  add r1, sp, #0x70
 *   0x08006e52  mov r0, r7
 *   0x08006e54  bl #0x800a40c
 *   0x08006e58  ldrb.w r3, [sp, #0x90]
 *   0x08006e5c  subs r3, #1
 *   0x08006e5e  uxtb r3, r3
 *   0x08006e60  cmp r3, #0xfd
 *   0x08006e62  bhi.w #0x8006f9e
 *   0x08006e66  ldr r2, [pc, #0xc8]
 *   0x08006e68  movs r1, #8
 *   0x08006e6a  subs r1, #1
 *   0x08006e6c  beq.w #0x8006f9e
 *   0x08006e70  ldrb r7, [r2, #-0x1]
 *   0x08006e74  add r5, sp, #0x90
 *   0x08006e76  mov r0, r2
 *   0x08006e78  movs r3, #0
 *   0x08006e7a  b #0x8006f52
 *   0x08006e7c  ldrb r1, [r6, #-0x1]
 *   0x08006e80  ldrb r0, [r6, #-0x2]
 *   0x08006e84  bl #0x800b6bc
 *   0x08006e88  b #0x8006bd8
 *   0x08006e8a  ldr r2, [pc, #0xa8]
 *   0x08006e8c  ldrb.w r3, [r2, #0x554]
 *   0x08006e90  cbnz r3, #0x8006ea4
 *   0x08006e92  strb.w r3, [r4, #0x446]
 *   0x08006e96  strb.w r3, [r4, #0x447]
 *   0x08006e9a  strb.w r3, [r4, #0x448]
 *   0x08006e9e  movs r3, #1
 *   0x08006ea0  strb.w r3, [r2, #0x554]
 *   0x08006ea4  ldr r0, [sp, #0xb0]
 *   0x08006ea6  movs r5, #1
 *   0x08006ea8  strb.w r5, [r4, #0x446]
 *   0x08006eac  bl #0x800b808
 *   0x08006eb0  movs r0, #0x90
 *   0x08006eb2  bl #0x800b84c
 *   0x08006eb6  cmp r0, #0
 *   0x08006eb8  bne #0x8006e18
 *   0x08006eba  ldr r3, [pc, #0x7c]
 *   0x08006ebc  ldr r2, [pc, #0x7c]
 *   0x08006ebe  str r0, [r3, #0x1c]
 *   0x08006ec0  str r0, [r3, #0x24]
 *   0x08006ec2  str r0, [r3, #8]
 *   0x08006ec4  str r0, [r3, #0xc]
 *   0x08006ec6  str r0, [r3, #0x14]
 *   0x08006ec8  str r0, [r3, #0x18]
 *   0x08006eca  str r0, [r3, #0x20]
 *   0x08006ecc  str r0, [r3, #0x2c]
 *   0x08006ece  str r0, [r3, #0x34]
 *   0x08006ed0  str r0, [r3, #0x38]
 *   0x08006ed2  str r0, [r3, #0x40]
 *   0x08006ed4  str r0, [r3, #0x30]
 *   0x08006ed6  str r0, [r3, #0x44]
 *   0x08006ed8  str r0, [r3, #0x48]
 *   0x08006eda  str r0, [r3, #0x4c]
 *   0x08006edc  str r0, [r3, #0x50]
 *   0x08006ede  str r0, [r3, #0x54]
 *   0x08006ee0  str r0, [r3, #0x58]
 *   0x08006ee2  str r0, [r3, #0x60]
 *   0x08006ee4  str r0, [r3, #0x5c]
 *   0x08006ee6  str r0, [r3, #0x40]
 *   0x08006ee8  str r2, [r3, #0x58]
 *   0x08006eea  movs r2, #3
 *   0x08006eec  str r2, [r3, #0x34]
 *   0x08006eee  movw r2, #0x6fe0
 *   0x08006ef2  str r5, [r3, #8]
 *   0x08006ef4  str r2, [r3, #0x38]
 *   0x08006ef6  mov.w r2, #0x16c
 *   0x08006efa  str r2, [r3, #0x58]
 *   0x08006efc  movs r2, #0x23
 *   0x08006efe  strb r2, [r3, #0x1c]
 *   0x08006f00  ldr r2, [pc, #0x3c]
 *   0x08006f02  str r2, [r3, #0x14]
 *   0x08006f04  b #0x8006e18
 *   0x08006f44  ldrb lr, [r0], #1
 *   0x08006f48  ldrb ip, [r5], #1
 *   0x08006f4c  cmp lr, ip
 *   0x08006f4e  bne #0x8006f56
 *   0x08006f50  adds r3, #1
 *   0x08006f52  cmp r3, r7
 *   0x08006f54  blt #0x8006f44
 *   0x08006f56  cmp r3, r7
 *   0x08006f58  add.w r2, r2, #0xa
 *   0x08006f5c  bne #0x8006e6a
 *   0x08006f5e  ldrb.w r2, [sp, #0x91]
 *   0x08006f62  ldrb.w r3, [sp, #0x92]
 *   0x08006f66  ldrb.w r1, [sp, #0x90]
 *   0x08006f6a  strh.w r2, [sp, #0xb2]
 *   0x08006f6e  strh.w r3, [sp, #0xb4]
 *   0x08006f72  strb.w r2, [r4, #0x1a0]
 *   0x08006f76  strb.w r3, [r4, #0x1a1]
 *   0x08006f7a  ldr r2, [pc, #0x288]
 *   0x08006f7c  ldrh.w r3, [sp, #0xb6]
 *   0x08006f80  strh.w r1, [sp, #0xb0]
 *   0x08006f84  strb.w r1, [r4, #0x19f]
 *   0x08006f88  strb.w r3, [r4, #0x1a2]
 *   0x08006f8c  movs r1, #0
 *   0x08006f8e  cmp r1, #7
 *   0x08006f90  beq #0x8006fd2
 *   0x08006f92  ldrb r7, [r2, #-0x1]
 *   0x08006f96  add r5, sp, #0xb0
 *   0x08006f98  mov r0, r2
 *   0x08006f9a  movs r3, #0
 *   0x08006f9c  b #0x8006fc4
 *   0x08006f9e  movs r3, #0x9f
 *   0x08006fa0  strb.w r3, [sp, #0x70]
 *   0x08006fa4  movs r3, #3
 *   0x08006fa6  str r3, [sp]
 *   0x08006fa8  add r2, sp, #0x90
 *   0x08006faa  movs r3, #1
 *   0x08006fac  add r1, sp, #0x70
 *   0x08006fae  movs r0, #0
 *   0x08006fb0  bl #0x800a40c
 *   0x08006fb4  b #0x8006f5e
 *   0x08006fb6  ldrh ip, [r5], #2
 *   0x08006fba  ldrb lr, [r0], #1
 *   0x08006fbe  cmp lr, ip
 *   0x08006fc0  bne #0x8006fc8
 *   0x08006fc2  adds r3, #1
 *   0x08006fc4  cmp r3, r7
 *   0x08006fc6  blt #0x8006fb6
 *   0x08006fc8  cmp r3, r7
 *   0x08006fca  add.w r2, r2, #0xa
 *   0x08006fce  bne #0x800704e
 *   0x08006fd0  strh r1, [r6, #0x1c]
 *   0x08006fd2  ldrsh.w r5, [r6, #0x1c]
 *   0x08006fd6  ldr r3, [pc, #0x230]
 *   0x08006fd8  cmp r5, #0
 *   0x08006fda  str.w r5, [r3, #0x558]
 *   0x08006fde  blt #0x8007086
 *   0x08006fe0  ldr r3, [pc, #0x228]
 *   0x08006fe2  ldr r6, [pc, #0x22c]
 *   0x08006fe4  ldr.w sl, [pc, #0x238]
 *   0x08006fe8  movs r7, #0x48
 *   0x08006fea  mla r7, r7, r5, r3
 *   0x08006fee  ldr r3, [r6, #4]
 *   0x08006ff0  mov.w r8, #0
 *   0x08006ff4  and r3, r3, #1
 *   0x08006ff8  adds r7, #0x40
 *   0x08006ffa  str r3, [sp, #0xc]
 *   0x08006ffc  mov sb, r8
 *   0x08006ffe  ldrb.w r3, [r7, r8]
 *   0x08007002  cmp r3, #2
 *   0x08007004  bhi #0x8007052
 *   0x08007006  cbz r3, #0x8007056
 *   0x08007008  ldr r3, [r6, #4]
 *   0x0800700a  bic r3, r3, #1
 *   0x0800700e  str r3, [r6, #4]
 *   0x08007010  add.w r3, r8, #2
 *   0x08007014  adds r1, r7, r3
 *   0x08007016  ldrb r3, [r7, r3]
 *   0x08007018  cmp r3, #5
 *   0x0800701a  bne.w #0x800712e
 *   0x0800701e  mov.w fp, #1
 *   0x08007022  movs r3, #1
 *   0x08007024  add r2, sp, #0xb0
 *   0x08007026  str.w fp, [sp]
 *   0x0800702a  movs r0, #0
 *   0x0800702c  str r1, [sp, #0x10]
 *   0x0800702e  bl #0x800a40c
 *   0x08007032  add.w r3, r7, r8
 *   0x08007036  ldr r1, [sp, #0x10]
 *   0x08007038  ldrb r2, [r3, #3]
 *   0x0800703a  ldrb.w r3, [sp, #0xb0]
 *   0x0800703e  tst r2, r3
 *   0x08007040  bne #0x8007022
 *   0x08007042  add.w r3, r7, r8
 *   0x08007046  ldrb r3, [r3, #1]
 *   0x08007048  adds r3, #2
 *   0x0800704a  add r8, r3
 *   0x0800704c  b #0x8006ffe
 *   0x0800704e  adds r1, #1
 *   0x08007050  b #0x8006f8e
 *   0x08007052  cmp r3, #3
 *   0x08007054  beq #0x800711e
 *   0x08007056  ldr r3, [sp, #0xc]
 *   0x08007058  cmp r3, #0
 *   0x0800705a  beq #0x8007126
 *   0x0800705c  ldr r3, [r6, #4]
 *   0x0800705e  orr r3, r3, #1
 *   0x08007062  str r3, [r6, #4]
 *   0x08007064  ldr r3, [pc, #0x1a4]
 *   0x08007066  movs r2, #0x48
 *   0x08007068  mla r5, r2, r5, r3
 *   0x0800706c  ldr r3, [pc, #0x1a0]
 *   0x0800706e  ldr r2, [r5, #0x18]
 *   0x08007070  str r2, [r3]
 *   0x08007072  ldr r2, [r5, #0x1c]
 *   0x08007074  str r2, [r3, #4]
 *   0x08007076  ldr r2, [r5, #0x20]
 *   0x08007078  str r2, [r3, #8]
 *   0x0800707a  ldr r2, [r5, #0x24]
 *   0x0800707c  str r2, [r3, #0xc]
 *   0x0800707e  ldr r2, [r5, #0x28]
 *   0x08007080  str r2, [r3, #0x24]
 *   0x08007082  ldr r2, [r5, #0x2c]
 *   0x08007084  str r2, [r3, #0x28]
 *   0x08007086  bl #0x8004114
 *   0x0800708a  ldrb.w r3, [r4, #0x1a1]
 *   0x0800708e  str r3, [sp]
 *   0x08007090  ldr r5, [pc, #0x174]
 *   0x08007092  ldrb.w r3, [r4, #0x1a0]
 *   0x08007096  ldrb.w r2, [r4, #0x19f]
 *   0x0800709a  ldr r1, [pc, #0x178]
 *   0x0800709c  movs r0, #0
 *   0x0800709e  bl #0x80045e0
 *   0x080070a2  ldr.w r2, [r5, #0x558]
 *   0x080070a6  ldr r1, [pc, #0x170]
 *   0x080070a8  movs r0, #0
 *   0x080070aa  bl #0x80045e0
 *   0x080070ae  ldr r1, [pc, #0x16c]
 *   0x080070b0  movs r0, #0
 *   0x080070b2  bl #0x80045e0
 *   0x080070b6  ldr.w r3, [r4, #0xec]
 *   0x080070ba  ldrh.w r2, [r3, #0xbc]
 *   0x080070be  cmp.w r2, #0x188
 *   0x080070c2  bls.w #0x8007232
 *   0x080070c6  ldrh.w r3, [r3, #0xbe]
 *   0x080070ca  add r3, r2
 *   0x080070cc  cmp.w r3, #0x18c
 *   0x080070d0  blo.w #0x8007232
 *   0x080070d4  ldrb.w r3, [r4, #0x164]
 *   0x080070d8  cmp r3, #0
 *   0x080070da  beq.w #0x8007224
 *   0x080070de  ldr.w r3, [r4, #0xe8]
 *   0x080070e2  ldr r6, [r3, #0x28]
 *   0x080070e4  cmp r6, #0
 *   0x080070e6  bne.w #0x8007380
 *   0x080070ea  ldrb.w r6, [sp, #0xb0]
 *   0x080070ee  cmp r6, #1
 *   0x080070f0  bne.w #0x8007232
 *   0x080070f4  ldrh.w r3, [sp, #0xb1]
 *   0x080070f8  movs r2, #5
 *   0x080070fa  movs r1, #0x3f
 *   0x080070fc  movs r0, #0x88
 *   0x080070fe  bl #0x800533c
 *   0x08007102  ldrb.w r3, [sp, #0xb3]
 *   0x08007106  movs r2, #0
 *   0x08007108  movs r1, #0x1f
 *   0x0800710a  movs r0, #0x88
 *   0x0800710c  bl #0x800533c
 *   0x08007110  mov r3, r6
 *   0x08007112  movs r2, #0xc
 *   0x08007114  mov r1, r6
 *   0x08007116  movs r0, #0x88
 *   0x08007118  bl #0x800533c
 *   0x0800711c  b #0x8007232
 *   0x0800711e  ldr r3, [r6, #4]
 *   0x08007120  orr r3, r3, #1
 *   0x08007124  b #0x800700e
 *   0x08007126  ldr r3, [r6, #4]
 *   0x08007128  bic r3, r3, #1
 *   0x0800712c  b #0x8007062
 *   0x0800712e  ldrb.w r2, [r4, #0x19f]
 *   0x08007132  cmp r2, #0xef
 *   0x08007134  bne #0x80071f6
 *   0x08007136  ldrb.w r2, [r4, #0x1a0]
 *   0x0800713a  cmp r2, #0x60
 *   0x0800713c  beq #0x8007142
 *   0x0800713e  cmp r2, #0x80
 *   0x08007140  bne #0x80071f6
 *   0x08007142  ldrb.w r2, [r4, #0x1a1]
 *   0x08007146  cmp r2, #0x17
 *   0x08007148  bne #0x80071f6
 *   0x0800714a  cmp r3, #1
 *   0x0800714c  add.w r2, r8, #1
 *   0x08007150  bne #0x80071ee
 *   0x08007152  strd r3, r1, [sp, #0x10]
 *   0x08007156  str r2, [sp, #0x18]
 *   0x08007158  bl #0x800a348
 *   0x0800715c  mov fp, r0
 *   0x0800715e  movs r0, #0
 *   0x08007160  bl #0x800b634
 *   0x08007164  movs r0, #6
 *   0x08007166  str.w r0, [sl]
 *   0x0800716a  ldr r3, [sp, #0x10]
 *   0x0800716c  str r3, [r6, #0x10]
 *   0x0800716e  movs r0, #0
 *   0x08007170  str r3, [sp, #0x10]
 *   0x08007172  str.w sb, [r6, #0x14]
 *   0x08007176  bl #0x800b5e8
 *   0x0800717a  mov r0, fp
 *   0x0800717c  bl #0x800b7b8
 *   0x08007180  bl #0x800a348
 *   0x08007184  mov fp, r0
 *   0x08007186  movs r0, #0
 *   0x08007188  bl #0x800b634
 *   0x0800718c  movs r0, #5
 *   0x0800718e  str.w r0, [sl]
 *   0x08007192  ldr r3, [sp, #0x10]
 *   0x08007194  str r3, [r6, #0x10]
 *   0x08007196  movs r0, #0
 *   0x08007198  str r3, [r6, #0x14]
 *   0x0800719a  bl #0x800b5e8
 *   0x0800719e  mov r0, fp
 *   0x080071a0  ldr.w r3, [sl]
 *   0x080071a4  bl #0x800b7b8
 *   0x080071a8  ubfx r3, r3, #8, #8
 *   0x080071ac  and r3, r3, #0x24
 *   0x080071b0  ldr r2, [sp, #0x18]
 *   0x080071b2  ldr r1, [sp, #0x14]
 *   0x080071b4  cmp r3, #0x24
 *   0x080071b6  ldrb r3, [r7, r2]
 *   0x080071b8  bne #0x80071d4
 *   0x080071ba  add.w r0, r8, #2
 *   0x080071be  add r0, r7
 *   0x080071c0  movs r2, #0
 *   0x080071c2  add r1, sp, #0xb0
 *   0x080071c4  cmp r2, r3
 *   0x080071c6  blo #0x80071e2
 *   0x080071c8  ldrb.w r2, [sp, #0xb0]
 *   0x080071cc  orr r2, r2, #0x24
 *   0x080071d0  strb.w r2, [sp, #0xb0]
 *   0x080071d4  str.w sb, [sp]
 *   0x080071d8  movs r2, #0
 *   0x080071da  mov r0, r2
 *   0x080071dc  bl #0x800a40c
 *   0x080071e0  b #0x8007042
 *   0x080071e2  ldrb ip, [r0, #1]!
 *   0x080071e6  strb.w ip, [r1, r2]
 *   0x080071ea  adds r2, #1
 *   0x080071ec  b #0x80071c4
 *   0x080071ee  str.w sb, [sp]
 *   0x080071f2  ldrb r3, [r7, r2]
 *   0x080071f4  b #0x80071d8
 *   0x080071f6  add.w r3, r7, r8
 *   0x080071fa  str.w sb, [sp]
 *   0x080071fe  ldrb r3, [r3, #1]
 *   0x08007200  b #0x80071d8
 *   0x08007224  bl #0x8003174
 *   0x08007228  ldrb.w r3, [r4, #0x164]
 *   0x0800722c  cmp r3, #0
 *   0x0800722e  bne.w #0x80070de
 *   0x08007232  movs r3, #1
 *   0x08007234  movs r2, #7
 *   0x08007236  mov r1, r3
 *   0x08007238  movs r0, #0x82
 *   0x0800723a  bl #0x800533c
 *   0x0800723e  ldr r1, [pc, #0x2bc]
 *   0x08007240  movs r0, #0
 *   0x08007242  bl #0x80045e0
 *   0x08007246  bl #0x800521e
 *   0x0800724a  add r1, sp, #0x90
 *   0x0800724c  mov.w r3, #0x8400
 *   0x08007250  add r0, sp, #0xb0
 *   0x08007252  strh.w r3, [sp, #0xb0]
 *   0x08007256  bl #0x80051ec
 *   0x0800725a  ldrb.w r2, [sp, #0x90]
 *   0x0800725e  ldrb.w r3, [sp, #0x91]
 *   0x08007262  add.w r3, r2, r3, lsl #8
 *   0x08007266  lsls r2, r2, #0x1a
 *   0x08007268  itt mi
 *   0x0800726a  movs r2, #1
 *   0x0800726c  strb.w r2, [r5, #0x55c]
 *   0x08007270  lsls r7, r3, #0x19
 *   0x08007272  itt mi
 *   0x08007274  movs r2, #0xe
 *   0x08007276  strb.w r2, [r5, #0x55c]
 *   0x0800727a  lsls r6, r3, #0x18
 *   0x0800727c  itt mi
 *   0x0800727e  movs r2, #0xa
 *   0x08007280  strb.w r2, [r5, #0x55c]
 *   0x08007284  lsls r0, r3, #0x17
 *   0x08007286  itt mi
 *   0x08007288  movs r2, #0xd
 *   0x0800728a  strb.w r2, [r5, #0x55c]
 *   0x0800728e  lsls r1, r3, #0x16
 *   0x08007290  itt mi
 *   0x08007292  movs r2, #8
 *   0x08007294  strb.w r2, [r5, #0x55c]
 *   0x08007298  lsls r2, r3, #0x15
 *   0x0800729a  itt mi
 *   0x0800729c  movs r2, #0xf
 *   0x0800729e  strb.w r2, [r5, #0x55c]
 *   0x080072a2  lsls r7, r3, #0x10
 *   0x080072a4  itt mi
 *   0x080072a6  movs r2, #4
 *   0x080072a8  strb.w r2, [r5, #0x55c]
 *   0x080072ac  lsls r6, r3, #0x14
 *   0x080072ae  itt mi
 *   0x080072b0  movs r3, #0xa
 *   0x080072b2  strb.w r3, [r5, #0x55c]
 *   0x080072b6  ldrb.w r2, [r5, #0x55c]
 *   0x080072ba  str r2, [sp, #0xc]
 *   0x080072bc  bl #0x800521e
 *   0x080072c0  mov.w r3, #0x8400
 *   0x080072c4  add r1, sp, #0x90
 *   0x080072c6  add r0, sp, #0xb0
 *   0x080072c8  strh.w r3, [sp, #0xb0]
 *   0x080072cc  bl #0x80051ec
 *   0x080072d0  ldrb.w r1, [sp, #0x90]
 *   0x080072d4  ldrb.w r3, [sp, #0x91]
 *   0x080072d8  ldr r2, [sp, #0xc]
 *   0x080072da  tst.w r1, #2
 *   0x080072de  add.w r3, r1, r3, lsl #8
 *   0x080072e2  itttt ne
 *   0x080072e4  ldrh.w r1, [r5, #0x55e]
 *   0x080072e8  orr r1, r1, #0x8000
 *   0x080072ec  orr r1, r1, #1
 *   0x080072f0  strh.w r1, [r5, #0x55e]
 *   0x080072f4  lsls r0, r3, #0x1d
 *   0x080072f6  ittt mi
 *   0x080072f8  ldrh.w r1, [r5, #0x55e]
 *   0x080072fc  orr r1, r1, #2
 *   0x08007300  strh.w r1, [r5, #0x55e]
 *   0x08007304  lsls r1, r3, #0x1f
 *   0x08007306  itttt mi
 *   0x08007308  ldrh.w r1, [r5, #0x55e]
 *   0x0800730c  orr r1, r1, #0x8000
 *   0x08007310  orr r1, r1, #4
 *   0x08007314  strh.w r1, [r5, #0x55e]
 *   0x08007318  lsls r7, r3, #0x1c
 *   0x0800731a  it mi
 *   0x0800731c  ldrh.w r1, [r5, #0x55e]
 *   0x08007320  ldr r7, [pc, #0x1dc]
 *   0x08007322  itt mi
 *   0x08007324  orr r1, r1, #4
 *   0x08007328  strh.w r1, [r5, #0x55e]
 *   0x0800732c  lsls r6, r3, #0x1b
 *   0x0800732e  it mi
 *   0x08007330  ldrh.w r3, [r5, #0x55e]
 *   0x08007334  ldr r6, [pc, #0x1cc]
 *   0x08007336  ldr r1, [pc, #0x1d0]
 *   0x08007338  itt mi
 *   0x0800733a  orr r3, r3, #1
 *   0x0800733e  strh.w r3, [r5, #0x55e]
 *   0x08007342  ldrb.w r3, [r5, #0x55e]
 *   0x08007346  movs r0, #0
 *   0x08007348  bl #0x80045e0
 *   0x0800734c  movs r3, #0
 *   0x0800734e  strd r3, r3, [r6, #0xc]
 *   0x08007352  ldr r0, [pc, #0x1b8]
 *   0x08007354  ldr.w ip, [pc, #0x1d8]
 *   0x08007358  strb r3, [r6]
 *   0x0800735a  str r3, [r6, #4]
 *   0x0800735c  mov r1, r3
 *   0x0800735e  mov.w r2, #0x8000000
 *   0x08007362  cmp r2, r0
 *   0x08007364  beq #0x8007376
 *   0x08007366  ldr.w lr, [r2]
 *   0x0800736a  cmp lr, r7
 *   0x0800736c  bne #0x800739a
 *   0x0800736e  ldr.w lr, [r2, #4]
 *   0x08007372  cmp lr, ip
 *   0x08007374  bne #0x800739a
 *   0x08007376  cbz r1, #0x800737a
 *   0x08007378  str r3, [r6, #4]
 *   0x0800737a  ldr r7, [r6, #4]
 *   0x0800737c  cbnz r7, #0x80073a2
 *   0x0800737e  b #0x800737e
 *   0x08007380  movs r3, #4
 *   0x08007382  str r3, [sp]
 *   0x08007384  ldr.w r0, [r4, #0xec]
 *   0x08007388  add r3, sp, #0xb0
 *   0x0800738a  mov.w r2, #0x188
 *   0x0800738e  movs r1, #1
 *   0x08007390  blx r6
 *   0x08007392  cmp r0, #0
 *   0x08007394  beq.w #0x80070ea
 *   0x08007398  b #0x8007232
 *   0x0800739a  adds r2, #0x30
 *   0x0800739c  adds r3, #1
 *   0x0800739e  movs r1, #1
 *   0x080073a0  b #0x8007362
 *   0x080073a2  ldr r3, [pc, #0x16c]
 *   0x080073a4  ldr.w ip, [pc, #0x164]
 *   0x080073a8  str r3, [r6, #8]
 *   0x080073aa  movs r0, #0
 *   0x080073ac  mov.w r2, #0x8000000
 *   0x080073b0  mov r8, r3
 *   0x080073b2  cmp r2, ip
 *   0x080073b4  bne #0x80073ba
 *   0x080073b6  subs r2, r7, #1
 *   0x080073b8  b #0x80073f4
 *   0x080073ba  ldr r1, [r2]
 *   0x080073bc  adds r0, #1
 *   0x080073be  cmp r7, r0
 *   0x080073c0  strd r1, r2, [r3]
 *   0x080073c4  add.w r3, r3, #8
 *   0x080073c8  beq #0x80073b6
 *   0x080073ca  adds r2, #0x30
 *   0x080073cc  b #0x80073b2
 *   0x080073ce  ldr.w ip, [r3]
 *   0x080073d2  ldr r1, [r3, #8]
 *   0x080073d4  cmp ip, r1
 *   0x080073d6  add.w r0, r0, #1
 *   0x080073da  bls #0x80073fc
 *   0x080073dc  str r1, [r3]
 *   0x080073de  ldr r1, [r3, #0xc]
 *   0x080073e0  ldr.w lr, [r3, #4]
 *   0x080073e4  str.w lr, [r3, #0xc]
 *   0x080073e8  strd r1, ip, [r3, #4]
 *   0x080073ec  adds r3, #8
 *   0x080073ee  cmp r0, r2
 *   0x080073f0  blo #0x80073ce
 *   0x080073f2  subs r2, #1
 *   0x080073f4  cbz r2, #0x8007422
 *   0x080073f6  ldr r3, [pc, #0x118]
 *   0x080073f8  movs r0, #0
 *   0x080073fa  b #0x80073ee
 *   0x080073fc  bne #0x80073ec
 *   0x080073fe  ldr r1, [pc, #0x114]
 *   0x08007400  movs r0, #3
 *   0x08007402  bl #0x80045e0
 *   0x08007406  ldrb r3, [r6]
 *   0x08007408  cbz r3, #0x8007446
 *   0x0800740a  ldr r0, [pc, #0x10c]
 *   0x0800740c  movs r3, #0
 *   0x0800740e  mov ip, r0
 *   0x08007410  cmp r7, r3
 *   0x08007412  beq #0x8007446
 *   0x08007414  ldr.w r1, [r8, r3, lsl #3]
 *   0x08007418  ldr r2, [r0]
 *   0x0800741a  cmp r1, r2
 *   0x0800741c  beq #0x8007428
 *   0x0800741e  adds r3, #1
 *   0x08007420  b #0x8007410
 *   0x08007422  movs r3, #1
 *   0x08007424  strb r3, [r6]
 *   0x08007426  b #0x8007406
 *   0x08007428  ldr r0, [pc, #0xf0]
 *   0x0800742a  movs r3, #0
 *   0x0800742c  cmp r7, r3
 *   0x0800742e  beq #0x800743e
 *   0x08007430  ldr.w r1, [r8, r3, lsl #3]
 *   0x08007434  ldr r2, [r0]
 *   0x08007436  cmp r1, r2
 *   0x08007438  beq #0x800743e
 *   0x0800743a  adds r3, #1
 *   0x0800743c  b #0x800742c
 *   0x0800743e  movs r3, #2
 *   0x08007440  str.w ip, [r6, #0xc]
 *   0x08007444  str r3, [r6, #0x10]
 *   0x08007446  ldr r2, [pc, #0xd8]
 *   0x08007448  ldr r1, [pc, #0xd8]
 *   0x0800744a  movs r0, #0
 *   0x0800744c  bl #0x80045e0
 *   0x08007450  ldrb.w r3, [r5, #0x560]
 *   0x08007454  cbnz r3, #0x8007460
 *   0x08007456  bl #0x8004114
 *   0x0800745a  movs r3, #1
 *   0x0800745c  strb.w r3, [r5, #0x560]
 *   0x08007460  ldr.w r6, [r4, #0x44c]
 *   0x08007464  ldr r5, [pc, #0xc0]
 *   0x08007466  cmp r6, #0
 *   0x08007468  bne.w #0x80075e2
 *   0x0800746c  movs r7, #0x12
 *   0x0800746e  ldr.w r8, [pc, #0xc4]
 *   0x08007472  mov sb, r7
 *   0x08007474  mul r3, r7, r6
 *   0x08007478  ldrb.w r2, [r3, r8]
 *   0x0800747c  cmp r2, #0xff
 *   0x0800747e  bne #0x8007486
 *   0x08007480  str.w r8, [r5, #0x44c]
 *   0x08007484  b #0x80075e2
 *   0x08007486  subs r3, r2, #2
 *   0x08007488  cmp r3, #0x15
 *   0x0800748a  bhi.w #0x80075da
 *   0x0800748e  tbb [pc, r3]
 *   0x080074a8  movs r0, #8
 *   0x080074aa  bl #0x8004d98
 *   0x080074ae  ldr r3, [pc, #0x7c]
 *   0x080074b0  mla sl, r7, r6, r3
 *   0x080074b4  add.w r0, r0, #-0x8000000
 *   0x080074b8  str.w r0, [sl, #0x23]
 *   0x080074bc  movs r0, #8
 *   0x080074be  bl #0x8004d80
 *   0x080074c2  str.w r0, [sl, #0x2b]
 *   0x080074c6  adds r6, #1
 *   0x080074c8  b #0x8007474
 *   0x080074ca  movs r0, #3
 *   0x080074cc  bl #0x8004d98
 *   0x080074d0  ldr r3, [pc, #0x58]
 *   0x080074d2  mla sl, r7, r6, r3
 *   0x080074d6  add.w r0, r0, #-0x8000000
 *   0x080074da  str.w r0, [sl, #0x23]
 *   0x080074de  movs r0, #3
 *   0x080074e0  b #0x80074be
 *   0x080074e2  movs r0, #4
 *   0x080074e4  bl #0x8004d98
 *   0x080074e8  ldr r3, [pc, #0x40]
 *   0x080074ea  mla sl, r7, r6, r3
 *   0x080074ee  add.w r0, r0, #-0x8000000
 *   0x080074f2  str.w r0, [sl, #0x23]
 *   0x080074f6  movs r0, #4
 *   0x080074f8  b #0x80074be
 *   0x08007538  movs r0, #7
 *   0x0800753a  bl #0x8004d98
 *   0x0800753e  ldr r3, [pc, #0x2ac]
 *   0x08007540  mla sl, r7, r6, r3
 *   0x08007544  add.w r0, r0, #-0x8000000
 *   0x08007548  str.w r0, [sl, #0x23]
 *   0x0800754c  movs r0, #7
 *   0x0800754e  b #0x80074be
 *   0x08007550  movs r0, #9
 *   0x08007552  bl #0x8004d98
 *   0x08007556  ldr r3, [pc, #0x294]
 *   0x08007558  mla sl, r7, r6, r3
 *   0x0800755c  add.w r0, r0, #-0x8000000
 *   0x08007560  str.w r0, [sl, #0x23]
 *   0x08007564  movs r0, #9
 *   0x08007566  b #0x80074be
 *   0x08007568  movs r0, #0xa
 *   0x0800756a  bl #0x8004d98
 *   0x0800756e  ldr r3, [pc, #0x27c]
 *   0x08007570  mla sl, r7, r6, r3
 *   0x08007574  add.w r0, r0, #-0x8000000
 *   0x08007578  str.w r0, [sl, #0x23]
 *   0x0800757c  movs r0, #0xa
 *   0x0800757e  b #0x80074be
 *   0x08007580  movs r0, #0xf
 *   0x08007582  bl #0x8004d98
 *   0x08007586  ldr r3, [pc, #0x264]
 *   0x08007588  mla sl, r7, r6, r3
 *   0x0800758c  add.w r0, r0, #-0x8000000
 *   0x08007590  str.w r0, [sl, #0x23]
 *   0x08007594  movs r0, #0xf
 *   0x08007596  b #0x80074be
 *   0x08007598  movs r0, #6
 *   0x0800759a  bl #0x8004d98
 *   0x0800759e  ldr r3, [pc, #0x24c]
 *   0x080075a0  mla sl, r7, r6, r3
 *   0x080075a4  add.w r0, r0, #-0x8000000
 *   0x080075a8  str.w r0, [sl, #0x23]
 *   0x080075ac  movs r0, #6
 *   0x080075ae  b #0x80074be
 *   0x080075b0  ldr r3, [pc, #0x238]
 *   0x080075b2  mla r3, sb, r6, r3
 *   0x080075b6  movs r2, #0
 *   0x080075b8  strb.w r2, [r3, #0x23]
 *   0x080075bc  strb.w r2, [r3, #0x24]
 *   0x080075c0  strb.w r2, [r3, #0x25]
 *   0x080075c4  strb.w r2, [r3, #0x26]
 *   0x080075c8  strb.w r2, [r3, #0x2b]
 *   0x080075cc  strb.w r2, [r3, #0x2c]
 *   0x080075d0  strb.w r2, [r3, #0x2d]
 *   0x080075d4  strb.w r2, [r3, #0x2e]
 *   0x080075d8  b #0x80074c6
 *   0x080075da  ldr r1, [pc, #0x214]
 *   0x080075dc  movs r0, #0
 *   0x080075de  bl #0x80045e0
 *   0x080075e2  movs r3, #0
 *   0x080075e4  strb.w r3, [r4, #0x449]
 *   0x080075e8  ldr.w r3, [r4, #0x16c]
 *   0x080075ec  cbnz r3, #0x80075f4
 *   0x080075ee  ldr r3, [pc, #0x204]
 *   0x080075f0  str.w r3, [r4, #0x16c]
 *   0x080075f4  movs r2, #2
 *   0x080075f6  add.w r1, sp, #0x52
 *   0x080075fa  movs r0, #1
 *   0x080075fc  bl #0x8004a9c
 *   0x08007600  cbz r0, #0x800760a
 *   0x08007602  ldr r1, [pc, #0x1f4]
 *   0x08007604  movs r0, #0
 *   0x08007606  bl #0x80045e0
 *   0x0800760a  ldrh.w r3, [sp, #0x52]
 *   0x0800760e  cmp.w r3, #0x100
 *   0x08007612  beq #0x8007696
 *   0x08007614  movw r2, #0x103
 *   0x08007618  cmp r3, r2
 *   0x0800761a  bne #0x800768c
 *   0x0800761c  ldr r1, [pc, #0x1dc]
 *   0x0800761e  movs r0, #0
 *   0x08007620  bl #0x80045e0
 *   0x08007624  ldr r1, [pc, #0x1d8]
 *   0x08007626  add r2, sp, #0xb0
 *   0x08007628  add r0, sp, #0x90
 *   0x0800762a  bl #0x80048c0
 *   0x0800762e  cbnz r0, #0x800763e
 *   0x08007630  ldrb.w r3, [sp, #0x90]
 *   0x08007634  cmp r3, #1
 *   0x08007636  bne #0x8007662
 *   0x08007638  ldr r1, [pc, #0x1c8]
 *   0x0800763a  bl #0x80045e0
 *   0x0800763e  movs r0, #3
 *   0x08007640  bl #0x8004d98
 *   0x08007644  ldr r1, [pc, #0x1c0]
 *   0x08007646  mov r2, r0
 *   0x08007648  mov r4, r0
 *   0x0800764a  movs r0, #0
 *   0x0800764c  bl #0x80045e0
 *   0x08007650  mov r0, r4
 *   0x08007652  bl #0x8003048
 *   0x08007656  movs r0, #0
 *   0x08007658  add sp, #0x134
 *   0x0800765a  vpop {d8}
 *   0x0800765e  pop.w {r4, r5, r6, r7, r8, sb, sl, fp, pc}
 *   0x08007662  ldr r1, [sp, #0xb0]
 *   0x08007664  ldr.w r0, [r5, #0x71c]
 *   0x08007668  sub.w r1, r1, #0x1000
 *   0x0800766c  bl #0x8005dc6
 *   0x08007670  ldr r1, [pc, #0x198]
 *   0x08007672  movs r0, #0
 *   0x08007674  bl #0x80045e0
 *   0x08007678  movw r4, #0x101
 *   0x0800767c  ldr r1, [pc, #0x190]
 *   0x0800767e  movs r0, #0
 *   0x08007680  bl #0x80045e0
 *   0x08007684  movs r0, #0
 *   0x08007686  bl #0x8005d64
 *   0x0800768a  b #0x8007870
 *   0x0800768c  bl #0x8004c54
 *   0x08007690  cbnz r0, #0x8007696
 *   0x08007692  ldr r1, [pc, #0x180]
 *   0x08007694  b #0x800763a
 *   0x08007696  ldr r1, [pc, #0x180]
 *   0x08007698  movs r0, #0
 *   0x0800769a  bl #0x80045e0
 *   0x0800769e  add r2, sp, #0x58
 *   0x080076a0  add r1, sp, #0x54
 *   0x080076a2  add.w r0, sp, #0x51
 *   0x080076a6  bl #0x80048c0
 *   0x080076aa  ldrb.w r3, [sp, #0x51]
 *   0x080076ae  orrs r3, r0
 *   0x080076b0  tst.w r3, #0xff
 *   0x080076b4  mov r4, r0
 *   0x080076b6  beq #0x80076d2
 *   0x080076b8  ldr r1, [pc, #0x160]
 *   0x080076ba  movs r0, #0
 *   0x080076bc  bl #0x80045e0
 *   0x080076c0  cmp r4, #0
 *   0x080076c2  beq #0x80077b8
 *   0x080076c4  ldr r1, [pc, #0x158]
 *   0x080076c6  movs r0, #0
 *   0x080076c8  bl #0x80045e0
 *   0x080076cc  mov.w r4, #0x104
 *   0x080076d0  b #0x800767c
 *   0x080076d2  ldr r4, [sp, #0x54]
 *   0x080076d4  movs r2, #4
 *   0x080076d6  add r1, sp, #0x60
 *   0x080076d8  add.w r0, r4, #0x100
 *   0x080076dc  bl #0x8004104
 *   0x080076e0  cmp r0, #0
 *   0x080076e2  bne #0x80076c4
 *   0x080076e4  ldrb.w r1, [sp, #0x60]
 *   0x080076e8  ldrb.w r3, [sp, #0x61]
 *   0x080076ec  ldrb.w r2, [sp, #0x62]
 *   0x080076f0  ldrb.w r0, [sp, #0x63]
 *   0x080076f4  cmp r1, #0x11
 *   0x080076f6  bne #0x8007702
 *   0x080076f8  cmp r2, #0xa
 *   0x080076fa  bne #0x8007702
 *   0x080076fc  orrs.w r6, r0, r3
 *   0x08007700  beq #0x8007712
 *   0x08007702  strd r2, r0, [sp]
 *   0x08007706  mov r2, r1
 *   0x08007708  movs r0, #0
 *   0x0800770a  ldr r1, [pc, #0x118]
 *   0x0800770c  bl #0x80045e0
 *   0x08007710  b #0x80076c4
 *   0x08007712  add r1, sp, #0x70
 *   0x08007714  add.w r0, r4, #0x104
 *   0x08007718  bl #0x8004104
 *   0x0800771c  cmp r0, #0
 *   0x0800771e  bne #0x80076c4
 *   0x08007720  ldr.w r2, [sp, #0x76]
 *   0x08007724  ldr r1, [sp, #0x58]
 *   0x08007726  add.w r3, r2, #0x2000
 *   0x0800772a  cmp r3, r1
 *   0x0800772c  bhi #0x80076c4
 *   0x0800772e  ldr.w r3, [sp, #0x72]
 *   0x08007732  cmp.w r3, #0x1000
 *   0x08007736  blo #0x80076c4
 *   0x08007738  add r3, r2
 *   0x0800773a  add.w r3, r3, #0x1000
 *   0x0800773e  cmp r1, r3
 *   0x08007740  blo #0x80076c4
 *   0x08007742  ldrb.w r3, [sp, #0x71]
 *   0x08007746  cbz r3, #0x800777c
 *   0x08007748  cmp r3, #1
 *   0x0800774a  bne #0x80076c4
 *   0x0800774c  ldr r4, [sp, #0x54]
 *   0x0800774e  add.w r2, r2, #0xf00
 *   0x08007752  add.w r1, r4, #0x100
 *   0x08007756  add r0, sp, #0x90
 *   0x08007758  bl #0x8004fe8
 *   0x0800775c  cmp r0, #0
 *   0x0800775e  bne #0x80076c4
 *   0x08007760  movs r2, #0x20
 *   0x08007762  add r1, sp, #0xb0
 *   0x08007764  mov r0, r4
 *   0x08007766  bl #0x8004104
 *   0x0800776a  cmp r0, #0
 *   0x0800776c  bne #0x80076c4
 *   0x0800776e  movs r2, #0x20
 *   0x08007770  add r1, sp, #0x90
 *   0x08007772  add r0, sp, #0xb0
 *   0x08007774  bl #0x8008b48
 *   0x08007778  cbz r0, #0x80077b0
 *   0x0800777a  b #0x80076c4
 *   0x0800777c  movs r1, #0
 *   0x0800777e  add.w r4, r2, #0xf00
 *   0x08007782  add r0, sp, #0xb4
 *   0x08007784  movs r2, #0x7c
 *   0x08007786  ldr.w sb, [sp, #0x54]
 *   0x0800778a  str r1, [sp, #0xb0]
 *   0x0800778c  bl #0x8008b38
 *   0x08007790  add.w r8, sb, #0x100
 *   0x08007794  movs r6, #0x80
 *   0x08007796  mov.w r7, #-1
 *   0x0800779a  cbnz r4, #0x80077c4
 *   0x0800779c  movs r2, #4
 *   0x0800779e  add r1, sp, #0xb0
 *   0x080077a0  mov r0, sb
 *   0x080077a2  bl #0x8004104
 *   0x080077a6  cmp r0, #0
 *   0x080077a8  bne #0x80076c4
 *   0x080077aa  ldr r3, [sp, #0xb0]
 *   0x080077ac  cmp r3, r7
 *   0x080077ae  bne #0x80076c4
 *   0x080077b0  ldr r1, [pc, #0x74]
 *   0x080077b2  movs r0, #0
 *   0x080077b4  bl #0x80045e0
 *   0x080077b8  bl #0x8005984
 *   0x080077bc  cmp r0, #0
 *   0x080077be  bne #0x8007830
 *   0x080077c0  ldr r1, [pc, #0x68]
 *   0x080077c2  b #0x80076c8
 *   0x080077c4  cmp r4, #0x7f
 *   0x080077c6  it ls
 *   0x080077c8  mov r6, r4
 *   0x080077ca  mov r2, r6
 *   0x080077cc  add r1, sp, #0xb0
 *   0x080077ce  mov r0, r8
 *   0x080077d0  bl #0x8004104
 *   0x080077d4  cmp r0, #0
 *   0x080077d6  bne.w #0x80076c4
 *   0x080077da  mov r2, r7
 *   0x080077dc  mov r1, r6
 *   0x080077de  add r0, sp, #0xb0
 *   0x080077e0  bl #0x80032d4
 *   0x080077e4  add r8, r6
 *   0x080077e6  mov r7, r0
 *   0x080077e8  subs r4, r4, r6
 *   0x080077ea  b #0x800779a
 *   0x08007830  mov.w r0, #0x100
 *   0x08007834  bl #0x8005d96
 *   0x08007838  movs r0, #0
 *   0x0800783a  ldr r1, [pc, #0x33c]
 *   0x0800783c  bl #0x80045e0
 *   0x08007840  ldr.w r0, [r5, #0x71c]
 *   0x08007844  cmp r0, #0
 *   0x08007846  bne #0x80078b6
 *   0x08007848  ldr r1, [pc, #0x330]
 *   0x0800784a  bl #0x80045e0
 *   0x0800784e  movs r4, #0xa0
 *   0x08007850  ldr r1, [pc, #0x32c]
 *   0x08007852  mov r2, r4
 *   0x08007854  movs r0, #0
 *   0x08007856  bl #0x80045e0
 *   0x0800785a  add.w r3, r4, #0x5a
 *   0x0800785e  uxtb r3, r3
 *   0x08007860  cmp r3, #2
 *   0x08007862  bls.w #0x80076cc
 *   0x08007866  cmp r4, #0xa4
 *   0x08007868  beq.w #0x80076cc
 *   0x0800786c  mov.w r4, #0x102
 *   0x08007870  mov r0, r4
 *   0x08007872  bl #0x8005d96
 *   0x08007876  mov r3, lr
 *   0x08007878  movs r0, #0xa
 *   0x0800787a  bl #0x800c008
 *   0x0800787e  ldr r4, [pc, #0x304]
 *   0x08007880  ldr r6, [pc, #0x304]
 *   0x08007882  add r0, sp, #0xb0
 *   0x08007884  bl #0x800b818
 *   0x08007888  ldr r2, [pc, #0x300]
 *   0x0800788a  str r2, [r4, #0x1c]
 *   0x0800788c  movs r2, #0x26
 *   0x0800788e  strh.w r2, [r4, #0x86]
 *   0x08007892  movs r5, #5
 *   0x08007894  str r6, [r4, #0x10]
 *   0x08007896  movs r0, #0x14
 *   0x08007898  bl #0x800c008
 *   0x0800789c  subs r5, #1
 *   0x0800789e  str r6, [r4, #0x10]
 *   0x080078a0  bne #0x8007896
 *   0x080078a2  ldr r0, [sp, #0xb0]
 *   0x080078a4  bl #0x800b808
 *   0x080078a8  ldr r1, [pc, #0x2e4]
 *   0x080078aa  mov.w r2, #-1
 *   0x080078ae  mov r0, r5
 *   0x080078b0  bl #0x80045e0
 *   0x080078b4  b #0x800763e
 *   0x080078b6  ldr.w r7, [r5, #0x72c]
 *   0x080078ba  movs r4, #0xc
 *   0x080078bc  mov r8, r7
 *   0x080078be  mov r0, r7
 *   0x080078c0  cmp r0, #1
 *   0x080078c2  bgt #0x8007958
 *   0x080078c4  subs r6, r7, #1
 *   0x080078c6  ldr.w sl, [pc, #0x2fc]
 *   0x080078ca  mov r4, r6
 *   0x080078cc  mov ip, r6
 *   0x080078ce  mov.w sb, #0xc
 *   0x080078d2  cmp.w ip, #0
 *   0x080078d6  bgt #0x800795c
 *   0x080078d8  mla r3, sb, r6, r5
 *   0x080078dc  ldr.w r1, [r3, #0x734]
 *   0x080078e0  ldr.w r0, [r3, #0x738]
 *   0x080078e4  and.w sl, r1, sl
 *   0x080078e8  cmp r1, sl
 *   0x080078ea  ite hi
 *   0x080078ec  mov.w r1, #0x1000
 *   0x080078f0  movs r1, #0
 *   0x080078f2  add r1, sl
 *   0x080078f4  bl #0x8004a3e
 *   0x080078f8  cmp r0, #0
 *   0x080078fa  bne #0x80079ec
 *   0x080078fc  ldr r1, [pc, #0x294]
 *   0x080078fe  mov r2, r6
 *   0x08007900  bl #0x80045e0
 *   0x08007904  ldr r1, [pc, #0x290]
 *   0x08007906  movs r0, #0
 *   0x08007908  bl #0x80045e0
 *   0x0800790c  movs r4, #0xa7
 *   0x0800790e  b #0x8007850
 *   0x08007910  subs r3, r1, #1
 *   0x08007912  mla r3, r4, r3, r5
 *   0x08007916  mla r2, r4, r1, r5
 *   0x0800791a  ldr.w r6, [r3, #0x738]
 *   0x0800791e  ldr.w ip, [r2, #0x738]
 *   0x08007922  cmp r6, ip
 *   0x08007924  bls #0x800794e
 *   0x08007926  ldr.w sl, [r2, #0x730]
 *   0x0800792a  ldr.w sb, [r3, #0x730]
 *   0x0800792e  str.w ip, [r3, #0x738]
 *   0x08007932  str.w sl, [r3, #0x730]
 *   0x08007936  ldr.w lr, [r3, #0x734]
 *   0x0800793a  ldr.w ip, [r2, #0x734]
 *   0x0800793e  str.w ip, [r3, #0x734]
 *   0x08007942  str.w sb, [r2, #0x730]
 *   0x08007946  str.w r6, [r2, #0x738]
 *   0x0800794a  str.w lr, [r2, #0x734]
 *   0x0800794e  adds r1, #1
 *   0x08007950  cmp r1, r0
 *   0x08007952  bne #0x8007910
 *   0x08007954  subs r0, #1
 *   0x08007956  b #0x80078c0
 *   0x08007958  movs r1, #1
 *   0x0800795a  b #0x8007950
 *   0x0800795c  add.w fp, ip, #-1
 *   0x08007960  mla r2, sb, fp, r5
 *   0x08007964  mla ip, sb, ip, r5
 *   0x08007968  ldr.w r3, [r2, #0x734]
 *   0x0800796c  ldr.w r0, [r2, #0x738]
 *   0x08007970  and.w r1, r3, sl
 *   0x08007974  cmp r3, r1
 *   0x08007976  ite hi
 *   0x08007978  mov.w r3, #0x1000
 *   0x0800797c  movs r3, #0
 *   0x0800797e  add r1, r3
 *   0x08007980  ldr.w r3, [ip, #0x738]
 *   0x08007984  adds r2, r1, r0
 *   0x08007986  cmp r2, r3
 *   0x08007988  bls #0x8007992
 *   0x0800798a  ldr r1, [pc, #0x208]
 *   0x0800798c  mov r2, fp
 *   0x0800798e  movs r0, #0
 *   0x08007990  b #0x8007900
 *   0x08007992  bl #0x8004a3e
 *   0x08007996  cmp r0, #0
 *   0x08007998  beq #0x800798a
 *   0x0800799a  mov ip, fp
 *   0x0800799c  b #0x80078d2
 *   0x0800799e  movs r1, #0xc
 *   0x080079a0  subs r3, r2, #1
 *   0x080079a2  mla r3, r1, r3, r5
 *   0x080079a6  mla r1, r1, r2, r5
 *   0x080079aa  ldr.w lr, [r3, #0x730]
 *   0x080079ae  ldr.w sl, [r1, #0x730]
 *   0x080079b2  cmp lr, sl
 *   0x080079b4  add.w sb, r3, #0x730
 *   0x080079b8  bls #0x80079e2
 *   0x080079ba  str.w sl, [r3, #0x730]
 *   0x080079be  ldr.w sl, [r1, #0x738]
 *   0x080079c2  ldr.w fp, [r3, #0x738]
 *   0x080079c6  str.w sl, [r3, #0x738]
 *   0x080079ca  ldr.w r0, [r3, #0x734]
 *   0x080079ce  ldr.w r3, [r1, #0x734]
 *   0x080079d2  str.w r3, [sb, #4]
 *   0x080079d6  str.w lr, [r1, #0x730]
 *   0x080079da  str.w fp, [r1, #0x738]
 *   0x080079de  str.w r0, [r1, #0x734]
 *   0x080079e2  adds r2, #1
 *   0x080079e4  cmp r2, r8
 *   0x080079e6  bne #0x800799e
 *   0x080079e8  add.w r8, r8, #-1
 *   0x080079ec  cmp.w r8, #1
 *   0x080079f0  bgt #0x8007a32
 *   0x080079f2  ldr r3, [pc, #0x1a8]
 *   0x080079f4  ldrb.w sb, [r3, #0x720]
 *   0x080079f8  mov r8, r3
 *   0x080079fa  cmp.w sb, #0
 *   0x080079fe  bne #0x8007a58
 *   0x08007a00  ldr.w r2, [r8, #0x71c]
 *   0x08007a04  ldr.w r3, [r3, #0x724]
 *   0x08007a08  subs r3, r3, r2
 *   0x08007a0a  ldr.w r2, [r8, #0x730]
 *   0x08007a0e  cmp r2, r3
 *   0x08007a10  blo #0x8007a2c
 *   0x08007a12  movs r1, #0xc
 *   0x08007a14  mla r2, r1, r6, r8
 *   0x08007a18  ldr.w r0, [r2, #0x730]
 *   0x08007a1c  ldr.w r2, [r2, #0x734]
 *   0x08007a20  add r0, r2
 *   0x08007a22  ldr.w r2, [r8, #0x728]
 *   0x08007a26  add r3, r2
 *   0x08007a28  cmp r0, r3
 *   0x08007a2a  bls #0x8007a54
 *   0x08007a2c  mov r2, r6
 *   0x08007a2e  ldr r1, [pc, #0x170]
 *   0x08007a30  b #0x800798e
 *   0x08007a32  movs r2, #1
 *   0x08007a34  b #0x80079e4
 *   0x08007a36  subs r2, r4, #1
 *   0x08007a38  mla r0, r1, r2, r5
 *   0x08007a3c  mla r4, r1, r4, r5
 *   0x08007a40  ldr.w r3, [r0, #0x730]
 *   0x08007a44  ldr.w r0, [r0, #0x734]
 *   0x08007a48  add r3, r0
 *   0x08007a4a  ldr.w r0, [r4, #0x730]
 *   0x08007a4e  cmp r3, r0
 *   0x08007a50  bhi #0x8007a2e
 *   0x08007a52  mov r4, r2
 *   0x08007a54  cmp r4, #0
 *   0x08007a56  bgt #0x8007a36
 *   0x08007a58  ldr r1, [pc, #0x148]
 *   0x08007a5a  movs r0, #0
 *   0x08007a5c  bl #0x80045e0
 *   0x08007a60  ldr r1, [pc, #0x144]
 *   0x08007a62  mov r2, sb
 *   0x08007a64  movs r0, #0
 *   0x08007a66  bl #0x80045e0
 *   0x08007a6a  add.w r3, sb, #-1
 *   0x08007a6e  cmp r3, #1
 *   0x08007a70  mov.w r6, #0
 *   0x08007a74  bls.w #0x8007bde
 *   0x08007a78  ldr.w sb, [pc, #0x14c]
 *   0x08007a7c  ldr.w r3, [r8, #0x72c]
 *   0x08007a80  cmp r6, r3
 *   0x08007a82  bhs.w #0x8007de8
 *   0x08007a86  movs r3, #0xc
 *   0x08007a88  mla r3, r3, r6, r8
 *   0x08007a8c  add.w fp, r3, #0x730
 *   0x08007a90  ldr.w r7, [r3, #0x738]
 *   0x08007a94  ldr.w r1, [r3, #0x734]
 *   0x08007a98  mov r0, r7
 *   0x08007a9a  bl #0x8005dc6
 *   0x08007a9e  mov r4, r0
 *   0x08007aa0  cmp r0, #0
 *   0x08007aa2  bne.w #0x8007850
 *   0x08007aa6  ldr.w r5, [fp]
 *   0x08007aaa  ldr.w r3, [r8, #0x71c]
 *   0x08007aae  mov.w sl, #0x400
 *   0x08007ab2  add r5, r3
 *   0x08007ab4  ldr.w r3, [fp, #4]
 *   0x08007ab8  cbz r3, #0x8007ac0
 *   0x08007aba  cmp r3, r4
 *   0x08007abc  bhi.w #0x800844c
 *   0x08007ac0  adds r6, #1
 *   0x08007ac2  b #0x8007a7c
 *   0x08007ac4  movs r4, #0xc
 *   0x08007ac6  mla r4, r4, r6, r5
 *   0x08007aca  movs r0, #0
 *   0x08007acc  ldr.w r2, [r4, #0x734]
 *   0x08007ad0  ubfx r1, r2, #0, #0xc
 *   0x08007ad4  lsrs r3, r2, #0xc
 *   0x08007ad6  cmp r1, #0
 *   0x08007ad8  it ne
 *   0x08007ada  adds r3, #1
 *   0x08007adc  mov r1, fp
 *   0x08007ade  str r3, [sp, #0xc]
 *   0x08007ae0  bl #0x80045e0
 *   0x08007ae4  movs r1, #0
 *   0x08007ae6  ldr.w r2, [sl, #0x58c]
 *   0x08007aea  ldr.w ip, [pc, #0xc0]
 *   0x08007aee  ldr r3, [sp, #0xc]
 *   0x08007af0  mov r0, r1
 *   0x08007af2  cmp r3, r0
 *   0x08007af4  lsl.w lr, r0, #0xc
 *   0x08007af8  bne #0x8007b60
 *   0x08007afa  cbz r1, #0x8007b00
 *   0x08007afc  str.w r2, [sl, #0x58c]
 *   0x08007b00  ldr.w r1, [sl, #0x58c]
 *   0x08007b04  subs r2, r1, r3
 *   0x08007b06  subs r1, #1
 *   0x08007b08  ldr r3, [pc, #0xa0]
 *   0x08007b0a  ldr.w r0, [r3, r1, lsl #2]
 *   0x08007b0e  strd r1, r0, [sp]
 *   0x08007b12  ldr r1, [pc, #0x9c]
 *   0x08007b14  ldr.w r3, [r3, r2, lsl #2]
 *   0x08007b18  movs r0, #0
 *   0x08007b1a  bl #0x80045e0
 *   0x08007b1e  adds r6, #1
 *   0x08007b20  cmp r7, r6
 *   0x08007b22  bne #0x8007ac4
 *   0x08007b24  ldr.w r3, [r5, #0x724]
 *   0x08007b28  ldr r1, [pc, #0x88]
 *   0x08007b2a  vmov s16, r3
 *   0x08007b2e  movs r0, #0
 *   0x08007b30  ldr.w r3, [r5, #0x728]
 *   0x08007b34  str r3, [sp, #0x44]
 *   0x08007b36  bl #0x80045e0
 *   0x08007b3a  cmp.w sb, #2
 *   0x08007b3e  bne #0x8007be8
 *   0x08007b40  ldr r1, [pc, #0x74]
 *   0x08007b42  movs r0, #0
 *   0x08007b44  bl #0x80045e0
 *   0x08007b48  ldr r1, [pc, #0x70]
 *   0x08007b4a  mov.w r2, #0x100
 *   0x08007b4e  vmov r0, s16
 *   0x08007b52  bl #0x80040a4
 *   0x08007b56  mov r4, r0
 *   0x08007b58  cmp r0, #0
 *   0x08007b5a  beq #0x8007bf0
 *   0x08007b5c  movs r4, #0xb0
 *   0x08007b5e  b #0x8007850
 *   0x08007b60  cmp.w r2, #0x800
 *   0x08007b64  blo #0x8007bcc
 *   0x08007b66  cbz r1, #0x8007b6c
 *   0x08007b68  str.w r2, [sl, #0x58c]
 *   0x08007b6c  ldr r1, [pc, #0x50]
 *   0x08007b6e  movs r0, #0
 *   0x08007b70  bl #0x80045e0
 *   0x08007b74  movs r4, #0xa8
 *   0x08007b76  b #0x8007850
 *   0x08007bcc  ldr.w r1, [r4, #0x738]
 *   0x08007bd0  add r1, lr
 *   0x08007bd2  str.w r1, [ip, r2, lsl #2]
 *   0x08007bd6  adds r0, #1
 *   0x08007bd8  adds r2, #1
 *   0x08007bda  movs r1, #1
 *   0x08007bdc  b #0x8007af2
 *   0x08007bde  ldr.w fp, [pc, #0x2c8]
 *   0x08007be2  ldr.w sl, [pc, #0x2b4]
 *   0x08007be6  b #0x8007b20
 *   0x08007be8  ldr r1, [pc, #0x284]
 *   0x08007bea  mov.w r2, #0x100
 *   0x08007bee  b #0x8007b4e
 *   0x08007bf0  ldrb.w r3, [r8, #0x720]
 *   0x08007bf4  cmp r3, #2
 *   0x08007bf6  ldr r3, [pc, #0x278]
 *   0x08007bf8  bne #0x8007c2e
 *   0x08007bfa  mov.w r2, #0x100
 *   0x08007bfe  strd r3, r2, [sp, #0x90]
 *   0x08007c02  sub.w r1, r3, #0x100
 *   0x08007c06  movs r3, #0x10
 *   0x08007c08  str r2, [sp, #0x74]
 *   0x08007c0a  str r1, [sp, #0x70]
 *   0x08007c0c  str r3, [sp, #0xb4]
 *   0x08007c0e  add r2, sp, #0xb0
 *   0x08007c10  ldr r3, [pc, #0x260]
 *   0x08007c12  str r3, [sp, #0xb0]
 *   0x08007c14  add r1, sp, #0x70
 *   0x08007c16  add r0, sp, #0x90
 *   0x08007c18  bl #0x8004db2
 *   0x08007c1c  mov r4, r0
 *   0x08007c1e  cbz r0, #0x8007c2e
 *   0x08007c20  ldr r1, [pc, #0x254]
 *   0x08007c22  mov r2, r0
 *   0x08007c24  movs r0, #0
 *   0x08007c26  bl #0x80045e0
 *   0x08007c2a  movs r4, #0xa4
 *   0x08007c2c  b #0x8007850
 *   0x08007c2e  ldr r1, [pc, #0x240]
 *   0x08007c30  add r2, sp, #0x60
 *   0x08007c32  movs r3, #0
 *   0x08007c34  cmp r3, #0xd
 *   0x08007c36  bne #0x8007d20
 *   0x08007c38  ldrb.w r3, [sp, #0x67]
 *   0x08007c3c  ldrb.w r2, [sp, #0x66]
 *   0x08007c40  ldr r1, [pc, #0x238]
 *   0x08007c42  lsls r3, r3, #0x10
 *   0x08007c44  add.w r3, r3, r2, lsl #8
 *   0x08007c48  ldrb.w r2, [sp, #0x65]
 *   0x08007c4c  add r3, r2
 *   0x08007c4e  ldrb.w r2, [sp, #0x68]
 *   0x08007c52  add.w r3, r3, r2, lsl #24
 *   0x08007c56  mov r2, r3
 *   0x08007c58  movs r0, #0
 *   0x08007c5a  str r3, [sp, #0xc]
 *   0x08007c5c  bl #0x80045e0
 *   0x08007c60  ldrb.w r6, [sp, #0x60]
 *   0x08007c64  movs r3, #0
 *   0x08007c66  cmp r6, #0xe0
 *   0x08007c68  str r3, [sp, #0xc0]
 *   0x08007c6a  str r3, [sp, #0xb8]
 *   0x08007c6c  bhi.w #0x8007e2c
 *   0x08007c70  movs r5, #9
 *   0x08007c72  udiv r5, r6, r5
 *   0x08007c76  add.w r3, r5, r5, lsl #3
 *   0x08007c7a  subs r6, r6, r3
 *   0x08007c7c  movs r3, #5
 *   0x08007c7e  udiv r3, r5, r3
 *   0x08007c82  uxtb r7, r3
 *   0x08007c84  add.w r3, r3, r3, lsl #2
 *   0x08007c88  subs r5, r5, r3
 *   0x08007c8a  uxtb r5, r5
 *   0x08007c8c  mov.w r3, #0x300
 *   0x08007c90  uxtb.w r8, r6
 *   0x08007c94  uxtab r6, r5, r6
 *   0x08007c98  lsl.w r6, r3, r6
 *   0x08007c9c  ldr.w sb, [pc, #0x1e4]
 *   0x08007ca0  ldr.w sl, [sp, #0x61]
 *   0x08007ca4  add r0, sp, #0xb0
 *   0x08007ca6  add.w r6, r6, #0x7c0
 *   0x08007caa  bl #0x80031fc
 *   0x08007cae  ldr.w r3, [sb]
 *   0x08007cb2  lsls r1, r6, #1
 *   0x08007cb4  mov r0, sb
 *   0x08007cb6  blx r3
 *   0x08007cb8  str r0, [sp, #0xb8]
 *   0x08007cba  cbz r0, #0x8007d1c
 *   0x08007cbc  add.w r0, r0, #0xd00
 *   0x08007cc0  cmp.w sl, #0x40000000
 *   0x08007cc4  str r0, [sp, #0xbc]
 *   0x08007cc6  str r6, [sp, #0xf8]
 *   0x08007cc8  bhs #0x8007d2c
 *   0x08007cca  ldr r2, [pc, #0x1b4]
 *   0x08007ccc  movw r3, #0xfff
 *   0x08007cd0  cmp.w sl, #0x400000
 *   0x08007cd4  it hs
 *   0x08007cd6  mov r3, r2
 *   0x08007cd8  cmp.w sl, #0x1000
 *   0x08007cdc  mov r6, sl
 *   0x08007cde  it lo
 *   0x08007ce0  mov.w r6, #0x1000
 *   0x08007ce4  add.w sl, r3, r6
 *   0x08007ce8  bic.w sl, sl, r3
 *   0x08007cec  ldr r1, [sp, #0xc0]
 *   0x08007cee  cmp sl, r6
 *   0x08007cf0  it lo
 *   0x08007cf2  mov sl, r6
 *   0x08007cf4  cbz r1, #0x8007cfc
 *   0x08007cf6  ldr r3, [sp, #0xc4]
 *   0x08007cf8  cmp sl, r3
 *   0x08007cfa  beq #0x8007d30
 *   0x08007cfc  ldr.w r3, [sb, #4]
 *   0x08007d00  ldr r0, [pc, #0x180]
 *   0x08007d02  blx r3
 *   0x08007d04  movs r3, #0
 *   0x08007d06  str r3, [sp, #0xc0]
 *   0x08007d08  ldr r0, [pc, #0x178]
 *   0x08007d0a  ldr.w r3, [sb]
 *   0x08007d0e  mov r1, sl
 *   0x08007d10  blx r3
 *   0x08007d12  str r0, [sp, #0xc0]
 *   0x08007d14  cbnz r0, #0x8007d30
 *   0x08007d16  add r0, sp, #0xb0
 *   0x08007d18  bl #0x80031fc
 *   0x08007d1c  movs r2, #2
 *   0x08007d1e  b #0x8007e2e
 *   0x08007d20  ldrb r0, [r1], #1
 *   0x08007d24  strb r0, [r2], #1
 *   0x08007d28  adds r3, #1
 *   0x08007d2a  b #0x8007c34
 *   0x08007d2c  ldr r3, [pc, #0x158]
 *   0x08007d2e  b #0x8007cd8
 *   0x08007d30  movs r3, #0
 *   0x08007d32  mov.w r2, #0x114
 *   0x08007d36  strd r3, r3, [sp, #0xd8]
 *   0x08007d3a  strb.w r8, [sp, #0xb0]
 *   0x08007d3e  strb.w r5, [sp, #0xb1]
 *   0x08007d42  mov r8, r3
 *   0x08007d44  mov.w r5, #0x100
 *   0x08007d48  strb.w r3, [sp, #0xb3]
 *   0x08007d4c  str r3, [sp, #0xc8]
 *   0x08007d4e  str r3, [sp, #0xfc]
 *   0x08007d50  movs r3, #0xd
 *   0x08007d52  strd r3, r5, [sp, #0x14]
 *   0x08007d56  str r2, [sp, #0xf4]
 *   0x08007d58  mov.w r3, #0x100
 *   0x08007d5c  movs r2, #1
 *   0x08007d5e  str.w sl, [sp, #0xc4]
 *   0x08007d62  strb.w r7, [sp, #0xb2]
 *   0x08007d66  str r6, [sp, #0xb4]
 *   0x08007d68  str r2, [sp, #0x38]
 *   0x08007d6a  str.w r8, [sp, #0x2c]
 *   0x08007d6e  str r3, [sp, #0x20]
 *   0x08007d70  mov r5, r8
 *   0x08007d72  bl #0x8005118
 *   0x08007d76  ldrd r3, r2, [sp, #0x14]
 *   0x08007d7a  cmp r3, r2
 *   0x08007d7c  bne.w #0x8007ed0
 *   0x08007d80  ldr r2, [sp, #0x20]
 *   0x08007d82  vmov r3, s16
 *   0x08007d86  adds r0, r3, r2
 *   0x08007d88  ldr r3, [pc, #0x100]
 *   0x08007d8a  ldrb.w r3, [r3, #0x720]
 *   0x08007d8e  cmp r3, #2
 *   0x08007d90  ite eq
 *   0x08007d92  ldr r1, [pc, #0xfc]
 *   0x08007d94  ldr r1, [pc, #0xd8]
 *   0x08007d96  mov.w r2, #0x100
 *   0x08007d9a  bl #0x80040a4
 *   0x08007d9e  mov r4, r0
 *   0x08007da0  cmp r0, #0
 *   0x08007da2  beq #0x8007e32
 *   0x08007da4  mov r2, r0
 *   0x08007da6  ldr r1, [pc, #0xec]
 *   0x08007da8  movs r0, #0
 *   0x08007daa  bl #0x80045e0
 *   0x08007dae  movs r4, #0xb0
 *   0x08007db0  ldr r7, [pc, #0xe4]
 *   0x08007db2  ldrb.w r3, [r7, #0x52c]
 *   0x08007db6  cmp r3, #0
 *   0x08007db8  bne.w #0x8008440
 *   0x08007dbc  add r0, sp, #0xb0
 *   0x08007dbe  bl #0x80031fc
 *   0x08007dc2  ldr r0, [pc, #0xc0]
 *   0x08007dc4  ldr r1, [sp, #0xc0]
 *   0x08007dc6  ldr r3, [r0, #4]
 *   0x08007dc8  blx r3
 *   0x08007dca  movs r0, #0
 *   0x08007dcc  ldr r1, [pc, #0xcc]
 *   0x08007dce  str r0, [sp, #0xc0]
 *   0x08007dd0  mov r3, r5
 *   0x08007dd2  mov r2, r4
 *   0x08007dd4  bl #0x80045e0
 *   0x08007dd8  cbnz r4, #0x8007de0
 *   0x08007dda  cmp r5, #0
 *   0x08007ddc  it ne
 *   0x08007dde  movs r4, #0xff
 *   0x08007de0  ands r4, r4, #0xff
 *   0x08007de4  bne.w #0x8007850
 *   0x08007de8  ldr r4, [pc, #0xac]
 *   0x08007dea  bl #0x8005118
 *   0x08007dee  ldrb.w r1, [r4, #0x550]
 *   0x08007df2  addw r0, r4, #0x534
 *   0x08007df6  bl #0x8005ce8
 *   0x08007dfa  mov r2, r0
 *   0x08007dfc  cbz r0, #0x8007e10
 *   0x08007dfe  ldr.w r3, [r4, #0x550]
 *   0x08007e02  str r3, [sp]
 *   0x08007e04  ldr r1, [pc, #0x98]
 *   0x08007e06  addw r3, r4, #0x534
 *   0x08007e0a  movs r0, #0
 *   0x08007e0c  bl #0x80045e0
 *   0x08007e10  movw r0, #0x103
 *   0x08007e14  bl #0x8005d96
 *   0x08007e18  ldr r3, [pc, #0x70]
 *   0x08007e1a  ldr.w r0, [r3, #0x71c]
 *   0x08007e1e  ldr.w r1, [r3, #0x724]
 *   0x08007e22  ldr.w r3, [r3, #0x728]
 *   0x08007e26  add r1, r3
 *   0x08007e28  subs r1, r1, r0
 *   0x08007e2a  b #0x800766c
 *   0x08007e2c  movs r2, #4
 *   0x08007e2e  ldr r1, [pc, #0x74]
 *   0x08007e30  b #0x8007c24
 *   0x08007e32  ldr r3, [pc, #0x58]
 *   0x08007e34  ldrb.w r3, [r3, #0x720]
 *   0x08007e38  cmp r3, #2
 *   0x08007e3a  bne #0x8007eac
 *   0x08007e3c  ldr r2, [pc, #0x50]
 *   0x08007e3e  str r2, [sp, #0x58]
 *   0x08007e40  mov.w r3, #0x100
 *   0x08007e44  str r3, [sp, #0x5c]
 *   0x08007e46  str r3, [sp, #0x74]
 *   0x08007e48  adds r3, r2, r3
 *   0x08007e4a  str r3, [sp, #0x70]
 *   0x08007e4c  movs r3, #0x10
 *   0x08007e4e  str r3, [sp, #0x94]
 *   0x08007e50  add r2, sp, #0x90
 *   0x08007e52  ldr r3, [pc, #0x20]
 *   0x08007e54  str r3, [sp, #0x90]
 *   0x08007e56  add r1, sp, #0x58
 *   0x08007e58  add r0, sp, #0x70
 *   0x08007e5a  bl #0x8004db2
 *   0x08007e5e  mov r4, r0
 *   0x08007e60  cbz r0, #0x8007eac
 *   0x08007e62  mov r2, r0
 *   0x08007e64  ldr r1, [pc, #0x10]
 *   0x08007e66  movs r0, #0
 *   0x08007e68  bl #0x80045e0
 *   0x08007e6c  movs r4, #0xa4
 *   0x08007e6e  b #0x8007db0
 *   0x08007eac  ldr r3, [sp, #0x20]
 *   0x08007eae  ldr r2, [sp, #0x44]
 *   0x08007eb0  add.w r3, r3, #0x100
 *   0x08007eb4  cmp r2, r3
 *   0x08007eb6  ittet lo
 *   0x08007eb8  mov r3, r2
 *   0x08007eba  ldr r2, [sp, #0x20]
 *   0x08007ebc  mov.w r3, #0x100
 *   0x08007ec0  subs r3, r3, r2
 *   0x08007ec2  str r3, [sp, #0x18]
 *   0x08007ec4  ldr r2, [sp, #0x18]
 *   0x08007ec6  ldr r3, [sp, #0x20]
 *   0x08007ec8  add r3, r2
 *   0x08007eca  str r3, [sp, #0x20]
 *   0x08007ecc  movs r3, #0
 *   0x08007ece  str r3, [sp, #0x14]
 *   0x08007ed0  ldrd r2, r3, [sp, #0x14]
 *   0x08007ed4  subs r3, r3, r2
 *   0x08007ed6  ldr r2, [sp, #0xc]
 *   0x08007ed8  str r3, [sp, #0x24]
 *   0x08007eda  rsb.w r3, r8, #0x1000
 *   0x08007ede  cmp r3, r2
 *   0x08007ee0  str r3, [sp, #0x10]
 *   0x08007ee2  ittet hi
 *   0x08007ee4  mov r3, r2
 *   0x08007ee6  str r3, [sp, #0x10]
 *   0x08007ee8  movs r3, #0
 *   0x08007eea  movs r3, #1
 *   0x08007eec  str r3, [sp, #0x48]
 *   0x08007eee  ldr r3, [pc, #0x2c8]
 *   0x08007ef0  ldr r2, [sp, #0x14]
 *   0x08007ef2  add r3, r8
 *   0x08007ef4  str r3, [sp, #0x40]
 *   0x08007ef6  ldr r3, [pc, #0x2c4]
 *   0x08007ef8  add r3, r2
 *   0x08007efa  str r3, [sp, #0x30]
 *   0x08007efc  movs r3, #0
 *   0x08007efe  str r3, [sp, #0x1c]
 *   0x08007f00  str r3, [sp, #0x34]
 *   0x08007f02  ldrd sl, r3, [sp, #0xc4]
 *   0x08007f06  cmp r3, sl
 *   0x08007f08  itt eq
 *   0x08007f0a  movs r3, #0
 *   0x08007f0c  str r3, [sp, #0xc8]
 *   0x08007f0e  ldr r3, [sp, #0xc8]
 *   0x08007f10  ldr r2, [sp, #0x10]
 *   0x08007f12  str r3, [sp, #0x28]
 *   0x08007f14  sub.w r3, sl, r3
 *   0x08007f18  cmp r3, r2
 *   0x08007f1a  itt hs
 *   0x08007f1c  ldr r3, [sp, #0x28]
 *   0x08007f1e  add.w sl, r3, r2
 *   0x08007f22  ldr r2, [sp, #0xf4]
 *   0x08007f24  ite hs
 *   0x08007f26  ldr r3, [sp, #0x48]
 *   0x08007f28  movs r3, #0
 *   0x08007f2a  cmp.w r2, #0x112
 *   0x08007f2e  str r3, [sp, #0x3c]
 *   0x08007f30  bls.w #0x800807a
 *   0x08007f34  cmp.w r2, #0x114
 *   0x08007f38  bhi.w #0x800804c
 *   0x08007f3c  ldr r3, [sp, #0xfc]
 *   0x08007f3e  ldr r7, [sp, #0x24]
 *   0x08007f40  ldr r5, [sp, #0x30]
 *   0x08007f42  movs r1, #0
 *   0x08007f44  add r0, sp, #0x100
 *   0x08007f46  ldr r6, [sp, #0x24]
 *   0x08007f48  subs r6, r6, r7
 *   0x08007f4a  cmp r7, #0
 *   0x08007f4c  bne.w #0x800805e
 *   0x08007f50  cbz r1, #0x8007f54
 *   0x08007f52  str r3, [sp, #0xfc]
 *   0x08007f54  ldr r3, [sp, #0xfc]
 *   0x08007f56  cmp r3, #0
 *   0x08007f58  beq.w #0x80080f0
 *   0x08007f5c  ldrb.w r1, [sp, #0x100]
 *   0x08007f60  cmp r1, #0
 *   0x08007f62  bne.w #0x80081da
 *   0x08007f66  cmp r3, #4
 *   0x08007f68  bls.w #0x80080f0
 *   0x08007f6c  ldrd r1, r3, [sp, #0xd8]
 *   0x08007f70  ldr.w r0, [sp, #0x101]
 *   0x08007f74  orrs r3, r1
 *   0x08007f76  rev r0, r0
 *   0x08007f78  str r0, [sp, #0xd4]
 *   0x08007f7a  bne #0x8007f84
 *   0x08007f7c  ldr r1, [pc, #0x240]
 *   0x08007f7e  cmp r0, r1
 *   0x08007f80  bhi.w #0x80081da
 *   0x08007f84  mov.w r3, #-1
 *   0x08007f88  str r3, [sp, #0xd0]
 *   0x08007f8a  cmp.w r2, #0x114
 *   0x08007f8e  mov.w r3, #0
 *   0x08007f92  str r3, [sp, #0xfc]
 *   0x08007f94  blo #0x8007fc2
 *   0x08007f96  ldrb.w r2, [sp, #0xb0]
 *   0x08007f9a  ldrb.w r1, [sp, #0xb1]
 *   0x08007f9e  add r1, r2
 *   0x08007fa0  mov.w r2, #0x300
 *   0x08007fa4  lsls r2, r1
 *   0x08007fa6  ldr r1, [sp, #0xb8]
 *   0x08007fa8  add.w r2, r2, #0x7c0
 *   0x08007fac  mov.w r0, #0x400
 *   0x08007fb0  cmp r2, r3
 *   0x08007fb2  bhi #0x8008072
 *   0x08007fb4  movs r3, #1
 *   0x08007fb6  strd r3, r3, [sp, #0xe8]
 *   0x08007fba  strd r3, r3, [sp, #0xe0]
 *   0x08007fbe  movs r3, #0
 *   0x08007fc0  str r3, [sp, #0xf0]
 *   0x08007fc2  movs r3, #0
 *   0x08007fc4  str r3, [sp, #0xf4]
 *   0x08007fc6  ldr r0, [sp, #0xf4]
 *   0x08007fc8  cmp.w r0, #0x112
 *   0x08007fcc  bne #0x8008088
 *   0x08007fce  ldr r3, [sp, #0xd4]
 *   0x08007fd0  cmp r3, #0
 *   0x08007fd2  itete ne
 *   0x08007fd4  movs r7, #0
 *   0x08007fd6  movs r7, #1
 *   0x08007fd8  movs r5, #1
 *   0x08007fda  movs r5, #0
 *   0x08007fdc  ldr r3, [sp, #0x30]
 *   0x08007fde  ldr r1, [sp, #0xc0]
 *   0x08007fe0  ldr r0, [sp, #0x40]
 *   0x08007fe2  add r3, r6
 *   0x08007fe4  str r3, [sp, #0x30]
 *   0x08007fe6  ldr r3, [sp, #0x24]
 *   0x08007fe8  subs r3, r3, r6
 *   0x08007fea  str r3, [sp, #0x24]
 *   0x08007fec  ldr r3, [sp, #0x34]
 *   0x08007fee  add r3, r6
 *   0x08007ff0  str r3, [sp, #0x34]
 *   0x08007ff2  ldr r6, [sp, #0xc8]
 *   0x08007ff4  ldr r3, [sp, #0x28]
 *   0x08007ff6  sub.w sb, r6, r3
 *   0x08007ffa  add r1, r3
 *   0x08007ffc  mov r2, sb
 *   0x08007ffe  bl #0x8008b1c
 *   0x08008002  ldr r3, [sp, #0x40]
 *   0x08008004  add r3, sb
 *   0x08008006  str r3, [sp, #0x40]
 *   0x08008008  ldr r3, [sp, #0x28]
 *   0x0800800a  subs r6, r3, r6
 *   0x0800800c  ldr r3, [sp, #0x10]
 *   0x0800800e  add r3, r6
 *   0x08008010  str r3, [sp, #0x10]
 *   0x08008012  ldr r3, [sp, #0x1c]
 *   0x08008014  add r3, sb
 *   0x08008016  str r3, [sp, #0x1c]
 *   0x08008018  cmp r5, #0
 *   0x0800801a  bne.w #0x800829c
 *   0x0800801e  cmp.w sb, #0
 *   0x08008022  beq #0x800802c
 *   0x08008024  ldr r3, [sp, #0x10]
 *   0x08008026  cmp r3, #0
 *   0x08008028  bne.w #0x8007f02
 *   0x0800802c  ldr r3, [sp, #0x34]
 *   0x0800802e  ldr r2, [sp, #0x1c]
 *   0x08008030  orrs.w r0, r3, r2
 *   0x08008034  bne.w #0x80082ac
 *   0x08008038  cmp r7, #1
 *   0x0800803a  beq.w #0x8007db0
 *   0x0800803e  ldr r1, [pc, #0x184]
 *   0x08008040  movs r3, #1
 *   0x08008042  mov r2, r7
 *   0x08008044  bl #0x80045e0
 *   0x08008048  movs r5, #1
 *   0x0800804a  b #0x8007db0
 *   0x0800804c  movw r3, #0x1ff
 *   0x08008050  movs r6, #0
 *   0x08008052  cmp r2, r3
 *   0x08008054  mov r7, r6
 *   0x08008056  beq.w #0x80081a6
 *   0x0800805a  movs r5, #1
 *   0x0800805c  b #0x8007fdc
 *   0x0800805e  cmp r3, #4
 *   0x08008060  bhi.w #0x8007f50
 *   0x08008064  ldrb r1, [r5], #1
 *   0x08008068  strb r1, [r0, r3]
 *   0x0800806a  subs r7, #1
 *   0x0800806c  adds r3, #1
 *   0x0800806e  movs r1, #1
 *   0x08008070  b #0x8007f46
 *   0x08008072  strh.w r0, [r1, r3, lsl #1]
 *   0x08008076  adds r3, #1
 *   0x08008078  b #0x8007fb0
 *   0x0800807a  ldr r7, [sp, #0x24]
 *   0x0800807c  ldr r5, [sp, #0x30]
 *   0x0800807e  movs r6, #0
 *   0x08008080  b #0x8007fc6
 *   0x08008082  subs r7, r7, r5
 *   0x08008084  mov r5, r1
 *   0x08008086  b #0x8007fc6
 *   0x08008088  cbz r0, #0x8008096
 *   0x0800808a  ldr r2, [sp, #0xc8]
 *   0x0800808c  sub.w r3, sl, r2
 *   0x08008090  cmp r0, r3
 *   0x08008092  bls #0x80080f6
 *   0x08008094  cbnz r3, #0x80080f8
 *   0x08008096  ldr r3, [sp, #0xc8]
 *   0x08008098  cmp sl, r3
 *   0x0800809a  bhi #0x8008140
 *   0x0800809c  ldr r3, [sp, #0xf4]
 *   0x0800809e  ldr r0, [sp, #0xd4]
 *   0x080080a0  orrs r0, r3
 *   0x080080a2  beq.w #0x8008294
 *   0x080080a6  ldr r2, [sp, #0x3c]
 *   0x080080a8  cmp r2, #0
 *   0x080080aa  beq.w #0x8008298
 *   0x080080ae  cmp r3, #0
 *   0x080080b0  bne #0x8008174
 *   0x080080b2  mov.w fp, #1
 *   0x080080b6  ldr.w sb, [sp, #0xfc]
 *   0x080080ba  cmp.w sb, #0
 *   0x080080be  bne.w #0x800821e
 *   0x080080c2  cmp r7, #0x13
 *   0x080080c4  bls #0x80080cc
 *   0x080080c6  cmp.w fp, #0
 *   0x080080ca  beq #0x80081aa
 *   0x080080cc  add.w sb, r5, r7
 *   0x080080d0  add r2, sp, #0x90
 *   0x080080d2  mov r1, r5
 *   0x080080d4  add r0, sp, #0xb0
 *   0x080080d6  str.w sb, [sp, #0x90]
 *   0x080080da  bl #0x80032fc
 *   0x080080de  cmp r0, #0
 *   0x080080e0  bne #0x8008150
 *   0x080080e2  cmp r7, #0x13
 *   0x080080e4  bhi #0x800819e
 *   0x080080e6  add r6, r7
 *   0x080080e8  str r7, [sp, #0xfc]
 *   0x080080ea  add r3, sp, #0x100
 *   0x080080ec  cmp r5, sb
 *   0x080080ee  bne #0x8008146
 *   0x080080f0  movs r7, #3
 *   0x080080f2  movs r5, #0
 *   0x080080f4  b #0x8007fdc
 *   0x080080f6  mov r3, r0
 *   0x080080f8  ldrd ip, r1, [sp, #0xd8]
 *   0x080080fc  cbnz r1, #0x800810a
 *   0x080080fe  ldr r1, [sp, #0xb4]
 *   0x08008100  sub.w lr, r1, ip
 *   0x08008104  cmp lr, r3
 *   0x08008106  it ls
 *   0x08008108  str r1, [sp, #0xdc]
 *   0x0800810a  subs r0, r0, r3
 *   0x0800810c  add.w r1, r3, ip
 *   0x08008110  str r0, [sp, #0xf4]
 *   0x08008112  ldr.w ip, [sp, #0xe0]
 *   0x08008116  ldr r0, [sp, #0xc0]
 *   0x08008118  ldr.w sb, [sp, #0xc4]
 *   0x0800811c  str r1, [sp, #0xd8]
 *   0x0800811e  add r3, r2
 *   0x08008120  sub.w r1, r2, ip
 *   0x08008124  cmp ip, r2
 *   0x08008126  ite hi
 *   0x08008128  mov lr, sb
 *   0x0800812a  mov.w lr, #0
 *   0x0800812e  add r1, r0
 *   0x08008130  ldrb.w r1, [r1, lr]
 *   0x08008134  strb r1, [r0, r2]
 *   0x08008136  adds r2, #1
 *   0x08008138  cmp r3, r2
 *   0x0800813a  bne #0x8008120
 *   0x0800813c  str r3, [sp, #0xc8]
 *   0x0800813e  b #0x8008096
 *   0x08008140  mov.w fp, #0
 *   0x08008144  b #0x80080b6
 *   0x08008146  ldrb r2, [r5], #1
 *   0x0800814a  strb r2, [r3], #1
 *   0x0800814e  b #0x80080ec
 *   0x08008150  ldr r3, [sp, #0x90]
 *   0x08008152  sub.w sb, r3, r5
 *   0x08008156  cmp.w sb, #0x14
 *   0x0800815a  bhi #0x800819e
 *   0x0800815c  cmp.w fp, #0
 *   0x08008160  beq #0x8008182
 *   0x08008162  cmp r0, #2
 *   0x08008164  beq #0x8008182
 *   0x08008166  add r6, sb
 *   0x08008168  str.w sb, [sp, #0xfc]
 *   0x0800816c  add r3, sp, #0x100
 *   0x0800816e  add sb, r5
 *   0x08008170  cmp sb, r5
 *   0x08008172  bne #0x8008178
 *   0x08008174  movs r7, #2
 *   0x08008176  b #0x800805a
 *   0x08008178  ldrb r2, [r5], #1
 *   0x0800817c  strb r2, [r3], #1
 *   0x08008180  b #0x8008170
 *   0x08008182  mov r2, r5
 *   0x08008184  mov r1, sl
 *   0x08008186  add r0, sp, #0xb0
 *   0x08008188  str r5, [sp, #0xcc]
 *   0x0800818a  bl #0x8003720
 *   0x0800818e  ldr r1, [sp, #0xcc]
 *   0x08008190  cmp.w sb, #0
 *   0x08008194  sub.w r5, r1, r5
 *   0x08008198  bge #0x80081c8
 *   0x0800819a  cmp r7, r5
 *   0x0800819c  bhs #0x80081cc
 *   0x0800819e  movw r3, #0x1ff
 *   0x080081a2  str r3, [sp, #0xf4]
 *   0x080081a4  movs r7, #0
 *   0x080081a6  movs r5, #0xb
 *   0x080081a8  b #0x8007fdc
 *   0x080081aa  sub.w r2, r7, #0x14
 *   0x080081ae  add r2, r5
 *   0x080081b0  mov.w sb, #-1
 *   0x080081b4  b #0x8008184
 *   0x080081c8  cmp r5, sb
 *   0x080081ca  bne #0x800819e
 *   0x080081cc  add r6, r5
 *   0x080081ce  cmp r0, #0
 *   0x080081d0  beq.w #0x8008082
 *   0x080081d4  mov.w r3, #0x200
 *   0x080081d8  str r3, [sp, #0xf4]
 *   0x080081da  movs r7, #0
 *   0x080081dc  b #0x800805a
 *   0x080081de  add.w sb, sb, #1
 *   0x080081e2  add.w r1, sp, #0xff
 *   0x080081e6  ldrb r2, [r5, r3]
 *   0x080081e8  strb.w r2, [r1, sb]
 *   0x080081ec  adds r3, #1
 *   0x080081ee  cmp.w sb, #0x13
 *   0x080081f2  bhi #0x8008222
 *   0x080081f4  cmp r3, r7
 *   0x080081f6  bne #0x80081de
 *   0x080081f8  add r1, sp, #0x100
 *   0x080081fa  add.w r2, r1, sb
 *   0x080081fe  str r2, [sp, #0x90]
 *   0x08008200  add r0, sp, #0xb0
 *   0x08008202  add r2, sp, #0x90
 *   0x08008204  str r3, [sp, #0x4c]
 *   0x08008206  bl #0x80032fc
 *   0x0800820a  ldr r3, [sp, #0x4c]
 *   0x0800820c  add r1, sp, #0x100
 *   0x0800820e  cbnz r0, #0x800826e
 *   0x08008210  cmp.w sb, #0x13
 *   0x08008214  bhi #0x800819e
 *   0x08008216  str.w sb, [sp, #0xfc]
 *   0x0800821a  add r6, r3
 *   0x0800821c  b #0x80080f0
 *   0x0800821e  movs r3, #0
 *   0x08008220  b #0x80081ee
 *   0x08008222  cmp.w fp, #0
 *   0x08008226  bne #0x80081f8
 *   0x08008228  mov.w sb, #-1
 *   0x0800822c  add.w fp, sp, #0x100
 *   0x08008230  mov r2, fp
 *   0x08008232  mov r1, sl
 *   0x08008234  add r0, sp, #0xb0
 *   0x08008236  str.w fp, [sp, #0xcc]
 *   0x0800823a  bl #0x8003720
 *   0x0800823e  ldr r2, [sp, #0xcc]
 *   0x08008240  ldr r3, [sp, #0xfc]
 *   0x08008242  cmp.w sb, #0
 *   0x08008246  sub.w r2, r2, fp
 *   0x0800824a  bge #0x800828e
 *   0x0800824c  cmp r2, #0x14
 *   0x0800824e  bhi #0x800819e
 *   0x08008250  cmp r2, r3
 *   0x08008252  blo #0x800819e
 *   0x08008254  sub.w ip, r2, r3
 *   0x08008258  subs r2, r3, r2
 *   0x0800825a  movs r3, #0
 *   0x0800825c  add.w r1, r5, ip
 *   0x08008260  add r7, r2
 *   0x08008262  add r6, ip
 *   0x08008264  str r3, [sp, #0xfc]
 *   0x08008266  cmp r0, #0
 *   0x08008268  beq.w #0x8008084
 *   0x0800826c  b #0x80081d4
 *   0x0800826e  ldr r3, [sp, #0x90]
 *   0x08008270  sub.w sb, r3, r1
 *   0x08008274  ldr r3, [sp, #0xfc]
 *   0x08008276  cmp r3, sb
 *   0x08008278  bhi #0x800819e
 *   0x0800827a  cmp.w fp, #0
 *   0x0800827e  beq #0x800822c
 *   0x08008280  cmp r0, #2
 *   0x08008282  beq #0x800822c
 *   0x08008284  add r6, sb
 *   0x08008286  subs r6, r6, r3
 *   0x08008288  str.w sb, [sp, #0xfc]
 *   0x0800828c  b #0x8008174
 *   0x0800828e  cmp r2, sb
 *   0x08008290  beq #0x8008254
 *   0x08008292  b #0x800819e
 *   0x08008294  movs r7, #4
 *   0x08008296  b #0x80080f2
 *   0x08008298  movs r7, #2
 *   0x0800829a  b #0x80080f2
 *   0x0800829c  ldr r1, [pc, #0x1e4]
 *   0x0800829e  mov r2, r5
 *   0x080082a0  movs r0, #0
 *   0x080082a2  bl #0x80045e0
 *   0x080082a6  movs r4, #0xa6
 *   0x080082a8  b.w #0x8007850
 *   0x080082ac  ldr r3, [sp, #0x14]
 *   0x080082ae  ldr r2, [sp, #0x34]
 *   0x080082b0  add r3, r2
 *   0x080082b2  str r3, [sp, #0x14]
 *   0x080082b4  ldr r3, [sp, #0x1c]
 *   0x080082b6  ldr r2, [sp, #0x1c]
 *   0x080082b8  add r8, r3
 *   0x080082ba  ldr r3, [sp, #0xc]
 *   0x080082bc  cmp.w r8, #0x1000
 *   0x080082c0  sub.w r3, r3, r2
 *   0x080082c4  str r3, [sp, #0xc]
 *   0x080082c6  bne #0x80082fa
 *   0x080082c8  ldr r3, [pc, #0x1bc]
 *   0x080082ca  ldr r2, [sp, #0x2c]
 *   0x080082cc  ldr.w r7, [r3, r2, lsl #2]
 *   0x080082d0  ldr r3, [pc, #0x1b8]
 *   0x080082d2  ldrb.w r6, [r3, #0x790]
 *   0x080082d6  cmp r6, #0
 *   0x080082d8  beq #0x8008368
 *   0x080082da  ldr r3, [sp, #0x38]
 *   0x080082dc  ldr.w r8, [pc, #0x1cc]
 *   0x080082e0  ldr.w sb, [pc, #0x1cc]
 *   0x080082e4  adds r3, #1
 *   0x080082e6  str r3, [sp, #0x38]
 *   0x080082e8  movs r6, #0
 *   0x080082ea  cmp.w r6, #0x1000
 *   0x080082ee  bne #0x800836e
 *   0x080082f0  ldr r3, [sp, #0x2c]
 *   0x080082f2  adds r3, #1
 *   0x080082f4  str r3, [sp, #0x2c]
 *   0x080082f6  mov.w r8, #0
 *   0x080082fa  ldr r3, [sp, #0xc]
 *   0x080082fc  cmp r3, #0
 *   0x080082fe  bne.w #0x8007d72
 *   0x08008302  ldr r1, [pc, #0x18c]
 *   0x08008304  mov r0, r3
 *   0x08008306  bl #0x80045e0
 *   0x0800830a  b #0x8007db0
 *   0x0800830c  ldr r3, [pc, #0x184]
 *   0x0800830e  mla r3, sl, r6, r3
 *   0x08008312  ldr.w sb, [r3, #0x738]
 *   0x08008316  ldr.w r8, [r3, #0x734]
 *   0x0800831a  cmp.w r8, #0
 *   0x0800831e  bne #0x8008336
 *   0x08008320  adds r6, #1
 *   0x08008322  ldr r3, [pc, #0x170]
 *   0x08008324  ldr.w r3, [r3, #0x72c]
 *   0x08008328  cmp r6, r3
 *   0x0800832a  blo #0x800830c
 *   0x0800832c  ldr r3, [pc, #0x15c]
 *   0x0800832e  movs r2, #1
 *   0x08008330  strb.w r2, [r3, #0x790]
 *   0x08008334  b #0x80082da
 *   0x08008336  cmp.w r8, #0x40000
 *   0x0800833a  mov fp, r8
 *   0x0800833c  it hs
 *   0x0800833e  mov.w fp, #0x40000
 *   0x08008342  mov r0, sb
 *   0x08008344  mov r1, fp
 *   0x08008346  bl #0x8005dc6
 *   0x0800834a  add sb, fp
 *   0x0800834c  sub.w r8, r8, fp
 *   0x08008350  cmp r0, #0
 *   0x08008352  beq #0x800831a
 *   0x08008354  str r0, [sp]
 *   0x08008356  ldr r2, [sp, #0x2c]
 *   0x08008358  ldr r1, [pc, #0x13c]
 *   0x0800835a  mov r3, r7
 *   0x0800835c  movs r0, #0
 *   0x0800835e  bl #0x80045e0
 *   0x08008362  movs r4, #0xa3
 *   0x08008364  b.w #0x8007850
 *   0x08008368  mov.w sl, #0xc
 *   0x0800836c  b #0x8008322
 *   0x0800836e  add.w sl, r7, r6
 *   0x08008372  mov.w r2, #0x100
 *   0x08008376  add.w r1, r8, r6
 *   0x0800837a  mov r0, sl
 *   0x0800837c  bl #0x80053bc
 *   0x08008380  mov r4, r0
 *   0x08008382  cbz r0, #0x8008394
 *   0x08008384  mov r2, r0
 *   0x08008386  strd r6, sl, [sp]
 *   0x0800838a  ldr r3, [sp, #0x38]
 *   0x0800838c  mov r1, sb
 *   0x0800838e  movs r0, #0
 *   0x08008390  bl #0x80045e0
 *   0x08008394  add.w r6, r6, #0x100
 *   0x08008398  b #0x80082ea
 *   0x0800839a  ldr.w r0, [r7, #0x530]
 *   0x0800839e  movs r2, #0x20
 *   0x080083a0  mov r1, r8
 *   0x080083a2  add.w r0, r0, r6, lsl #5
 *   0x080083a6  bl #0x80040a4
 *   0x080083aa  movs r2, #0x20
 *   0x080083ac  mov r1, sb
 *   0x080083ae  mov r0, r8
 *   0x080083b0  bl #0x8008b00
 *   0x080083b4  cbz r0, #0x80083f6
 *   0x080083b6  mov r2, r6
 *   0x080083b8  ldr r1, [pc, #0xe0]
 *   0x080083ba  ldr r6, [pc, #0xe4]
 *   0x080083bc  mov r0, r4
 *   0x080083be  bl #0x80045e0
 *   0x080083c2  cmp r4, #0x20
 *   0x080083c4  bne #0x80083d2
 *   0x080083c6  ldr r6, [pc, #0xdc]
 *   0x080083c8  movs r4, #0
 *   0x080083ca  cmp r4, #0x20
 *   0x080083cc  bne #0x80083e4
 *   0x080083ce  movs r4, #0xa5
 *   0x080083d0  b #0x8007dbc
 *   0x080083d2  ldr.w r3, [sb, r4]
 *   0x080083d6  mov r2, r4
 *   0x080083d8  mov r1, r6
 *   0x080083da  movs r0, #0
 *   0x080083dc  bl #0x80045e0
 *   0x080083e0  adds r4, #4
 *   0x080083e2  b #0x80083c2
 *   0x080083e4  ldr.w r3, [r8, r4]
 *   0x080083e8  mov r2, r4
 *   0x080083ea  mov r1, r6
 *   0x080083ec  movs r0, #0
 *   0x080083ee  bl #0x80045e0
 *   0x080083f2  adds r4, #4
 *   0x080083f4  b #0x80083ca
 *   0x080083f6  adds r6, #1
 *   0x080083f8  ldr.w r3, [sl, #0x72c]
 *   0x080083fc  cmp r6, r3
 *   0x080083fe  bhs.w #0x8007dbc
 *   0x08008402  movs r2, #0x20
 *   0x08008404  movs r1, #0
 *   0x08008406  add.w sb, sp, #0x90
 *   0x0800840a  mov r0, r8
 *   0x0800840c  bl #0x8008b38
 *   0x08008410  movs r2, #0x20
 *   0x08008412  movs r1, #0
 *   0x08008414  mov r0, sb
 *   0x08008416  bl #0x8008b38
 *   0x0800841a  movs r3, #0xc
 *   0x0800841c  mla r3, r3, r6, sl
 *   0x08008420  mov r0, sb
 *   0x08008422  ldr.w r2, [r3, #0x734]
 *   0x08008426  ldr.w r1, [r3, #0x738]
 *   0x0800842a  bl #0x8004fe8
 *   0x0800842e  mov r4, r0
 *   0x08008430  cmp r0, #0
 *   0x08008432  beq #0x800839a
 *   0x08008434  mov r2, r0
 *   0x08008436  ldr r1, [pc, #0x70]
 *   0x08008438  movs r0, #0
 *   0x0800843a  bl #0x80045e0
 *   0x0800843e  b #0x8007dbc
 *   0x08008440  ldr.w sl, [pc, #0x50]
 *   0x08008444  movs r6, #0
 *   0x08008446  add.w r8, sp, #0x70
 *   0x0800844a  b #0x80083f8
 *   0x0800844c  subs r3, r3, r4
 *   0x0800844e  cmp.w r3, #0x400
 *   0x08008452  it lo
 *   0x08008454  mov sl, r3
 *   0x08008456  mov r2, sl
 *   0x08008458  mov r1, sb
 *   0x0800845a  mov r0, r5
 *   0x0800845c  bl #0x80040a4
 *   0x08008460  cmp r0, #0
 *   0x08008462  bne.w #0x8007b5c
 *   0x08008466  mov r2, sl
 *   0x08008468  mov r1, sb
 *   0x0800846a  mov r0, r7
 *   0x0800846c  bl #0x80053bc
 *   0x08008470  cbnz r0, #0x800847c
 *   0x08008472  add r4, sl
 *   0x08008474  add r5, sl
 *   0x08008476  add r7, sl
 *   0x08008478  b.w #0x8007ab4
 *   0x0800847c  movs r4, #0xb1
 *   0x0800847e  b.w #0x8007850
 * Proof decides: this file converts nothing until bootregion_probe.py records C-byte or C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08003048(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08003174(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_080031fc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_080032d4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_080032fc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08003720(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_080040a4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08004104(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08004114(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_080045e0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_080048c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08004a3e(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08004a9c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08004c54(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08004d80(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08004d98(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08004db2(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08004ea0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08004fe8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08005118(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_080051ec(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0800521e(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0800533c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_080053bc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08005984(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08005ce8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08005d64(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08005d96(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08005dc6(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08008b00(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08008b1c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08008b38(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08008b48(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0800a348(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0800a40c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0800b5e8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0800b634(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0800b6bc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0800b7b8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0800b808(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0800b818(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0800b84c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0800bb28(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0800c008(uint32_t, uint32_t, uint32_t, uint32_t);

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
static inline __attribute__((always_inline)) uint32_t sh_ror(uint32_t v, uint32_t n)
{   uint32_t m;
    n &= 0xFFu;
    if (n == 0) { _shc = -1; return v; }
    m = n & 31u;
    if (m == 0) { _shc = (int)((v >> 31) & 1u); return v; }
    v = (v >> m) | (v << (32 - m)); _shc = (int)((v >> 31) & 1u); return v; }
__attribute__((section(".text.func_08006ba8"), used))
uint32_t boot_08006ba8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    int _itfN = 0, _itfZ = 0, _itfC = 0, _itfV = 0;
    uint8_t _frame[2048];
    (void)_frame; (void)lr_;
    for (int _k = 0; _k < 2048; _k++) _frame[_k] = (uint8_t)((_k - 1024) & 0xFF);
    uint32_t _s[32] = {0}; uint32_t _vflags = 0; (void)_vflags;
    goto L08006ba8;
L08006ba8:
    *(uint32_t *)(_frame + 988) = r4;
    *(uint32_t *)(_frame + 992) = r5;
    *(uint32_t *)(_frame + 996) = r6;
    *(uint32_t *)(_frame + 1000) = r7;
    *(uint32_t *)(_frame + 1004) = r8;
    *(uint32_t *)(_frame + 1008) = r9;
    *(uint32_t *)(_frame + 1012) = r10;
    *(uint32_t *)(_frame + 1016) = r11;
    *(uint32_t *)(_frame + 1020) = lr_;
    *(uint32_t *)(_frame + 980) = _s[16];
    *(uint32_t *)(_frame + 984) = _s[17];
    r4 = 0x04015000u;
    r1 = 0x04006118u;
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x0000006Cu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 672) + 0x000000B0u;
    *(uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1104)) = (uint8_t)r3;
    *(uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1105)) = (uint8_t)r3;
    *(uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1106)) = (uint8_t)r3;
    *(uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1107)) = (uint8_t)r3;
    *(uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1108)) = (uint8_t)r3;
    r0 = ext_08008b1c(r0, r1, r2, r3);
    r6 = (uint32_t)(uintptr_t)(_frame + 672) + 0x000000B0u;
    r5 = 0x00000037u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L08006bd8:
    { int64_t _d = (int64_t)(r5) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000001u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    r5 = (r5 & 0x000000FFu);
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = r6 + 0x00000002u;
    if (!fZ) goto L08006e7c;
L08006be6:
    r3 = 0xA2020000u;
    r2 = *(uint32_t *)(((uint8_t *)(uintptr_t)r3 + 640));
    r2 = (r2 | 0x00000100u);
    *(uint32_t *)(((uint8_t *)(uintptr_t)r3 + 640)) = (uint32_t)r2;
    r2 = *(uint32_t *)(((uint8_t *)(uintptr_t)r3 + 648));
    r2 = (r2 | 0x00000001u);
    *(uint32_t *)(((uint8_t *)(uintptr_t)r3 + 648)) = (uint32_t)r2;
    r2 = *(uint32_t *)(((uint8_t *)(uintptr_t)r3 + 648));
    r2 = (r2 | 0x00000100u);
    *(uint32_t *)(((uint8_t *)(uintptr_t)r3 + 648)) = (uint32_t)r2;
    r2 = *(uint32_t *)(((uint8_t *)(uintptr_t)r3 + 648));
    r2 = (r2 | 0x00010000u);
    *(uint32_t *)(((uint8_t *)(uintptr_t)r3 + 648)) = (uint32_t)r2;
    r2 = *(uint32_t *)(((uint8_t *)(uintptr_t)r3 + 640));
    r2 = (r2 | 0x00000001u);
    *(uint32_t *)(((uint8_t *)(uintptr_t)r3 + 640)) = (uint32_t)r2;
    r2 = *(uint32_t *)(((uint8_t *)(uintptr_t)r3 + 644));
    r2 = (r2 | 0x00000001u);
    *(uint32_t *)(((uint8_t *)(uintptr_t)r3 + 644)) = (uint32_t)r2;
    r2 = *(uint32_t *)(((uint8_t *)(uintptr_t)r3 + 644));
    r2 = (r2 | 0x00000100u);
    *(uint32_t *)(((uint8_t *)(uintptr_t)r3 + 644)) = (uint32_t)r2;
    r2 = *(uint32_t *)(((uint8_t *)(uintptr_t)r3 + 644));
    r2 = (r2 | 0x00010000u);
    *(uint32_t *)(((uint8_t *)(uintptr_t)r3 + 644)) = (uint32_t)r2;
    r0 = ext_08004ea0(r0, r1, r2, r3);
    r1 = 0x00000002u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r5;
    r0 = ext_0800bb28(r0, r1, r2, r3);
    r1 = 0x00000002u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0800bb28(r0, r1, r2, r3);
    r1 = 0x00000002u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r1;
    r0 = ext_0800bb28(r0, r1, r2, r3);
    r1 = 0x00000004u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000006u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0800bb28(r0, r1, r2, r3);
    r1 = 0x00000002u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000007u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0800bb28(r0, r1, r2, r3);
    r5 = 0xA2040000u;
    r1 = 0x00000002u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000008u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0800bb28(r0, r1, r2, r3);
    r1 = 0x00000002u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000009u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0800bb28(r0, r1, r2, r3);
    r3 = *(uint32_t *)(((uint8_t *)(uintptr_t)r5 + 512));
    r1 = sh_lsl(r3, 0x0000001Fu);
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (fN) goto L08006c92;
L08006c8e:
    r0 = ext_08004ea0(r0, r1, r2, r3);
L08006c92:
    r0 = 0x0000005Au;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0800b84c(r0, r1, r2, r3);
    r3 = *(uint32_t *)(((uint8_t *)(uintptr_t)r5));
    r3 &= ~0x00000001u;
    *(uint32_t *)(((uint8_t *)(uintptr_t)r5)) = (uint32_t)r3;
    r3 = *(uint32_t *)(((uint8_t *)(uintptr_t)r5 + 8));
    r3 &= ~0x00000001u;
    *(uint32_t *)(((uint8_t *)(uintptr_t)r5 + 8)) = (uint32_t)r3;
    r3 = 0xA2020000u;
    r2 = *(uint32_t *)(((uint8_t *)(uintptr_t)r3 + 320));
    r2 = (r2 | 0x0000FF00u);
    *(uint32_t *)(((uint8_t *)(uintptr_t)r3 + 320)) = (uint32_t)r2;
    r2 = *(uint32_t *)(((uint8_t *)(uintptr_t)r3 + 320));
    r2 = (r2 | 0x00010000u);
    *(uint32_t *)(((uint8_t *)(uintptr_t)r3 + 320)) = (uint32_t)r2;
    r2 = *(uint32_t *)(((uint8_t *)(uintptr_t)r3 + 324));
    r2 = (r2 | 0x00000001u);
    *(uint32_t *)(((uint8_t *)(uintptr_t)r3 + 324)) = (uint32_t)r2;
    r2 = *(uint32_t *)(((uint8_t *)(uintptr_t)r3 + 320));
    r1 = 0x00000006u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = (r2 & ~0x1F000000u) | ((r1 << 24) & 0x1F000000u);
    *(uint32_t *)(((uint8_t *)(uintptr_t)r3 + 320)) = (uint32_t)r2;
    r2 = *(uint32_t *)(((uint8_t *)(uintptr_t)r3 + 324));
    r1 = *(uint32_t *)(((uint8_t *)(uintptr_t)r3 + 324));
    r2 = (r2 >> 24) & 0x00000001u;
    r2 = (r2 ^ 0x00000001u);
    r1 = (r1 & ~0x01000000u) | ((r2 << 24) & 0x01000000u);
    *(uint32_t *)(((uint8_t *)(uintptr_t)r3 + 324)) = (uint32_t)r1;
    r3 = r3 + 0x00200000u;
    r1 = 0x00000002u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = *(uint32_t *)(((uint8_t *)(uintptr_t)r3 + 304));
    r2 &= ~0x0000003Fu;
    *(uint32_t *)(((uint8_t *)(uintptr_t)r3 + 304)) = (uint32_t)r2;
    r2 = *(uint32_t *)(((uint8_t *)(uintptr_t)r3 + 308));
    r2 = (r2 | 0x00000100u);
    *(uint32_t *)(((uint8_t *)(uintptr_t)r3 + 308)) = (uint32_t)r2;
    r2 = *(uint32_t *)(((uint8_t *)(uintptr_t)r3 + 308));
    r2 = (r2 | 0x00000001u);
    *(uint32_t *)(((uint8_t *)(uintptr_t)r3 + 308)) = (uint32_t)r2;
    r2 = *(uint32_t *)(((uint8_t *)(uintptr_t)r3 + 304));
    r2 = (r2 | 0x01000000u);
    *(uint32_t *)(((uint8_t *)(uintptr_t)r3 + 304)) = (uint32_t)r2;
    r2 = *(uint32_t *)(((uint8_t *)(uintptr_t)r3 + 288));
    r2 &= ~0x0000003Fu;
    *(uint32_t *)(((uint8_t *)(uintptr_t)r3 + 288)) = (uint32_t)r2;
    r2 = *(uint32_t *)(((uint8_t *)(uintptr_t)r3 + 292));
    r2 = (r2 | 0x00000100u);
    *(uint32_t *)(((uint8_t *)(uintptr_t)r3 + 292)) = (uint32_t)r2;
    r2 = *(uint32_t *)(((uint8_t *)(uintptr_t)r3 + 288));
    r2 = (r2 | 0x01000000u);
    *(uint32_t *)(((uint8_t *)(uintptr_t)r3 + 288)) = (uint32_t)r2;
    r2 = 0xA2030000u;
    r0 = *(uint32_t *)(((uint8_t *)(uintptr_t)r2 + 3072));
    r0 = (r0 & ~0x0000003Fu) | ((r1 << 0) & 0x0000003Fu);
    *(uint32_t *)(((uint8_t *)(uintptr_t)r2 + 3072)) = (uint32_t)r0;
    r0 = *(uint32_t *)(((uint8_t *)(uintptr_t)r2 + 3072));
    r0 = (r0 & ~0x00001F00u) | ((r1 << 8) & 0x00001F00u);
    *(uint32_t *)(((uint8_t *)(uintptr_t)r2 + 3072)) = (uint32_t)r0;
    r0 = *(uint32_t *)(((uint8_t *)(uintptr_t)r2 + 3072));
    r0 = (r0 | 0x00010000u);
    *(uint32_t *)(((uint8_t *)(uintptr_t)r2 + 3072)) = (uint32_t)r0;
    r0 = *(uint32_t *)(((uint8_t *)(uintptr_t)r2 + 3076));
    r0 = (r0 | 0x00000100u);
    *(uint32_t *)(((uint8_t *)(uintptr_t)r2 + 3076)) = (uint32_t)r0;
    r0 = *(uint32_t *)(((uint8_t *)(uintptr_t)r2 + 3076));
    r0 = (r0 | 0x00000001u);
    *(uint32_t *)(((uint8_t *)(uintptr_t)r2 + 3076)) = (uint32_t)r0;
    r0 = *(uint32_t *)(((uint8_t *)(uintptr_t)r2 + 3072));
    r0 = (r0 | 0x01000000u);
    *(uint32_t *)(((uint8_t *)(uintptr_t)r2 + 3072)) = (uint32_t)r0;
    r2 = *(uint32_t *)(((uint8_t *)(uintptr_t)r3 + 256));
    r2 &= ~0x0000003Fu;
    *(uint32_t *)(((uint8_t *)(uintptr_t)r3 + 256)) = (uint32_t)r2;
    r2 = *(uint32_t *)(((uint8_t *)(uintptr_t)r3 + 256));
    r2 = (r2 & ~0x00001F00u) | ((r1 << 8) & 0x00001F00u);
    *(uint32_t *)(((uint8_t *)(uintptr_t)r3 + 256)) = (uint32_t)r2;
    r2 = *(uint32_t *)(((uint8_t *)(uintptr_t)r3 + 256));
    r2 = (r2 | 0x00010000u);
    *(uint32_t *)(((uint8_t *)(uintptr_t)r3 + 256)) = (uint32_t)r2;
    r2 = *(uint32_t *)(((uint8_t *)(uintptr_t)r3 + 260));
    r2 = (r2 | 0x00000100u);
    *(uint32_t *)(((uint8_t *)(uintptr_t)r3 + 260)) = (uint32_t)r2;
    r2 = *(uint32_t *)(((uint8_t *)(uintptr_t)r3 + 260));
    r2 = (r2 | 0x00000001u);
    *(uint32_t *)(((uint8_t *)(uintptr_t)r3 + 260)) = (uint32_t)r2;
    r2 = *(uint32_t *)(((uint8_t *)(uintptr_t)r3 + 256));
    r2 = (r2 | 0x01000000u);
    *(uint32_t *)(((uint8_t *)(uintptr_t)r3 + 256)) = (uint32_t)r2;
    r2 = *(uint32_t *)(((uint8_t *)(uintptr_t)r3 + 272));
    r2 &= ~0x0000003Fu;
    *(uint32_t *)(((uint8_t *)(uintptr_t)r3 + 272)) = (uint32_t)r2;
    r2 = *(uint32_t *)(((uint8_t *)(uintptr_t)r3 + 276));
    r2 = (r2 | 0x00000100u);
    *(uint32_t *)(((uint8_t *)(uintptr_t)r3 + 276)) = (uint32_t)r2;
    r2 = *(uint32_t *)(((uint8_t *)(uintptr_t)r3 + 272));
    r2 = (r2 | 0x01000000u);
    *(uint32_t *)(((uint8_t *)(uintptr_t)r3 + 272)) = (uint32_t)r2;
    r0 = (uint32_t)(uintptr_t)(_frame + 672) + 0x000000B0u;
    r0 = ext_0800b818(r0, r1, r2, r3);
    r3 = *(uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1094));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08006e8a;
L08006e12:
    r0 = *(uint32_t *)((_frame + 848));
    r0 = ext_0800b808(r0, r1, r2, r3);
L08006e18:
    r7 = 0x00000000u;
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x040068B9u;
    *(uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1093)) = (uint8_t)r7;
    r0 = r7;
    r0 = ext_080045e0(r0, r1, r2, r3);
    r3 = 0xA0070028u;
    r2 = 0x06000006u;
    *(uint32_t *)(((uint8_t *)(uintptr_t)r3)) = (uint32_t)r2;
    r2 = 0xA0070008u;
    r6 = 0x040093B0u;
    r3 = *(uint32_t *)(((uint8_t *)(uintptr_t)r2));
    r3 = (r3 | 0x00000010u);
    *(uint32_t *)(((uint8_t *)(uintptr_t)r2)) = (uint32_t)r3;
    r5 = (uint32_t)(int32_t)(*(int16_t *)(((uint8_t *)(uintptr_t)r6 + 28)));
    { int64_t _d = (int64_t)(r5) - (r7);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (r7)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fN == fV)) goto L08006fd6;
L08006e42:
    r3 = 0x000000AFu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(uint8_t *)((_frame + 784)) = (uint8_t)r3;
    r3 = 0x00000003u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(uint32_t *)((_frame + 672)) = (uint32_t)r3;
    r2 = (uint32_t)(uintptr_t)(_frame + 672) + 0x00000090u;
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (uint32_t)(uintptr_t)(_frame + 672) + 0x00000070u;
    r0 = r7;
    r0 = ext_0800a40c(r0, r1, r2, r3);
    r3 = *(uint8_t *)((_frame + 816));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r3 = r3 & 0xFFu;
    { int64_t _d = (int64_t)(r3) - (0x000000FDu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x000000FDu)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L08006f9e;
L08006e66:
    r2 = 0x04005F8Au;
    r1 = 0x00000008u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L08006e6a:
    { int64_t _d = (int64_t)(r1) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000001u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    if (fZ) goto L08006f9e;
L08006e70:
    r7 = *(uint8_t *)(((uint8_t *)(uintptr_t)r2 + -1));
    r5 = (uint32_t)(uintptr_t)(_frame + 672) + 0x00000090u;
    r0 = r2;
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08006f52;
L08006e7c:
    r1 = *(uint8_t *)(((uint8_t *)(uintptr_t)r6 + -1));
    r0 = *(uint8_t *)(((uint8_t *)(uintptr_t)r6 + -2));
    r0 = ext_0800b6bc(r0, r1, r2, r3);
    goto L08006bd8;
L08006e8a:
    r2 = 0x040160F8u;
    r3 = *(uint8_t *)(((uint8_t *)(uintptr_t)r2 + 1364));
    if (r3 != 0) goto L08006ea4;
L08006e92:
    *(uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1094)) = (uint8_t)r3;
    *(uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1095)) = (uint8_t)r3;
    *(uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1096)) = (uint8_t)r3;
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(uint8_t *)(((uint8_t *)(uintptr_t)r2 + 1364)) = (uint8_t)r3;
L08006ea4:
    r0 = *(uint32_t *)((_frame + 848));
    r5 = 0x00000001u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1094)) = (uint8_t)r5;
    r0 = ext_0800b808(r0, r1, r2, r3);
    r0 = 0x00000090u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0800b84c(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08006e18;
L08006eba:
    r3 = 0xA0040000u;
    r2 = 0xFFFFFC00u;
    *(uint32_t *)(((uint8_t *)(uintptr_t)r3 + 28)) = (uint32_t)r0;
    *(uint32_t *)(((uint8_t *)(uintptr_t)r3 + 36)) = (uint32_t)r0;
    *(uint32_t *)(((uint8_t *)(uintptr_t)r3 + 8)) = (uint32_t)r0;
    *(uint32_t *)(((uint8_t *)(uintptr_t)r3 + 12)) = (uint32_t)r0;
    *(uint32_t *)(((uint8_t *)(uintptr_t)r3 + 20)) = (uint32_t)r0;
    *(uint32_t *)(((uint8_t *)(uintptr_t)r3 + 24)) = (uint32_t)r0;
    *(uint32_t *)(((uint8_t *)(uintptr_t)r3 + 32)) = (uint32_t)r0;
    *(uint32_t *)(((uint8_t *)(uintptr_t)r3 + 44)) = (uint32_t)r0;
    *(uint32_t *)(((uint8_t *)(uintptr_t)r3 + 52)) = (uint32_t)r0;
    *(uint32_t *)(((uint8_t *)(uintptr_t)r3 + 56)) = (uint32_t)r0;
    *(uint32_t *)(((uint8_t *)(uintptr_t)r3 + 64)) = (uint32_t)r0;
    *(uint32_t *)(((uint8_t *)(uintptr_t)r3 + 48)) = (uint32_t)r0;
    *(uint32_t *)(((uint8_t *)(uintptr_t)r3 + 68)) = (uint32_t)r0;
    *(uint32_t *)(((uint8_t *)(uintptr_t)r3 + 72)) = (uint32_t)r0;
    *(uint32_t *)(((uint8_t *)(uintptr_t)r3 + 76)) = (uint32_t)r0;
    *(uint32_t *)(((uint8_t *)(uintptr_t)r3 + 80)) = (uint32_t)r0;
    *(uint32_t *)(((uint8_t *)(uintptr_t)r3 + 84)) = (uint32_t)r0;
    *(uint32_t *)(((uint8_t *)(uintptr_t)r3 + 88)) = (uint32_t)r0;
    *(uint32_t *)(((uint8_t *)(uintptr_t)r3 + 96)) = (uint32_t)r0;
    *(uint32_t *)(((uint8_t *)(uintptr_t)r3 + 92)) = (uint32_t)r0;
    *(uint32_t *)(((uint8_t *)(uintptr_t)r3 + 64)) = (uint32_t)r0;
    *(uint32_t *)(((uint8_t *)(uintptr_t)r3 + 88)) = (uint32_t)r2;
    r2 = 0x00000003u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(uint32_t *)(((uint8_t *)(uintptr_t)r3 + 52)) = (uint32_t)r2;
    r2 = 0x6FE0u;
    *(uint32_t *)(((uint8_t *)(uintptr_t)r3 + 8)) = (uint32_t)r5;
    *(uint32_t *)(((uint8_t *)(uintptr_t)r3 + 56)) = (uint32_t)r2;
    r2 = 0x0000016Cu;
    *(uint32_t *)(((uint8_t *)(uintptr_t)r3 + 88)) = (uint32_t)r2;
    r2 = 0x00000023u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(uint8_t *)(((uint8_t *)(uintptr_t)r3 + 28)) = (uint8_t)r2;
    r2 = 0x01010801u;
    *(uint32_t *)(((uint8_t *)(uintptr_t)r3 + 20)) = (uint32_t)r2;
    goto L08006e18;
L08006f44:
    lr_ = *(uint8_t *)(((uint8_t *)(uintptr_t)r0));
    r0 += 1;
    r12 = *(uint8_t *)(((uint8_t *)(uintptr_t)r5));
    r5 += 1;
    { int64_t _d = (int64_t)(lr_) - (r12);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((lr_) ^ (r12)) & ((lr_) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08006f56;
L08006f50:
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
L08006f52:
    { int64_t _d = (int64_t)(r3) - (r7);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r7)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fN != fV)) goto L08006f44;
L08006f56:
    { int64_t _d = (int64_t)(r3) - (r7);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r7)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = r2 + 0x0000000Au;
    if (!fZ) goto L08006e6a;
L08006f5e:
    r2 = *(uint8_t *)((_frame + 817));
    r3 = *(uint8_t *)((_frame + 818));
    r1 = *(uint8_t *)((_frame + 816));
    *(uint16_t *)((_frame + 850)) = (uint16_t)r2;
    *(uint16_t *)((_frame + 852)) = (uint16_t)r3;
    *(uint8_t *)(((uint8_t *)(uintptr_t)r4 + 416)) = (uint8_t)r2;
    *(uint8_t *)(((uint8_t *)(uintptr_t)r4 + 417)) = (uint8_t)r3;
    r2 = 0x04005F8Au;
    r3 = *(uint16_t *)((_frame + 854));
    *(uint16_t *)((_frame + 848)) = (uint16_t)r1;
    *(uint8_t *)(((uint8_t *)(uintptr_t)r4 + 415)) = (uint8_t)r1;
    *(uint8_t *)(((uint8_t *)(uintptr_t)r4 + 418)) = (uint8_t)r3;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L08006f8e:
    { int64_t _d = (int64_t)(r1) - (0x00000007u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000007u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08006fd2;
L08006f92:
    r7 = *(uint8_t *)(((uint8_t *)(uintptr_t)r2 + -1));
    r5 = (uint32_t)(uintptr_t)(_frame + 672) + 0x000000B0u;
    r0 = r2;
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08006fc4;
L08006f9e:
    r3 = 0x0000009Fu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(uint8_t *)((_frame + 784)) = (uint8_t)r3;
    r3 = 0x00000003u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(uint32_t *)((_frame + 672)) = (uint32_t)r3;
    r2 = (uint32_t)(uintptr_t)(_frame + 672) + 0x00000090u;
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (uint32_t)(uintptr_t)(_frame + 672) + 0x00000070u;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0800a40c(r0, r1, r2, r3);
    goto L08006f5e;
L08006fb6:
    r12 = *(uint16_t *)(((uint8_t *)(uintptr_t)r5));
    r5 += 2;
    lr_ = *(uint8_t *)(((uint8_t *)(uintptr_t)r0));
    r0 += 1;
    { int64_t _d = (int64_t)(lr_) - (r12);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((lr_) ^ (r12)) & ((lr_) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08006fc8;
L08006fc2:
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
L08006fc4:
    { int64_t _d = (int64_t)(r3) - (r7);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r7)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fN != fV)) goto L08006fb6;
L08006fc8:
    { int64_t _d = (int64_t)(r3) - (r7);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r7)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = r2 + 0x0000000Au;
    if (!fZ) goto L0800704e;
L08006fd0:
    *(uint16_t *)(((uint8_t *)(uintptr_t)r6 + 28)) = (uint16_t)r1;
L08006fd2:
    r5 = (uint32_t)(int32_t)(*(int16_t *)(((uint8_t *)(uintptr_t)r6 + 28)));
L08006fd6:
    r3 = 0x040160F8u;
    { int64_t _d = (int64_t)(r5) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000000u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(uint32_t *)(((uint8_t *)(uintptr_t)r3 + 1368)) = (uint32_t)r5;
    if ((fN != fV)) goto L08007086;
L08006fe0:
    r3 = 0x040070B4u;
    r6 = 0xA0070000u;
    r10 = 0xA0070800u;
    r7 = 0x00000048u;
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = r7 * r5 + r3;
    r3 = *(uint32_t *)(((uint8_t *)(uintptr_t)r6 + 4));
    r8 = 0x00000000u;
    r3 = (r3 & 0x00000001u);
    { uint64_t _s = (uint64_t)(r7) + (0x00000040u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r7) ^ _res) & ((0x00000040u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = _res;
    *(uint32_t *)((_frame + 684)) = (uint32_t)r3;
    r9 = r8;
L08006ffe:
    r3 = *(uint8_t *)(((uint8_t *)(uintptr_t)r7 + r8));
    { int64_t _d = (int64_t)(r3) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000002u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L08007052;
L08007006:
    if (r3 == 0) goto L08007056;
L08007008:
    r3 = *(uint32_t *)(((uint8_t *)(uintptr_t)r6 + 4));
    r3 = (r3 & ~0x00000001u);
L0800700e:
    *(uint32_t *)(((uint8_t *)(uintptr_t)r6 + 4)) = (uint32_t)r3;
    r3 = r8 + 0x00000002u;
    { uint64_t _s = (uint64_t)(r7) + (r3);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r7) ^ _res) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    r3 = *(uint8_t *)(((uint8_t *)(uintptr_t)r7 + r3));
    { int64_t _d = (int64_t)(r3) - (0x00000005u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000005u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0800712e;
L0800701e:
    r11 = 0x00000001u;
L08007022:
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = (uint32_t)(uintptr_t)(_frame + 672) + 0x000000B0u;
    *(uint32_t *)((_frame + 672)) = (uint32_t)r11;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(uint32_t *)((_frame + 688)) = (uint32_t)r1;
    r0 = ext_0800a40c(r0, r1, r2, r3);
    r3 = r7 + r8;
    r1 = *(uint32_t *)((_frame + 688));
    r2 = *(uint8_t *)(((uint8_t *)(uintptr_t)r3 + 3));
    r3 = *(uint8_t *)((_frame + 848));
    _res = (r2 & r3);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08007022;
L08007042:
    r3 = r7 + r8;
    r3 = *(uint8_t *)(((uint8_t *)(uintptr_t)r3 + 1));
    { uint64_t _s = (uint64_t)(r3) + (0x00000002u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000002u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r8 = r8 + r3;
    goto L08006ffe;
L0800704e:
    { uint64_t _s = (uint64_t)(r1) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r1) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    goto L08006f8e;
L08007052:
    { int64_t _d = (int64_t)(r3) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000003u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0800711e;
L08007056:
    r3 = *(uint32_t *)((_frame + 684));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08007126;
L0800705c:
    r3 = *(uint32_t *)(((uint8_t *)(uintptr_t)r6 + 4));
    r3 = (r3 | 0x00000001u);
L08007062:
    *(uint32_t *)(((uint8_t *)(uintptr_t)r6 + 4)) = (uint32_t)r3;
    r3 = 0x040070B4u;
    r2 = 0x00000048u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = r2 * r5 + r3;
    r3 = 0xA0070000u;
    r2 = *(uint32_t *)(((uint8_t *)(uintptr_t)r5 + 24));
    *(uint32_t *)(((uint8_t *)(uintptr_t)r3)) = (uint32_t)r2;
    r2 = *(uint32_t *)(((uint8_t *)(uintptr_t)r5 + 28));
    *(uint32_t *)(((uint8_t *)(uintptr_t)r3 + 4)) = (uint32_t)r2;
    r2 = *(uint32_t *)(((uint8_t *)(uintptr_t)r5 + 32));
    *(uint32_t *)(((uint8_t *)(uintptr_t)r3 + 8)) = (uint32_t)r2;
    r2 = *(uint32_t *)(((uint8_t *)(uintptr_t)r5 + 36));
    *(uint32_t *)(((uint8_t *)(uintptr_t)r3 + 12)) = (uint32_t)r2;
    r2 = *(uint32_t *)(((uint8_t *)(uintptr_t)r5 + 40));
    *(uint32_t *)(((uint8_t *)(uintptr_t)r3 + 36)) = (uint32_t)r2;
    r2 = *(uint32_t *)(((uint8_t *)(uintptr_t)r5 + 44));
    *(uint32_t *)(((uint8_t *)(uintptr_t)r3 + 40)) = (uint32_t)r2;
L08007086:
    r0 = ext_08004114(r0, r1, r2, r3);
    r3 = *(uint8_t *)(((uint8_t *)(uintptr_t)r4 + 417));
    *(uint32_t *)((_frame + 672)) = (uint32_t)r3;
    r5 = 0x040160F8u;
    r3 = *(uint8_t *)(((uint8_t *)(uintptr_t)r4 + 416));
    r2 = *(uint8_t *)(((uint8_t *)(uintptr_t)r4 + 415));
    r1 = 0x040068C8u;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_080045e0(r0, r1, r2, r3);
    r2 = *(uint32_t *)(((uint8_t *)(uintptr_t)r5 + 1368));
    r1 = 0x040068E6u;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_080045e0(r0, r1, r2, r3);
    r1 = 0x040068F5u;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_080045e0(r0, r1, r2, r3);
    r3 = *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 236));
    r2 = *(uint16_t *)(((uint8_t *)(uintptr_t)r3 + 188));
    { int64_t _d = (int64_t)(r2) - (0x00000188u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000188u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L08007232;
L080070c6:
    r3 = *(uint16_t *)(((uint8_t *)(uintptr_t)r3 + 190));
    r3 = r3 + r2;
    { int64_t _d = (int64_t)(r3) - (0x0000018Cu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x0000018Cu)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fC) goto L08007232;
L080070d4:
    r3 = *(uint8_t *)(((uint8_t *)(uintptr_t)r4 + 356));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08007224;
L080070de:
    r3 = *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 232));
    r6 = *(uint32_t *)(((uint8_t *)(uintptr_t)r3 + 40));
    { int64_t _d = (int64_t)(r6) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000000u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08007380;
L080070ea:
    r6 = *(uint8_t *)((_frame + 848));
    { int64_t _d = (int64_t)(r6) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000001u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08007232;
L080070f4:
    r3 = *(uint16_t *)((_frame + 849));
    r2 = 0x00000005u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x0000003Fu;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000088u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0800533c(r0, r1, r2, r3);
    r3 = *(uint8_t *)((_frame + 851));
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x0000001Fu;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000088u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0800533c(r0, r1, r2, r3);
    r3 = r6;
    r2 = 0x0000000Cu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r6;
    r0 = 0x00000088u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0800533c(r0, r1, r2, r3);
    goto L08007232;
L0800711e:
    r3 = *(uint32_t *)(((uint8_t *)(uintptr_t)r6 + 4));
    r3 = (r3 | 0x00000001u);
    goto L0800700e;
L08007126:
    r3 = *(uint32_t *)(((uint8_t *)(uintptr_t)r6 + 4));
    r3 = (r3 & ~0x00000001u);
    goto L08007062;
L0800712e:
    r2 = *(uint8_t *)(((uint8_t *)(uintptr_t)r4 + 415));
    { int64_t _d = (int64_t)(r2) - (0x000000EFu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x000000EFu)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L080071f6;
L08007136:
    r2 = *(uint8_t *)(((uint8_t *)(uintptr_t)r4 + 416));
    { int64_t _d = (int64_t)(r2) - (0x00000060u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000060u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08007142;
L0800713e:
    { int64_t _d = (int64_t)(r2) - (0x00000080u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000080u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L080071f6;
L08007142:
    r2 = *(uint8_t *)(((uint8_t *)(uintptr_t)r4 + 417));
    { int64_t _d = (int64_t)(r2) - (0x00000017u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000017u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L080071f6;
L0800714a:
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = r8 + 0x00000001u;
    if (!fZ) goto L080071ee;
L08007152:
    *(uint32_t *)((_frame + 688)) = r3;
    *(uint32_t *)((uint8_t *)((_frame + 688)) + 4) = r1;
    *(uint32_t *)((_frame + 696)) = (uint32_t)r2;
    r0 = ext_0800a348(r0, r1, r2, r3);
    r11 = r0;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0800b634(r0, r1, r2, r3);
    r0 = 0x00000006u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(uint32_t *)(((uint8_t *)(uintptr_t)r10)) = (uint32_t)r0;
    r3 = *(uint32_t *)((_frame + 688));
    *(uint32_t *)(((uint8_t *)(uintptr_t)r6 + 16)) = (uint32_t)r3;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(uint32_t *)((_frame + 688)) = (uint32_t)r3;
    *(uint32_t *)(((uint8_t *)(uintptr_t)r6 + 20)) = (uint32_t)r9;
    r0 = ext_0800b5e8(r0, r1, r2, r3);
    r0 = r11;
    r0 = ext_0800b7b8(r0, r1, r2, r3);
    r0 = ext_0800a348(r0, r1, r2, r3);
    r11 = r0;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0800b634(r0, r1, r2, r3);
    r0 = 0x00000005u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(uint32_t *)(((uint8_t *)(uintptr_t)r10)) = (uint32_t)r0;
    r3 = *(uint32_t *)((_frame + 688));
    *(uint32_t *)(((uint8_t *)(uintptr_t)r6 + 16)) = (uint32_t)r3;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(uint32_t *)(((uint8_t *)(uintptr_t)r6 + 20)) = (uint32_t)r3;
    r0 = ext_0800b5e8(r0, r1, r2, r3);
    r0 = r11;
    r3 = *(uint32_t *)(((uint8_t *)(uintptr_t)r10));
    r0 = ext_0800b7b8(r0, r1, r2, r3);
    r3 = (r3 >> 8) & 0x000000FFu;
    r3 = (r3 & 0x00000024u);
    r2 = *(uint32_t *)((_frame + 696));
    r1 = *(uint32_t *)((_frame + 692));
    { int64_t _d = (int64_t)(r3) - (0x00000024u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000024u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = *(uint8_t *)(((uint8_t *)(uintptr_t)r7 + r2));
    if (!fZ) goto L080071d4;
L080071ba:
    r0 = r8 + 0x00000002u;
    r0 = r0 + r7;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (uint32_t)(uintptr_t)(_frame + 672) + 0x000000B0u;
L080071c4:
    { int64_t _d = (int64_t)(r2) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r3)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fC) goto L080071e2;
L080071c8:
    r2 = *(uint8_t *)((_frame + 848));
    r2 = (r2 | 0x00000024u);
    *(uint8_t *)((_frame + 848)) = (uint8_t)r2;
L080071d4:
    *(uint32_t *)((_frame + 672)) = (uint32_t)r9;
L080071d8:
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r2;
    r0 = ext_0800a40c(r0, r1, r2, r3);
    goto L08007042;
L080071e2:
    _ea = (uintptr_t)(((uint8_t *)(uintptr_t)r0 + 1));
    r12 = *(uint8_t *)(((uint8_t *)_ea));
    r0 = (uint32_t)_ea;
    *(uint8_t *)(((uint8_t *)(uintptr_t)r1 + r2)) = (uint8_t)r12;
    { uint64_t _s = (uint64_t)(r2) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r2) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    goto L080071c4;
L080071ee:
    *(uint32_t *)((_frame + 672)) = (uint32_t)r9;
    r3 = *(uint8_t *)(((uint8_t *)(uintptr_t)r7 + r2));
    goto L080071d8;
L080071f6:
    r3 = r7 + r8;
    *(uint32_t *)((_frame + 672)) = (uint32_t)r9;
    r3 = *(uint8_t *)(((uint8_t *)(uintptr_t)r3 + 1));
    goto L080071d8;
L08007224:
    r0 = ext_08003174(r0, r1, r2, r3);
    r3 = *(uint8_t *)(((uint8_t *)(uintptr_t)r4 + 356));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L080070de;
L08007232:
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x00000007u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r3;
    r0 = 0x00000082u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0800533c(r0, r1, r2, r3);
    r1 = 0x04006900u;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_080045e0(r0, r1, r2, r3);
    r0 = ext_0800521e(r0, r1, r2, r3);
    r1 = (uint32_t)(uintptr_t)(_frame + 672) + 0x00000090u;
    r3 = 0x00008400u;
    r0 = (uint32_t)(uintptr_t)(_frame + 672) + 0x000000B0u;
    *(uint16_t *)((_frame + 848)) = (uint16_t)r3;
    r0 = ext_080051ec(r0, r1, r2, r3);
    r2 = *(uint8_t *)((_frame + 816));
    r3 = *(uint8_t *)((_frame + 817));
    r3 = r2 + sh_lsl(r3, 8u);
    r2 = sh_lsl(r2, 0x0000001Au);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    _itfN = fN; _itfZ = fZ; _itfC = fC; _itfV = fV;
    if (fN) {
        r2 = 0x00000001u;
    }
    if (fN) {
        *(uint8_t *)(((uint8_t *)(uintptr_t)r5 + 1372)) = (uint8_t)r2;
    }
    r7 = sh_lsl(r3, 0x00000019u);
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    _itfN = fN; _itfZ = fZ; _itfC = fC; _itfV = fV;
    if (fN) {
        r2 = 0x0000000Eu;
    }
    if (fN) {
        *(uint8_t *)(((uint8_t *)(uintptr_t)r5 + 1372)) = (uint8_t)r2;
    }
    r6 = sh_lsl(r3, 0x00000018u);
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    _itfN = fN; _itfZ = fZ; _itfC = fC; _itfV = fV;
    if (fN) {
        r2 = 0x0000000Au;
    }
    if (fN) {
        *(uint8_t *)(((uint8_t *)(uintptr_t)r5 + 1372)) = (uint8_t)r2;
    }
    r0 = sh_lsl(r3, 0x00000017u);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    _itfN = fN; _itfZ = fZ; _itfC = fC; _itfV = fV;
    if (fN) {
        r2 = 0x0000000Du;
    }
    if (fN) {
        *(uint8_t *)(((uint8_t *)(uintptr_t)r5 + 1372)) = (uint8_t)r2;
    }
    r1 = sh_lsl(r3, 0x00000016u);
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    _itfN = fN; _itfZ = fZ; _itfC = fC; _itfV = fV;
    if (fN) {
        r2 = 0x00000008u;
    }
    if (fN) {
        *(uint8_t *)(((uint8_t *)(uintptr_t)r5 + 1372)) = (uint8_t)r2;
    }
    r2 = sh_lsl(r3, 0x00000015u);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    _itfN = fN; _itfZ = fZ; _itfC = fC; _itfV = fV;
    if (fN) {
        r2 = 0x0000000Fu;
    }
    if (fN) {
        *(uint8_t *)(((uint8_t *)(uintptr_t)r5 + 1372)) = (uint8_t)r2;
    }
    r7 = sh_lsl(r3, 0x00000010u);
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    _itfN = fN; _itfZ = fZ; _itfC = fC; _itfV = fV;
    if (fN) {
        r2 = 0x00000004u;
    }
    if (fN) {
        *(uint8_t *)(((uint8_t *)(uintptr_t)r5 + 1372)) = (uint8_t)r2;
    }
    r6 = sh_lsl(r3, 0x00000014u);
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    _itfN = fN; _itfZ = fZ; _itfC = fC; _itfV = fV;
    if (fN) {
        r3 = 0x0000000Au;
    }
    if (fN) {
        *(uint8_t *)(((uint8_t *)(uintptr_t)r5 + 1372)) = (uint8_t)r3;
    }
    r2 = *(uint8_t *)(((uint8_t *)(uintptr_t)r5 + 1372));
    *(uint32_t *)((_frame + 684)) = (uint32_t)r2;
    r0 = ext_0800521e(r0, r1, r2, r3);
    r3 = 0x00008400u;
    r1 = (uint32_t)(uintptr_t)(_frame + 672) + 0x00000090u;
    r0 = (uint32_t)(uintptr_t)(_frame + 672) + 0x000000B0u;
    *(uint16_t *)((_frame + 848)) = (uint16_t)r3;
    r0 = ext_080051ec(r0, r1, r2, r3);
    r1 = *(uint8_t *)((_frame + 816));
    r3 = *(uint8_t *)((_frame + 817));
    r2 = *(uint32_t *)((_frame + 684));
    _res = (r1 & 0x00000002u);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r1 + sh_lsl(r3, 8u);
    _itfN = fN; _itfZ = fZ; _itfC = fC; _itfV = fV;
    if (!fZ) {
        r1 = *(uint16_t *)(((uint8_t *)(uintptr_t)r5 + 1374));
    }
    if (!fZ) {
        r1 = (r1 | 0x00008000u);
    }
    if (!fZ) {
        r1 = (r1 | 0x00000001u);
    }
    if (!fZ) {
        *(uint16_t *)(((uint8_t *)(uintptr_t)r5 + 1374)) = (uint16_t)r1;
    }
    r0 = sh_lsl(r3, 0x0000001Du);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    _itfN = fN; _itfZ = fZ; _itfC = fC; _itfV = fV;
    if (fN) {
        r1 = *(uint16_t *)(((uint8_t *)(uintptr_t)r5 + 1374));
    }
    if (fN) {
        r1 = (r1 | 0x00000002u);
    }
    if (fN) {
        *(uint16_t *)(((uint8_t *)(uintptr_t)r5 + 1374)) = (uint16_t)r1;
    }
    r1 = sh_lsl(r3, 0x0000001Fu);
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    _itfN = fN; _itfZ = fZ; _itfC = fC; _itfV = fV;
    if (fN) {
        r1 = *(uint16_t *)(((uint8_t *)(uintptr_t)r5 + 1374));
    }
    if (fN) {
        r1 = (r1 | 0x00008000u);
    }
    if (fN) {
        r1 = (r1 | 0x00000004u);
    }
    if (fN) {
        *(uint16_t *)(((uint8_t *)(uintptr_t)r5 + 1374)) = (uint16_t)r1;
    }
    r7 = sh_lsl(r3, 0x0000001Cu);
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    _itfN = fN; _itfZ = fZ; _itfC = fC; _itfV = fV;
    if (fN) {
        r1 = *(uint16_t *)(((uint8_t *)(uintptr_t)r5 + 1374));
    }
    r7 = 0x4D4D5544u;
    _itfN = fN; _itfZ = fZ; _itfC = fC; _itfV = fV;
    if (fN) {
        r1 = (r1 | 0x00000004u);
    }
    if (fN) {
        *(uint16_t *)(((uint8_t *)(uintptr_t)r5 + 1374)) = (uint16_t)r1;
    }
    r6 = sh_lsl(r3, 0x0000001Bu);
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    _itfN = fN; _itfZ = fZ; _itfC = fC; _itfV = fV;
    if (fN) {
        r3 = *(uint16_t *)(((uint8_t *)(uintptr_t)r5 + 1374));
    }
    r6 = 0x04021A74u;
    r1 = 0x04006916u;
    _itfN = fN; _itfZ = fZ; _itfC = fC; _itfV = fV;
    if (fN) {
        r3 = (r3 | 0x00000001u);
    }
    if (fN) {
        *(uint16_t *)(((uint8_t *)(uintptr_t)r5 + 1374)) = (uint16_t)r3;
    }
    r3 = *(uint8_t *)(((uint8_t *)(uintptr_t)r5 + 1374));
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_080045e0(r0, r1, r2, r3);
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(uint32_t *)(((uint8_t *)(uintptr_t)r6 + 12)) = r3;
    *(uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r6 + 12)) + 4) = r3;
    r0 = 0x08000FF0u;
    r12 = 0x444E4559u;
    *(uint8_t *)(((uint8_t *)(uintptr_t)r6)) = (uint8_t)r3;
    *(uint32_t *)(((uint8_t *)(uintptr_t)r6 + 4)) = (uint32_t)r3;
    r1 = r3;
    r2 = 0x08000000u;
L08007362:
    { int64_t _d = (int64_t)(r2) - (r0);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r0)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08007376;
L08007366:
    lr_ = *(uint32_t *)(((uint8_t *)(uintptr_t)r2));
    { int64_t _d = (int64_t)(lr_) - (r7);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((lr_) ^ (r7)) & ((lr_) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0800739a;
L0800736e:
    lr_ = *(uint32_t *)(((uint8_t *)(uintptr_t)r2 + 4));
    { int64_t _d = (int64_t)(lr_) - (r12);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((lr_) ^ (r12)) & ((lr_) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0800739a;
L08007376:
    if (r1 == 0) goto L0800737a;
L08007378:
    *(uint32_t *)(((uint8_t *)(uintptr_t)r6 + 4)) = (uint32_t)r3;
L0800737a:
    r7 = *(uint32_t *)(((uint8_t *)(uintptr_t)r6 + 4));
    if (r7 != 0) goto L080073a2;
L0800737e:
    goto L0800737e;
L08007380:
    r3 = 0x00000004u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(uint32_t *)((_frame + 672)) = (uint32_t)r3;
    r0 = *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 236));
    r3 = (uint32_t)(uintptr_t)(_frame + 672) + 0x000000B0u;
    r2 = 0x00000188u;
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ((uint32_t (*)(uint32_t, uint32_t, uint32_t, uint32_t))(uintptr_t)r6)(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L080070ea;
L08007398:
    goto L08007232;
L0800739a:
    { uint64_t _s = (uint64_t)(r2) + (0x00000030u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r2) ^ _res) & ((0x00000030u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08007362;
L080073a2:
    r3 = 0x04021A88u;
    r12 = 0x08000FF0u;
    *(uint32_t *)(((uint8_t *)(uintptr_t)r6 + 8)) = (uint32_t)r3;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x08000000u;
    r8 = r3;
L080073b2:
    { int64_t _d = (int64_t)(r2) - (r12);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r12)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L080073ba;
L080073b6:
    { int64_t _d = (int64_t)(r7) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000001u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    goto L080073f4;
L080073ba:
    r1 = *(uint32_t *)(((uint8_t *)(uintptr_t)r2));
    { uint64_t _s = (uint64_t)(r0) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    { int64_t _d = (int64_t)(r7) - (r0);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (r0)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(uint32_t *)(((uint8_t *)(uintptr_t)r3)) = r1;
    *(uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r3)) + 4) = r2;
    r3 = r3 + 0x00000008u;
    if (fZ) goto L080073b6;
L080073ca:
    { uint64_t _s = (uint64_t)(r2) + (0x00000030u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r2) ^ _res) & ((0x00000030u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    goto L080073b2;
L080073ce:
    r12 = *(uint32_t *)(((uint8_t *)(uintptr_t)r3));
    r1 = *(uint32_t *)(((uint8_t *)(uintptr_t)r3 + 8));
    { int64_t _d = (int64_t)(r12) - (r1);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r12) ^ (r1)) & ((r12) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r0 + 0x00000001u;
    if ((!fC || fZ)) goto L080073fc;
L080073dc:
    *(uint32_t *)(((uint8_t *)(uintptr_t)r3)) = (uint32_t)r1;
    r1 = *(uint32_t *)(((uint8_t *)(uintptr_t)r3 + 12));
    lr_ = *(uint32_t *)(((uint8_t *)(uintptr_t)r3 + 4));
    *(uint32_t *)(((uint8_t *)(uintptr_t)r3 + 12)) = (uint32_t)lr_;
    *(uint32_t *)(((uint8_t *)(uintptr_t)r3 + 4)) = r1;
    *(uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r3 + 4)) + 4) = r12;
L080073ec:
    { uint64_t _s = (uint64_t)(r3) + (0x00000008u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000008u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
L080073ee:
    { int64_t _d = (int64_t)(r0) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (r2)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fC) goto L080073ce;
L080073f2:
    { int64_t _d = (int64_t)(r2) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000001u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
L080073f4:
    if (r2 == 0) goto L08007422;
L080073f6:
    r3 = 0x04021A88u;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L080073ee;
L080073fc:
    if (!fZ) goto L080073ec;
L080073fe:
    r1 = 0x0400692Eu;
    r0 = 0x00000003u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_080045e0(r0, r1, r2, r3);
L08007406:
    r3 = *(uint8_t *)(((uint8_t *)(uintptr_t)r6));
    if (r3 == 0) goto L08007446;
L0800740a:
    r0 = 0x04006184u;
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r12 = r0;
L08007410:
    { int64_t _d = (int64_t)(r7) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (r3)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08007446;
L08007414:
    r1 = *(uint32_t *)(((uint8_t *)(uintptr_t)r8 + (r3 << 3)));
    r2 = *(uint32_t *)(((uint8_t *)(uintptr_t)r0));
    { int64_t _d = (int64_t)(r1) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (r2)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08007428;
L0800741e:
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    goto L08007410;
L08007422:
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(uint8_t *)(((uint8_t *)(uintptr_t)r6)) = (uint8_t)r3;
    goto L08007406;
L08007428:
    r0 = 0x04006188u;
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0800742c:
    { int64_t _d = (int64_t)(r7) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (r3)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0800743e;
L08007430:
    r1 = *(uint32_t *)(((uint8_t *)(uintptr_t)r8 + (r3 << 3)));
    r2 = *(uint32_t *)(((uint8_t *)(uintptr_t)r0));
    { int64_t _d = (int64_t)(r1) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (r2)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0800743e;
L0800743a:
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    goto L0800742c;
L0800743e:
    r3 = 0x00000002u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(uint32_t *)(((uint8_t *)(uintptr_t)r6 + 12)) = (uint32_t)r12;
    *(uint32_t *)(((uint8_t *)(uintptr_t)r6 + 16)) = (uint32_t)r3;
L08007446:
    r2 = 0x0400618Cu;
    r1 = 0x04006948u;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_080045e0(r0, r1, r2, r3);
    r3 = *(uint8_t *)(((uint8_t *)(uintptr_t)r5 + 1376));
    if (r3 != 0) goto L08007460;
L08007456:
    r0 = ext_08004114(r0, r1, r2, r3);
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(uint8_t *)(((uint8_t *)(uintptr_t)r5 + 1376)) = (uint8_t)r3;
L08007460:
    r6 = *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 1100));
    r5 = 0x04015000u;
    { int64_t _d = (int64_t)(r6) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000000u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L080075e2;
L0800746c:
    r7 = 0x00000012u;
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r8 = 0x040093CEu;
    r9 = r7;
L08007474:
    r3 = r7 * r6;
    r2 = *(uint8_t *)(((uint8_t *)(uintptr_t)r3 + r8));
    { int64_t _d = (int64_t)(r2) - (0x000000FFu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x000000FFu)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08007486;
L08007480:
    *(uint32_t *)(((uint8_t *)(uintptr_t)r5 + 1100)) = (uint32_t)r8;
    goto L080075e2;
L08007486:
    { int64_t _d = (int64_t)(r2) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000002u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    { int64_t _d = (int64_t)(r3) - (0x00000015u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000015u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L080075da;
L0800748e:
    switch (r3) {
    case 0: goto L080074a8;
    case 1: goto L080075da;
    case 2: goto L080075da;
    case 3: goto L080074ca;
    case 4: goto L080074e2;
    case 5: goto L080075da;
    case 6: goto L080075da;
    case 7: goto L08007538;
    case 8: goto L08007598;
    case 9: goto L080075b0;
    case 10: goto L08007550;
    case 11: goto L080075da;
    case 12: goto L080075da;
    case 13: goto L080075da;
    case 14: goto L080075da;
    case 15: goto L08007568;
    case 16: goto L080075da;
    case 17: goto L080075da;
    case 18: goto L080075da;
    case 19: goto L080075da;
    case 20: goto L080075da;
    case 21: goto L08007580;
    default: return r0; }
L080074a8:
    r0 = 0x00000008u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08004d98(r0, r1, r2, r3);
    r3 = 0x040093B0u;
    r10 = r7 * r6 + r3;
    r0 = r0 + 0xF8000000u;
    *(uint32_t *)(((uint8_t *)(uintptr_t)r10 + 35)) = (uint32_t)r0;
    r0 = 0x00000008u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L080074be:
    r0 = ext_08004d80(r0, r1, r2, r3);
    *(uint32_t *)(((uint8_t *)(uintptr_t)r10 + 43)) = (uint32_t)r0;
L080074c6:
    { uint64_t _s = (uint64_t)(r6) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r6) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
    goto L08007474;
L080074ca:
    r0 = 0x00000003u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08004d98(r0, r1, r2, r3);
    r3 = 0x040093B0u;
    r10 = r7 * r6 + r3;
    r0 = r0 + 0xF8000000u;
    *(uint32_t *)(((uint8_t *)(uintptr_t)r10 + 35)) = (uint32_t)r0;
    r0 = 0x00000003u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L080074be;
L080074e2:
    r0 = 0x00000004u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08004d98(r0, r1, r2, r3);
    r3 = 0x040093B0u;
    r10 = r7 * r6 + r3;
    r0 = r0 + 0xF8000000u;
    *(uint32_t *)(((uint8_t *)(uintptr_t)r10 + 35)) = (uint32_t)r0;
    r0 = 0x00000004u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L080074be;
L08007538:
    r0 = 0x00000007u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08004d98(r0, r1, r2, r3);
    r3 = 0x040093B0u;
    r10 = r7 * r6 + r3;
    r0 = r0 + 0xF8000000u;
    *(uint32_t *)(((uint8_t *)(uintptr_t)r10 + 35)) = (uint32_t)r0;
    r0 = 0x00000007u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L080074be;
L08007550:
    r0 = 0x00000009u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08004d98(r0, r1, r2, r3);
    r3 = 0x040093B0u;
    r10 = r7 * r6 + r3;
    r0 = r0 + 0xF8000000u;
    *(uint32_t *)(((uint8_t *)(uintptr_t)r10 + 35)) = (uint32_t)r0;
    r0 = 0x00000009u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L080074be;
L08007568:
    r0 = 0x0000000Au;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08004d98(r0, r1, r2, r3);
    r3 = 0x040093B0u;
    r10 = r7 * r6 + r3;
    r0 = r0 + 0xF8000000u;
    *(uint32_t *)(((uint8_t *)(uintptr_t)r10 + 35)) = (uint32_t)r0;
    r0 = 0x0000000Au;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L080074be;
L08007580:
    r0 = 0x0000000Fu;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08004d98(r0, r1, r2, r3);
    r3 = 0x040093B0u;
    r10 = r7 * r6 + r3;
    r0 = r0 + 0xF8000000u;
    *(uint32_t *)(((uint8_t *)(uintptr_t)r10 + 35)) = (uint32_t)r0;
    r0 = 0x0000000Fu;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L080074be;
L08007598:
    r0 = 0x00000006u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08004d98(r0, r1, r2, r3);
    r3 = 0x040093B0u;
    r10 = r7 * r6 + r3;
    r0 = r0 + 0xF8000000u;
    *(uint32_t *)(((uint8_t *)(uintptr_t)r10 + 35)) = (uint32_t)r0;
    r0 = 0x00000006u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L080074be;
L080075b0:
    r3 = 0x040093B0u;
    r3 = r9 * r6 + r3;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(uint8_t *)(((uint8_t *)(uintptr_t)r3 + 35)) = (uint8_t)r2;
    *(uint8_t *)(((uint8_t *)(uintptr_t)r3 + 36)) = (uint8_t)r2;
    *(uint8_t *)(((uint8_t *)(uintptr_t)r3 + 37)) = (uint8_t)r2;
    *(uint8_t *)(((uint8_t *)(uintptr_t)r3 + 38)) = (uint8_t)r2;
    *(uint8_t *)(((uint8_t *)(uintptr_t)r3 + 43)) = (uint8_t)r2;
    *(uint8_t *)(((uint8_t *)(uintptr_t)r3 + 44)) = (uint8_t)r2;
    *(uint8_t *)(((uint8_t *)(uintptr_t)r3 + 45)) = (uint8_t)r2;
    *(uint8_t *)(((uint8_t *)(uintptr_t)r3 + 46)) = (uint8_t)r2;
    goto L080074c6;
L080075da:
    r1 = 0x0400694Du;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_080045e0(r0, r1, r2, r3);
L080075e2:
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1097)) = (uint8_t)r3;
    r3 = *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 364));
    if (r3 != 0) goto L080075f4;
L080075ee:
    r3 = 0x0401665Cu;
    *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 364)) = (uint32_t)r3;
L080075f4:
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (uint32_t)(uintptr_t)(_frame + 672) + 0x00000052u;
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08004a9c(r0, r1, r2, r3);
    if (r0 == 0) goto L0800760a;
L08007602:
    r1 = 0x04006969u;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_080045e0(r0, r1, r2, r3);
L0800760a:
    r3 = *(uint16_t *)((_frame + 754));
    { int64_t _d = (int64_t)(r3) - (0x00000100u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000100u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08007696;
L08007614:
    r2 = 0x0103u;
    { int64_t _d = (int64_t)(r3) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r2)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0800768c;
L0800761c:
    r1 = 0x04006981u;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_080045e0(r0, r1, r2, r3);
    r1 = 0x0401571Cu;
    r2 = (uint32_t)(uintptr_t)(_frame + 672) + 0x000000B0u;
    r0 = (uint32_t)(uintptr_t)(_frame + 672) + 0x00000090u;
    r0 = ext_080048c0(r0, r1, r2, r3);
    if (r0 != 0) goto L0800763e;
L08007630:
    r3 = *(uint8_t *)((_frame + 816));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08007662;
L08007638:
    r1 = 0x040063A4u;
L0800763a:
    r0 = ext_080045e0(r0, r1, r2, r3);
L0800763e:
    r0 = 0x00000003u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08004d98(r0, r1, r2, r3);
    r1 = 0x04006E96u;
    r2 = r0;
    r4 = r0;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_080045e0(r0, r1, r2, r3);
    r0 = r4;
    r0 = ext_08003048(r0, r1, r2, r3);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    _s[16] = *(uint32_t *)(_frame + 980);
    _s[17] = *(uint32_t *)(_frame + 984);
    r4 = *(uint32_t *)(_frame + 988);
    r5 = *(uint32_t *)(_frame + 992);
    r6 = *(uint32_t *)(_frame + 996);
    r7 = *(uint32_t *)(_frame + 1000);
    r8 = *(uint32_t *)(_frame + 1004);
    r9 = *(uint32_t *)(_frame + 1008);
    r10 = *(uint32_t *)(_frame + 1012);
    r11 = *(uint32_t *)(_frame + 1016);
    return r0;
L08007662:
    r1 = *(uint32_t *)((_frame + 848));
    r0 = *(uint32_t *)(((uint8_t *)(uintptr_t)r5 + 1820));
    r1 = r1 - 0x00001000u;
L0800766c:
    r0 = ext_08005dc6(r0, r1, r2, r3);
    r1 = 0x04006E44u;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_080045e0(r0, r1, r2, r3);
    r4 = 0x0101u;
L0800767c:
    r1 = 0x04006E5Cu;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_080045e0(r0, r1, r2, r3);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08005d64(r0, r1, r2, r3);
    goto L08007870;
L0800768c:
    r0 = ext_08004c54(r0, r1, r2, r3);
    if (r0 != 0) goto L08007696;
L08007692:
    r1 = 0x040069A1u;
    goto L0800763a;
L08007696:
    r1 = 0x040069BCu;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_080045e0(r0, r1, r2, r3);
    r2 = (uint32_t)(uintptr_t)(_frame + 672) + 0x00000058u;
    r1 = (uint32_t)(uintptr_t)(_frame + 672) + 0x00000054u;
    r0 = (uint32_t)(uintptr_t)(_frame + 672) + 0x00000051u;
    r0 = ext_080048c0(r0, r1, r2, r3);
    r3 = *(uint8_t *)((_frame + 753));
    r3 = (r3 | r0);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    _res = (r3 & 0x000000FFu);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = r0;
    if (fZ) goto L080076d2;
L080076b8:
    r1 = 0x040069D1u;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_080045e0(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r4) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000000u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L080077b8;
L080076c4:
    r1 = 0x04006A7Fu;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L080076c8:
    r0 = ext_080045e0(r0, r1, r2, r3);
L080076cc:
    r4 = 0x00000104u;
    goto L0800767c;
L080076d2:
    r4 = *(uint32_t *)((_frame + 756));
    r2 = 0x00000004u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (uint32_t)(uintptr_t)(_frame + 672) + 0x00000060u;
    r0 = r4 + 0x00000100u;
    r0 = ext_08004104(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L080076c4;
L080076e4:
    r1 = *(uint8_t *)((_frame + 768));
    r3 = *(uint8_t *)((_frame + 769));
    r2 = *(uint8_t *)((_frame + 770));
    r0 = *(uint8_t *)((_frame + 771));
    { int64_t _d = (int64_t)(r1) - (0x00000011u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000011u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08007702;
L080076f8:
    { int64_t _d = (int64_t)(r2) - (0x0000000Au);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x0000000Au)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08007702;
L080076fc:
    r6 = (r0 | r3);
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08007712;
L08007702:
    *(uint32_t *)((_frame + 672)) = r2;
    *(uint32_t *)((uint8_t *)((_frame + 672)) + 4) = r0;
    r2 = r1;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x04006A14u;
    r0 = ext_080045e0(r0, r1, r2, r3);
    goto L080076c4;
L08007712:
    r1 = (uint32_t)(uintptr_t)(_frame + 672) + 0x00000070u;
    r0 = r4 + 0x00000104u;
    r0 = ext_08004104(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L080076c4;
L08007720:
    r2 = *(uint32_t *)((_frame + 790));
    r1 = *(uint32_t *)((_frame + 760));
    r3 = r2 + 0x00002000u;
    { int64_t _d = (int64_t)(r3) - (r1);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r1)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L080076c4;
L0800772e:
    r3 = *(uint32_t *)((_frame + 786));
    { int64_t _d = (int64_t)(r3) - (0x00001000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00001000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fC) goto L080076c4;
L08007738:
    r3 = r3 + r2;
    r3 = r3 + 0x00001000u;
    { int64_t _d = (int64_t)(r1) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (r3)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fC) goto L080076c4;
L08007742:
    r3 = *(uint8_t *)((_frame + 785));
    if (r3 == 0) goto L0800777c;
L08007748:
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L080076c4;
L0800774c:
    r4 = *(uint32_t *)((_frame + 756));
    r2 = r2 + 0x00000F00u;
    r1 = r4 + 0x00000100u;
    r0 = (uint32_t)(uintptr_t)(_frame + 672) + 0x00000090u;
    r0 = ext_08004fe8(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L080076c4;
L08007760:
    r2 = 0x00000020u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (uint32_t)(uintptr_t)(_frame + 672) + 0x000000B0u;
    r0 = r4;
    r0 = ext_08004104(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L080076c4;
L0800776e:
    r2 = 0x00000020u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (uint32_t)(uintptr_t)(_frame + 672) + 0x00000090u;
    r0 = (uint32_t)(uintptr_t)(_frame + 672) + 0x000000B0u;
    r0 = ext_08008b48(r0, r1, r2, r3);
    if (r0 == 0) goto L080077b0;
L0800777a:
    goto L080076c4;
L0800777c:
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = r2 + 0x00000F00u;
    r0 = (uint32_t)(uintptr_t)(_frame + 672) + 0x000000B4u;
    r2 = 0x0000007Cu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r9 = *(uint32_t *)((_frame + 756));
    *(uint32_t *)((_frame + 848)) = (uint32_t)r1;
    r0 = ext_08008b38(r0, r1, r2, r3);
    r8 = r9 + 0x00000100u;
    r6 = 0x00000080u;
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = 0xFFFFFFFFu;
L0800779a:
    if (r4 != 0) goto L080077c4;
L0800779c:
    r2 = 0x00000004u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (uint32_t)(uintptr_t)(_frame + 672) + 0x000000B0u;
    r0 = r9;
    r0 = ext_08004104(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L080076c4;
L080077aa:
    r3 = *(uint32_t *)((_frame + 848));
    { int64_t _d = (int64_t)(r3) - (r7);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r7)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L080076c4;
L080077b0:
    r1 = 0x04006A44u;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_080045e0(r0, r1, r2, r3);
L080077b8:
    r0 = ext_08005984(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08007830;
L080077c0:
    r1 = 0x04006A96u;
    goto L080076c8;
L080077c4:
    { int64_t _d = (int64_t)(r4) - (0x0000007Fu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x0000007Fu)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    _itfN = fN; _itfZ = fZ; _itfC = fC; _itfV = fV;
    if ((!fC || fZ)) {
        r6 = r4;
    }
    r2 = r6;
    r1 = (uint32_t)(uintptr_t)(_frame + 672) + 0x000000B0u;
    r0 = r8;
    r0 = ext_08004104(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L080076c4;
L080077da:
    r2 = r7;
    r1 = r6;
    r0 = (uint32_t)(uintptr_t)(_frame + 672) + 0x000000B0u;
    r0 = ext_080032d4(r0, r1, r2, r3);
    r8 = r8 + r6;
    r7 = r0;
    { int64_t _d = (int64_t)(r4) - (r6);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (r6)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    goto L0800779a;
L08007830:
    r0 = 0x00000100u;
    r0 = ext_08005d96(r0, r1, r2, r3);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x04006AAAu;
    r0 = ext_080045e0(r0, r1, r2, r3);
    r0 = *(uint32_t *)(((uint8_t *)(uintptr_t)r5 + 1820));
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L080078b6;
L08007848:
    r1 = 0x04006ABEu;
    r0 = ext_080045e0(r0, r1, r2, r3);
    r4 = 0x000000A0u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L08007850:
    r1 = 0x04006DE4u;
    r2 = r4;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_080045e0(r0, r1, r2, r3);
    r3 = r4 + 0x0000005Au;
    r3 = r3 & 0xFFu;
    { int64_t _d = (int64_t)(r3) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000002u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L080076cc;
L08007866:
    { int64_t _d = (int64_t)(r4) - (0x000000A4u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x000000A4u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L080076cc;
L0800786c:
    r4 = 0x00000102u;
L08007870:
    r0 = r4;
    r0 = ext_08005d96(r0, r1, r2, r3);
    r3 = lr_;
    r0 = 0x0000000Au;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0800c008(r0, r1, r2, r3);
    r4 = 0xA2090000u;
    r6 = 0x156789ABu;
    r0 = (uint32_t)(uintptr_t)(_frame + 672) + 0x000000B0u;
    r0 = ext_0800b818(r0, r1, r2, r3);
    r2 = 0x00180017u;
    *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 28)) = (uint32_t)r2;
    r2 = 0x00000026u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(uint16_t *)(((uint8_t *)(uintptr_t)r4 + 134)) = (uint16_t)r2;
    r5 = 0x00000005u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 16)) = (uint32_t)r6;
L08007896:
    r0 = 0x00000014u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0800c008(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r5) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000001u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 16)) = (uint32_t)r6;
    if (!fZ) goto L08007896;
L080078a2:
    r0 = *(uint32_t *)((_frame + 848));
    r0 = ext_0800b808(r0, r1, r2, r3);
    r1 = 0x04006E78u;
    r2 = 0xFFFFFFFFu;
    r0 = r5;
    r0 = ext_080045e0(r0, r1, r2, r3);
    goto L0800763e;
L080078b6:
    r7 = *(uint32_t *)(((uint8_t *)(uintptr_t)r5 + 1836));
    r4 = 0x0000000Cu;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r8 = r7;
    r0 = r7;
L080078c0:
    { int64_t _d = (int64_t)(r0) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000001u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fZ && (fN == fV))) goto L08007958;
L080078c4:
    { int64_t _d = (int64_t)(r7) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000001u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
    r10 = 0xFFFFF000u;
    r4 = r6;
    r12 = r6;
    r9 = 0x0000000Cu;
L080078d2:
    { int64_t _d = (int64_t)(r12) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r12) ^ (0x00000000u)) & ((r12) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fZ && (fN == fV))) goto L0800795c;
L080078d8:
    r3 = r9 * r6 + r5;
    r1 = *(uint32_t *)(((uint8_t *)(uintptr_t)r3 + 1844));
    r0 = *(uint32_t *)(((uint8_t *)(uintptr_t)r3 + 1848));
    r10 = (r1 & r10);
    { int64_t _d = (int64_t)(r1) - (r10);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (r10)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    _itfN = fN; _itfZ = fZ; _itfC = fC; _itfV = fV;
    if ((fC && !fZ)) {
        r1 = 0x00001000u;
    }
    if ((!fC || fZ)) {
        r1 = 0x00000000u;
    }
    r1 = r1 + r10;
    r0 = ext_08004a3e(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L080079ec;
L080078fc:
    r1 = 0x04006AC9u;
    r2 = r6;
L08007900:
    r0 = ext_080045e0(r0, r1, r2, r3);
    r1 = 0x04006B46u;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_080045e0(r0, r1, r2, r3);
    r4 = 0x000000A7u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08007850;
L08007910:
    { int64_t _d = (int64_t)(r1) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000001u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r3 = r4 * r3 + r5;
    r2 = r4 * r1 + r5;
    r6 = *(uint32_t *)(((uint8_t *)(uintptr_t)r3 + 1848));
    r12 = *(uint32_t *)(((uint8_t *)(uintptr_t)r2 + 1848));
    { int64_t _d = (int64_t)(r6) - (r12);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (r12)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L0800794e;
L08007926:
    r10 = *(uint32_t *)(((uint8_t *)(uintptr_t)r2 + 1840));
    r9 = *(uint32_t *)(((uint8_t *)(uintptr_t)r3 + 1840));
    *(uint32_t *)(((uint8_t *)(uintptr_t)r3 + 1848)) = (uint32_t)r12;
    *(uint32_t *)(((uint8_t *)(uintptr_t)r3 + 1840)) = (uint32_t)r10;
    lr_ = *(uint32_t *)(((uint8_t *)(uintptr_t)r3 + 1844));
    r12 = *(uint32_t *)(((uint8_t *)(uintptr_t)r2 + 1844));
    *(uint32_t *)(((uint8_t *)(uintptr_t)r3 + 1844)) = (uint32_t)r12;
    *(uint32_t *)(((uint8_t *)(uintptr_t)r2 + 1840)) = (uint32_t)r9;
    *(uint32_t *)(((uint8_t *)(uintptr_t)r2 + 1848)) = (uint32_t)r6;
    *(uint32_t *)(((uint8_t *)(uintptr_t)r2 + 1844)) = (uint32_t)lr_;
L0800794e:
    { uint64_t _s = (uint64_t)(r1) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r1) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
L08007950:
    { int64_t _d = (int64_t)(r1) - (r0);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (r0)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08007910;
L08007954:
    { int64_t _d = (int64_t)(r0) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000001u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    goto L080078c0;
L08007958:
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08007950;
L0800795c:
    r11 = r12 + 0xFFFFFFFFu;
    r2 = r9 * r11 + r5;
    r12 = r9 * r12 + r5;
    r3 = *(uint32_t *)(((uint8_t *)(uintptr_t)r2 + 1844));
    r0 = *(uint32_t *)(((uint8_t *)(uintptr_t)r2 + 1848));
    r1 = (r3 & r10);
    { int64_t _d = (int64_t)(r3) - (r1);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r1)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    _itfN = fN; _itfZ = fZ; _itfC = fC; _itfV = fV;
    if ((fC && !fZ)) {
        r3 = 0x00001000u;
    }
    if ((!fC || fZ)) {
        r3 = 0x00000000u;
    }
    r1 = r1 + r3;
    r3 = *(uint32_t *)(((uint8_t *)(uintptr_t)r12 + 1848));
    { uint64_t _s = (uint64_t)(r1) + (r0);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r1) ^ _res) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    { int64_t _d = (int64_t)(r2) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r3)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L08007992;
L0800798a:
    r1 = 0x04006AC9u;
    r2 = r11;
L0800798e:
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08007900;
L08007992:
    r0 = ext_08004a3e(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0800798a;
L0800799a:
    r12 = r11;
    goto L080078d2;
L0800799e:
    r1 = 0x0000000Cu;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { int64_t _d = (int64_t)(r2) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000001u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r3 = r1 * r3 + r5;
    r1 = r1 * r2 + r5;
    lr_ = *(uint32_t *)(((uint8_t *)(uintptr_t)r3 + 1840));
    r10 = *(uint32_t *)(((uint8_t *)(uintptr_t)r1 + 1840));
    { int64_t _d = (int64_t)(lr_) - (r10);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((lr_) ^ (r10)) & ((lr_) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r9 = r3 + 0x00000730u;
    if ((!fC || fZ)) goto L080079e2;
L080079ba:
    *(uint32_t *)(((uint8_t *)(uintptr_t)r3 + 1840)) = (uint32_t)r10;
    r10 = *(uint32_t *)(((uint8_t *)(uintptr_t)r1 + 1848));
    r11 = *(uint32_t *)(((uint8_t *)(uintptr_t)r3 + 1848));
    *(uint32_t *)(((uint8_t *)(uintptr_t)r3 + 1848)) = (uint32_t)r10;
    r0 = *(uint32_t *)(((uint8_t *)(uintptr_t)r3 + 1844));
    r3 = *(uint32_t *)(((uint8_t *)(uintptr_t)r1 + 1844));
    *(uint32_t *)(((uint8_t *)(uintptr_t)r9 + 4)) = (uint32_t)r3;
    *(uint32_t *)(((uint8_t *)(uintptr_t)r1 + 1840)) = (uint32_t)lr_;
    *(uint32_t *)(((uint8_t *)(uintptr_t)r1 + 1848)) = (uint32_t)r11;
    *(uint32_t *)(((uint8_t *)(uintptr_t)r1 + 1844)) = (uint32_t)r0;
L080079e2:
    { uint64_t _s = (uint64_t)(r2) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r2) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
L080079e4:
    { int64_t _d = (int64_t)(r2) - (r8);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r8)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0800799e;
L080079e8:
    r8 = r8 + 0xFFFFFFFFu;
L080079ec:
    { int64_t _d = (int64_t)(r8) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (0x00000001u)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fZ && (fN == fV))) goto L08007a32;
L080079f2:
    r3 = 0x04015000u;
    r9 = *(uint8_t *)(((uint8_t *)(uintptr_t)r3 + 1824));
    r8 = r3;
    { int64_t _d = (int64_t)(r9) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r9) ^ (0x00000000u)) & ((r9) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08007a58;
L08007a00:
    r2 = *(uint32_t *)(((uint8_t *)(uintptr_t)r8 + 1820));
    r3 = *(uint32_t *)(((uint8_t *)(uintptr_t)r3 + 1828));
    { int64_t _d = (int64_t)(r3) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r2)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r2 = *(uint32_t *)(((uint8_t *)(uintptr_t)r8 + 1840));
    { int64_t _d = (int64_t)(r2) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r3)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fC) goto L08007a2c;
L08007a12:
    r1 = 0x0000000Cu;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = r1 * r6 + r8;
    r0 = *(uint32_t *)(((uint8_t *)(uintptr_t)r2 + 1840));
    r2 = *(uint32_t *)(((uint8_t *)(uintptr_t)r2 + 1844));
    r0 = r0 + r2;
    r2 = *(uint32_t *)(((uint8_t *)(uintptr_t)r8 + 1832));
    r3 = r3 + r2;
    { int64_t _d = (int64_t)(r0) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (r3)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L08007a54;
L08007a2c:
    r2 = r6;
L08007a2e:
    r1 = 0x04006AF2u;
    goto L0800798e;
L08007a32:
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L080079e4;
L08007a36:
    { int64_t _d = (int64_t)(r4) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000001u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    r0 = r1 * r2 + r5;
    r4 = r1 * r4 + r5;
    r3 = *(uint32_t *)(((uint8_t *)(uintptr_t)r0 + 1840));
    r0 = *(uint32_t *)(((uint8_t *)(uintptr_t)r0 + 1844));
    r3 = r3 + r0;
    r0 = *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 1840));
    { int64_t _d = (int64_t)(r3) - (r0);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r0)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L08007a2e;
L08007a52:
    r4 = r2;
L08007a54:
    { int64_t _d = (int64_t)(r4) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000000u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fZ && (fN == fV))) goto L08007a36;
L08007a58:
    r1 = 0x04006B16u;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_080045e0(r0, r1, r2, r3);
    r1 = 0x04006B2Cu;
    r2 = r9;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_080045e0(r0, r1, r2, r3);
    r3 = r9 + 0xFFFFFFFFu;
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = 0x00000000u;
    if ((!fC || fZ)) goto L08007bde;
L08007a78:
    r9 = 0x04018A70u;
L08007a7c:
    r3 = *(uint32_t *)(((uint8_t *)(uintptr_t)r8 + 1836));
    { int64_t _d = (int64_t)(r6) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (r3)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fC) goto L08007de8;
L08007a86:
    r3 = 0x0000000Cu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r3 * r6 + r8;
    r11 = r3 + 0x00000730u;
    r7 = *(uint32_t *)(((uint8_t *)(uintptr_t)r3 + 1848));
    r1 = *(uint32_t *)(((uint8_t *)(uintptr_t)r3 + 1844));
    r0 = r7;
    r0 = ext_08005dc6(r0, r1, r2, r3);
    r4 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08007850;
L08007aa6:
    r5 = *(uint32_t *)(((uint8_t *)(uintptr_t)r11));
    r3 = *(uint32_t *)(((uint8_t *)(uintptr_t)r8 + 1820));
    r10 = 0x00000400u;
    r5 = r5 + r3;
L08007ab4:
    r3 = *(uint32_t *)(((uint8_t *)(uintptr_t)r11 + 4));
    if (r3 == 0) goto L08007ac0;
L08007aba:
    { int64_t _d = (int64_t)(r3) - (r4);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r4)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L0800844c;
L08007ac0:
    { uint64_t _s = (uint64_t)(r6) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r6) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
    goto L08007a7c;
L08007ac4:
    r4 = 0x0000000Cu;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = r4 * r6 + r5;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 1844));
    r1 = (r2 >> 0) & 0x00000FFFu;
    r3 = sh_lsr(r2, 0x0000000Cu);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    { int64_t _d = (int64_t)(r1) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000000u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    _itfN = fN; _itfZ = fZ; _itfC = fC; _itfV = fV;
    if (!fZ) {
        r3 = r3 + 0x00000001u;
    }
    r1 = r11;
    *(uint32_t *)((_frame + 684)) = (uint32_t)r3;
    r0 = ext_080045e0(r0, r1, r2, r3);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = *(uint32_t *)(((uint8_t *)(uintptr_t)r10 + 1420));
    r12 = 0x04016A70u;
    r3 = *(uint32_t *)((_frame + 684));
    r0 = r1;
L08007af2:
    { int64_t _d = (int64_t)(r3) - (r0);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r0)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    lr_ = sh_lsl(r0, 0x0000000Cu);
    if (!fZ) goto L08007b60;
L08007afa:
    if (r1 == 0) goto L08007b00;
L08007afc:
    *(uint32_t *)(((uint8_t *)(uintptr_t)r10 + 1420)) = (uint32_t)r2;
L08007b00:
    r1 = *(uint32_t *)(((uint8_t *)(uintptr_t)r10 + 1420));
    { int64_t _d = (int64_t)(r1) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (r3)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    { int64_t _d = (int64_t)(r1) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000001u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    r3 = 0x04016A70u;
    r0 = *(uint32_t *)(((uint8_t *)(uintptr_t)r3 + (r1 << 2)));
    *(uint32_t *)((_frame + 672)) = r1;
    *(uint32_t *)((uint8_t *)((_frame + 672)) + 4) = r0;
    r1 = 0x04006BA0u;
    r3 = *(uint32_t *)(((uint8_t *)(uintptr_t)r3 + (r2 << 2)));
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_080045e0(r0, r1, r2, r3);
    { uint64_t _s = (uint64_t)(r6) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r6) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
L08007b20:
    { int64_t _d = (int64_t)(r7) - (r6);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (r6)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08007ac4;
L08007b24:
    r3 = *(uint32_t *)(((uint8_t *)(uintptr_t)r5 + 1828));
    r1 = 0x04006BF3u;
    _s[16] = r3;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = *(uint32_t *)(((uint8_t *)(uintptr_t)r5 + 1832));
    *(uint32_t *)((_frame + 740)) = (uint32_t)r3;
    r0 = ext_080045e0(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r9) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r9) ^ (0x00000002u)) & ((r9) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08007be8;
L08007b40:
    r1 = 0x04006C00u;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_080045e0(r0, r1, r2, r3);
    r1 = 0x04016688u;
    r2 = 0x00000100u;
L08007b4e:
    r0 = _s[16];
    r0 = ext_080040a4(r0, r1, r2, r3);
    r4 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08007bf0;
L08007b5c:
    r4 = 0x000000B0u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08007850;
L08007b60:
    { int64_t _d = (int64_t)(r2) - (0x00000800u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000800u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fC) goto L08007bcc;
L08007b66:
    if (r1 == 0) goto L08007b6c;
L08007b68:
    *(uint32_t *)(((uint8_t *)(uintptr_t)r10 + 1420)) = (uint32_t)r2;
L08007b6c:
    r1 = 0x04006B71u;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_080045e0(r0, r1, r2, r3);
    r4 = 0x000000A8u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08007850;
L08007bcc:
    r1 = *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 1848));
    r1 = r1 + lr_;
    *(uint32_t *)(((uint8_t *)(uintptr_t)r12 + (r2 << 2))) = (uint32_t)r1;
    { uint64_t _s = (uint64_t)(r0) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    { uint64_t _s = (uint64_t)(r2) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r2) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08007af2;
L08007bde:
    r11 = 0x04006B5Bu;
    r10 = 0x040160F8u;
    goto L08007b20;
L08007be8:
    r1 = 0x04016788u;
    r2 = 0x00000100u;
    goto L08007b4e;
L08007bf0:
    r3 = *(uint8_t *)(((uint8_t *)(uintptr_t)r8 + 1824));
    { int64_t _d = (int64_t)(r3) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000002u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = 0x04016788u;
    if (!fZ) goto L08007c2e;
L08007bfa:
    r2 = 0x00000100u;
    *(uint32_t *)((_frame + 816)) = r3;
    *(uint32_t *)((uint8_t *)((_frame + 816)) + 4) = r2;
    r1 = r3 - 0x00000100u;
    r3 = 0x00000010u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(uint32_t *)((_frame + 788)) = (uint32_t)r2;
    *(uint32_t *)((_frame + 784)) = (uint32_t)r1;
    *(uint32_t *)((_frame + 852)) = (uint32_t)r3;
    r2 = (uint32_t)(uintptr_t)(_frame + 672) + 0x000000B0u;
    r3 = 0x04009482u;
    *(uint32_t *)((_frame + 848)) = (uint32_t)r3;
    r1 = (uint32_t)(uintptr_t)(_frame + 672) + 0x00000070u;
    r0 = (uint32_t)(uintptr_t)(_frame + 672) + 0x00000090u;
    r0 = ext_08004db2(r0, r1, r2, r3);
    r4 = r0;
    if (r0 == 0) goto L08007c2e;
L08007c20:
    r1 = 0x04006C0Bu;
    r2 = r0;
L08007c24:
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_080045e0(r0, r1, r2, r3);
    r4 = 0x000000A4u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08007850;
L08007c2e:
    r1 = 0x04016788u;
    r2 = (uint32_t)(uintptr_t)(_frame + 672) + 0x00000060u;
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L08007c34:
    { int64_t _d = (int64_t)(r3) - (0x0000000Du);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x0000000Du)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08007d20;
L08007c38:
    r3 = *(uint8_t *)((_frame + 775));
    r2 = *(uint8_t *)((_frame + 774));
    r1 = 0x04006C28u;
    r3 = sh_lsl(r3, 0x00000010u);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r3 = r3 + sh_lsl(r2, 8u);
    r2 = *(uint8_t *)((_frame + 773));
    r3 = r3 + r2;
    r2 = *(uint8_t *)((_frame + 776));
    r3 = r3 + sh_lsl(r2, 24u);
    r2 = r3;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(uint32_t *)((_frame + 684)) = (uint32_t)r3;
    r0 = ext_080045e0(r0, r1, r2, r3);
    r6 = *(uint8_t *)((_frame + 768));
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { int64_t _d = (int64_t)(r6) - (0x000000E0u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x000000E0u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(uint32_t *)((_frame + 864)) = (uint32_t)r3;
    *(uint32_t *)((_frame + 856)) = (uint32_t)r3;
    if ((fC && !fZ)) goto L08007e2c;
L08007c70:
    r5 = 0x00000009u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = r5 ? r6 / r5 : 0u;
    r3 = r5 + sh_lsl(r5, 3u);
    { int64_t _d = (int64_t)(r6) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (r3)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
    r3 = 0x00000005u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r3 ? r5 / r3 : 0u;
    r7 = r3 & 0xFFu;
    r3 = r3 + sh_lsl(r3, 2u);
    { int64_t _d = (int64_t)(r5) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (r3)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    r5 = r5 & 0xFFu;
    r3 = 0x00000300u;
    r8 = r6 & 0xFFu;
    r6 = r5 + (r6 & 0xFFu);
    r6 = sh_lsl(r3, r6);
    r9 = 0x040093B0u;
    r10 = *(uint32_t *)((_frame + 769));
    r0 = (uint32_t)(uintptr_t)(_frame + 672) + 0x000000B0u;
    r6 = r6 + 0x000007C0u;
    r0 = ext_080031fc(r0, r1, r2, r3);
    r3 = *(uint32_t *)(((uint8_t *)(uintptr_t)r9));
    r1 = sh_lsl(r6, 0x00000001u);
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r0 = r9;
    r0 = ((uint32_t (*)(uint32_t, uint32_t, uint32_t, uint32_t))(uintptr_t)r3)(r0, r1, r2, r3);
    *(uint32_t *)((_frame + 856)) = (uint32_t)r0;
    if (r0 == 0) goto L08007d1c;
L08007cbc:
    r0 = r0 + 0x00000D00u;
    { int64_t _d = (int64_t)(r10) - (0x40000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r10) ^ (0x40000000u)) & ((r10) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(uint32_t *)((_frame + 860)) = (uint32_t)r0;
    *(uint32_t *)((_frame + 920)) = (uint32_t)r6;
    if (fC) goto L08007d2c;
L08007cca:
    r2 = 0x000FFFFFu;
    r3 = 0x0FFFu;
    { int64_t _d = (int64_t)(r10) - (0x00400000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r10) ^ (0x00400000u)) & ((r10) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    _itfN = fN; _itfZ = fZ; _itfC = fC; _itfV = fV;
    if (fC) {
        r3 = r2;
    }
L08007cd8:
    { int64_t _d = (int64_t)(r10) - (0x00001000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r10) ^ (0x00001000u)) & ((r10) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = r10;
    _itfN = fN; _itfZ = fZ; _itfC = fC; _itfV = fV;
    if (!fC) {
        r6 = 0x00001000u;
    }
    r10 = r3 + r6;
    r10 = (r10 & ~r3);
    r1 = *(uint32_t *)((_frame + 864));
    { int64_t _d = (int64_t)(r10) - (r6);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r10) ^ (r6)) & ((r10) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    _itfN = fN; _itfZ = fZ; _itfC = fC; _itfV = fV;
    if (!fC) {
        r10 = r6;
    }
    if (r1 == 0) goto L08007cfc;
L08007cf6:
    r3 = *(uint32_t *)((_frame + 868));
    { int64_t _d = (int64_t)(r10) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r10) ^ (r3)) & ((r10) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08007d30;
L08007cfc:
    r3 = *(uint32_t *)(((uint8_t *)(uintptr_t)r9 + 4));
    r0 = 0x040093B0u;
    r0 = ((uint32_t (*)(uint32_t, uint32_t, uint32_t, uint32_t))(uintptr_t)r3)(r0, r1, r2, r3);
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(uint32_t *)((_frame + 864)) = (uint32_t)r3;
    r0 = 0x040093B0u;
    r3 = *(uint32_t *)(((uint8_t *)(uintptr_t)r9));
    r1 = r10;
    r0 = ((uint32_t (*)(uint32_t, uint32_t, uint32_t, uint32_t))(uintptr_t)r3)(r0, r1, r2, r3);
    *(uint32_t *)((_frame + 864)) = (uint32_t)r0;
    if (r0 != 0) goto L08007d30;
L08007d16:
    r0 = (uint32_t)(uintptr_t)(_frame + 672) + 0x000000B0u;
    r0 = ext_080031fc(r0, r1, r2, r3);
L08007d1c:
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08007e2e;
L08007d20:
    r0 = *(uint8_t *)(((uint8_t *)(uintptr_t)r1));
    r1 += 1;
    *(uint8_t *)(((uint8_t *)(uintptr_t)r2)) = (uint8_t)r0;
    r2 += 1;
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    goto L08007c34;
L08007d2c:
    r3 = 0x003FFFFFu;
    goto L08007cd8;
L08007d30:
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x00000114u;
    *(uint32_t *)((_frame + 888)) = r3;
    *(uint32_t *)((uint8_t *)((_frame + 888)) + 4) = r3;
    *(uint8_t *)((_frame + 848)) = (uint8_t)r8;
    *(uint8_t *)((_frame + 849)) = (uint8_t)r5;
    r8 = r3;
    r5 = 0x00000100u;
    *(uint8_t *)((_frame + 851)) = (uint8_t)r3;
    *(uint32_t *)((_frame + 872)) = (uint32_t)r3;
    *(uint32_t *)((_frame + 924)) = (uint32_t)r3;
    r3 = 0x0000000Du;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(uint32_t *)((_frame + 692)) = r3;
    *(uint32_t *)((uint8_t *)((_frame + 692)) + 4) = r5;
    *(uint32_t *)((_frame + 916)) = (uint32_t)r2;
    r3 = 0x00000100u;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(uint32_t *)((_frame + 868)) = (uint32_t)r10;
    *(uint8_t *)((_frame + 850)) = (uint8_t)r7;
    *(uint32_t *)((_frame + 852)) = (uint32_t)r6;
    *(uint32_t *)((_frame + 728)) = (uint32_t)r2;
    *(uint32_t *)((_frame + 716)) = (uint32_t)r8;
    *(uint32_t *)((_frame + 704)) = (uint32_t)r3;
    r5 = r8;
L08007d72:
    r0 = ext_08005118(r0, r1, r2, r3);
    r3 = *(uint32_t *)((_frame + 692));
    r2 = *(uint32_t *)((uint8_t *)((_frame + 692)) + 4);
    { int64_t _d = (int64_t)(r3) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r2)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08007ed0;
L08007d80:
    r2 = *(uint32_t *)((_frame + 704));
    r3 = _s[16];
    { uint64_t _s = (uint64_t)(r3) + (r2);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r3 = 0x04015000u;
    r3 = *(uint8_t *)(((uint8_t *)(uintptr_t)r3 + 1824));
    { int64_t _d = (int64_t)(r3) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000002u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    _itfN = fN; _itfZ = fZ; _itfC = fC; _itfV = fV;
    if (fZ) {
        r1 = 0x04016688u;
    }
    if (!fZ) {
        r1 = 0x04016788u;
    }
    r2 = 0x00000100u;
    r0 = ext_080040a4(r0, r1, r2, r3);
    r4 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08007e32;
L08007da4:
    r2 = r0;
    r1 = 0x04006C68u;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_080045e0(r0, r1, r2, r3);
    r4 = 0x000000B0u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L08007db0:
    r7 = 0x040160F8u;
    r3 = *(uint8_t *)(((uint8_t *)(uintptr_t)r7 + 1324));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08008440;
L08007dbc:
    r0 = (uint32_t)(uintptr_t)(_frame + 672) + 0x000000B0u;
    r0 = ext_080031fc(r0, r1, r2, r3);
    r0 = 0x040093B0u;
    r1 = *(uint32_t *)((_frame + 864));
    r3 = *(uint32_t *)(((uint8_t *)(uintptr_t)r0 + 4));
    r0 = ((uint32_t (*)(uint32_t, uint32_t, uint32_t, uint32_t))(uintptr_t)r3)(r0, r1, r2, r3);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x04006DD4u;
    *(uint32_t *)((_frame + 864)) = (uint32_t)r0;
    r3 = r5;
    r2 = r4;
    r0 = ext_080045e0(r0, r1, r2, r3);
    if (r4 != 0) goto L08007de0;
L08007dda:
    { int64_t _d = (int64_t)(r5) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000000u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    _itfN = fN; _itfZ = fZ; _itfC = fC; _itfV = fV;
    if (!fZ) {
        r4 = 0x000000FFu;
    }
L08007de0:
    r4 = (r4 & 0x000000FFu);
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08007850;
L08007de8:
    r4 = 0x040160F8u;
    r0 = ext_08005118(r0, r1, r2, r3);
    r1 = *(uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1360));
    r0 = r4 + 0x00000534u;
    r0 = ext_08005ce8(r0, r1, r2, r3);
    r2 = r0;
    if (r0 == 0) goto L08007e10;
L08007dfe:
    r3 = *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 1360));
    *(uint32_t *)((_frame + 672)) = (uint32_t)r3;
    r1 = 0x04006E09u;
    r3 = r4 + 0x00000534u;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_080045e0(r0, r1, r2, r3);
L08007e10:
    r0 = 0x0103u;
    r0 = ext_08005d96(r0, r1, r2, r3);
    r3 = 0x04015000u;
    r0 = *(uint32_t *)(((uint8_t *)(uintptr_t)r3 + 1820));
    r1 = *(uint32_t *)(((uint8_t *)(uintptr_t)r3 + 1828));
    r3 = *(uint32_t *)(((uint8_t *)(uintptr_t)r3 + 1832));
    r1 = r1 + r3;
    { int64_t _d = (int64_t)(r1) - (r0);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (r0)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    goto L0800766c;
L08007e2c:
    r2 = 0x00000004u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L08007e2e:
    r1 = 0x04006C45u;
    goto L08007c24;
L08007e32:
    r3 = 0x04015000u;
    r3 = *(uint8_t *)(((uint8_t *)(uintptr_t)r3 + 1824));
    { int64_t _d = (int64_t)(r3) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000002u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08007eac;
L08007e3c:
    r2 = 0x04016688u;
    *(uint32_t *)((_frame + 760)) = (uint32_t)r2;
    r3 = 0x00000100u;
    *(uint32_t *)((_frame + 764)) = (uint32_t)r3;
    *(uint32_t *)((_frame + 788)) = (uint32_t)r3;
    { uint64_t _s = (uint64_t)(r2) + (r3);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r2) ^ _res) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    *(uint32_t *)((_frame + 784)) = (uint32_t)r3;
    r3 = 0x00000010u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(uint32_t *)((_frame + 820)) = (uint32_t)r3;
    r2 = (uint32_t)(uintptr_t)(_frame + 672) + 0x00000090u;
    r3 = 0x04009482u;
    *(uint32_t *)((_frame + 816)) = (uint32_t)r3;
    r1 = (uint32_t)(uintptr_t)(_frame + 672) + 0x00000058u;
    r0 = (uint32_t)(uintptr_t)(_frame + 672) + 0x00000070u;
    r0 = ext_08004db2(r0, r1, r2, r3);
    r4 = r0;
    if (r0 == 0) goto L08007eac;
L08007e62:
    r2 = r0;
    r1 = 0x04006C0Bu;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_080045e0(r0, r1, r2, r3);
    r4 = 0x000000A4u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08007db0;
L08007eac:
    r3 = *(uint32_t *)((_frame + 704));
    r2 = *(uint32_t *)((_frame + 740));
    r3 = r3 + 0x00000100u;
    { int64_t _d = (int64_t)(r2) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r3)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    _itfN = fN; _itfZ = fZ; _itfC = fC; _itfV = fV;
    if (!fC) {
        r3 = r2;
    }
    if (!fC) {
        r2 = *(uint32_t *)((_frame + 704));
    }
    if (fC) {
        r3 = 0x00000100u;
    }
    if (!fC) {
        r3 = r3 - r2;
    }
    *(uint32_t *)((_frame + 696)) = (uint32_t)r3;
    r2 = *(uint32_t *)((_frame + 696));
    r3 = *(uint32_t *)((_frame + 704));
    r3 = r3 + r2;
    *(uint32_t *)((_frame + 704)) = (uint32_t)r3;
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(uint32_t *)((_frame + 692)) = (uint32_t)r3;
L08007ed0:
    r2 = *(uint32_t *)((_frame + 692));
    r3 = *(uint32_t *)((uint8_t *)((_frame + 692)) + 4);
    { int64_t _d = (int64_t)(r3) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r2)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r2 = *(uint32_t *)((_frame + 684));
    *(uint32_t *)((_frame + 708)) = (uint32_t)r3;
    r3 = 0x00001000u - r8;
    { int64_t _d = (int64_t)(r3) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r2)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(uint32_t *)((_frame + 688)) = (uint32_t)r3;
    _itfN = fN; _itfZ = fZ; _itfC = fC; _itfV = fV;
    if ((fC && !fZ)) {
        r3 = r2;
    }
    if ((fC && !fZ)) {
        *(uint32_t *)((_frame + 688)) = (uint32_t)r3;
    }
    if ((!fC || fZ)) {
        r3 = 0x00000000u;
    }
    if ((fC && !fZ)) {
        r3 = 0x00000001u;
    }
    *(uint32_t *)((_frame + 744)) = (uint32_t)r3;
    r3 = 0x04018A70u;
    r2 = *(uint32_t *)((_frame + 692));
    r3 = r3 + r8;
    *(uint32_t *)((_frame + 736)) = (uint32_t)r3;
    r3 = 0x04016788u;
    r3 = r3 + r2;
    *(uint32_t *)((_frame + 720)) = (uint32_t)r3;
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(uint32_t *)((_frame + 700)) = (uint32_t)r3;
    *(uint32_t *)((_frame + 724)) = (uint32_t)r3;
L08007f02:
    r10 = *(uint32_t *)((_frame + 868));
    r3 = *(uint32_t *)((uint8_t *)((_frame + 868)) + 4);
    { int64_t _d = (int64_t)(r3) - (r10);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r10)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    _itfN = fN; _itfZ = fZ; _itfC = fC; _itfV = fV;
    if (fZ) {
        r3 = 0x00000000u;
    }
    if (fZ) {
        *(uint32_t *)((_frame + 872)) = (uint32_t)r3;
    }
    r3 = *(uint32_t *)((_frame + 872));
    r2 = *(uint32_t *)((_frame + 688));
    *(uint32_t *)((_frame + 712)) = (uint32_t)r3;
    r3 = r10 - r3;
    { int64_t _d = (int64_t)(r3) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r2)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    _itfN = fN; _itfZ = fZ; _itfC = fC; _itfV = fV;
    if (fC) {
        r3 = *(uint32_t *)((_frame + 712));
    }
    if (fC) {
        r10 = r3 + r2;
    }
    r2 = *(uint32_t *)((_frame + 916));
    _itfN = fN; _itfZ = fZ; _itfC = fC; _itfV = fV;
    if (fC) {
        r3 = *(uint32_t *)((_frame + 744));
    }
    if (!fC) {
        r3 = 0x00000000u;
    }
    { int64_t _d = (int64_t)(r2) - (0x00000112u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000112u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(uint32_t *)((_frame + 732)) = (uint32_t)r3;
    if ((!fC || fZ)) goto L0800807a;
L08007f34:
    { int64_t _d = (int64_t)(r2) - (0x00000114u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000114u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L0800804c;
L08007f3c:
    r3 = *(uint32_t *)((_frame + 924));
    r7 = *(uint32_t *)((_frame + 708));
    r5 = *(uint32_t *)((_frame + 720));
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 672) + 0x00000100u;
L08007f46:
    r6 = *(uint32_t *)((_frame + 708));
    { int64_t _d = (int64_t)(r6) - (r7);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (r7)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
    { int64_t _d = (int64_t)(r7) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000000u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0800805e;
L08007f50:
    if (r1 == 0) goto L08007f54;
L08007f52:
    *(uint32_t *)((_frame + 924)) = (uint32_t)r3;
L08007f54:
    r3 = *(uint32_t *)((_frame + 924));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L080080f0;
L08007f5c:
    r1 = *(uint8_t *)((_frame + 928));
    { int64_t _d = (int64_t)(r1) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000000u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L080081da;
L08007f66:
    { int64_t _d = (int64_t)(r3) - (0x00000004u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000004u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L080080f0;
L08007f6c:
    r1 = *(uint32_t *)((_frame + 888));
    r3 = *(uint32_t *)((uint8_t *)((_frame + 888)) + 4);
    r0 = *(uint32_t *)((_frame + 929));
    r3 = (r3 | r1);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = __builtin_bswap32(r0);
    *(uint32_t *)((_frame + 884)) = (uint32_t)r0;
    if (!fZ) goto L08007f84;
L08007f7c:
    r1 = 0xBFFFFBFFu;
    { int64_t _d = (int64_t)(r0) - (r1);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (r1)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L080081da;
L08007f84:
    r3 = 0xFFFFFFFFu;
    *(uint32_t *)((_frame + 880)) = (uint32_t)r3;
    { int64_t _d = (int64_t)(r2) - (0x00000114u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000114u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = 0x00000000u;
    *(uint32_t *)((_frame + 924)) = (uint32_t)r3;
    if (!fC) goto L08007fc2;
L08007f96:
    r2 = *(uint8_t *)((_frame + 848));
    r1 = *(uint8_t *)((_frame + 849));
    r1 = r1 + r2;
    r2 = 0x00000300u;
    r2 = sh_lsl(r2, r1);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r1 = *(uint32_t *)((_frame + 856));
    r2 = r2 + 0x000007C0u;
    r0 = 0x00000400u;
L08007fb0:
    { int64_t _d = (int64_t)(r2) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r3)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L08008072;
L08007fb4:
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(uint32_t *)((_frame + 904)) = r3;
    *(uint32_t *)((uint8_t *)((_frame + 904)) + 4) = r3;
    *(uint32_t *)((_frame + 896)) = r3;
    *(uint32_t *)((uint8_t *)((_frame + 896)) + 4) = r3;
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(uint32_t *)((_frame + 912)) = (uint32_t)r3;
L08007fc2:
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(uint32_t *)((_frame + 916)) = (uint32_t)r3;
L08007fc6:
    r0 = *(uint32_t *)((_frame + 916));
    { int64_t _d = (int64_t)(r0) - (0x00000112u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000112u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08008088;
L08007fce:
    r3 = *(uint32_t *)((_frame + 884));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    _itfN = fN; _itfZ = fZ; _itfC = fC; _itfV = fV;
    if (!fZ) {
        r7 = 0x00000000u;
    }
    if (fZ) {
        r7 = 0x00000001u;
    }
    if (!fZ) {
        r5 = 0x00000001u;
    }
    if (fZ) {
        r5 = 0x00000000u;
    }
L08007fdc:
    r3 = *(uint32_t *)((_frame + 720));
    r1 = *(uint32_t *)((_frame + 864));
    r0 = *(uint32_t *)((_frame + 736));
    r3 = r3 + r6;
    *(uint32_t *)((_frame + 720)) = (uint32_t)r3;
    r3 = *(uint32_t *)((_frame + 708));
    { int64_t _d = (int64_t)(r3) - (r6);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r6)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    *(uint32_t *)((_frame + 708)) = (uint32_t)r3;
    r3 = *(uint32_t *)((_frame + 724));
    r3 = r3 + r6;
    *(uint32_t *)((_frame + 724)) = (uint32_t)r3;
    r6 = *(uint32_t *)((_frame + 872));
    r3 = *(uint32_t *)((_frame + 712));
    r9 = r6 - r3;
    r1 = r1 + r3;
    r2 = r9;
    r0 = ext_08008b1c(r0, r1, r2, r3);
    r3 = *(uint32_t *)((_frame + 736));
    r3 = r3 + r9;
    *(uint32_t *)((_frame + 736)) = (uint32_t)r3;
    r3 = *(uint32_t *)((_frame + 712));
    { int64_t _d = (int64_t)(r3) - (r6);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r6)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
    r3 = *(uint32_t *)((_frame + 688));
    r3 = r3 + r6;
    *(uint32_t *)((_frame + 688)) = (uint32_t)r3;
    r3 = *(uint32_t *)((_frame + 700));
    r3 = r3 + r9;
    *(uint32_t *)((_frame + 700)) = (uint32_t)r3;
    { int64_t _d = (int64_t)(r5) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000000u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0800829c;
L0800801e:
    { int64_t _d = (int64_t)(r9) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r9) ^ (0x00000000u)) & ((r9) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0800802c;
L08008024:
    r3 = *(uint32_t *)((_frame + 688));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08007f02;
L0800802c:
    r3 = *(uint32_t *)((_frame + 724));
    r2 = *(uint32_t *)((_frame + 700));
    r0 = (r3 | r2);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L080082ac;
L08008038:
    { int64_t _d = (int64_t)(r7) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000001u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08007db0;
L0800803e:
    r1 = 0x04006CAFu;
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = r7;
    r0 = ext_080045e0(r0, r1, r2, r3);
    r5 = 0x00000001u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08007db0;
L0800804c:
    r3 = 0x01FFu;
    r6 = 0x00000000u;
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { int64_t _d = (int64_t)(r2) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r3)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = r6;
    if (fZ) goto L080081a6;
L0800805a:
    r5 = 0x00000001u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08007fdc;
L0800805e:
    { int64_t _d = (int64_t)(r3) - (0x00000004u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000004u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L08007f50;
L08008064:
    r1 = *(uint8_t *)(((uint8_t *)(uintptr_t)r5));
    r5 += 1;
    *(uint8_t *)(((uint8_t *)(uintptr_t)r0 + r3)) = (uint8_t)r1;
    { int64_t _d = (int64_t)(r7) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000001u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = _res;
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08007f46;
L08008072:
    *(uint16_t *)(((uint8_t *)(uintptr_t)r1 + (r3 << 1))) = (uint16_t)r0;
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    goto L08007fb0;
L0800807a:
    r7 = *(uint32_t *)((_frame + 708));
    r5 = *(uint32_t *)((_frame + 720));
    r6 = 0x00000000u;
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08007fc6;
L08008082:
    { int64_t _d = (int64_t)(r7) - (r5);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (r5)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = _res;
L08008084:
    r5 = r1;
    goto L08007fc6;
L08008088:
    if (r0 == 0) goto L08008096;
L0800808a:
    r2 = *(uint32_t *)((_frame + 872));
    r3 = r10 - r2;
    { int64_t _d = (int64_t)(r0) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (r3)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L080080f6;
L08008094:
    if (r3 != 0) goto L080080f8;
L08008096:
    r3 = *(uint32_t *)((_frame + 872));
    { int64_t _d = (int64_t)(r10) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r10) ^ (r3)) & ((r10) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L08008140;
L0800809c:
    r3 = *(uint32_t *)((_frame + 916));
    r0 = *(uint32_t *)((_frame + 884));
    r0 = (r0 | r3);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08008294;
L080080a6:
    r2 = *(uint32_t *)((_frame + 732));
    { int64_t _d = (int64_t)(r2) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000000u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08008298;
L080080ae:
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08008174;
L080080b2:
    r11 = 0x00000001u;
L080080b6:
    r9 = *(uint32_t *)((_frame + 924));
    { int64_t _d = (int64_t)(r9) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r9) ^ (0x00000000u)) & ((r9) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0800821e;
L080080c2:
    { int64_t _d = (int64_t)(r7) - (0x00000013u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000013u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L080080cc;
L080080c6:
    { int64_t _d = (int64_t)(r11) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r11) ^ (0x00000000u)) & ((r11) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L080081aa;
L080080cc:
    r9 = r5 + r7;
    r2 = (uint32_t)(uintptr_t)(_frame + 672) + 0x00000090u;
    r1 = r5;
    r0 = (uint32_t)(uintptr_t)(_frame + 672) + 0x000000B0u;
    *(uint32_t *)((_frame + 816)) = (uint32_t)r9;
    r0 = ext_080032fc(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08008150;
L080080e2:
    { int64_t _d = (int64_t)(r7) - (0x00000013u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000013u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L0800819e;
L080080e6:
    r6 = r6 + r7;
    *(uint32_t *)((_frame + 924)) = (uint32_t)r7;
    r3 = (uint32_t)(uintptr_t)(_frame + 672) + 0x00000100u;
L080080ec:
    { int64_t _d = (int64_t)(r5) - (r9);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (r9)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08008146;
L080080f0:
    r7 = 0x00000003u;
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L080080f2:
    r5 = 0x00000000u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08007fdc;
L080080f6:
    r3 = r0;
L080080f8:
    r12 = *(uint32_t *)((_frame + 888));
    r1 = *(uint32_t *)((uint8_t *)((_frame + 888)) + 4);
    if (r1 != 0) goto L0800810a;
L080080fe:
    r1 = *(uint32_t *)((_frame + 852));
    lr_ = r1 - r12;
    { int64_t _d = (int64_t)(lr_) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((lr_) ^ (r3)) & ((lr_) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    _itfN = fN; _itfZ = fZ; _itfC = fC; _itfV = fV;
    if ((!fC || fZ)) {
        *(uint32_t *)((_frame + 892)) = (uint32_t)r1;
    }
L0800810a:
    { int64_t _d = (int64_t)(r0) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (r3)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r1 = r3 + r12;
    *(uint32_t *)((_frame + 916)) = (uint32_t)r0;
    r12 = *(uint32_t *)((_frame + 896));
    r0 = *(uint32_t *)((_frame + 864));
    r9 = *(uint32_t *)((_frame + 868));
    *(uint32_t *)((_frame + 888)) = (uint32_t)r1;
    r3 = r3 + r2;
L08008120:
    r1 = r2 - r12;
    { int64_t _d = (int64_t)(r12) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r12) ^ (r2)) & ((r12) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    _itfN = fN; _itfZ = fZ; _itfC = fC; _itfV = fV;
    if ((fC && !fZ)) {
        lr_ = r9;
    }
    if ((!fC || fZ)) {
        lr_ = 0x00000000u;
    }
    r1 = r1 + r0;
    r1 = *(uint8_t *)(((uint8_t *)(uintptr_t)r1 + lr_));
    *(uint8_t *)(((uint8_t *)(uintptr_t)r0 + r2)) = (uint8_t)r1;
    { uint64_t _s = (uint64_t)(r2) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r2) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    { int64_t _d = (int64_t)(r3) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r2)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08008120;
L0800813c:
    *(uint32_t *)((_frame + 872)) = (uint32_t)r3;
    goto L08008096;
L08008140:
    r11 = 0x00000000u;
    goto L080080b6;
L08008146:
    r2 = *(uint8_t *)(((uint8_t *)(uintptr_t)r5));
    r5 += 1;
    *(uint8_t *)(((uint8_t *)(uintptr_t)r3)) = (uint8_t)r2;
    r3 += 1;
    goto L080080ec;
L08008150:
    r3 = *(uint32_t *)((_frame + 816));
    r9 = r3 - r5;
    { int64_t _d = (int64_t)(r9) - (0x00000014u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r9) ^ (0x00000014u)) & ((r9) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L0800819e;
L0800815c:
    { int64_t _d = (int64_t)(r11) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r11) ^ (0x00000000u)) & ((r11) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08008182;
L08008162:
    { int64_t _d = (int64_t)(r0) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000002u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08008182;
L08008166:
    r6 = r6 + r9;
    *(uint32_t *)((_frame + 924)) = (uint32_t)r9;
    r3 = (uint32_t)(uintptr_t)(_frame + 672) + 0x00000100u;
    r9 = r9 + r5;
L08008170:
    { int64_t _d = (int64_t)(r9) - (r5);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r9) ^ (r5)) & ((r9) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08008178;
L08008174:
    r7 = 0x00000002u;
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0800805a;
L08008178:
    r2 = *(uint8_t *)(((uint8_t *)(uintptr_t)r5));
    r5 += 1;
    *(uint8_t *)(((uint8_t *)(uintptr_t)r3)) = (uint8_t)r2;
    r3 += 1;
    goto L08008170;
L08008182:
    r2 = r5;
L08008184:
    r1 = r10;
    r0 = (uint32_t)(uintptr_t)(_frame + 672) + 0x000000B0u;
    *(uint32_t *)((_frame + 876)) = (uint32_t)r5;
    r0 = ext_08003720(r0, r1, r2, r3);
    r1 = *(uint32_t *)((_frame + 876));
    { int64_t _d = (int64_t)(r9) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r9) ^ (0x00000000u)) & ((r9) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = r1 - r5;
    if ((fN == fV)) goto L080081c8;
L0800819a:
    { int64_t _d = (int64_t)(r7) - (r5);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (r5)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fC) goto L080081cc;
L0800819e:
    r3 = 0x01FFu;
    *(uint32_t *)((_frame + 916)) = (uint32_t)r3;
    r7 = 0x00000000u;
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L080081a6:
    r5 = 0x0000000Bu;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08007fdc;
L080081aa:
    r2 = r7 - 0x00000014u;
    r2 = r2 + r5;
    r9 = 0xFFFFFFFFu;
    goto L08008184;
L080081c8:
    { int64_t _d = (int64_t)(r5) - (r9);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (r9)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0800819e;
L080081cc:
    r6 = r6 + r5;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08008082;
L080081d4:
    r3 = 0x00000200u;
    *(uint32_t *)((_frame + 916)) = (uint32_t)r3;
L080081da:
    r7 = 0x00000000u;
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0800805a;
L080081de:
    r9 = r9 + 0x00000001u;
    r1 = (uint32_t)(uintptr_t)(_frame + 672) + 0x000000FFu;
    r2 = *(uint8_t *)(((uint8_t *)(uintptr_t)r5 + r3));
    *(uint8_t *)(((uint8_t *)(uintptr_t)r1 + r9)) = (uint8_t)r2;
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
L080081ee:
    { int64_t _d = (int64_t)(r9) - (0x00000013u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r9) ^ (0x00000013u)) & ((r9) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L08008222;
L080081f4:
    { int64_t _d = (int64_t)(r3) - (r7);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r7)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L080081de;
L080081f8:
    r1 = (uint32_t)(uintptr_t)(_frame + 672) + 0x00000100u;
    r2 = r1 + r9;
    *(uint32_t *)((_frame + 816)) = (uint32_t)r2;
    r0 = (uint32_t)(uintptr_t)(_frame + 672) + 0x000000B0u;
    r2 = (uint32_t)(uintptr_t)(_frame + 672) + 0x00000090u;
    *(uint32_t *)((_frame + 748)) = (uint32_t)r3;
    r0 = ext_080032fc(r0, r1, r2, r3);
    r3 = *(uint32_t *)((_frame + 748));
    r1 = (uint32_t)(uintptr_t)(_frame + 672) + 0x00000100u;
    if (r0 != 0) goto L0800826e;
L08008210:
    { int64_t _d = (int64_t)(r9) - (0x00000013u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r9) ^ (0x00000013u)) & ((r9) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L0800819e;
L08008216:
    *(uint32_t *)((_frame + 924)) = (uint32_t)r9;
    r6 = r6 + r3;
    goto L080080f0;
L0800821e:
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L080081ee;
L08008222:
    { int64_t _d = (int64_t)(r11) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r11) ^ (0x00000000u)) & ((r11) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L080081f8;
L08008228:
    r9 = 0xFFFFFFFFu;
L0800822c:
    r11 = (uint32_t)(uintptr_t)(_frame + 672) + 0x00000100u;
    r2 = r11;
    r1 = r10;
    r0 = (uint32_t)(uintptr_t)(_frame + 672) + 0x000000B0u;
    *(uint32_t *)((_frame + 876)) = (uint32_t)r11;
    r0 = ext_08003720(r0, r1, r2, r3);
    r2 = *(uint32_t *)((_frame + 876));
    r3 = *(uint32_t *)((_frame + 924));
    { int64_t _d = (int64_t)(r9) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r9) ^ (0x00000000u)) & ((r9) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = r2 - r11;
    if ((fN == fV)) goto L0800828e;
L0800824c:
    { int64_t _d = (int64_t)(r2) - (0x00000014u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000014u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L0800819e;
L08008250:
    { int64_t _d = (int64_t)(r2) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r3)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fC) goto L0800819e;
L08008254:
    r12 = r2 - r3;
    { int64_t _d = (int64_t)(r3) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r2)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r5 + r12;
    r7 = r7 + r2;
    r6 = r6 + r12;
    *(uint32_t *)((_frame + 924)) = (uint32_t)r3;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08008084;
L0800826c:
    goto L080081d4;
L0800826e:
    r3 = *(uint32_t *)((_frame + 816));
    r9 = r3 - r1;
    r3 = *(uint32_t *)((_frame + 924));
    { int64_t _d = (int64_t)(r3) - (r9);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r9)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L0800819e;
L0800827a:
    { int64_t _d = (int64_t)(r11) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r11) ^ (0x00000000u)) & ((r11) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0800822c;
L08008280:
    { int64_t _d = (int64_t)(r0) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000002u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0800822c;
L08008284:
    r6 = r6 + r9;
    { int64_t _d = (int64_t)(r6) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (r3)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
    *(uint32_t *)((_frame + 924)) = (uint32_t)r9;
    goto L08008174;
L0800828e:
    { int64_t _d = (int64_t)(r2) - (r9);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r9)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08008254;
L08008292:
    goto L0800819e;
L08008294:
    r7 = 0x00000004u;
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L080080f2;
L08008298:
    r7 = 0x00000002u;
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L080080f2;
L0800829c:
    r1 = 0x04006C8Au;
    r2 = r5;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_080045e0(r0, r1, r2, r3);
    r4 = 0x000000A6u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08007850;
L080082ac:
    r3 = *(uint32_t *)((_frame + 692));
    r2 = *(uint32_t *)((_frame + 724));
    r3 = r3 + r2;
    *(uint32_t *)((_frame + 692)) = (uint32_t)r3;
    r3 = *(uint32_t *)((_frame + 700));
    r2 = *(uint32_t *)((_frame + 700));
    r8 = r8 + r3;
    r3 = *(uint32_t *)((_frame + 684));
    { int64_t _d = (int64_t)(r8) - (0x00001000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (0x00001000u)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r3 - r2;
    *(uint32_t *)((_frame + 684)) = (uint32_t)r3;
    if (!fZ) goto L080082fa;
L080082c8:
    r3 = 0x04016A70u;
    r2 = *(uint32_t *)((_frame + 716));
    r7 = *(uint32_t *)(((uint8_t *)(uintptr_t)r3 + (r2 << 2)));
    r3 = 0x040160F8u;
    r6 = *(uint8_t *)(((uint8_t *)(uintptr_t)r3 + 1936));
    { int64_t _d = (int64_t)(r6) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000000u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08008368;
L080082da:
    r3 = *(uint32_t *)((_frame + 728));
    r8 = 0x04018A70u;
    r9 = 0x04006D10u;
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    *(uint32_t *)((_frame + 728)) = (uint32_t)r3;
    r6 = 0x00000000u;
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L080082ea:
    { int64_t _d = (int64_t)(r6) - (0x00001000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00001000u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0800836e;
L080082f0:
    r3 = *(uint32_t *)((_frame + 716));
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    *(uint32_t *)((_frame + 716)) = (uint32_t)r3;
    r8 = 0x00000000u;
L080082fa:
    r3 = *(uint32_t *)((_frame + 684));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08007d72;
L08008302:
    r1 = 0x04006D37u;
    r0 = r3;
    r0 = ext_080045e0(r0, r1, r2, r3);
    goto L08007db0;
L0800830c:
    r3 = 0x04015000u;
    r3 = r10 * r6 + r3;
    r9 = *(uint32_t *)(((uint8_t *)(uintptr_t)r3 + 1848));
    r8 = *(uint32_t *)(((uint8_t *)(uintptr_t)r3 + 1844));
L0800831a:
    { int64_t _d = (int64_t)(r8) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (0x00000000u)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08008336;
L08008320:
    { uint64_t _s = (uint64_t)(r6) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r6) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
L08008322:
    r3 = 0x04015000u;
    r3 = *(uint32_t *)(((uint8_t *)(uintptr_t)r3 + 1836));
    { int64_t _d = (int64_t)(r6) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (r3)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fC) goto L0800830c;
L0800832c:
    r3 = 0x040160F8u;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(uint8_t *)(((uint8_t *)(uintptr_t)r3 + 1936)) = (uint8_t)r2;
    goto L080082da;
L08008336:
    { int64_t _d = (int64_t)(r8) - (0x00040000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (0x00040000u)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r11 = r8;
    _itfN = fN; _itfZ = fZ; _itfC = fC; _itfV = fV;
    if (fC) {
        r11 = 0x00040000u;
    }
    r0 = r9;
    r1 = r11;
    r0 = ext_08005dc6(r0, r1, r2, r3);
    r9 = r9 + r11;
    r8 = r8 - r11;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0800831a;
L08008354:
    *(uint32_t *)((_frame + 672)) = (uint32_t)r0;
    r2 = *(uint32_t *)((_frame + 716));
    r1 = 0x04006CD8u;
    r3 = r7;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_080045e0(r0, r1, r2, r3);
    r4 = 0x000000A3u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08007850;
L08008368:
    r10 = 0x0000000Cu;
    goto L08008322;
L0800836e:
    r10 = r7 + r6;
    r2 = 0x00000100u;
    r1 = r8 + r6;
    r0 = r10;
    r0 = ext_080053bc(r0, r1, r2, r3);
    r4 = r0;
    if (r0 == 0) goto L08008394;
L08008384:
    r2 = r0;
    *(uint32_t *)((_frame + 672)) = r6;
    *(uint32_t *)((uint8_t *)((_frame + 672)) + 4) = r10;
    r3 = *(uint32_t *)((_frame + 728));
    r1 = r9;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_080045e0(r0, r1, r2, r3);
L08008394:
    r6 = r6 + 0x00000100u;
    goto L080082ea;
L0800839a:
    r0 = *(uint32_t *)(((uint8_t *)(uintptr_t)r7 + 1328));
    r2 = 0x00000020u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r8;
    r0 = r0 + sh_lsl(r6, 5u);
    r0 = ext_080040a4(r0, r1, r2, r3);
    r2 = 0x00000020u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r9;
    r0 = r8;
    r0 = ext_08008b00(r0, r1, r2, r3);
    if (r0 == 0) goto L080083f6;
L080083b6:
    r2 = r6;
    r1 = 0x04006D91u;
    r6 = 0x04006DB2u;
    r0 = r4;
    r0 = ext_080045e0(r0, r1, r2, r3);
L080083c2:
    { int64_t _d = (int64_t)(r4) - (0x00000020u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000020u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L080083d2;
L080083c6:
    r6 = 0x04006DC3u;
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L080083ca:
    { int64_t _d = (int64_t)(r4) - (0x00000020u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000020u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L080083e4;
L080083ce:
    r4 = 0x000000A5u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08007dbc;
L080083d2:
    r3 = *(uint32_t *)(((uint8_t *)(uintptr_t)r9 + r4));
    r2 = r4;
    r1 = r6;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_080045e0(r0, r1, r2, r3);
    { uint64_t _s = (uint64_t)(r4) + (0x00000004u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000004u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    goto L080083c2;
L080083e4:
    r3 = *(uint32_t *)(((uint8_t *)(uintptr_t)r8 + r4));
    r2 = r4;
    r1 = r6;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_080045e0(r0, r1, r2, r3);
    { uint64_t _s = (uint64_t)(r4) + (0x00000004u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000004u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    goto L080083ca;
L080083f6:
    { uint64_t _s = (uint64_t)(r6) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r6) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
L080083f8:
    r3 = *(uint32_t *)(((uint8_t *)(uintptr_t)r10 + 1836));
    { int64_t _d = (int64_t)(r6) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (r3)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fC) goto L08007dbc;
L08008402:
    r2 = 0x00000020u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r9 = (uint32_t)(uintptr_t)(_frame + 672) + 0x00000090u;
    r0 = r8;
    r0 = ext_08008b38(r0, r1, r2, r3);
    r2 = 0x00000020u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r9;
    r0 = ext_08008b38(r0, r1, r2, r3);
    r3 = 0x0000000Cu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r3 * r6 + r10;
    r0 = r9;
    r2 = *(uint32_t *)(((uint8_t *)(uintptr_t)r3 + 1844));
    r1 = *(uint32_t *)(((uint8_t *)(uintptr_t)r3 + 1848));
    r0 = ext_08004fe8(r0, r1, r2, r3);
    r4 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0800839a;
L08008434:
    r2 = r0;
    r1 = 0x04006D75u;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_080045e0(r0, r1, r2, r3);
    goto L08007dbc;
L08008440:
    r10 = 0x04015000u;
    r6 = 0x00000000u;
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r8 = (uint32_t)(uintptr_t)(_frame + 672) + 0x00000070u;
    goto L080083f8;
L0800844c:
    { int64_t _d = (int64_t)(r3) - (r4);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r4)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    { int64_t _d = (int64_t)(r3) - (0x00000400u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000400u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    _itfN = fN; _itfZ = fZ; _itfC = fC; _itfV = fV;
    if (!fC) {
        r10 = r3;
    }
    r2 = r10;
    r1 = r9;
    r0 = r5;
    r0 = ext_080040a4(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08007b5c;
L08008466:
    r2 = r10;
    r1 = r9;
    r0 = r7;
    r0 = ext_080053bc(r0, r1, r2, r3);
    if (r0 != 0) goto L0800847c;
L08008472:
    r4 = r4 + r10;
    r5 = r5 + r10;
    r7 = r7 + r10;
    goto L08007ab4;
L0800847c:
    r4 = 0x000000B1u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08007850;
    return r0;
}

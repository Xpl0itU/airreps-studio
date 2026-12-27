/*
 * fn_082d7d80 — S865 CM4 image, flash 0x082D7D80, 2066 bytes.
 * GENERATED candidate (tools/gen_band.py, sim backend) from
 * the original:
 *   0x082d7d80  push.w {r4, r5, r6, r7, r8, sb, sl, lr}
 *   0x082d7d84  ldr r5, [pc, #0x250]
 *   0x082d7d86  ldrb.w r3, [r5, #0x20]
 *   0x082d7d8a  sub sp, #0x28
 *   0x082d7d8c  cmp r3, #0xa
 *   0x082d7d8e  bhi #0x82d7dd6
 *   0x082d7d90  tbh [pc, r3, lsl #1]
 *   0x082d7daa  bl #0x82d7d00
 *   0x082d7dae  cbz r0, #0x82d7dd2
 *   0x082d7db0  ldr r3, [pc, #0x228]
 *   0x082d7db2  ldr.w r3, [r3, #0x614]
 *   0x082d7db6  and r3, r3, #0xf
 *   0x082d7dba  cmp r3, #7
 *   0x082d7dbc  bne #0x82d7ddc
 *   0x082d7dbe  ldr r3, [pc, #0x220]
 *   0x082d7dc0  ldrb.w r2, [r3, #0x5e9]
 *   0x082d7dc4  cbz r2, #0x82d7de8
 *   0x082d7dc6  movs r2, #0
 *   0x082d7dc8  strb.w r2, [r3, #0x5e8]
 *   0x082d7dcc  movs r3, #4
 *   0x082d7dce  strb.w r3, [r5, #0x20]
 *   0x082d7dd2  bl #0x82d7d80
 *   0x082d7dd6  add sp, #0x28
 *   0x082d7dd8  pop.w {r4, r5, r6, r7, r8, sb, sl, pc}
 *   0x082d7ddc  cmp r3, #6
 *   0x082d7dde  ittt ls
 *   0x082d7de0  ldr r3, [pc, #0x1fc]
 *   0x082d7de2  movs r2, #1
 *   0x082d7de4  strb.w r2, [r3, #0x5e8]
 *   0x082d7de8  movs r3, #1
 *   0x082d7dea  b #0x82d7dce
 *   0x082d7dec  ldr r3, [pc, #0x1ec]
 *   0x082d7dee  ldr r7, [pc, #0x1f0]
 *   0x082d7df0  ldr.w r6, [r3, #0x614]
 *   0x082d7df4  bl #0x8309670
 *   0x082d7df8  and r6, r6, #0xf
 *   0x082d7dfc  str.w r0, [r7, #0x5cc]
 *   0x082d7e00  mov r1, r6
 *   0x082d7e02  mov sl, r0
 *   0x082d7e04  addw r0, r7, #0x5c4
 *   0x082d7e08  bl #0x8309520
 *   0x082d7e0c  addw r0, r7, #0x5c4
 *   0x082d7e10  bl #0x830a180
 *   0x082d7e14  mov r4, r0
 *   0x082d7e16  cbz r0, #0x82d7e30
 *   0x082d7e18  ldrb.w r3, [r7, #0x5d2]
 *   0x082d7e1c  lsls r0, r3, #0x1b
 *   0x082d7e1e  ubfx r4, r3, #4, #1
 *   0x082d7e22  bmi #0x82d7e28
 *   0x082d7e24  cmp r6, #8
 *   0x082d7e26  bne #0x82d7e30
 *   0x082d7e28  ldrb.w r4, [r7, #0x5d2]
 *   0x082d7e2c  and r4, r4, #1
 *   0x082d7e30  and r8, r4, #0xff
 *   0x082d7e34  cmp r4, #0
 *   0x082d7e36  beq.w #0x82d7fd2
 *   0x082d7e3a  ldrb.w r2, [r7, #0x5d2]
 *   0x082d7e3e  ldrb.w r3, [r7, #0x532]
 *   0x082d7e42  lsls r1, r2, #0x1e
 *   0x082d7e44  bpl.w #0x82d7f50
 *   0x082d7e48  cmp r3, #1
 *   0x082d7e4a  movw r3, #0x1a7c
 *   0x082d7e4e  ldrb.w sb, [sl, #9]
 *   0x082d7e52  ldrb r3, [r7, r3]
 *   0x082d7e54  it eq
 *   0x082d7e56  strb.w sb, [r7, #0x5c6]
 *   0x082d7e5a  sxtb r4, r4
 *   0x082d7e5c  cmp r3, #0
 *   0x082d7e5e  beq #0x82d7f00
 *   0x082d7e60  lsls r0, r2, #0x1c
 *   0x082d7e62  bpl #0x82d7f00
 *   0x082d7e64  ldrh.w r3, [r7, #0x5d0]
 *   0x082d7e68  movw r2, #0x401
 *   0x082d7e6c  tst r2, r3
 *   0x082d7e6e  ite ne
 *   0x082d7e70  mov r8, r4
 *   0x082d7e72  mov.w r8, #0
 *   0x082d7e76  cmp.w r8, #0
 *   0x082d7e7a  ldr r0, [pc, #0x168]
 *   0x082d7e7c  ite ne
 *   0x082d7e7e  movs r4, #0xff
 *   0x082d7e80  movs r4, #4
 *   0x082d7e82  bl #0x8309ca0
 *   0x082d7e86  cbz r0, #0x82d7e94
 *   0x082d7e88  ldr r0, [pc, #0x158]
 *   0x082d7e8a  bl #0x83097a0
 *   0x082d7e8e  subs r0, #0
 *   0x082d7e90  it ne
 *   0x082d7e92  movs r0, #1
 *   0x082d7e94  and.w r2, r0, r8
 *   0x082d7e98  cmp r4, #0xff
 *   0x082d7e9a  mov r8, r2
 *   0x082d7e9c  bne #0x82d7ea4
 *   0x082d7e9e  cmp r2, #0
 *   0x082d7ea0  it eq
 *   0x082d7ea2  movs r4, #0
 *   0x082d7ea4  cmp r6, #8
 *   0x082d7ea6  bne #0x82d7ee0
 *   0x082d7ea8  cmp.w sb, #0xff
 *   0x082d7eac  beq #0x82d7ee0
 *   0x082d7eae  ldrb.w r3, [r7, #0x5d2]
 *   0x082d7eb2  lsls r3, r3, #0x1c
 *   0x082d7eb4  bpl #0x82d7ee0
 *   0x082d7eb6  ldr.w r3, [r7, #0x5a8]
 *   0x082d7eba  ldr.w r1, [r7, #0x5d9]
 *   0x082d7ebe  ldr r0, [r3, #0x14]
 *   0x082d7ec0  cmp r0, r1
 *   0x082d7ec2  bne #0x82d7f4a
 *   0x082d7ec4  ldrh.w r8, [r3, #0x18]
 *   0x082d7ec8  ldrh.w r3, [r7, #0x5dd]
 *   0x082d7ecc  sub.w ip, r8, r3
 *   0x082d7ed0  rsbs.w r8, ip, #0
 *   0x082d7ed4  adc.w r8, r8, ip
 *   0x082d7ed8  eor r8, r8, #1
 *   0x082d7edc  and.w r8, r2, r8
 *   0x082d7ee0  cmp r4, #0xff
 *   0x082d7ee2  bne #0x82d7f6e
 *   0x082d7ee4  cmp.w r8, #0
 *   0x082d7ee8  bne #0x82d7f74
 *   0x082d7eea  movs r4, #4
 *   0x082d7eec  ldr r3, [pc, #0xf8]
 *   0x082d7eee  ldrh.w r2, [r3, r4, lsl #1]
 *   0x082d7ef2  adds r2, #1
 *   0x082d7ef4  strh.w r2, [r3, r4, lsl #1]
 *   0x082d7ef8  ldrh r2, [r3, #0x10]
 *   0x082d7efa  adds r2, #1
 *   0x082d7efc  strh r2, [r3, #0x10]
 *   0x082d7efe  b #0x82d7fd2
 *   0x082d7f00  ldr.w r2, [r7, #0x5bb]
 *   0x082d7f04  ldr.w r3, [r7, #0x5d9]
 *   0x082d7f08  cmp r2, r3
 *   0x082d7f0a  bne #0x82d7f46
 *   0x082d7f0c  ldrh.w r3, [r7, #0x5bf]
 *   0x082d7f10  ldrh.w r2, [r7, #0x5dd]
 *   0x082d7f14  subs r1, r3, r2
 *   0x082d7f16  rsbs r3, r1, #0
 *   0x082d7f18  adcs r3, r1
 *   0x082d7f1a  and r8, r3, #0xff
 *   0x082d7f1e  cbz r3, #0x82d7f40
 *   0x082d7f20  ldrb.w r3, [r7, #0x5c2]
 *   0x082d7f24  and r3, r3, #0xfd
 *   0x082d7f28  subs r2, r3, #1
 *   0x082d7f2a  rsbs r3, r2, #0
 *   0x082d7f2c  adcs r3, r2
 *   0x082d7f2e  ldrb.w r2, [sl, #0xc]
 *   0x082d7f32  cmp.w r3, r2, lsr #7
 *   0x082d7f36  ite eq
 *   0x082d7f38  mov.w r8, #1
 *   0x082d7f3c  mov.w r8, #0
 *   0x082d7f40  and.w r8, r4, r8
 *   0x082d7f44  b #0x82d7e76
 *   0x082d7f46  movs r3, #0
 *   0x082d7f48  b #0x82d7f1a
 *   0x082d7f4a  mov.w r8, #0
 *   0x082d7f4e  b #0x82d7ed8
 *   0x082d7f50  cbnz r3, #0x82d7f82
 *   0x082d7f52  ldr r0, [pc, #0x90]
 *   0x082d7f54  bl #0x83097a0
 *   0x082d7f58  cbz r0, #0x82d7f64
 *   0x082d7f5a  ldrb.w r3, [r7, #0x5c7]
 *   0x082d7f5e  clz r0, r3
 *   0x082d7f62  lsrs r0, r0, #5
 *   0x082d7f64  and.w r8, r0, r4
 *   0x082d7f68  mov r4, r8
 *   0x082d7f6a  rsbs r4, r4, #0
 *   0x082d7f6c  uxtb r4, r4
 *   0x082d7f6e  cmp.w r8, #0
 *   0x082d7f72  beq #0x82d7fce
 *   0x082d7f74  ldrb.w r3, [r7, #0x5e8]
 *   0x082d7f78  cbnz r3, #0x82d7fca
 *   0x082d7f7a  cmp r6, #7
 *   0x082d7f7c  bne #0x82d7fb4
 *   0x082d7f7e  movs r3, #6
 *   0x082d7f80  b #0x82d7dce
 *   0x082d7f82  cmp r3, #1
 *   0x082d7f84  bne #0x82d7fa4
 *   0x082d7f86  ldrb.w r3, [sl, #9]
 *   0x082d7f8a  ldr r0, [pc, #0x58]
 *   0x082d7f8c  strb.w r3, [r7, #0x5c6]
 *   0x082d7f90  bl #0x83097a0
 *   0x082d7f94  cmp r0, #0
 *   0x082d7f96  beq #0x82d7f64
 *   0x082d7f98  ldrb.w r0, [r7, #0x5c7]
 *   0x082d7f9c  subs r0, #0
 *   0x082d7f9e  it ne
 *   0x082d7fa0  movs r0, #1
 *   0x082d7fa2  b #0x82d7f64
 *   0x082d7fa4  ldr r1, [pc, #0x44]
 *   0x082d7fa6  ldr r0, [pc, #0x48]
 *   0x082d7fa8  movw r2, #0x23d
 *   0x082d7fac  bl #0x8267dd4
 *   0x082d7fb0  movs r4, #0xff
 *   0x082d7fb2  b #0x82d7f6e
 *   0x082d7fb4  cmp r6, #8
 *   0x082d7fb6  bne #0x82d7fbc
 *   0x082d7fb8  movs r3, #9
 *   0x082d7fba  b #0x82d7dce
 *   0x082d7fbc  ldr r1, [pc, #0x2c]
 *   0x082d7fbe  ldr r0, [pc, #0x30]
 *   0x082d7fc0  movw r2, #0x247
 *   0x082d7fc4  bl #0x8267dd4
 *   0x082d7fc8  b #0x82d7dd2
 *   0x082d7fca  movs r3, #8
 *   0x082d7fcc  b #0x82d7dce
 *   0x082d7fce  cmp r4, #8
 *   0x082d7fd0  bls #0x82d7eec
 *   0x082d7fd2  movs r3, #2
 *   0x082d7fd4  b #0x82d7dce
 *   0x082d7ff4  bl #0x8309670
 *   0x082d7ff8  ldr r4, [pc, #0x294]
 *   0x082d7ffa  str.w r0, [r4, #0x5cc]
 *   0x082d7ffe  ldrh r3, [r0]
 *   0x082d8000  adds r1, r0, r3
 *   0x082d8002  ldrb r3, [r0, r3]
 *   0x082d8004  lsls r6, r3, #0x19
 *   0x082d8006  bpl #0x82d80d8
 *   0x082d8008  ldrb r3, [r1, #1]
 *   0x082d800a  and r3, r3, #0x18
 *   0x082d800e  cmp r3, #0x18
 *   0x082d8010  bne #0x82d80d8
 *   0x082d8012  ldrb r0, [r0, #0xe]
 *   0x082d8014  movs r3, #0
 *   0x082d8016  addw r2, r4, #0x5fc
 *   0x082d801a  bl #0x8309f60
 *   0x082d801e  cmp r0, #0
 *   0x082d8020  beq #0x82d80d8
 *   0x082d8022  ldrh.w r3, [r4, #0x628]
 *   0x082d8026  ldr.w r1, [r4, #0x5b0]
 *   0x082d802a  strh.w r3, [r4, #0x5f8]
 *   0x082d802e  ldr r3, [r1, #0x10]
 *   0x082d8030  ldr r2, [r3, #0x70]
 *   0x082d8032  str r2, [sp]
 *   0x082d8034  ldr r3, [r3, #0x6c]
 *   0x082d8036  ldr r1, [r1, #0xc]
 *   0x082d8038  addw r2, r4, #0x544
 *   0x082d803c  add.w r0, r4, #0x610
 *   0x082d8040  bl #0x8309960
 *   0x082d8044  ldrsb.w r3, [r4, #0x610]
 *   0x082d8048  ldr.w r0, [r4, #0x610]
 *   0x082d804c  ldrb.w r2, [r4, #0x610]
 *   0x082d8050  ldr.w r1, [r4, #0x548]
 *   0x082d8054  str.w r1, [r4, #0x638]
 *   0x082d8058  cmp r3, #0
 *   0x082d805a  ite lt
 *   0x082d805c  mov.w r3, #0x12c
 *   0x082d8060  movs r3, #0x1e
 *   0x082d8062  ubfx r0, r0, #8, #0xd
 *   0x082d8066  tst.w r2, #0x40
 *   0x082d806a  smulbb r0, r0, r3
 *   0x082d806e  uxth r3, r0
 *   0x082d8070  ldrh.w r1, [r4, #0x544]
 *   0x082d8074  strh.w r3, [r4, #0x642]
 *   0x082d8078  movw r0, #0x2ee
 *   0x082d807c  it ne
 *   0x082d807e  mov.w r0, #0x12c
 *   0x082d8082  strh.w r1, [r4, #0x63c]
 *   0x082d8086  muls r0, r3, r0
 *   0x082d8088  add.w r2, r4, #0x638
 *   0x082d808c  ldr r3, [pc, #0x204]
 *   0x082d808e  sdiv r0, r0, r3
 *   0x082d8092  add.w r1, r4, #0x5f0
 *   0x082d8096  strh.w r0, [r4, #0x5ec]
 *   0x082d809a  uxth r0, r0
 *   0x082d809c  bl #0x83095d0
 *   0x082d80a0  ldrb.w r3, [r4, #0x612]
 *   0x082d80a4  tst.w r3, #0xe0
 *   0x082d80a8  ite eq
 *   0x082d80aa  mov.w r0, #0x3ec
 *   0x082d80ae  mov.w r0, #0x298
 *   0x082d80b2  strh.w r0, [r4, #0x5ea]
 *   0x082d80b6  add r2, sp, #0x20
 *   0x082d80b8  add.w r1, r4, #0x5f0
 *   0x082d80bc  bl #0x8309500
 *   0x082d80c0  movs r1, #0
 *   0x082d80c2  movs r0, #0x5a
 *   0x082d80c4  add.w r2, r4, #0x630
 *   0x082d80c8  bl #0x830a1b0
 *   0x082d80cc  add.w r1, r4, #0x5a0
 *   0x082d80d0  add r0, sp, #0x20
 *   0x082d80d2  bl #0x8309720
 *   0x082d80d6  cbnz r0, #0x82d80dc
 *   0x082d80d8  movs r3, #2
 *   0x082d80da  b #0x82d80ee
 *   0x082d80dc  add.w r1, r4, #0x630
 *   0x082d80e0  add.w r0, r4, #0x5f0
 *   0x082d80e4  bl #0x8309720
 *   0x082d80e8  cmp r0, #0
 *   0x082d80ea  bne #0x82d80d8
 *   0x082d80ec  movs r3, #5
 *   0x082d80ee  strb.w r3, [r5, #0x20]
 *   0x082d80f2  bl #0x82d7d80
 *   0x082d80f6  ldr r0, [pc, #0x1a0]
 *   0x082d80f8  bl #0x8309e50
 *   0x082d80fc  bl #0x8308ec0
 *   0x082d8100  b #0x82d7dd6
 *   0x082d8102  ldr r4, [pc, #0x18c]
 *   0x082d8104  ldr r6, [pc, #0x194]
 *   0x082d8106  ldr.w r3, [r4, #0x5b0]
 *   0x082d810a  ldr r2, [r3, #0x10]
 *   0x082d810c  ldrb.w r3, [r4, #0x610]
 *   0x082d8110  ubfx r3, r3, #0, #6
 *   0x082d8114  strb r3, [r2, #8]
 *   0x082d8116  ldr.w r3, [r4, #0x5b0]
 *   0x082d811a  ldr r2, [r3, #0xc]
 *   0x082d811c  ldrb.w r3, [r4, #0x612]
 *   0x082d8120  ldrb r1, [r2, #8]
 *   0x082d8122  lsrs r3, r3, #5
 *   0x082d8124  bfi r1, r3, #1, #1
 *   0x082d8128  strb r1, [r2, #8]
 *   0x082d812a  ldr.w r3, [r4, #0x5b0]
 *   0x082d812e  ldr r2, [r3, #0xc]
 *   0x082d8130  ldrb.w r3, [r4, #0x612]
 *   0x082d8134  ldrb r1, [r2, #8]
 *   0x082d8136  lsrs r3, r3, #5
 *   0x082d8138  bfi r1, r3, #0, #1
 *   0x082d813c  strb r1, [r2, #8]
 *   0x082d813e  ldr.w r3, [r4, #0x5b0]
 *   0x082d8142  ldr r3, [r3, #0xc]
 *   0x082d8144  ldrb r1, [r3, #8]
 *   0x082d8146  ubfx r1, r1, #1, #1
 *   0x082d814a  mov r0, r1
 *   0x082d814c  movs r2, #0
 *   0x082d814e  bl #0x8309240
 *   0x082d8152  ldrsb.w r3, [r4, #0x610]
 *   0x082d8156  ldrh.w r2, [r4, #0x5ec]
 *   0x082d815a  cmp r3, #0
 *   0x082d815c  ite lt
 *   0x082d815e  mov.w r3, #0x12c
 *   0x082d8162  movs r3, #0x1e
 *   0x082d8164  add.w r3, r3, r2, lsl #1
 *   0x082d8168  adds r3, #0x38
 *   0x082d816a  uxth r3, r3
 *   0x082d816c  lsls r3, r3, #1
 *   0x082d816e  movw r0, #0x9c4
 *   0x082d8172  movw r1, #0x271
 *   0x082d8176  sdiv r2, r3, r0
 *   0x082d817a  sdiv r1, r3, r1
 *   0x082d817e  mls r3, r0, r2, r3
 *   0x082d8182  strh.w r1, [r4, #0x54e]
 *   0x082d8186  strh.w r3, [r4, #0x54c]
 *   0x082d818a  uxth r1, r1
 *   0x082d818c  uxth r3, r3
 *   0x082d818e  str.w r1, [r6, #0x1ec]
 *   0x082d8192  str.w r3, [r6, #0x1f0]
 *   0x082d8196  ldr.w r3, [r4, #0x548]
 *   0x082d819a  str.w r3, [r4, #0x638]
 *   0x082d819e  ldrh.w r3, [r4, #0x544]
 *   0x082d81a2  strh.w r3, [r4, #0x63c]
 *   0x082d81a6  ldrh.w r1, [r4, #0x5f4]
 *   0x082d81aa  ldr.w r0, [r4, #0x5f0]
 *   0x082d81ae  bl #0x830a2f0
 *   0x082d81b2  movs r3, #0xc7
 *   0x082d81b4  str.w r3, [r6, #0x310]
 *   0x082d81b8  movs r3, #2
 *   0x082d81ba  strb.w r3, [r6, #0x1a4]
 *   0x082d81be  movs r3, #0
 *   0x082d81c0  strb.w r3, [r4, #0x5e9]
 *   0x082d81c4  strb.w r3, [r5, #0x20]
 *   0x082d81c8  movs r3, #6
 *   0x082d81ca  str r3, [r5, #0x1c]
 *   0x082d81cc  b #0x82d7dd6
 *   0x082d81ce  ldr r4, [pc, #0xc0]
 *   0x082d81d0  ldr r7, [pc, #0xc8]
 *   0x082d81d2  ldr.w r8, [r4, #0x5cc]
 *   0x082d81d6  ldr.w r6, [r7, #0x614]
 *   0x082d81da  ldrh.w r1, [r8]
 *   0x082d81de  ldrb.w r0, [r8, #0xe]
 *   0x082d81e2  movs r3, #0
 *   0x082d81e4  addw r2, r4, #0x5fc
 *   0x082d81e8  add r1, r8
 *   0x082d81ea  bl #0x8309f60
 *   0x082d81ee  cmp r0, #0
 *   0x082d81f0  beq #0x82d828c
 *   0x082d81f2  and r6, r6, #0xf
 *   0x082d81f6  cmp r6, #7
 *   0x082d81f8  bne #0x82d8280
 *   0x082d81fa  ldr.w r3, [r7, #0x658]
 *   0x082d81fe  ubfx r3, r3, #0, #0x1c
 *   0x082d8202  str.w r3, [r4, #0x638]
 *   0x082d8206  ldr.w r3, [r7, #0x65c]
 *   0x082d820a  str.w r8, [r4, #0x5cc]
 *   0x082d820e  ubfx r3, r3, #0, #0xc
 *   0x082d8212  strh.w r3, [r4, #0x63c]
 *   0x082d8216  ldrb.w r3, [r4, #0x5fe]
 *   0x082d821a  lsls r2, r3, #0x1c
 *   0x082d821c  bpl.w #0x82d7fd2
 *   0x082d8220  ldrh.w r2, [r4, #0x5f8]
 *   0x082d8224  ldrh.w r3, [r4, #0x628]
 *   0x082d8228  cmp r2, r3
 *   0x082d822a  bne.w #0x82d7fd2
 *   0x082d822e  ldr.w r3, [r7, #0x104]
 *   0x082d8232  str r3, [sp, #0x18]
 *   0x082d8234  ldrh.w r3, [r7, #0x108]
 *   0x082d8238  strh.w r3, [sp, #0x1c]
 *   0x082d823c  add.w r1, r4, #0x638
 *   0x082d8240  movs r0, #0x46
 *   0x082d8242  add r2, sp, #0x20
 *   0x082d8244  bl #0x8309500
 *   0x082d8248  add r1, sp, #0x18
 *   0x082d824a  add r0, sp, #0x20
 *   0x082d824c  bl #0x8309720
 *   0x082d8250  cbz r0, #0x82d827a
 *   0x082d8252  movs r3, #2
 *   0x082d8254  strb.w r3, [r5, #0x20]
 *   0x082d8258  ldrh.w r3, [sp, #0x1c]
 *   0x082d825c  str r3, [sp, #8]
 *   0x082d825e  ldr r3, [sp, #0x18]
 *   0x082d8260  str r3, [sp, #4]
 *   0x082d8262  ldrh.w r3, [sp, #0x24]
 *   0x082d8266  str r3, [sp]
 *   0x082d8268  ldr r1, [pc, #0x34]
 *   0x082d826a  ldr r3, [sp, #0x20]
 *   0x082d826c  movs r2, #4
 *   0x082d826e  movs r0, #1
 *   0x082d8270  bl #0x81fd344
 *   0x082d8274  bl #0x82d7d80
 *   0x082d8278  b #0x82d80fc
 *   0x082d827a  strb.w r6, [r5, #0x20]
 *   0x082d827e  b #0x82d8274
 *   0x082d8280  cmp r6, #8
 *   0x082d8282  bne #0x82d8274
 *   0x082d8284  movs r3, #9
 *   0x082d8286  strb.w r3, [r5, #0x20]
 *   0x082d828a  b #0x82d8274
 *   0x082d828c  movs r3, #2
 *   0x082d828e  b #0x82d8286
 *   0x082d82a4  ldr r4, [pc, #0x2ec]
 *   0x082d82a6  ldr.w r7, [r4, #0x5a8]
 *   0x082d82aa  ldr.w r3, [r4, #0x5d3]
 *   0x082d82ae  ldrb.w r2, [r4, #0x5c6]
 *   0x082d82b2  ldr.w r6, [r4, #0x5b0]
 *   0x082d82b6  str.w r3, [r7, #0x1a]
 *   0x082d82ba  ldrh.w r3, [r4, #0x5d7]
 *   0x082d82be  strh r3, [r7, #0x1e]
 *   0x082d82c0  ldr.w r3, [r4, #0x5cc]
 *   0x082d82c4  ldrb r1, [r7, #0xc]
 *   0x082d82c6  ldrb r3, [r3, #0xc]
 *   0x082d82c8  ubfx r3, r3, #6, #1
 *   0x082d82cc  bfi r1, r3, #7, #1
 *   0x082d82d0  strb r1, [r7, #0xc]
 *   0x082d82d2  ldrb.w r3, [r4, #0x5c2]
 *   0x082d82d6  subs r3, #2
 *   0x082d82d8  cmp r3, #1
 *   0x082d82da  bhi #0x82d830a
 *   0x082d82dc  cmp r2, #0xff
 *   0x082d82de  beq #0x82d830a
 *   0x082d82e0  movw r1, #0x1a48
 *   0x082d82e4  add.w r3, r2, r2, lsl #2
 *   0x082d82e8  ldr r1, [r4, r1]
 *   0x082d82ea  add.w r3, r3, r3, lsl #2
 *   0x082d82ee  add r3, r1
 *   0x082d82f0  ldrb r3, [r3, #6]
 *   0x082d82f2  lsls r3, r3, #0x1e
 *   0x082d82f4  bmi #0x82d830a
 *   0x082d82f6  movs r3, #6
 *   0x082d82f8  movw r1, #0x1a4c
 *   0x082d82fc  smlabb r3, r3, r2, r1
 *   0x082d8300  adds r2, r3, r4
 *   0x082d8302  ldr r3, [r3, r4]
 *   0x082d8304  str r3, [r7, #0x14]
 *   0x082d8306  ldrh r3, [r2, #4]
 *   0x082d8308  strh r3, [r7, #0x18]
 *   0x082d830a  bl #0x830a0e0
 *   0x082d830e  ldr r2, [r6, #0x38]
 *   0x082d8310  subs r0, r2, r0
 *   0x082d8312  ldrb.w r2, [r4, #0x5e8]
 *   0x082d8316  bic r3, r0, #0xf0000000
 *   0x082d831a  cmp r2, #0
 *   0x082d831c  beq #0x82d83dc
 *   0x082d831e  subs r3, #7
 *   0x082d8320  ldr.w r2, [r6, #0x80]
 *   0x082d8324  lsrs r3, r3, #2
 *   0x082d8326  mov.w r8, #0
 *   0x082d832a  cmp r2, r3
 *   0x082d832c  bls #0x82d83e0
 *   0x082d832e  strh r3, [r7, #0x28]
 *   0x082d8330  ldrb.w sb, [r4, #0x5e8]
 *   0x082d8334  ldr r3, [pc, #0x260]
 *   0x082d8336  movs r2, #2
 *   0x082d8338  cmp.w sb, #0
 *   0x082d833c  beq #0x82d83e8
 *   0x082d833e  movs r1, #3
 *   0x082d8340  str.w r1, [r3, #0x310]
 *   0x082d8344  strb.w r2, [r3, #0x1a4]
 *   0x082d8348  movs r3, #9
 *   0x082d834a  strb.w r3, [r5, #0x20]
 *   0x082d834e  ldr.w r3, [r6, #0x80]
 *   0x082d8352  ldr r4, [pc, #0x244]
 *   0x082d8354  mul r2, r3, r8
 *   0x082d8358  ldr r3, [r6, #0x38]
 *   0x082d835a  sub.w r3, r3, r2, lsl #2
 *   0x082d835e  bic r3, r3, #0xf0000000
 *   0x082d8362  str r3, [r6, #0x38]
 *   0x082d8364  ldr.w r1, [r4, #0x10c]
 *   0x082d8368  ldrh.w r2, [r4, #0x110]
 *   0x082d836c  str r1, [sp, #4]
 *   0x082d836e  uxth r2, r2
 *   0x082d8370  strd r2, r8, [sp, #8]
 *   0x082d8374  ldrh r2, [r6, #0x3c]
 *   0x082d8376  ldr r1, [pc, #0x224]
 *   0x082d8378  str r2, [sp]
 *   0x082d837a  movs r0, #1
 *   0x082d837c  movs r2, #5
 *   0x082d837e  bl #0x81fd344
 *   0x082d8382  ldr.w r2, [r4, #0x10c]
 *   0x082d8386  ldr r3, [r6, #0x38]
 *   0x082d8388  subs r3, r3, r2
 *   0x082d838a  lsls r1, r3, #4
 *   0x082d838c  bpl #0x82d839a
 *   0x082d838e  ldr r1, [pc, #0x210]
 *   0x082d8390  ldr r0, [pc, #0x210]
 *   0x082d8392  movw r2, #0x36e
 *   0x082d8396  bl #0x8267dd4
 *   0x082d839a  ldr.w r3, [r4, #0x658]
 *   0x082d839e  ubfx r3, r3, #0, #0x1c
 *   0x082d83a2  str r3, [r6, #0x60]
 *   0x082d83a4  ldr.w r3, [r4, #0x65c]
 *   0x082d83a8  ubfx r3, r3, #0, #0xc
 *   0x082d83ac  strh.w r3, [r6, #0x64]
 *   0x082d83b0  ldr r3, [r6, #0xc]
 *   0x082d83b2  ldrb r0, [r3, #8]
 *   0x082d83b4  and r0, r0, #1
 *   0x082d83b8  movs r3, #0x2b
 *   0x082d83ba  adds r0, #2
 *   0x082d83bc  add.w r2, r6, #0x60
 *   0x082d83c0  lsl.w r0, r3, r0
 *   0x082d83c4  mov r1, r2
 *   0x082d83c6  adds r0, #0x9e
 *   0x082d83c8  str r2, [sp, #0x14]
 *   0x082d83ca  bl #0x8309500
 *   0x082d83ce  ldr r1, [r6, #0x10]
 *   0x082d83d0  ldr r2, [sp, #0x14]
 *   0x082d83d2  adds r1, #0x6c
 *   0x082d83d4  mov r0, r2
 *   0x082d83d6  bl #0x8309b10
 *   0x082d83da  b #0x82d7dd6
 *   0x082d83dc  subs r3, #0xb
 *   0x082d83de  b #0x82d8320
 *   0x082d83e0  add.w r8, r8, #1
 *   0x082d83e4  subs r3, r3, r2
 *   0x082d83e6  b #0x82d832a
 *   0x082d83e8  movw r1, #0x8301
 *   0x082d83ec  str.w r1, [r3, #0x310]
 *   0x082d83f0  strb.w r2, [r3, #0x1a4]
 *   0x082d83f4  ldr.w r0, [r4, #0x5cc]
 *   0x082d83f8  strb.w sb, [r4, #0x5e9]
 *   0x082d83fc  bl #0x8309150
 *   0x082d8400  ldrb.w r3, [r4, #0x5e0]
 *   0x082d8404  str.w sb, [r4, #0x5cc]
 *   0x082d8408  cmp r3, #3
 *   0x082d840a  bne #0x82d842a
 *   0x082d840c  ldr.w r3, [r4, #0x5b0]
 *   0x082d8410  ldr r3, [r3, #0xc]
 *   0x082d8412  ldrb r3, [r3, #8]
 *   0x082d8414  lsls r0, r3, #0x1e
 *   0x082d8416  bpl #0x82d842a
 *   0x082d8418  ldrh.w r3, [r4, #0x5e2]
 *   0x082d841c  strh r3, [r7, #0x2a]
 *   0x082d841e  ldrh.w r3, [r4, #0x5e4]
 *   0x082d8422  strh r3, [r7, #0x2c]
 *   0x082d8424  ldrh.w r3, [r4, #0x5e6]
 *   0x082d8428  strh r3, [r7, #0x2e]
 *   0x082d842a  movs r3, #0
 *   0x082d842c  b #0x82d834a
 *   0x082d842e  ldr r2, [pc, #0x164]
 *   0x082d8430  ldrb.w r3, [r2, #0x5e8]
 *   0x082d8434  ldr.w r1, [r2, #0x5b0]
 *   0x082d8438  cbz r3, #0x82d84a0
 *   0x082d843a  ldr.w r3, [r2, #0x5a8]
 *   0x082d843e  ldrb r3, [r3, #0xc]
 *   0x082d8440  ands r3, r3, #0x20
 *   0x082d8444  beq #0x82d8450
 *   0x082d8446  ldr.w r3, [r2, #0x5cc]
 *   0x082d844a  ldrb r3, [r3, #0xc]
 *   0x082d844c  ubfx r3, r3, #5, #1
 *   0x082d8450  ldr r2, [r1, #0x10]
 *   0x082d8452  movs r0, #1
 *   0x082d8454  strb r3, [r2, #0x11]
 *   0x082d8456  bl #0x830a270
 *   0x082d845a  movs r3, #0xa
 *   0x082d845c  ldr r0, [pc, #0x148]
 *   0x082d845e  strb.w r3, [r5, #0x20]
 *   0x082d8462  bl #0x8309e50
 *   0x082d8466  ldr r3, [pc, #0x130]
 *   0x082d8468  ldr.w r2, [r3, #0x2e0]
 *   0x082d846c  bic r2, r2, #1
 *   0x082d8470  str.w r2, [r3, #0x2e0]
 *   0x082d8474  ldr.w r2, [r3, #0x2e8]
 *   0x082d8478  bfc r2, #0x1f, #1
 *   0x082d847c  str.w r2, [r3, #0x2e8]
 *   0x082d8480  ldrh.w r2, [r3, #0x2f6]
 *   0x082d8484  bfc r2, #0xf, #1
 *   0x082d8488  strh.w r2, [r3, #0x2f6]
 *   0x082d848c  ldrh.w r2, [r3, #0x2f6]
 *   0x082d8490  bfc r2, #0xc, #1
 *   0x082d8494  strh.w r2, [r3, #0x2f6]
 *   0x082d8498  movs r3, #0
 *   0x082d849a  str r3, [r5, #0x14]
 *   0x082d849c  movs r3, #0xff
 *   0x082d849e  b #0x82d81ca
 *   0x082d84a0  movs r3, #1
 *   0x082d84a2  b #0x82d8450
 *   0x082d84a4  ldr r4, [pc, #0xec]
 *   0x082d84a6  ldr.w r0, [r4, #0x5cc]
 *   0x082d84aa  cbz r0, #0x82d84ba
 *   0x082d84ac  bl #0x8309150
 *   0x082d84b0  movs r3, #0
 *   0x082d84b2  str.w r3, [r4, #0x5cc]
 *   0x082d84b6  bl #0x8308ec0
 *   0x082d84ba  ldr r2, [pc, #0xf0]
 *   0x082d84bc  ldrh r3, [r2, #0xc]
 *   0x082d84be  adds r3, #1
 *   0x082d84c0  strh r3, [r2, #0xc]
 *   0x082d84c2  bl #0x8309650
 *   0x082d84c6  ldr r7, [pc, #0xcc]
 *   0x082d84c8  ldr.w r3, [r7, #0x5b0]
 *   0x082d84cc  ldrb.w r2, [r7, #0x531]
 *   0x082d84d0  ldr r3, [r3, #0x10]
 *   0x082d84d2  strb r2, [r3, #8]
 *   0x082d84d4  ldrb.w r3, [r7, #0x540]
 *   0x082d84d8  ldr.w r4, [r7, #0x5b0]
 *   0x082d84dc  cmp r3, #0
 *   0x082d84de  beq #0x82d858a
 *   0x082d84e0  movs r3, #0
 *   0x082d84e2  strb.w r3, [r7, #0x540]
 *   0x082d84e6  ldr.w sb, [pc, #0xd0]
 *   0x082d84ea  ldr.w r8, [pc, #0xd0]
 *   0x082d84ee  movs r3, #1
 *   0x082d84f0  mov r1, sb
 *   0x082d84f2  strb.w r3, [r7, #0x5e9]
 *   0x082d84f6  mov r0, r8
 *   0x082d84f8  bl #0x8309f80
 *   0x082d84fc  ldm.w r8, {r2, r3}
 *   0x082d8500  mov r6, r0
 *   0x082d8502  ldm.w sb, {r0, r1}
 *   0x082d8506  ldr.w r4, [r4, #0x80]
 *   0x082d850a  bl #0x8309e60
 *   0x082d850e  mov sb, r0
 *   0x082d8510  cmp r0, #0
 *   0x082d8512  bne #0x82d845a
 *   0x082d8514  movw r3, #0x4e2
 *   0x082d8518  muls r4, r3, r4
 *   0x082d851a  cmp r4, r6
 *   0x082d851c  it hs
 *   0x082d851e  mov r4, r6
 *   0x082d8520  cmp r4, #0x32
 *   0x082d8522  bls #0x82d845a
 *   0x082d8524  ldr r6, [pc, #0x70]
 *   0x082d8526  movw r2, #0x9c4
 *   0x082d852a  lsls r4, r4, #1
 *   0x082d852c  movw r3, #0x271
 *   0x082d8530  udiv r3, r4, r3
 *   0x082d8534  str.w r3, [r6, #0x1ec]
 *   0x082d8538  udiv r3, r4, r2
 *   0x082d853c  mls r3, r2, r3, r4
 *   0x082d8540  uxth r3, r3
 *   0x082d8542  str.w r3, [r6, #0x1f0]
 *   0x082d8546  movw r3, #0x1a3c
 *   0x082d854a  ldr.w r0, [r8]
 *   0x082d854e  ldrh r1, [r7, r3]
 *   0x082d8550  bl #0x830a2f0
 *   0x082d8554  ldr.w r3, [r7, #0x5b0]
 *   0x082d8558  ldr r3, [r3, #0xc]
 *   0x082d855a  ldrb r2, [r3, #8]
 *   0x082d855c  lsls r2, r2, #0x1e
 *   0x082d855e  bpl #0x82d856e
 *   0x082d8560  strb.w sb, [r3, #8]
 *   0x082d8564  mov r2, sb
 *   0x082d8566  mov r1, sb
 *   0x082d8568  mov r0, sb
 *   0x082d856a  bl #0x8309240
 *   0x082d856e  movs r3, #0xc7
 *   0x082d8570  str.w r3, [r6, #0x310]
 *   0x082d8574  movs r3, #2
 *   0x082d8576  strb.w r3, [r6, #0x1a4]
 *   0x082d857a  ldr r0, [pc, #0x34]
 *   0x082d857c  mov r1, r4
 *   0x082d857e  bl #0x82d7cc8
 *   0x082d8582  movs r3, #0
 *   0x082d8584  strb.w r3, [r5, #0x20]
 *   0x082d8588  b #0x82d7dd6
 *   0x082d858a  ldr r0, [pc, #0x28]
 *   0x082d858c  bl #0x8309d00
 *   0x082d8590  b #0x82d84e6
 * Proof decides: this file converts nothing until the ae2_probe
 * ladder records C-byte or C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fd344(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08267dd4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d7cc8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d7d00(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d7d80(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08308ec0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309150(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309240(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309500(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309520(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083095d0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309650(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309670(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309720(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083097a0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309960(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309b10(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309ca0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309d00(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309e50(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309e60(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309f60(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309f80(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0830a0e0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0830a180(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0830a1b0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0830a270(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0830a2f0(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t fn_082d7d80(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082d7d80;
L082d7d80:
    *(uint32_t *)(_frame + 992) = r4;
    *(uint32_t *)(_frame + 996) = r5;
    *(uint32_t *)(_frame + 1000) = r6;
    *(uint32_t *)(_frame + 1004) = r7;
    *(uint32_t *)(_frame + 1008) = r8;
    *(uint32_t *)(_frame + 1012) = r9;
    *(uint32_t *)(_frame + 1016) = r10;
    *(uint32_t *)(_frame + 1020) = lr_;
    r5 = 0x0402445Cu;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 32));
    { int64_t _d = (int64_t)(r3) - (0x0000000Au);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x0000000Au)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L082d7dd6;
L082d7d90:
    switch (r3) {
    case 0: goto L082d7daa;
    case 1: goto L082d7dec;
    case 2: goto L082d84a4;
    case 3: goto L082d84c6;
    case 4: goto L082d7ff4;
    case 5: goto L082d8102;
    case 6: goto L082d81ce;
    case 7: goto L082d82a4;
    case 8: goto L082d82a4;
    case 9: goto L082d842e;
    case 10: goto L082d845a;
    default: return r0; }
L082d7daa:
    r0 = ext_082d7d00(r0, r1, r2, r3);
    if (r0 == 0) goto L082d7dd2;
L082d7db0:
    r3 = 0xB0010000u;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 1556));
    r3 = (r3 & 0x0000000Fu);
    { int64_t _d = (int64_t)(r3) - (0x00000007u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000007u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082d7ddc;
L082d7dbe:
    r3 = 0x04026C30u;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 1513));
    if (r2 == 0) goto L082d7de8;
L082d7dc6:
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 1512)) = (uint8_t)r2;
    r3 = 0x00000004u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082d7dce:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 32)) = (uint8_t)r3;
L082d7dd2:
    r0 = func_082d7d80(r0, r1, r2, r3);
L082d7dd6:
    r4 = *(uint32_t *)(_frame + 992);
    r5 = *(uint32_t *)(_frame + 996);
    r6 = *(uint32_t *)(_frame + 1000);
    r7 = *(uint32_t *)(_frame + 1004);
    r8 = *(uint32_t *)(_frame + 1008);
    r9 = *(uint32_t *)(_frame + 1012);
    r10 = *(uint32_t *)(_frame + 1016);
    return r0;
L082d7ddc:
    { int64_t _d = (int64_t)(r3) - (0x00000006u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000006u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ittt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((!fC || fZ)) {
        r3 = 0x04026C30u;
    }
    if ((!fC || fZ)) {
        r2 = 0x00000001u;
    }
    if ((!fC || fZ)) {
        *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 1512)) = (uint8_t)r2;
    }
L082d7de8:
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082d7dce;
L082d7dec:
    r3 = 0xB0010000u;
    r7 = 0x04026C30u;
    r6 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 1556));
    r0 = ext_08309670(r0, r1, r2, r3);
    r6 = (r6 & 0x0000000Fu);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 1484)) = (uint32_t)r0;
    r1 = r6;
    r10 = r0;
    r0 = r7 + 0x000005C4u;
    r0 = ext_08309520(r0, r1, r2, r3);
    r0 = r7 + 0x000005C4u;
    r0 = ext_0830a180(r0, r1, r2, r3);
    r4 = r0;
    if (r0 == 0) goto L082d7e30;
L082d7e18:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 1490));
    r0 = sh_lsl(r3, 0x0000001Bu);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r4 = (r3 >> 4) & 0x00000001u;
    if (fN) goto L082d7e28;
L082d7e24:
    { int64_t _d = (int64_t)(r6) - (0x00000008u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000008u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082d7e30;
L082d7e28:
    r4 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 1490));
    r4 = (r4 & 0x00000001u);
L082d7e30:
    r8 = (r4 & 0x000000FFu);
    { int64_t _d = (int64_t)(r4) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000000u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082d7fd2;
L082d7e3a:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 1490));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 1330));
    r1 = sh_lsl(r2, 0x0000001Eu);
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L082d7f50;
L082d7e48:
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = 0x1A7Cu;
    r9 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r10 + 9));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + r3));
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 1478)) = (uint8_t)r9;
    }
    r4 = (uint32_t)((int32_t)(r4 << 24) >> 24);
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082d7f00;
L082d7e60:
    r0 = sh_lsl(r2, 0x0000001Cu);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L082d7f00;
L082d7e64:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r7 + 1488));
    r2 = 0x0401u;
    _res = (r2 & r3);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r8 = r4;
    }
    if (fZ) {
        r8 = 0x00000000u;
    }
L082d7e76:
    { int64_t _d = (int64_t)(r8) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (0x00000000u)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x040271F4u;
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r4 = 0x000000FFu;
    }
    if (fZ) {
        r4 = 0x00000004u;
    }
    r0 = ext_08309ca0(r0, r1, r2, r3);
    if (r0 == 0) goto L082d7e94;
L082d7e88:
    r0 = 0x040271F4u;
    r0 = ext_083097a0(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r0 = 0x00000001u;
    }
L082d7e94:
    r2 = (r0 & r8);
    { int64_t _d = (int64_t)(r4) - (0x000000FFu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x000000FFu)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r8 = r2;
    if (!fZ) goto L082d7ea4;
L082d7e9e:
    { int64_t _d = (int64_t)(r2) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000000u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r4 = 0x00000000u;
    }
L082d7ea4:
    { int64_t _d = (int64_t)(r6) - (0x00000008u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000008u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082d7ee0;
L082d7ea8:
    { int64_t _d = (int64_t)(r9) - (0x000000FFu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r9) ^ (0x000000FFu)) & ((r9) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082d7ee0;
L082d7eae:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 1490));
    r3 = sh_lsl(r3, 0x0000001Cu);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L082d7ee0;
L082d7eb6:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 1448));
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 1497));
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 20));
    { int64_t _d = (int64_t)(r0) - (r1);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (r1)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082d7f4a;
L082d7ec4:
    r8 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 24));
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r7 + 1501));
    r12 = r8 - r3;
    { int64_t _d = (int64_t)(0x00000000u) - (r12);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((0x00000000u) ^ (r12)) & ((0x00000000u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r8 = _res;
    { uint64_t _s = (uint64_t)(r8) + (r12) + fC;
      _res = (uint32_t)_s; }
    r8 = _res;
L082d7ed8:
    r8 = (r8 ^ 0x00000001u);
    r8 = (r2 & r8);
L082d7ee0:
    { int64_t _d = (int64_t)(r4) - (0x000000FFu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x000000FFu)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082d7f6e;
L082d7ee4:
    { int64_t _d = (int64_t)(r8) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (0x00000000u)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082d7f74;
L082d7eea:
    r4 = 0x00000004u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082d7eec:
    r3 = 0x14245624u;
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + (r4 << 1)));
    { uint64_t _s = (uint64_t)(r2) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r2) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + (r4 << 1))) = (uint16_t)r2;
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 16));
    { uint64_t _s = (uint64_t)(r2) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r2) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 16)) = (uint16_t)r2;
    goto L082d7fd2;
L082d7f00:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 1467));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 1497));
    { int64_t _d = (int64_t)(r2) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r3)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082d7f46;
L082d7f0c:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r7 + 1471));
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r7 + 1501));
    { int64_t _d = (int64_t)(r3) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r2)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    { int64_t _d = (int64_t)(0x00000000u) - (r1);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((0x00000000u) ^ (r1)) & ((0x00000000u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    { uint64_t _s = (uint64_t)(r3) + (r1) + fC;
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
L082d7f1a:
    r8 = (r3 & 0x000000FFu);
    if (r3 == 0) goto L082d7f40;
L082d7f20:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 1474));
    r3 = (r3 & 0x000000FDu);
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    { int64_t _d = (int64_t)(0x00000000u) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((0x00000000u) ^ (r2)) & ((0x00000000u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    { uint64_t _s = (uint64_t)(r3) + (r2) + fC;
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r10 + 12));
    { int64_t _d = (int64_t)(r3) - (sh_lsr(r2, 7u));
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (sh_lsr(r2, 7u))) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r8 = 0x00000001u;
    }
    if (!fZ) {
        r8 = 0x00000000u;
    }
L082d7f40:
    r8 = (r4 & r8);
    goto L082d7e76;
L082d7f46:
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082d7f1a;
L082d7f4a:
    r8 = 0x00000000u;
    goto L082d7ed8;
L082d7f50:
    if (r3 != 0) goto L082d7f82;
L082d7f52:
    r0 = 0x040271F4u;
    r0 = ext_083097a0(r0, r1, r2, r3);
    if (r0 == 0) goto L082d7f64;
L082d7f5a:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 1479));
    r0 = r3 ? (uint32_t)__builtin_clz(r3) : 32u;
    r0 = sh_lsr(r0, 0x00000005u);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
L082d7f64:
    r8 = (r0 & r4);
    r4 = r8;
    { int64_t _d = (int64_t)(0x00000000u) - (r4);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((0x00000000u) ^ (r4)) & ((0x00000000u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    r4 = r4 & 0xFFu;
L082d7f6e:
    { int64_t _d = (int64_t)(r8) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (0x00000000u)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082d7fce;
L082d7f74:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 1512));
    if (r3 != 0) goto L082d7fca;
L082d7f7a:
    { int64_t _d = (int64_t)(r6) - (0x00000007u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000007u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082d7fb4;
L082d7f7e:
    r3 = 0x00000006u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082d7dce;
L082d7f82:
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082d7fa4;
L082d7f86:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r10 + 9));
    r0 = 0x040271F4u;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 1478)) = (uint8_t)r3;
    r0 = ext_083097a0(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082d7f64;
L082d7f98:
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 1479));
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r0 = 0x00000001u;
    }
    goto L082d7f64;
L082d7fa4:
    r1 = 0x08331086u;
    r0 = 0x0832E881u;
    r2 = 0x023Du;
    r0 = ext_08267dd4(r0, r1, r2, r3);
    r4 = 0x000000FFu;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082d7f6e;
L082d7fb4:
    { int64_t _d = (int64_t)(r6) - (0x00000008u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000008u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082d7fbc;
L082d7fb8:
    r3 = 0x00000009u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082d7dce;
L082d7fbc:
    r1 = 0x08331086u;
    r0 = 0x0832E881u;
    r2 = 0x0247u;
    r0 = ext_08267dd4(r0, r1, r2, r3);
    goto L082d7dd2;
L082d7fca:
    r3 = 0x00000008u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082d7dce;
L082d7fce:
    { int64_t _d = (int64_t)(r4) - (0x00000008u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000008u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L082d7eec;
L082d7fd2:
    r3 = 0x00000002u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082d7dce;
L082d7ff4:
    r0 = ext_08309670(r0, r1, r2, r3);
    r4 = 0x04026C30u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 1484)) = (uint32_t)r0;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0));
    { uint64_t _s = (uint64_t)(r0) + (r3);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + r3));
    r6 = sh_lsl(r3, 0x00000019u);
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L082d80d8;
L082d8008:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + 1));
    r3 = (r3 & 0x00000018u);
    { int64_t _d = (int64_t)(r3) - (0x00000018u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000018u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082d80d8;
L082d8012:
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 14));
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = r4 + 0x000005FCu;
    r0 = ext_08309f60(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082d80d8;
L082d8022:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 1576));
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 1456));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 1528)) = (uint16_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 16));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 112));
    *(volatile uint32_t *)((_frame + 952)) = (uint32_t)r2;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 108));
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 12));
    r2 = r4 + 0x00000544u;
    r0 = r4 + 0x00000610u;
    r0 = ext_08309960(r0, r1, r2, r3);
    r3 = (uint32_t)(int32_t)(*(volatile int8_t *)(((uint8_t *)(uintptr_t)r4 + 1552)));
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 1552));
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1552));
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 1352));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 1592)) = (uint32_t)r1;
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((fN != fV)) {
        r3 = 0x0000012Cu;
    }
    if ((fN == fV)) {
        r3 = 0x0000001Eu;
    }
    r0 = (r0 >> 8) & 0x00001FFFu;
    _res = (r2 & 0x00000040u);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)((int32_t)(int16_t)(r0 & 0xFFFFu) * (int32_t)(int16_t)(r3 & 0xFFFFu));
    r3 = r0 & 0xFFFFu;
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 1348));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 1602)) = (uint16_t)r3;
    r0 = 0x02EEu;
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r0 = 0x0000012Cu;
    }
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 1596)) = (uint16_t)r1;
    r0 = r3 * r0;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = r4 + 0x00000638u;
    r3 = 0x000F4240u;
    r0 = (uint32_t)(r3 == 0 ? 0 : ((int32_t)r0 == (-2147483647 - 1) && (int32_t)r3 == -1) ? (-2147483647 - 1) : (int32_t)r0 / (int32_t)r3);
    r1 = r4 + 0x000005F0u;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 1516)) = (uint16_t)r0;
    r0 = r0 & 0xFFFFu;
    r0 = ext_083095d0(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1554));
    _res = (r3 & 0x000000E0u);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r0 = 0x000003ECu;
    }
    if (!fZ) {
        r0 = 0x00000298u;
    }
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 1514)) = (uint16_t)r0;
    r2 = (uint32_t)(uintptr_t)(_frame + 952) + 0x00000020u;
    r1 = r4 + 0x000005F0u;
    r0 = ext_08309500(r0, r1, r2, r3);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x0000005Au;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = r4 + 0x00000630u;
    r0 = ext_0830a1b0(r0, r1, r2, r3);
    r1 = r4 + 0x000005A0u;
    r0 = (uint32_t)(uintptr_t)(_frame + 952) + 0x00000020u;
    r0 = ext_08309720(r0, r1, r2, r3);
    if (r0 != 0) goto L082d80dc;
L082d80d8:
    r3 = 0x00000002u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082d80ee;
L082d80dc:
    r1 = r4 + 0x00000630u;
    r0 = r4 + 0x000005F0u;
    r0 = ext_08309720(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082d80d8;
L082d80ec:
    r3 = 0x00000005u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082d80ee:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 32)) = (uint8_t)r3;
    r0 = func_082d7d80(r0, r1, r2, r3);
    r0 = 0x040271F4u;
    r0 = ext_08309e50(r0, r1, r2, r3);
L082d80fc:
    r0 = ext_08308ec0(r0, r1, r2, r3);
    goto L082d7dd6;
L082d8102:
    r4 = 0x04026C30u;
    r6 = 0xB0010000u;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 1456));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 16));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1552));
    r3 = (r3 >> 0) & 0x0000003Fu;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 8)) = (uint8_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 1456));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 12));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1554));
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 8));
    r3 = sh_lsr(r3, 0x00000005u);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r1 = (r1 & ~0x00000002u) | ((r3 << 1) & 0x00000002u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 8)) = (uint8_t)r1;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 1456));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 12));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1554));
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 8));
    r3 = sh_lsr(r3, 0x00000005u);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r1 = (r1 & ~0x00000001u) | ((r3 << 0) & 0x00000001u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 8)) = (uint8_t)r1;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 1456));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 12));
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 8));
    r1 = (r1 >> 1) & 0x00000001u;
    r0 = r1;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309240(r0, r1, r2, r3);
    r3 = (uint32_t)(int32_t)(*(volatile int8_t *)(((uint8_t *)(uintptr_t)r4 + 1552)));
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 1516));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((fN != fV)) {
        r3 = 0x0000012Cu;
    }
    if ((fN == fV)) {
        r3 = 0x0000001Eu;
    }
    r3 = r3 + sh_lsl(r2, 1u);
    { uint64_t _s = (uint64_t)(r3) + (0x00000038u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000038u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r3 = r3 & 0xFFFFu;
    r3 = sh_lsl(r3, 0x00000001u);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r0 = 0x09C4u;
    r1 = 0x0271u;
    r2 = (uint32_t)(r0 == 0 ? 0 : ((int32_t)r3 == (-2147483647 - 1) && (int32_t)r0 == -1) ? (-2147483647 - 1) : (int32_t)r3 / (int32_t)r0);
    r1 = (uint32_t)(r1 == 0 ? 0 : ((int32_t)r3 == (-2147483647 - 1) && (int32_t)r1 == -1) ? (-2147483647 - 1) : (int32_t)r3 / (int32_t)r1);
    r3 = r3 - r0 * r2;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 1358)) = (uint16_t)r1;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 1356)) = (uint16_t)r3;
    r1 = r1 & 0xFFFFu;
    r3 = r3 & 0xFFFFu;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 492)) = (uint32_t)r1;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 496)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 1352));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 1592)) = (uint32_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 1348));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 1596)) = (uint16_t)r3;
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 1524));
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 1520));
    r0 = ext_0830a2f0(r0, r1, r2, r3);
    r3 = 0x000000C7u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 784)) = (uint32_t)r3;
    r3 = 0x00000002u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 420)) = (uint8_t)r3;
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1513)) = (uint8_t)r3;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 32)) = (uint8_t)r3;
    r3 = 0x00000006u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082d81ca:
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 28)) = (uint32_t)r3;
    goto L082d7dd6;
L082d81ce:
    r4 = 0x04026C30u;
    r7 = 0xB0010000u;
    r8 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 1484));
    r6 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 1556));
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r8));
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + 14));
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = r4 + 0x000005FCu;
    r1 = r1 + r8;
    r0 = ext_08309f60(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082d828c;
L082d81f2:
    r6 = (r6 & 0x0000000Fu);
    { int64_t _d = (int64_t)(r6) - (0x00000007u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000007u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082d8280;
L082d81fa:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 1624));
    r3 = (r3 >> 0) & 0x0FFFFFFFu;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 1592)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 1628));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 1484)) = (uint32_t)r8;
    r3 = (r3 >> 0) & 0x00000FFFu;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 1596)) = (uint16_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1534));
    r2 = sh_lsl(r3, 0x0000001Cu);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L082d7fd2;
L082d8220:
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 1528));
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 1576));
    { int64_t _d = (int64_t)(r2) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r3)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082d7fd2;
L082d822e:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 260));
    *(volatile uint32_t *)((_frame + 976)) = (uint32_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r7 + 264));
    *(volatile uint16_t *)((_frame + 980)) = (uint16_t)r3;
    r1 = r4 + 0x00000638u;
    r0 = 0x00000046u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = (uint32_t)(uintptr_t)(_frame + 952) + 0x00000020u;
    r0 = ext_08309500(r0, r1, r2, r3);
    r1 = (uint32_t)(uintptr_t)(_frame + 952) + 0x00000018u;
    r0 = (uint32_t)(uintptr_t)(_frame + 952) + 0x00000020u;
    r0 = ext_08309720(r0, r1, r2, r3);
    if (r0 == 0) goto L082d827a;
L082d8252:
    r3 = 0x00000002u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 32)) = (uint8_t)r3;
    r3 = *(volatile uint16_t *)((_frame + 980));
    *(volatile uint32_t *)((_frame + 960)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)((_frame + 976));
    *(volatile uint32_t *)((_frame + 956)) = (uint32_t)r3;
    r3 = *(volatile uint16_t *)((_frame + 988));
    *(volatile uint32_t *)((_frame + 952)) = (uint32_t)r3;
    r1 = 0x060CD7C5u;
    r3 = *(volatile uint32_t *)((_frame + 984));
    r2 = 0x00000004u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fd344(r0, r1, r2, r3);
L082d8274:
    r0 = func_082d7d80(r0, r1, r2, r3);
    goto L082d80fc;
L082d827a:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 32)) = (uint8_t)r6;
    goto L082d8274;
L082d8280:
    { int64_t _d = (int64_t)(r6) - (0x00000008u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000008u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082d8274;
L082d8284:
    r3 = 0x00000009u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082d8286:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 32)) = (uint8_t)r3;
    goto L082d8274;
L082d828c:
    r3 = 0x00000002u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082d8286;
L082d82a4:
    r4 = 0x04026C30u;
    r7 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 1448));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 1491));
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1478));
    r6 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 1456));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 26)) = (uint32_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 1495));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r7 + 30)) = (uint16_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 1484));
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 12));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 12));
    r3 = (r3 >> 6) & 0x00000001u;
    r1 = (r1 & ~0x00000080u) | ((r3 << 7) & 0x00000080u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 12)) = (uint8_t)r1;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1474));
    { int64_t _d = (int64_t)(r3) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000002u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L082d830a;
L082d82dc:
    { int64_t _d = (int64_t)(r2) - (0x000000FFu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x000000FFu)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082d830a;
L082d82e0:
    r1 = 0x1A48u;
    r3 = r2 + sh_lsl(r2, 2u);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + r1));
    r3 = r3 + sh_lsl(r3, 2u);
    r3 = r3 + r1;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 6));
    r3 = sh_lsl(r3, 0x0000001Eu);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (fN) goto L082d830a;
L082d82f6:
    r3 = 0x00000006u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x1A4Cu;
    r3 = (uint32_t)((int32_t)(int16_t)(r3 & 0xFFFFu) * (int32_t)(int16_t)(r2 & 0xFFFFu) + (int32_t)r1);
    { uint64_t _s = (uint64_t)(r3) + (r4);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + r4));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 20)) = (uint32_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2 + 4));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r7 + 24)) = (uint16_t)r3;
L082d830a:
    r0 = ext_0830a0e0(r0, r1, r2, r3);
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 56));
    { int64_t _d = (int64_t)(r2) - (r0);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r0)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1512));
    r3 = (r0 & ~0xF0000000u);
    { int64_t _d = (int64_t)(r2) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000000u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082d83dc;
L082d831e:
    { int64_t _d = (int64_t)(r3) - (0x00000007u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000007u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
L082d8320:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 128));
    r3 = sh_lsr(r3, 0x00000002u);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r8 = 0x00000000u;
L082d832a:
    { int64_t _d = (int64_t)(r2) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r3)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L082d83e0;
L082d832e:
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r7 + 40)) = (uint16_t)r3;
    r9 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1512));
    r3 = 0xB0010000u;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { int64_t _d = (int64_t)(r9) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r9) ^ (0x00000000u)) & ((r9) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082d83e8;
L082d833e:
    r1 = 0x00000003u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 784)) = (uint32_t)r1;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 420)) = (uint8_t)r2;
    r3 = 0x00000009u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082d834a:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 32)) = (uint8_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 128));
    r4 = 0xB0010000u;
    r2 = r3 * r8;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 56));
    r3 = r3 - sh_lsl(r2, 2u);
    r3 = (r3 & ~0xF0000000u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 56)) = (uint32_t)r3;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 268));
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 272));
    *(volatile uint32_t *)((_frame + 956)) = (uint32_t)r1;
    r2 = r2 & 0xFFFFu;
    *(volatile uint32_t *)((_frame + 960)) = r2;
    *(volatile uint32_t *)((uint8_t *)((_frame + 960)) + 4) = r8;
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6 + 60));
    r1 = 0x060CD830u;
    *(volatile uint32_t *)((_frame + 952)) = (uint32_t)r2;
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x00000005u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fd344(r0, r1, r2, r3);
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 268));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 56));
    { int64_t _d = (int64_t)(r3) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r2)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r1 = sh_lsl(r3, 0x00000004u);
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L082d839a;
L082d838e:
    r1 = 0x08331086u;
    r0 = 0x0832E881u;
    r2 = 0x036Eu;
    r0 = ext_08267dd4(r0, r1, r2, r3);
L082d839a:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 1624));
    r3 = (r3 >> 0) & 0x0FFFFFFFu;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 96)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 1628));
    r3 = (r3 >> 0) & 0x00000FFFu;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6 + 100)) = (uint16_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 12));
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 8));
    r0 = (r0 & 0x00000001u);
    r3 = 0x0000002Bu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { uint64_t _s = (uint64_t)(r0) + (0x00000002u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000002u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r2 = r6 + 0x00000060u;
    r0 = r3 << (r0 & 0xFFu);
    r1 = r2;
    { uint64_t _s = (uint64_t)(r0) + (0x0000009Eu);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x0000009Eu) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    *(volatile uint32_t *)((_frame + 972)) = (uint32_t)r2;
    r0 = ext_08309500(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 16));
    r2 = *(volatile uint32_t *)((_frame + 972));
    { uint64_t _s = (uint64_t)(r1) + (0x0000006Cu);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r1) ^ _res) & ((0x0000006Cu) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    r0 = r2;
    r0 = ext_08309b10(r0, r1, r2, r3);
    goto L082d7dd6;
L082d83dc:
    { int64_t _d = (int64_t)(r3) - (0x0000000Bu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x0000000Bu)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    goto L082d8320;
L082d83e0:
    r8 = r8 + 0x00000001u;
    { int64_t _d = (int64_t)(r3) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r2)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    goto L082d832a;
L082d83e8:
    r1 = 0x8301u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 784)) = (uint32_t)r1;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 420)) = (uint8_t)r2;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 1484));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1513)) = (uint8_t)r9;
    r0 = ext_08309150(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1504));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 1484)) = (uint32_t)r9;
    { int64_t _d = (int64_t)(r3) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000003u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082d842a;
L082d840c:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 1456));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 12));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 8));
    r0 = sh_lsl(r3, 0x0000001Eu);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L082d842a;
L082d8418:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 1506));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r7 + 42)) = (uint16_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 1508));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r7 + 44)) = (uint16_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 1510));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r7 + 46)) = (uint16_t)r3;
L082d842a:
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082d834a;
L082d842e:
    r2 = 0x04026C30u;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 1512));
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 1456));
    if (r3 == 0) goto L082d84a0;
L082d843a:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 1448));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 12));
    r3 = (r3 & 0x00000020u);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082d8450;
L082d8446:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 1484));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 12));
    r3 = (r3 >> 5) & 0x00000001u;
L082d8450:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 16));
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 17)) = (uint8_t)r3;
    r0 = ext_0830a270(r0, r1, r2, r3);
L082d845a:
    r3 = 0x0000000Au;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x040271F4u;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 32)) = (uint8_t)r3;
    r0 = ext_08309e50(r0, r1, r2, r3);
    r3 = 0xB0010000u;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 736));
    r2 = (r2 & ~0x00000001u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 736)) = (uint32_t)r2;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 744));
    r2 &= ~0x80000000u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 744)) = (uint32_t)r2;
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 758));
    r2 &= ~0x00008000u;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 758)) = (uint16_t)r2;
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 758));
    r2 &= ~0x00001000u;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 758)) = (uint16_t)r2;
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 20)) = (uint32_t)r3;
    r3 = 0x000000FFu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082d81ca;
L082d84a0:
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082d8450;
L082d84a4:
    r4 = 0x04026C30u;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 1484));
    if (r0 == 0) goto L082d84ba;
L082d84ac:
    r0 = ext_08309150(r0, r1, r2, r3);
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 1484)) = (uint32_t)r3;
    r0 = ext_08308ec0(r0, r1, r2, r3);
L082d84ba:
    r2 = 0x14245636u;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2 + 12));
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2 + 12)) = (uint16_t)r3;
    r0 = ext_08309650(r0, r1, r2, r3);
L082d84c6:
    r7 = 0x04026C30u;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 1456));
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 1329));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 16));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 8)) = (uint8_t)r2;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 1344));
    r4 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 1456));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082d858a;
L082d84e0:
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 1344)) = (uint8_t)r3;
L082d84e6:
    r9 = 0x040271D0u;
    r8 = 0x04028668u;
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r9;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 1513)) = (uint8_t)r3;
    r0 = r8;
    r0 = ext_08309f80(r0, r1, r2, r3);
    r2 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)r8 + 0);
    r3 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)r8 + 4);
    r6 = r0;
    r0 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)r9 + 0);
    r1 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)r9 + 4);
    r4 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 128));
    r0 = ext_08309e60(r0, r1, r2, r3);
    r9 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082d845a;
L082d8514:
    r3 = 0x04E2u;
    r4 = r3 * r4;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { int64_t _d = (int64_t)(r4) - (r6);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (r6)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fC) {
        r4 = r6;
    }
    { int64_t _d = (int64_t)(r4) - (0x00000032u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000032u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L082d845a;
L082d8524:
    r6 = 0xB0010000u;
    r2 = 0x09C4u;
    r4 = sh_lsl(r4, 0x00000001u);
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r3 = 0x0271u;
    r3 = r3 ? (r4 / r3) : 0;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 492)) = (uint32_t)r3;
    r3 = r2 ? (r4 / r2) : 0;
    r3 = r4 - r2 * r3;
    r3 = r3 & 0xFFFFu;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 496)) = (uint32_t)r3;
    r3 = 0x1A3Cu;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8));
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r7 + r3));
    r0 = ext_0830a2f0(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 1456));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 12));
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 8));
    r2 = sh_lsl(r2, 0x0000001Eu);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L082d856e;
L082d8560:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 8)) = (uint8_t)r9;
    r2 = r9;
    r1 = r9;
    r0 = r9;
    r0 = ext_08309240(r0, r1, r2, r3);
L082d856e:
    r3 = 0x000000C7u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 784)) = (uint32_t)r3;
    r3 = 0x00000002u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 420)) = (uint8_t)r3;
    r0 = 0x04027160u;
    r1 = r4;
    r0 = ext_082d7cc8(r0, r1, r2, r3);
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 32)) = (uint8_t)r3;
    goto L082d7dd6;
L082d858a:
    r0 = 0x0402865Cu;
    r0 = ext_08309d00(r0, r1, r2, r3);
    goto L082d84e6;
    return r0;
}

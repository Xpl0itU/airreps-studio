/*
 * fn_08359f4c — S865 CM4 image, flash 0x08359F4C, 2606 bytes.
 * GENERATED candidate (tools/gen_band.py, sim backend) from
 * the original:
 *   0x08359f4c  push {r4, r5, r6, r7, lr}
 *   0x08359f4e  ldr r5, [pc, #0x208]
 *   0x08359f50  ldrb.w r3, [r5, #0x20]
 *   0x08359f54  ldr r4, [r5, #0x24]
 *   0x08359f56  subs r2, r3, #5
 *   0x08359f58  ldrd r7, r6, [r4, #0xd4]
 *   0x08359f5c  sub sp, #0x14
 *   0x08359f5e  cmp r2, #0x18
 *   0x08359f60  bhi #0x8359fe2
 *   0x08359f62  tbh [pc, r2, lsl #1]
 *   0x08359f98  ldrb.w r0, [r4, #0x243]
 *   0x08359f9c  adds r0, #0x50
 *   0x08359f9e  bl #0x8359d44
 *   0x08359fa2  cmp r0, #1
 *   0x08359fa4  bne #0x8359fe6
 *   0x08359fa6  mov r0, r4
 *   0x08359fa8  bl #0x8359290
 *   0x08359fac  ldrh.w r1, [r4, #0x9c]
 *   0x08359fb0  ldr.w r0, [r4, #0x98]
 *   0x08359fb4  bl #0x835e968
 *   0x08359fb8  ldr r3, [pc, #0x1a0]
 *   0x08359fba  movw r2, #0xa325
 *   0x08359fbe  str.w r2, [r3, #0x310]
 *   0x08359fc2  movs r2, #2
 *   0x08359fc4  strb.w r2, [r3, #0x1a4]
 *   0x08359fc8  mov r0, r4
 *   0x08359fca  bl #0x8358c7c
 *   0x08359fce  ldrb r3, [r4, #3]
 *   0x08359fd0  subs r3, #0x1a
 *   0x08359fd2  lsls r3, r3, #4
 *   0x08359fd4  strb.w r3, [r5, #0x21]
 *   0x08359fd8  movs r3, #6
 *   0x08359fda  str r3, [r5, #0x1c]
 *   0x08359fdc  movs r3, #0xb
 *   0x08359fde  strb.w r3, [r5, #0x20]
 *   0x08359fe2  add sp, #0x14
 *   0x08359fe4  pop {r4, r5, r6, r7, pc}
 *   0x08359fe6  ldr.w r3, [r4, #0x200]
 *   0x08359fea  adds r3, #1
 *   0x08359fec  str.w r3, [r4, #0x200]
 *   0x08359ff0  mov r0, r4
 *   0x08359ff2  bl #0x8359a78
 *   0x08359ff6  movs r3, #0xd
 *   0x08359ff8  strb.w r3, [r5, #0x20]
 *   0x08359ffc  bl #0x8359f4c
 *   0x0835a000  b #0x8359fe2
 *   0x0835a002  ldrb.w r0, [r4, #0x244]
 *   0x0835a006  adds r0, #0x45
 *   0x0835a008  bl #0x8359d44
 *   0x0835a00c  cmp r0, #1
 *   0x0835a00e  bne #0x835a070
 *   0x0835a010  ldr r6, [pc, #0x148]
 *   0x0835a012  ldrh.w r1, [r4, #0x9c]
 *   0x0835a016  ldr.w r0, [r4, #0x98]
 *   0x0835a01a  bl #0x835e968
 *   0x0835a01e  movs r3, #0xeb
 *   0x0835a020  str.w r3, [r6, #0x310]
 *   0x0835a024  movs r3, #2
 *   0x0835a026  strb.w r3, [r6, #0x1a4]
 *   0x0835a02a  ldr.w r2, [r4, #0xb8]
 *   0x0835a02e  ldrh.w r3, [r4, #0xbc]
 *   0x0835a032  str.w r2, [r6, #0x1ec]
 *   0x0835a036  str.w r3, [r6, #0x1f0]
 *   0x0835a03a  ldr.w r2, [r4, #0x88]
 *   0x0835a03e  ldrh.w r3, [r4, #0x8c]
 *   0x0835a042  str.w r2, [r6, #0x1f4]
 *   0x0835a046  mov r0, r4
 *   0x0835a048  str.w r3, [r6, #0x1f8]
 *   0x0835a04c  bl #0x8358c7c
 *   0x0835a050  ldrb r3, [r4, #3]
 *   0x0835a052  subs r3, #0x1a
 *   0x0835a054  lsls r3, r3, #4
 *   0x0835a056  strb.w r3, [r5, #0x21]
 *   0x0835a05a  ldr r3, [pc, #0x104]
 *   0x0835a05c  ldr.w r2, [r6, #0x10c]
 *   0x0835a060  str r2, [r3]
 *   0x0835a062  ldrh.w r2, [r6, #0x110]
 *   0x0835a066  strh r2, [r3, #4]
 *   0x0835a068  movs r3, #6
 *   0x0835a06a  str r3, [r5, #0x1c]
 *   0x0835a06c  movs r3, #0xe
 *   0x0835a06e  b #0x8359fde
 *   0x0835a070  ldr.w r3, [r4, #0x200]
 *   0x0835a074  adds r3, #1
 *   0x0835a076  str.w r3, [r4, #0x200]
 *   0x0835a07a  mov r0, r4
 *   0x0835a07c  bl #0x8359a78
 *   0x0835a080  movs r3, #0x11
 *   0x0835a082  b #0x8359ff8
 *   0x0835a084  ldrb.w r3, [r5, #0x57]
 *   0x0835a088  cmp r3, #0
 *   0x0835a08a  bne #0x835a10c
 *   0x0835a08c  ldr r3, [pc, #0xcc]
 *   0x0835a08e  ldrh.w r3, [r3, #0x604]
 *   0x0835a092  strh.w r3, [r4, #0xdc]
 *   0x0835a096  movs r3, #0xc
 *   0x0835a098  mov r0, r4
 *   0x0835a09a  strb.w r3, [r5, #0x20]
 *   0x0835a09e  bl #0x8359a78
 *   0x0835a0a2  ldr.w r3, [r4, #0x150]
 *   0x0835a0a6  cbz r3, #0x835a0bc
 *   0x0835a0a8  mov.w r1, #-1
 *   0x0835a0ac  ldr r2, [r5, #0x24]
 *   0x0835a0ae  str r1, [r3, #4]
 *   0x0835a0b0  movs r1, #0
 *   0x0835a0b2  strb r1, [r3, #0xd]
 *   0x0835a0b4  ldr.w r2, [r2, #0xd8]
 *   0x0835a0b8  ldr r2, [r2, #0x34]
 *   0x0835a0ba  strh r2, [r3, #0x12]
 *   0x0835a0bc  ldrh.w r3, [r4, #0xdc]
 *   0x0835a0c0  lsls r5, r3, #0x1f
 *   0x0835a0c2  bpl #0x835a116
 *   0x0835a0c4  ldr r2, [pc, #0x9c]
 *   0x0835a0c6  ldr r3, [r2, #8]
 *   0x0835a0c8  mov r0, r4
 *   0x0835a0ca  adds r3, #1
 *   0x0835a0cc  str r3, [r2, #8]
 *   0x0835a0ce  bl #0x83591c0
 *   0x0835a0d2  ldr r3, [r4, #4]
 *   0x0835a0d4  ldrh.w r3, [r3, #0x8a]
 *   0x0835a0d8  movw r0, #0x2710
 *   0x0835a0dc  add.w r1, r4, #0x80
 *   0x0835a0e0  add.w r2, r4, #0xb0
 *   0x0835a0e4  muls r0, r3, r0
 *   0x0835a0e6  bl #0x835e6c4
 *   0x0835a0ea  ldrb r3, [r7, #8]
 *   0x0835a0ec  ubfx r0, r3, #1, #1
 *   0x0835a0f0  movs r3, #6
 *   0x0835a0f2  muls r3, r0, r3
 *   0x0835a0f4  ldr r0, [r4, #4]
 *   0x0835a0f6  add.w r3, r3, #0x106
 *   0x0835a0fa  add r0, r3
 *   0x0835a0fc  bl #0x8364244
 *   0x0835a100  ldr r3, [r4, #4]
 *   0x0835a102  movs r0, #5
 *   0x0835a104  ldrb r1, [r3]
 *   0x0835a106  bl #0x8364b24
 *   0x0835a10a  b #0x8359ffc
 *   0x0835a10c  movs r3, #4
 *   0x0835a10e  strh.w r3, [r4, #0xdc]
 *   0x0835a112  movs r3, #0xd
 *   0x0835a114  b #0x835a098
 *   0x0835a116  ldrb.w r1, [r4, #0x145]
 *   0x0835a11a  cmp r1, #0xff
 *   0x0835a11c  and r2, r3, #0x10
 *   0x0835a120  bne #0x835a144
 *   0x0835a122  cbnz r2, #0x835a138
 *   0x0835a124  movw r2, #0x4808
 *   0x0835a128  tst r3, r2
 *   0x0835a12a  beq #0x835a138
 *   0x0835a12c  movw r2, #0xbf6
 *   0x0835a130  ldr r1, [pc, #0x34]
 *   0x0835a132  ldr r0, [pc, #0x38]
 *   0x0835a134  bl #0x8366848
 *   0x0835a138  bl #0x835ec28
 *   0x0835a13c  mov r0, r4
 *   0x0835a13e  bl #0x8359d70
 *   0x0835a142  b #0x8359ffc
 *   0x0835a144  cmp r2, #0
 *   0x0835a146  bne #0x835a138
 *   0x0835a148  movw r2, #0x4828
 *   0x0835a14c  tst r3, r2
 *   0x0835a14e  beq #0x835a138
 *   0x0835a150  movw r2, #0xbf8
 *   0x0835a154  b #0x835a130
 *   0x0835a170  ldrb.w r3, [r5, #0x57]
 *   0x0835a174  cmp r3, #0
 *   0x0835a176  bne.w #0x835a2b0
 *   0x0835a17a  ldr r3, [pc, #0x2fc]
 *   0x0835a17c  ldrh.w r3, [r3, #0x604]
 *   0x0835a180  uxth r3, r3
 *   0x0835a182  strh.w r3, [r4, #0xdc]
 *   0x0835a186  ldr.w r3, [r4, #0x150]
 *   0x0835a18a  cbz r3, #0x835a19e
 *   0x0835a18c  mov.w r2, #-1
 *   0x0835a190  str r2, [r3, #4]
 *   0x0835a192  movs r2, #0
 *   0x0835a194  strb r2, [r3, #0xd]
 *   0x0835a196  ldr.w r2, [r4, #0xd8]
 *   0x0835a19a  ldr r2, [r2, #0x34]
 *   0x0835a19c  strh r2, [r3, #0x12]
 *   0x0835a19e  ldrh.w r3, [r4, #0xdc]
 *   0x0835a1a2  lsls r0, r3, #0x1f
 *   0x0835a1a4  bpl #0x835a1d8
 *   0x0835a1a6  ldr r2, [pc, #0x2d4]
 *   0x0835a1a8  ldr r3, [r2, #8]
 *   0x0835a1aa  mov r0, r4
 *   0x0835a1ac  adds r3, #1
 *   0x0835a1ae  str r3, [r2, #8]
 *   0x0835a1b0  bl #0x83591c0
 *   0x0835a1b4  mov r0, r4
 *   0x0835a1b6  bl #0x8359290
 *   0x0835a1ba  ldr r3, [pc, #0x2bc]
 *   0x0835a1bc  movs r2, #0x23
 *   0x0835a1be  str.w r2, [r3, #0x310]
 *   0x0835a1c2  movs r2, #2
 *   0x0835a1c4  strb.w r2, [r3, #0x1a4]
 *   0x0835a1c8  movs r3, #0xf
 *   0x0835a1ca  strb.w r3, [r5, #0x20]
 *   0x0835a1ce  ldr r3, [r4, #4]
 *   0x0835a1d0  movs r0, #5
 *   0x0835a1d2  ldrb r1, [r3]
 *   0x0835a1d4  bl #0x8364b24
 *   0x0835a1d8  ldrh.w r3, [r4, #0xdc]
 *   0x0835a1dc  and r3, r3, #0x11
 *   0x0835a1e0  cbz r3, #0x835a23e
 *   0x0835a1e2  ldr.w r3, [r4, #0x234]
 *   0x0835a1e6  ldrb r1, [r3, #3]
 *   0x0835a1e8  adds r1, #0x1a
 *   0x0835a1ea  uxtb r1, r1
 *   0x0835a1ec  add.w r0, r6, #0x6c
 *   0x0835a1f0  bl #0x835e5b8
 *   0x0835a1f4  ldr.w r3, [r4, #0x88]
 *   0x0835a1f8  str.w r3, [r4, #0xa8]
 *   0x0835a1fc  ldrh.w r3, [r4, #0x8c]
 *   0x0835a200  strh.w r3, [r4, #0xac]
 *   0x0835a204  ldr r3, [r4, #4]
 *   0x0835a206  ldrh.w r3, [r3, #0x8a]
 *   0x0835a20a  movw r0, #0x2710
 *   0x0835a20e  muls r0, r3, r0
 *   0x0835a210  add.w r2, r4, #0xb0
 *   0x0835a214  add.w r1, r4, #0x80
 *   0x0835a218  bl #0x835e6c4
 *   0x0835a21c  mov r0, r4
 *   0x0835a21e  bl #0x836143e
 *   0x0835a222  ldrb r3, [r7, #8]
 *   0x0835a224  ubfx r0, r3, #1, #1
 *   0x0835a228  movs r3, #6
 *   0x0835a22a  muls r3, r0, r3
 *   0x0835a22c  ldr r0, [r4, #4]
 *   0x0835a22e  add.w r3, r3, #0x106
 *   0x0835a232  add r0, r3
 *   0x0835a234  bl #0x8364244
 *   0x0835a238  mov r0, r4
 *   0x0835a23a  bl #0x8359cc4
 *   0x0835a23e  ldrb.w r3, [r5, #0x57]
 *   0x0835a242  cbnz r3, #0x835a266
 *   0x0835a244  ldr r3, [pc, #0x230]
 *   0x0835a246  ldr.w r2, [r3, #0x408]
 *   0x0835a24a  ldr r3, [r6, #0x40]
 *   0x0835a24c  lsrs r3, r3, #0x16
 *   0x0835a24e  ubfx r2, r2, #0, #0x16
 *   0x0835a252  lsls r3, r3, #0x16
 *   0x0835a254  orrs r3, r2
 *   0x0835a256  str r3, [r6, #0x40]
 *   0x0835a258  ldrb r2, [r4, #0x10]
 *   0x0835a25a  ubfx r3, r3, #0x10, #0x10
 *   0x0835a25e  bfi r3, r2, #6, #5
 *   0x0835a262  strh.w r3, [r6, #0x42]
 *   0x0835a266  mov r0, r4
 *   0x0835a268  bl #0x8359a78
 *   0x0835a26c  ldrh.w r3, [r4, #0xdc]
 *   0x0835a270  lsls r1, r3, #0x1f
 *   0x0835a272  bmi.w #0x8359fe2
 *   0x0835a276  ldrb.w r1, [r4, #0x145]
 *   0x0835a27a  cmp r1, #0xff
 *   0x0835a27c  and r2, r3, #0x10
 *   0x0835a280  bne #0x835a2b4
 *   0x0835a282  cbnz r2, #0x835a298
 *   0x0835a284  movw r2, #0x4808
 *   0x0835a288  tst r3, r2
 *   0x0835a28a  beq #0x835a298
 *   0x0835a28c  movw r2, #0xc47
 *   0x0835a290  ldr r1, [pc, #0x1ec]
 *   0x0835a292  ldr r0, [pc, #0x1f0]
 *   0x0835a294  bl #0x8366848
 *   0x0835a298  bl #0x835ec28
 *   0x0835a29c  mov r0, r4
 *   0x0835a29e  bl #0x8359d70
 *   0x0835a2a2  ldrb.w r3, [r5, #0x57]
 *   0x0835a2a6  cmp r3, #0
 *   0x0835a2a8  ite eq
 *   0x0835a2aa  movs r3, #0x10
 *   0x0835a2ac  movs r3, #0x11
 *   0x0835a2ae  b #0x8359ff8
 *   0x0835a2b0  movs r3, #4
 *   0x0835a2b2  b #0x835a182
 *   0x0835a2b4  cmp r2, #0
 *   0x0835a2b6  bne #0x835a298
 *   0x0835a2b8  movw r2, #0x4828
 *   0x0835a2bc  tst r3, r2
 *   0x0835a2be  beq #0x835a298
 *   0x0835a2c0  movw r2, #0xc49
 *   0x0835a2c4  b #0x835a290
 *   0x0835a2c6  movs r3, #0x10
 *   0x0835a2c8  b #0x8359ff8
 *   0x0835a2ca  cmp r3, #0xc
 *   0x0835a2cc  bne #0x835a2f0
 *   0x0835a2ce  ldr r3, [pc, #0x1a8]
 *   0x0835a2d0  ldr.w r2, [r3, #0x408]
 *   0x0835a2d4  ldr r3, [r6, #0x40]
 *   0x0835a2d6  lsrs r3, r3, #0x16
 *   0x0835a2d8  ubfx r2, r2, #0, #0x16
 *   0x0835a2dc  lsls r3, r3, #0x16
 *   0x0835a2de  orrs r3, r2
 *   0x0835a2e0  str r3, [r6, #0x40]
 *   0x0835a2e2  ldrb r2, [r4, #0x10]
 *   0x0835a2e4  ubfx r3, r3, #0x10, #0x10
 *   0x0835a2e8  bfi r3, r2, #6, #5
 *   0x0835a2ec  strh.w r3, [r6, #0x42]
 *   0x0835a2f0  ldrb.w r3, [r5, #0x2b]
 *   0x0835a2f4  cbz r3, #0x835a30e
 *   0x0835a2f6  movs r3, #0x13
 *   0x0835a2f8  strb.w r3, [r5, #0x20]
 *   0x0835a2fc  ldrb r3, [r4, #0x10]
 *   0x0835a2fe  str r3, [sp]
 *   0x0835a300  ldr r3, [r4, #8]
 *   0x0835a302  ldr r1, [pc, #0x184]
 *   0x0835a304  movs r2, #2
 *   0x0835a306  movs r0, #1
 *   0x0835a308  bl #0x8366168
 *   0x0835a30c  b #0x8359ffc
 *   0x0835a30e  movs r1, #1
 *   0x0835a310  mov r0, r4
 *   0x0835a312  bl #0x835973c
 *   0x0835a316  add r6, sp, #8
 *   0x0835a318  cmp r0, #0
 *   0x0835a31a  beq #0x835a398
 *   0x0835a31c  ldrb r2, [r4, #0x10]
 *   0x0835a31e  ldrb.w r3, [r4, #0x64]
 *   0x0835a322  cmp r2, r3
 *   0x0835a324  bhs #0x835a398
 *   0x0835a326  ldr r3, [pc, #0x164]
 *   0x0835a328  ldm.w r3, {r0, r1}
 *   0x0835a32c  stm.w r6, {r0, r1}
 *   0x0835a330  ldr.w r2, [r4, #0x234]
 *   0x0835a334  ldr r2, [r2, #0x40]
 *   0x0835a336  cmp r2, r4
 *   0x0835a338  bne #0x835a394
 *   0x0835a33a  ldrb.w r2, [r5, #0x29]
 *   0x0835a33e  cbnz r2, #0x835a378
 *   0x0835a340  ldrb r3, [r4]
 *   0x0835a342  and r3, r3, #0x3f
 *   0x0835a346  strb.w r3, [r5, #0x20]
 *   0x0835a34a  ldrb r3, [r4, #1]
 *   0x0835a34c  bfc r3, #4, #1
 *   0x0835a350  strb r3, [r4, #1]
 *   0x0835a352  mov r1, r6
 *   0x0835a354  mov r0, r4
 *   0x0835a356  bl #0x8361790
 *   0x0835a35a  ldrb r3, [r4, #0x10]
 *   0x0835a35c  ldr.w r2, [r4, #0xd8]
 *   0x0835a360  cmp r3, #1
 *   0x0835a362  ldrb r1, [r2, #7]
 *   0x0835a364  ite ls
 *   0x0835a366  movs r3, #0
 *   0x0835a368  movs r3, #1
 *   0x0835a36a  bfi r1, r3, #4, #1
 *   0x0835a36e  strb r1, [r2, #7]
 *   0x0835a370  mov r0, r4
 *   0x0835a372  bl #0x83591ae
 *   0x0835a376  b #0x8359ffc
 *   0x0835a378  ldrb.w r2, [r4, #0x1c9]
 *   0x0835a37c  ldrd r0, r1, [r3, #8]
 *   0x0835a380  adds r2, #1
 *   0x0835a382  strb.w r2, [r4, #0x1c9]
 *   0x0835a386  movs r2, #1
 *   0x0835a388  strb.w r2, [r4, #0x1ca]
 *   0x0835a38c  movs r3, #0x13
 *   0x0835a38e  stm.w r6, {r0, r1}
 *   0x0835a392  b #0x835a346
 *   0x0835a394  movs r3, #0x12
 *   0x0835a396  b #0x835a346
 *   0x0835a398  ldr r2, [pc, #0xf4]
 *   0x0835a39a  movs r3, #0x12
 *   0x0835a39c  ldm.w r2, {r0, r1}
 *   0x0835a3a0  strb.w r3, [r5, #0x20]
 *   0x0835a3a4  ldr r3, [r5, #0x30]
 *   0x0835a3a6  cmp r3, r4
 *   0x0835a3a8  stm.w r6, {r0, r1}
 *   0x0835a3ac  bne #0x835a3cc
 *   0x0835a3ae  ldrb.w r1, [r4, #0x64]
 *   0x0835a3b2  adds r1, #1
 *   0x0835a3b4  subs r2, #0x10
 *   0x0835a3b6  uxtb r1, r1
 *   0x0835a3b8  mov r0, r4
 *   0x0835a3ba  bl #0x83599e0
 *   0x0835a3be  ldr.w r3, [r4, #0x234]
 *   0x0835a3c2  ldr r2, [r3, #0x40]
 *   0x0835a3c4  cmp r2, r4
 *   0x0835a3c6  itt eq
 *   0x0835a3c8  movs r2, #0
 *   0x0835a3ca  str r2, [r3, #0x40]
 *   0x0835a3cc  bl #0x8359f4c
 *   0x0835a3d0  ldrb r3, [r4, #1]
 *   0x0835a3d2  bfc r3, #4, #1
 *   0x0835a3d6  strb r3, [r4, #1]
 *   0x0835a3d8  mov r1, r6
 *   0x0835a3da  mov r0, r4
 *   0x0835a3dc  bl #0x8361790
 *   0x0835a3e0  ldrb r3, [r4, #0x10]
 *   0x0835a3e2  ldr.w r2, [r4, #0xd8]
 *   0x0835a3e6  cmp r3, #1
 *   0x0835a3e8  ldrb r1, [r2, #7]
 *   0x0835a3ea  ite ls
 *   0x0835a3ec  movs r3, #0
 *   0x0835a3ee  movs r3, #1
 *   0x0835a3f0  bfi r1, r3, #4, #1
 *   0x0835a3f4  strb r1, [r2, #7]
 *   0x0835a3f6  mov r0, r4
 *   0x0835a3f8  bl #0x83591ae
 *   0x0835a3fc  b #0x8359fe2
 *   0x0835a3fe  ldrb.w r0, [r4, #0x243]
 *   0x0835a402  adds r0, #0x53
 *   0x0835a404  bl #0x8359d44
 *   0x0835a408  cmp r0, #1
 *   0x0835a40a  bne #0x835a454
 *   0x0835a40c  movs r3, #0x15
 *   0x0835a40e  add.w r1, r6, #0x2c
 *   0x0835a412  mov r0, r4
 *   0x0835a414  strb.w r3, [r5, #0x20]
 *   0x0835a418  bl #0x83594b4
 *   0x0835a41c  mov r0, r4
 *   0x0835a41e  bl #0x83595c0
 *   0x0835a422  ldrh.w r1, [r4, #0x9c]
 *   0x0835a426  ldr.w r0, [r4, #0x98]
 *   0x0835a42a  bl #0x835e968
 *   0x0835a42e  ldr r3, [pc, #0x48]
 *   0x0835a430  movs r2, #0x27
 *   0x0835a432  str.w r2, [r3, #0x310]
 *   0x0835a436  movs r2, #2
 *   0x0835a438  strb.w r2, [r3, #0x1a4]
 *   0x0835a43c  mov r0, r4
 *   0x0835a43e  bl #0x8359a78
 *   0x0835a442  movs r3, #6
 *   0x0835a444  ldr.w r0, [r4, #0x234]
 *   0x0835a448  str r3, [r5, #0x1c]
 *   0x0835a44a  movs r2, #0
 *   0x0835a44c  movs r1, #9
 *   0x0835a44e  bl #0x8362030
 *   0x0835a452  b #0x8359fe2
 *   0x0835a454  ldr.w r3, [r4, #0x200]
 *   0x0835a458  ldr r1, [pc, #0x38]
 *   0x0835a45a  adds r3, #1
 *   0x0835a45c  str.w r3, [r4, #0x200]
 *   0x0835a460  ldrb r3, [r4, #0x10]
 *   0x0835a462  str r3, [sp, #4]
 *   0x0835a464  ldr r3, [r4, #8]
 *   0x0835a466  str r3, [sp]
 *   0x0835a468  ldr r3, [r6]
 *   0x0835a46a  movs r2, #3
 *   0x0835a46c  movs r0, #1
 *   0x0835a46e  bl #0x8366168
 *   0x0835a472  movs r3, #0x16
 *   0x0835a474  b #0x8359ff8
 *   0x0835a498  movs r1, #0
 *   0x0835a49a  mov r0, r4
 *   0x0835a49c  bl #0x835946a
 *   0x0835a4a0  ldrb r3, [r4, #0x10]
 *   0x0835a4a2  cmp r3, r0
 *   0x0835a4a4  bne #0x835a51e
 *   0x0835a4a6  ldrb.w r0, [r4, #0x244]
 *   0x0835a4aa  adds r0, #0x47
 *   0x0835a4ac  bl #0x8359d44
 *   0x0835a4b0  cmp r0, #1
 *   0x0835a4b2  bne #0x835a51e
 *   0x0835a4b4  add.w r1, r6, #0x34
 *   0x0835a4b8  mov r0, r4
 *   0x0835a4ba  ldr r6, [pc, #0x2a8]
 *   0x0835a4bc  bl #0x83594b4
 *   0x0835a4c0  ldrh.w r1, [r4, #0x9c]
 *   0x0835a4c4  ldr.w r0, [r4, #0x98]
 *   0x0835a4c8  bl #0x835e968
 *   0x0835a4cc  movs r3, #0xeb
 *   0x0835a4ce  str.w r3, [r6, #0x310]
 *   0x0835a4d2  movs r3, #2
 *   0x0835a4d4  strb.w r3, [r6, #0x1a4]
 *   0x0835a4d8  ldr.w r2, [r4, #0xb8]
 *   0x0835a4dc  ldrh.w r3, [r4, #0xbc]
 *   0x0835a4e0  str.w r2, [r6, #0x1ec]
 *   0x0835a4e4  str.w r3, [r6, #0x1f0]
 *   0x0835a4e8  ldr.w r2, [r4, #0x88]
 *   0x0835a4ec  ldrh.w r3, [r4, #0x8c]
 *   0x0835a4f0  str.w r2, [r6, #0x1f4]
 *   0x0835a4f4  mov r0, r4
 *   0x0835a4f6  str.w r3, [r6, #0x1f8]
 *   0x0835a4fa  bl #0x8358c7c
 *   0x0835a4fe  ldrb r3, [r4, #3]
 *   0x0835a500  subs r3, #0x1a
 *   0x0835a502  lsls r3, r3, #4
 *   0x0835a504  strb.w r3, [r5, #0x21]
 *   0x0835a508  ldr r3, [pc, #0x25c]
 *   0x0835a50a  ldr.w r2, [r6, #0x10c]
 *   0x0835a50e  str r2, [r3]
 *   0x0835a510  ldrh.w r2, [r6, #0x110]
 *   0x0835a514  strh r2, [r3, #4]
 *   0x0835a516  movs r3, #6
 *   0x0835a518  str r3, [r5, #0x1c]
 *   0x0835a51a  movs r3, #0x14
 *   0x0835a51c  b #0x8359fde
 *   0x0835a51e  ldr.w r3, [r4, #0x200]
 *   0x0835a522  adds r3, #1
 *   0x0835a524  str.w r3, [r4, #0x200]
 *   0x0835a528  movs r3, #0x18
 *   0x0835a52a  b #0x8359ff8
 *   0x0835a52c  movs r3, #0x1c
 *   0x0835a52e  movs r0, #0x50
 *   0x0835a530  strb.w r3, [r5, #0x20]
 *   0x0835a534  bl #0x8359d14
 *   0x0835a538  cmp r0, #1
 *   0x0835a53a  bne #0x835a578
 *   0x0835a53c  ldr.w r6, [r4, #0x234]
 *   0x0835a540  ldr r7, [pc, #0x220]
 *   0x0835a542  ldrd r3, r2, [r6, #0x34]
 *   0x0835a546  str.w r3, [r7, #0x184]
 *   0x0835a54a  ldrb.w r1, [r4, #0x65]
 *   0x0835a54e  adds r2, #0x2c
 *   0x0835a550  add.w r0, r4, #0x1c
 *   0x0835a554  bl #0x83611f6
 *   0x0835a558  mov r0, r4
 *   0x0835a55a  bl #0x8359620
 *   0x0835a55e  ldrh r1, [r6, #0x28]
 *   0x0835a560  ldr r0, [r6, #0x24]
 *   0x0835a562  bl #0x835e968
 *   0x0835a566  movs r3, #0x27
 *   0x0835a568  str.w r3, [r7, #0x310]
 *   0x0835a56c  movs r3, #2
 *   0x0835a56e  strb.w r3, [r7, #0x1a4]
 *   0x0835a572  movs r3, #6
 *   0x0835a574  str r3, [r5, #0x1c]
 *   0x0835a576  b #0x8359fe2
 *   0x0835a578  ldr.w r3, [r4, #0x200]
 *   0x0835a57c  ldr r1, [pc, #0x1ec]
 *   0x0835a57e  adds r3, #1
 *   0x0835a580  str.w r3, [r4, #0x200]
 *   0x0835a584  ldrb r3, [r4, #0x10]
 *   0x0835a586  str r3, [sp]
 *   0x0835a588  ldr r3, [r4, #8]
 *   0x0835a58a  movs r2, #2
 *   0x0835a58c  b #0x835a306
 *   0x0835a58e  ldr.w r3, [r4, #0x234]
 *   0x0835a592  movs r2, #0
 *   0x0835a594  strb r2, [r3, #0xa]
 *   0x0835a596  movs r0, #0x4b
 *   0x0835a598  bl #0x8359d14
 *   0x0835a59c  cmp r0, #1
 *   0x0835a59e  bne #0x835a60a
 *   0x0835a5a0  ldr.w r7, [r4, #0x234]
 *   0x0835a5a4  ldr r6, [pc, #0x1bc]
 *   0x0835a5a6  ldrd r3, r2, [r7, #0x34]
 *   0x0835a5aa  str.w r3, [r6, #0x184]
 *   0x0835a5ae  ldrb.w r1, [r4, #0x65]
 *   0x0835a5b2  adds r2, #0x34
 *   0x0835a5b4  add.w r0, r4, #0x1c
 *   0x0835a5b8  bl #0x83611f6
 *   0x0835a5bc  ldr r3, [pc, #0x1b0]
 *   0x0835a5be  ldr r3, [r3, #4]
 *   0x0835a5c0  cbz r3, #0x835a604
 *   0x0835a5c2  str.w r3, [r6, #0x1c8]
 *   0x0835a5c6  ldr r2, [r7, #0x2c]
 *   0x0835a5c8  ldrh r3, [r7, #0x30]
 *   0x0835a5ca  str.w r2, [r6, #0x1ec]
 *   0x0835a5ce  str.w r3, [r6, #0x1f0]
 *   0x0835a5d2  ldrh r3, [r7, #0x18]
 *   0x0835a5d4  ldr r2, [r7, #0x14]
 *   0x0835a5d6  str.w r2, [r6, #0x1f4]
 *   0x0835a5da  str.w r3, [r6, #0x1f8]
 *   0x0835a5de  ldrh r1, [r7, #0x28]
 *   0x0835a5e0  ldr r0, [r7, #0x24]
 *   0x0835a5e2  bl #0x835e968
 *   0x0835a5e6  movs r3, #0xeb
 *   0x0835a5e8  str.w r3, [r6, #0x310]
 *   0x0835a5ec  movs r3, #2
 *   0x0835a5ee  strb.w r3, [r6, #0x1a4]
 *   0x0835a5f2  ldrb r3, [r4, #3]
 *   0x0835a5f4  subs r3, #0x1a
 *   0x0835a5f6  lsls r3, r3, #4
 *   0x0835a5f8  strb.w r3, [r5, #0x21]
 *   0x0835a5fc  movs r3, #6
 *   0x0835a5fe  str r3, [r5, #0x1c]
 *   0x0835a600  movs r3, #0x1b
 *   0x0835a602  b #0x8359fde
 *   0x0835a604  bl #0x835ebb8
 *   0x0835a608  b #0x835a5c6
 *   0x0835a60a  ldr.w r3, [r4, #0x200]
 *   0x0835a60e  ldr r1, [pc, #0x164]
 *   0x0835a610  adds r3, #1
 *   0x0835a612  str.w r3, [r4, #0x200]
 *   0x0835a616  movs r3, #0x1c
 *   0x0835a618  strb.w r3, [r5, #0x20]
 *   0x0835a61c  ldrb r3, [r4, #0x10]
 *   0x0835a61e  str r3, [sp]
 *   0x0835a620  ldr r3, [r4, #8]
 *   0x0835a622  movs r2, #2
 *   0x0835a624  b #0x835a306
 *   0x0835a626  ldrb.w r1, [r5, #0x57]
 *   0x0835a62a  cmp r1, #0
 *   0x0835a62c  bne #0x835a6aa
 *   0x0835a62e  ldr r2, [pc, #0x134]
 *   0x0835a630  ldrh.w r2, [r2, #0x604]
 *   0x0835a634  strh.w r2, [r4, #0xdc]
 *   0x0835a638  ldrh.w r2, [r4, #0xdc]
 *   0x0835a63c  lsls r2, r2, #0x1d
 *   0x0835a63e  bmi #0x835a6b8
 *   0x0835a640  cmp r3, #0x14
 *   0x0835a642  bne #0x835a650
 *   0x0835a644  ldrb.w r3, [r5, #0x21]
 *   0x0835a648  lsls r7, r3, #0x1c
 *   0x0835a64a  bne #0x835a650
 *   0x0835a64c  bl #0x8359be4
 *   0x0835a650  ldrb.w r3, [r5, #0x20]
 *   0x0835a654  cmp r3, #0x14
 *   0x0835a656  bne #0x835a6cc
 *   0x0835a658  ldrh.w r3, [r4, #0xdc]
 *   0x0835a65c  ands r2, r3, #1
 *   0x0835a660  bne #0x835a67a
 *   0x0835a662  ldr.w r3, [r4, #0x150]
 *   0x0835a666  cbz r3, #0x835a67a
 *   0x0835a668  ldr r1, [r5, #0x24]
 *   0x0835a66a  strb r2, [r3, #0xd]
 *   0x0835a66c  mov.w r0, #-1
 *   0x0835a670  str r0, [r3, #4]
 *   0x0835a672  ldr.w r2, [r1, #0xd8]
 *   0x0835a676  ldr r2, [r2, #0x34]
 *   0x0835a678  strh r2, [r3, #0x12]
 *   0x0835a67a  ldrb.w r3, [r5, #0x57]
 *   0x0835a67e  cbnz r3, #0x835a6c8
 *   0x0835a680  movs r3, #0x17
 *   0x0835a682  strb.w r3, [r5, #0x20]
 *   0x0835a686  ldrh.w r3, [r4, #0xdc]
 *   0x0835a68a  lsls r6, r3, #0x1f
 *   0x0835a68c  bpl #0x835a6d0
 *   0x0835a68e  mov r0, r4
 *   0x0835a690  bl #0x8359504
 *   0x0835a694  bl #0x8359f4c
 *   0x0835a698  ldrh.w r3, [r4, #0xdc]
 *   0x0835a69c  lsls r5, r3, #0x1f
 *   0x0835a69e  bpl.w #0x8359fe2
 *   0x0835a6a2  mov r0, r4
 *   0x0835a6a4  bl #0x8359cc4
 *   0x0835a6a8  b #0x8359fe2
 *   0x0835a6aa  ldr.w r2, [r4, #0x200]
 *   0x0835a6ae  adds r2, #1
 *   0x0835a6b0  str.w r2, [r4, #0x200]
 *   0x0835a6b4  movs r2, #4
 *   0x0835a6b6  b #0x835a634
 *   0x0835a6b8  cmp r3, #0x1b
 *   0x0835a6ba  beq #0x835a650
 *   0x0835a6bc  cmp r1, #0
 *   0x0835a6be  bne #0x835a650
 *   0x0835a6c0  mov r0, r4
 *   0x0835a6c2  bl #0x8359a78
 *   0x0835a6c6  b #0x835a650
 *   0x0835a6c8  movs r3, #0x18
 *   0x0835a6ca  b #0x835a682
 *   0x0835a6cc  movs r3, #0x1c
 *   0x0835a6ce  b #0x835a682
 *   0x0835a6d0  ldrb.w r1, [r4, #0x145]
 *   0x0835a6d4  cmp r1, #0xff
 *   0x0835a6d6  and r2, r3, #0x10
 *   0x0835a6da  bne #0x835a6fe
 *   0x0835a6dc  cbnz r2, #0x835a6f2
 *   0x0835a6de  movw r2, #0x4808
 *   0x0835a6e2  tst r3, r2
 *   0x0835a6e4  beq #0x835a6f2
 *   0x0835a6e6  movw r2, #0xd77
 *   0x0835a6ea  ldr r1, [pc, #0x8c]
 *   0x0835a6ec  ldr r0, [pc, #0x8c]
 *   0x0835a6ee  bl #0x8366848
 *   0x0835a6f2  bl #0x835ec28
 *   0x0835a6f6  mov r0, r4
 *   0x0835a6f8  bl #0x8359d70
 *   0x0835a6fc  b #0x835a694
 *   0x0835a6fe  cmp r2, #0
 *   0x0835a700  bne #0x835a6f2
 *   0x0835a702  movw r2, #0x4828
 *   0x0835a706  tst r3, r2
 *   0x0835a708  beq #0x835a6f2
 *   0x0835a70a  movw r2, #0xd79
 *   0x0835a70e  b #0x835a6ea
 *   0x0835a710  cmp r3, #0x15
 *   0x0835a712  bne #0x835a722
 *   0x0835a714  ldrb.w r3, [r5, #0x57]
 *   0x0835a718  cmp r3, #1
 *   0x0835a71a  itt eq
 *   0x0835a71c  movs r3, #0x16
 *   0x0835a71e  strb.w r3, [r5, #0x20]
 *   0x0835a722  ldrb.w r3, [r5, #0x20]
 *   0x0835a726  and r3, r3, #0xfd
 *   0x0835a72a  cmp r3, #0x15
 *   0x0835a72c  bne #0x835a75a
 *   0x0835a72e  ldr r3, [pc, #0x34]
 *   0x0835a730  ldr.w r2, [r3, #0x408]
 *   0x0835a734  ldr r3, [r6, #0x40]
 *   0x0835a736  lsrs r3, r3, #0x16
 *   0x0835a738  ubfx r2, r2, #0, #0x16
 *   0x0835a73c  lsls r3, r3, #0x16
 *   0x0835a73e  orrs r3, r2
 *   0x0835a740  str r3, [r6, #0x40]
 *   0x0835a742  ldrb r2, [r4, #0x10]
 *   0x0835a744  ubfx r3, r3, #0x10, #0x10
 *   0x0835a748  bfi r3, r2, #6, #5
 *   0x0835a74c  strh.w r3, [r6, #0x42]
 *   0x0835a750  ldrb.w r1, [r5, #0x2b]
 *   0x0835a754  cbz r1, #0x835a780
 *   0x0835a756  movs r3, #0x13
 *   0x0835a758  b #0x8359ff8
 *   0x0835a75a  mov r0, r4
 *   0x0835a75c  bl #0x8359a78
 *   0x0835a760  b #0x835a750
 *   0x0835a780  mov r0, r4
 *   0x0835a782  bl #0x835973c
 *   0x0835a786  ldr.w r6, [r4, #0x234]
 *   0x0835a78a  cmp r0, #0
 *   0x0835a78c  beq #0x835a814
 *   0x0835a78e  ldrb r2, [r4, #0x10]
 *   0x0835a790  ldrb.w r3, [r4, #0x64]
 *   0x0835a794  cmp r2, r3
 *   0x0835a796  bhs #0x835a814
 *   0x0835a798  ldr r3, [pc, #0x1e0]
 *   0x0835a79a  ldm.w r3, {r0, r1}
 *   0x0835a79e  add r2, sp, #8
 *   0x0835a7a0  stm.w r2, {r0, r1}
 *   0x0835a7a4  ldr r3, [r6, #0x40]
 *   0x0835a7a6  cmp r3, r4
 *   0x0835a7a8  bne #0x835a810
 *   0x0835a7aa  ldrb.w r3, [r5, #0x29]
 *   0x0835a7ae  cbz r3, #0x835a7c0
 *   0x0835a7b0  ldrb.w r3, [r5, #0x2c]
 *   0x0835a7b4  cmp r3, #2
 *   0x0835a7b6  bhi #0x835a7f2
 *   0x0835a7b8  ldrb.w r3, [r4, #0x15c]
 *   0x0835a7bc  cmp r3, #9
 *   0x0835a7be  bhi #0x835a7f2
 *   0x0835a7c0  ldrb r3, [r4]
 *   0x0835a7c2  and r3, r3, #0x3f
 *   0x0835a7c6  strb.w r3, [r5, #0x20]
 *   0x0835a7ca  ldrb r3, [r4, #1]
 *   0x0835a7cc  bfc r3, #4, #1
 *   0x0835a7d0  mov r1, r2
 *   0x0835a7d2  strb r3, [r4, #1]
 *   0x0835a7d4  mov r0, r4
 *   0x0835a7d6  bl #0x8361790
 *   0x0835a7da  ldrb r3, [r4, #0x10]
 *   0x0835a7dc  ldr.w r2, [r4, #0xd8]
 *   0x0835a7e0  cmp r3, #1
 *   0x0835a7e2  ldrb r1, [r2, #7]
 *   0x0835a7e4  ite ls
 *   0x0835a7e6  movs r3, #0
 *   0x0835a7e8  movs r3, #1
 *   0x0835a7ea  bfi r1, r3, #4, #1
 *   0x0835a7ee  strb r1, [r2, #7]
 *   0x0835a7f0  b #0x8359ffc
 *   0x0835a7f2  ldrb.w r3, [r4, #0x1c9]
 *   0x0835a7f6  adds r3, #1
 *   0x0835a7f8  strb.w r3, [r4, #0x1c9]
 *   0x0835a7fc  movs r3, #1
 *   0x0835a7fe  strb.w r3, [r4, #0x1ca]
 *   0x0835a802  ldr r3, [pc, #0x17c]
 *   0x0835a804  ldm.w r3, {r0, r1}
 *   0x0835a808  movs r3, #0x1d
 *   0x0835a80a  stm.w r2, {r0, r1}
 *   0x0835a80e  b #0x835a7c6
 *   0x0835a810  movs r3, #0x1c
 *   0x0835a812  b #0x835a7c6
 *   0x0835a814  ldrb r2, [r4, #1]
 *   0x0835a816  lsls r0, r2, #0x1f
 *   0x0835a818  bpl #0x835a830
 *   0x0835a81a  ldr r3, [r6, #0x48]
 *   0x0835a81c  cbz r3, #0x835a830
 *   0x0835a81e  ands r2, r2, #8
 *   0x0835a822  it ne
 *   0x0835a824  ldrb.w r2, [r4, #0xe5]
 *   0x0835a828  movs r1, #0xb
 *   0x0835a82a  mov r0, r6
 *   0x0835a82c  bl #0x8362030
 *   0x0835a830  ldr.w r3, [r4, #0x234]
 *   0x0835a834  ldr r3, [r3, #0x44]
 *   0x0835a836  ldr.w r3, [r3, #0x23c]
 *   0x0835a83a  cmp r4, r3
 *   0x0835a83c  bne #0x835a84c
 *   0x0835a83e  ldrb r2, [r4, #0x10]
 *   0x0835a840  ldrb.w r3, [r4, #0x64]
 *   0x0835a844  cmp r2, r3
 *   0x0835a846  bne #0x835a892
 *   0x0835a848  ldrh r3, [r6, #0xa]
 *   0x0835a84a  cbnz r3, #0x835a8a0
 *   0x0835a84c  ldr r3, [pc, #0x134]
 *   0x0835a84e  ldm.w r3, {r0, r1}
 *   0x0835a852  movs r3, #0x1c
 *   0x0835a854  strb.w r3, [r5, #0x20]
 *   0x0835a858  ldr r3, [r5, #0x30]
 *   0x0835a85a  add r6, sp, #8
 *   0x0835a85c  cmp r3, r4
 *   0x0835a85e  stm.w r6, {r0, r1}
 *   0x0835a862  beq #0x835a8b6
 *   0x0835a864  bl #0x8359f4c
 *   0x0835a868  ldrb r3, [r4, #1]
 *   0x0835a86a  bfc r3, #4, #1
 *   0x0835a86e  strb r3, [r4, #1]
 *   0x0835a870  mov r1, r6
 *   0x0835a872  mov r0, r4
 *   0x0835a874  bl #0x8361790
 *   0x0835a878  ldrb r3, [r4, #0x10]
 *   0x0835a87a  ldr.w r2, [r4, #0xd8]
 *   0x0835a87e  cmp r3, #1
 *   0x0835a880  ldrb r1, [r2, #7]
 *   0x0835a882  ite ls
 *   0x0835a884  movs r3, #0
 *   0x0835a886  movs r3, #1
 *   0x0835a888  bfi r1, r3, #4, #1
 *   0x0835a88c  strb r1, [r2, #7]
 *   0x0835a88e  b.w #0x8359fe2
 *   0x0835a892  movs r1, #0
 *   0x0835a894  mov r0, r4
 *   0x0835a896  bl #0x835973c
 *   0x0835a89a  cmp r0, #0
 *   0x0835a89c  beq #0x835a848
 *   0x0835a89e  b #0x835a84c
 *   0x0835a8a0  ldrb r3, [r6, #0xa]
 *   0x0835a8a2  cmp r3, #0
 *   0x0835a8a4  ite ne
 *   0x0835a8a6  movs r3, #0x1a
 *   0x0835a8a8  movs r3, #0x19
 *   0x0835a8aa  strb.w r3, [r5, #0x20]
 *   0x0835a8ae  movs r3, #0
 *   0x0835a8b0  str r3, [r6, #0x40]
 *   0x0835a8b2  b.w #0x8359ffc
 *   0x0835a8b6  ldrb.w r1, [r4, #0x64]
 *   0x0835a8ba  adds r1, #1
 *   0x0835a8bc  add.w r2, r4, #0x88
 *   0x0835a8c0  uxtb r1, r1
 *   0x0835a8c2  mov r0, r4
 *   0x0835a8c4  bl #0x83599e0
 *   0x0835a8c8  ldr.w r3, [r4, #0x234]
 *   0x0835a8cc  ldr r2, [r3, #0x40]
 *   0x0835a8ce  cmp r2, r4
 *   0x0835a8d0  itt eq
 *   0x0835a8d2  movs r2, #0
 *   0x0835a8d4  str r2, [r3, #0x40]
 *   0x0835a8d6  b #0x835a864
 *   0x0835a8d8  mov r0, r4
 *   0x0835a8da  bl #0x83598b8
 *   0x0835a8de  cbz r0, #0x835a8f0
 *   0x0835a8e0  ldrb r3, [r4, #1]
 *   0x0835a8e2  bfc r3, #1, #1
 *   0x0835a8e6  strb r3, [r4, #1]
 *   0x0835a8e8  bl #0x835aad0
 *   0x0835a8ec  b.w #0x8359fe2
 *   0x0835a8f0  movs r0, #0xe
 *   0x0835a8f2  bl #0x8346828
 *   0x0835a8f6  ldr r3, [pc, #0x90]
 *   0x0835a8f8  ldrb r0, [r3, #4]
 *   0x0835a8fa  cmp r0, #0x1c
 *   0x0835a8fc  beq #0x835a902
 *   0x0835a8fe  bl #0x8358b38
 *   0x0835a902  mov r0, r4
 *   0x0835a904  bl #0x8359ec4
 *   0x0835a908  ldrb r2, [r4]
 *   0x0835a90a  and r3, r2, #6
 *   0x0835a90e  cmp r3, #6
 *   0x0835a910  beq #0x835a942
 *   0x0835a912  mov r0, r4
 *   0x0835a914  bl #0x8358b82
 *   0x0835a918  cbz r0, #0x835a942
 *   0x0835a91a  lsls r1, r2, #0x1f
 *   0x0835a91c  bpl #0x835a962
 *   0x0835a91e  ldr.w r3, [r4, #0xe0]
 *   0x0835a922  cbz r3, #0x835a95e
 *   0x0835a924  ldrh r2, [r3]
 *   0x0835a926  add r3, r2
 *   0x0835a928  movs r5, #0x3e
 *   0x0835a92a  strb r5, [r3, #1]
 *   0x0835a92c  ldr.w r0, [r4, #0xe0]
 *   0x0835a930  bl #0x836248c
 *   0x0835a934  movs r3, #0
 *   0x0835a936  str.w r3, [r4, #0xe0]
 *   0x0835a93a  mov r1, r5
 *   0x0835a93c  mov r0, r4
 *   0x0835a93e  bl #0x8358b58
 *   0x0835a942  ldrb r3, [r4]
 *   0x0835a944  lsls r3, r3, #0x1f
 *   0x0835a946  bpl.w #0x8359fe2
 *   0x0835a94a  ldr.w r3, [r4, #0xd4]
 *   0x0835a94e  ldr r0, [r4, #4]
 *   0x0835a950  ldrb r1, [r3, #8]
 *   0x0835a952  ubfx r1, r1, #1, #1
 *   0x0835a956  bl #0x83578e8
 *   0x0835a95a  b.w #0x8359fe2
 *   0x0835a95e  movs r1, #8
 *   0x0835a960  b #0x835a93c
 *   0x0835a962  movw r3, #0x802
 *   0x0835a966  strh.w r3, [r4, #0xe4]
 *   0x0835a96a  ldr r3, [r4, #8]
 *   0x0835a96c  orn r2, r2, #0x7f
 *   0x0835a970  adds r3, #1
 *   0x0835a972  strb r2, [r4]
 *   0x0835a974  strh.w r3, [r4, #0xe6]
 *   0x0835a978  b #0x835a942
 * Proof decides: this file converts nothing until the ae2_probe
 * ladder records C-byte or C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08346828(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083578e8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08358b38(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08358b58(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08358b82(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08358c7c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083591ae(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083591c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08359290(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0835946a(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083594b4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08359504(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083595c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08359620(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0835973c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083598b8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083599e0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08359a78(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08359be4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08359cc4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08359d14(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08359d44(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08359d70(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08359ec4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08359f4c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0835aad0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0835e5b8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0835e6c4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0835e968(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0835ebb8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0835ec28(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083611f6(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0836143e(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08361790(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08362030(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0836248c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08364244(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08364b24(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08366168(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08366848(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t fn_08359f4c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08359f4c;
L08359f4c:
    *(uint32_t *)(_frame + 1004) = r4;
    *(uint32_t *)(_frame + 1008) = r5;
    *(uint32_t *)(_frame + 1012) = r6;
    *(uint32_t *)(_frame + 1016) = r7;
    *(uint32_t *)(_frame + 1020) = lr_;
    r5 = 0x0402445Cu;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 32));
    r4 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 36));
    { int64_t _d = (int64_t)(r3) - (0x00000005u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000005u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    r7 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 212));
    r6 = *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r4 + 212)) + 4);
    { int64_t _d = (int64_t)(r2) - (0x00000018u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000018u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L08359fe2;
L08359f62:
    switch (r2) {
    case 0: goto L08359f98;
    case 1: goto L0835a3fe;
    case 2: goto L08359fe2;
    case 3: goto L08359fe2;
    case 4: goto L0835a002;
    case 5: goto L0835a498;
    case 6: goto L0835a084;
    case 7: goto L0835a2ca;
    case 8: goto L0835a2ca;
    case 9: goto L0835a170;
    case 10: goto L0835a2c6;
    case 11: goto L0835a2ca;
    case 12: goto L0835a2ca;
    case 13: goto L0835a8d8;
    case 14: goto L0835a8f0;
    case 15: goto L0835a626;
    case 16: goto L0835a710;
    case 17: goto L0835a710;
    case 18: goto L0835a710;
    case 19: goto L0835a710;
    case 20: goto L0835a52c;
    case 21: goto L0835a58e;
    case 22: goto L0835a626;
    case 23: goto L0835a8d8;
    case 24: goto L0835a8f0;
    default: return r0; }
L08359f98:
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 579));
    { uint64_t _s = (uint64_t)(r0) + (0x00000050u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000050u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r0 = ext_08359d44(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000001u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08359fe6;
L08359fa6:
    r0 = r4;
    r0 = ext_08359290(r0, r1, r2, r3);
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 156));
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 152));
    r0 = ext_0835e968(r0, r1, r2, r3);
    r3 = 0xB0010000u;
    r2 = 0xA325u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 784)) = (uint32_t)r2;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 420)) = (uint8_t)r2;
    r0 = r4;
    r0 = ext_08358c7c(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 3));
    { int64_t _d = (int64_t)(r3) - (0x0000001Au);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x0000001Au)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r3 = sh_lsl(r3, 0x00000004u);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 33)) = (uint8_t)r3;
    r3 = 0x00000006u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 28)) = (uint32_t)r3;
    r3 = 0x0000000Bu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L08359fde:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 32)) = (uint8_t)r3;
L08359fe2:
    r4 = *(uint32_t *)(_frame + 1004);
    r5 = *(uint32_t *)(_frame + 1008);
    r6 = *(uint32_t *)(_frame + 1012);
    r7 = *(uint32_t *)(_frame + 1016);
    return r0;
L08359fe6:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 512));
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 512)) = (uint32_t)r3;
    r0 = r4;
    r0 = ext_08359a78(r0, r1, r2, r3);
    r3 = 0x0000000Du;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L08359ff8:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 32)) = (uint8_t)r3;
L08359ffc:
    r0 = func_08359f4c(r0, r1, r2, r3);
    goto L08359fe2;
L0835a002:
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 580));
    { uint64_t _s = (uint64_t)(r0) + (0x00000045u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000045u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r0 = ext_08359d44(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000001u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0835a070;
L0835a010:
    r6 = 0xB0010000u;
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 156));
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 152));
    r0 = ext_0835e968(r0, r1, r2, r3);
    r3 = 0x000000EBu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 784)) = (uint32_t)r3;
    r3 = 0x00000002u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 420)) = (uint8_t)r3;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 184));
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 188));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 492)) = (uint32_t)r2;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 496)) = (uint32_t)r3;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 136));
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 140));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 500)) = (uint32_t)r2;
    r0 = r4;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 504)) = (uint32_t)r3;
    r0 = ext_08358c7c(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 3));
    { int64_t _d = (int64_t)(r3) - (0x0000001Au);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x0000001Au)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r3 = sh_lsl(r3, 0x00000004u);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 33)) = (uint8_t)r3;
    r3 = 0x14245A60u;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 268));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3)) = (uint32_t)r2;
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6 + 272));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 4)) = (uint16_t)r2;
    r3 = 0x00000006u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 28)) = (uint32_t)r3;
    r3 = 0x0000000Eu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08359fde;
L0835a070:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 512));
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 512)) = (uint32_t)r3;
    r0 = r4;
    r0 = ext_08359a78(r0, r1, r2, r3);
    r3 = 0x00000011u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08359ff8;
L0835a084:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 87));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0835a10c;
L0835a08c:
    r3 = 0xB0010000u;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 1540));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 220)) = (uint16_t)r3;
    r3 = 0x0000000Cu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0835a098:
    r0 = r4;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 32)) = (uint8_t)r3;
    r0 = ext_08359a78(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 336));
    if (r3 == 0) goto L0835a0bc;
L0835a0a8:
    r1 = 0xFFFFFFFFu;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 36));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 4)) = (uint32_t)r1;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 13)) = (uint8_t)r1;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 216));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 52));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 18)) = (uint16_t)r2;
L0835a0bc:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 220));
    r5 = sh_lsl(r3, 0x0000001Fu);
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L0835a116;
L0835a0c4:
    r2 = 0x04298478u;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 8));
    r0 = r4;
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 8)) = (uint32_t)r3;
    r0 = ext_083591c0(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 138));
    r0 = 0x2710u;
    r1 = r4 + 0x00000080u;
    r2 = r4 + 0x000000B0u;
    r0 = r3 * r0;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0835e6c4(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 8));
    r0 = (r3 >> 1) & 0x00000001u;
    r3 = 0x00000006u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r0 * r3;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    r3 = r3 + 0x00000106u;
    r0 = r0 + r3;
    r0 = ext_08364244(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    r0 = 0x00000005u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3));
    r0 = ext_08364b24(r0, r1, r2, r3);
    goto L08359ffc;
L0835a10c:
    r3 = 0x00000004u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 220)) = (uint16_t)r3;
    r3 = 0x0000000Du;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0835a098;
L0835a116:
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 325));
    { int64_t _d = (int64_t)(r1) - (0x000000FFu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x000000FFu)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = (r3 & 0x00000010u);
    if (!fZ) goto L0835a144;
L0835a122:
    if (r2 != 0) goto L0835a138;
L0835a124:
    r2 = 0x4808u;
    _res = (r3 & r2);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0835a138;
L0835a12c:
    r2 = 0x0BF6u;
L0835a130:
    r1 = 0x083310D0u;
    r0 = 0x0832E881u;
    r0 = ext_08366848(r0, r1, r2, r3);
L0835a138:
    r0 = ext_0835ec28(r0, r1, r2, r3);
    r0 = r4;
    r0 = ext_08359d70(r0, r1, r2, r3);
    goto L08359ffc;
L0835a144:
    { int64_t _d = (int64_t)(r2) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000000u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0835a138;
L0835a148:
    r2 = 0x4828u;
    _res = (r3 & r2);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0835a138;
L0835a150:
    r2 = 0x0BF8u;
    goto L0835a130;
L0835a170:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 87));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0835a2b0;
L0835a17a:
    r3 = 0xB0010000u;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 1540));
    r3 = r3 & 0xFFFFu;
L0835a182:
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 220)) = (uint16_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 336));
    if (r3 == 0) goto L0835a19e;
L0835a18c:
    r2 = 0xFFFFFFFFu;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 4)) = (uint32_t)r2;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 13)) = (uint8_t)r2;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 216));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 52));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 18)) = (uint16_t)r2;
L0835a19e:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 220));
    r0 = sh_lsl(r3, 0x0000001Fu);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L0835a1d8;
L0835a1a6:
    r2 = 0x04298478u;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 8));
    r0 = r4;
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 8)) = (uint32_t)r3;
    r0 = ext_083591c0(r0, r1, r2, r3);
    r0 = r4;
    r0 = ext_08359290(r0, r1, r2, r3);
    r3 = 0xB0010000u;
    r2 = 0x00000023u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 784)) = (uint32_t)r2;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 420)) = (uint8_t)r2;
    r3 = 0x0000000Fu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 32)) = (uint8_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    r0 = 0x00000005u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3));
    r0 = ext_08364b24(r0, r1, r2, r3);
L0835a1d8:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 220));
    r3 = (r3 & 0x00000011u);
    if (r3 == 0) goto L0835a23e;
L0835a1e2:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 564));
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 3));
    { uint64_t _s = (uint64_t)(r1) + (0x0000001Au);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r1) ^ _res) & ((0x0000001Au) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    r1 = r1 & 0xFFu;
    r0 = r6 + 0x0000006Cu;
    r0 = ext_0835e5b8(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 136));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 168)) = (uint32_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 140));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 172)) = (uint16_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 138));
    r0 = 0x2710u;
    r0 = r3 * r0;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = r4 + 0x000000B0u;
    r1 = r4 + 0x00000080u;
    r0 = ext_0835e6c4(r0, r1, r2, r3);
    r0 = r4;
    r0 = ext_0836143e(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 8));
    r0 = (r3 >> 1) & 0x00000001u;
    r3 = 0x00000006u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r0 * r3;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    r3 = r3 + 0x00000106u;
    r0 = r0 + r3;
    r0 = ext_08364244(r0, r1, r2, r3);
    r0 = r4;
    r0 = ext_08359cc4(r0, r1, r2, r3);
L0835a23e:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 87));
    if (r3 != 0) goto L0835a266;
L0835a244:
    r3 = 0xB0010000u;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 1032));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 64));
    r3 = sh_lsr(r3, 0x00000016u);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r2 = (r2 >> 0) & 0x003FFFFFu;
    r3 = sh_lsl(r3, 0x00000016u);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r3 = (r3 | r2);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 64)) = (uint32_t)r3;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 16));
    r3 = (r3 >> 16) & 0x0000FFFFu;
    r3 = (r3 & ~0x000007C0u) | ((r2 << 6) & 0x000007C0u);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6 + 66)) = (uint16_t)r3;
L0835a266:
    r0 = r4;
    r0 = ext_08359a78(r0, r1, r2, r3);
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 220));
    r1 = sh_lsl(r3, 0x0000001Fu);
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (fN) goto L08359fe2;
L0835a276:
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 325));
    { int64_t _d = (int64_t)(r1) - (0x000000FFu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x000000FFu)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = (r3 & 0x00000010u);
    if (!fZ) goto L0835a2b4;
L0835a282:
    if (r2 != 0) goto L0835a298;
L0835a284:
    r2 = 0x4808u;
    _res = (r3 & r2);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0835a298;
L0835a28c:
    r2 = 0x0C47u;
L0835a290:
    r1 = 0x083310D0u;
    r0 = 0x0832E881u;
    r0 = ext_08366848(r0, r1, r2, r3);
L0835a298:
    r0 = ext_0835ec28(r0, r1, r2, r3);
    r0 = r4;
    r0 = ext_08359d70(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 87));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r3 = 0x00000010u;
    }
    if (!fZ) {
        r3 = 0x00000011u;
    }
    goto L08359ff8;
L0835a2b0:
    r3 = 0x00000004u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0835a182;
L0835a2b4:
    { int64_t _d = (int64_t)(r2) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000000u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0835a298;
L0835a2b8:
    r2 = 0x4828u;
    _res = (r3 & r2);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0835a298;
L0835a2c0:
    r2 = 0x0C49u;
    goto L0835a290;
L0835a2c6:
    r3 = 0x00000010u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08359ff8;
L0835a2ca:
    { int64_t _d = (int64_t)(r3) - (0x0000000Cu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x0000000Cu)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0835a2f0;
L0835a2ce:
    r3 = 0xB0010000u;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 1032));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 64));
    r3 = sh_lsr(r3, 0x00000016u);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r2 = (r2 >> 0) & 0x003FFFFFu;
    r3 = sh_lsl(r3, 0x00000016u);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r3 = (r3 | r2);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 64)) = (uint32_t)r3;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 16));
    r3 = (r3 >> 16) & 0x0000FFFFu;
    r3 = (r3 & ~0x000007C0u) | ((r2 << 6) & 0x000007C0u);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6 + 66)) = (uint16_t)r3;
L0835a2f0:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 43));
    if (r3 == 0) goto L0835a30e;
L0835a2f6:
    r3 = 0x00000013u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 32)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 16));
    *(volatile uint32_t *)((_frame + 984)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 8));
    r1 = 0x060CDB49u;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0835a306:
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08366168(r0, r1, r2, r3);
    goto L08359ffc;
L0835a30e:
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r4;
    r0 = ext_0835973c(r0, r1, r2, r3);
    r6 = (uint32_t)(uintptr_t)(_frame + 984) + 0x00000008u;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0835a398;
L0835a31c:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 16));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 100));
    { int64_t _d = (int64_t)(r2) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r3)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fC) goto L0835a398;
L0835a326:
    r3 = 0x04024490u;
    r0 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)r3 + 0);
    r1 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)r3 + 4);
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)r6 + 0) = r0;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)r6 + 4) = r1;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 564));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 64));
    { int64_t _d = (int64_t)(r2) - (r4);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r4)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0835a394;
L0835a33a:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 41));
    if (r2 != 0) goto L0835a378;
L0835a340:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4));
    r3 = (r3 & 0x0000003Fu);
L0835a346:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 32)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1));
    r3 &= ~0x00000010u;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1)) = (uint8_t)r3;
    r1 = r6;
    r0 = r4;
    r0 = ext_08361790(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 16));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 216));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 7));
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((!fC || fZ)) {
        r3 = 0x00000000u;
    }
    if ((fC && !fZ)) {
        r3 = 0x00000001u;
    }
    r1 = (r1 & ~0x00000010u) | ((r3 << 4) & 0x00000010u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 7)) = (uint8_t)r1;
    r0 = r4;
    r0 = ext_083591ae(r0, r1, r2, r3);
    goto L08359ffc;
L0835a378:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 457));
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 8));
    r1 = *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r3 + 8)) + 4);
    { uint64_t _s = (uint64_t)(r2) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r2) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 457)) = (uint8_t)r2;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 458)) = (uint8_t)r2;
    r3 = 0x00000013u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)r6 + 0) = r0;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)r6 + 4) = r1;
    goto L0835a346;
L0835a394:
    r3 = 0x00000012u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0835a346;
L0835a398:
    r2 = 0x040244A0u;
    r3 = 0x00000012u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)r2 + 0);
    r1 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)r2 + 4);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 32)) = (uint8_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 48));
    { int64_t _d = (int64_t)(r3) - (r4);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r4)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)r6 + 0) = r0;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)r6 + 4) = r1;
    if (!fZ) goto L0835a3cc;
L0835a3ae:
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 100));
    { uint64_t _s = (uint64_t)(r1) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r1) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    { int64_t _d = (int64_t)(r2) - (0x00000010u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000010u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    r1 = r1 & 0xFFu;
    r0 = r4;
    r0 = ext_083599e0(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 564));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 64));
    { int64_t _d = (int64_t)(r2) - (r4);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r4)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* itt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r2 = 0x00000000u;
    }
    if (fZ) {
        *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 64)) = (uint32_t)r2;
    }
L0835a3cc:
    r0 = func_08359f4c(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1));
    r3 &= ~0x00000010u;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1)) = (uint8_t)r3;
    r1 = r6;
    r0 = r4;
    r0 = ext_08361790(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 16));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 216));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 7));
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((!fC || fZ)) {
        r3 = 0x00000000u;
    }
    if ((fC && !fZ)) {
        r3 = 0x00000001u;
    }
    r1 = (r1 & ~0x00000010u) | ((r3 << 4) & 0x00000010u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 7)) = (uint8_t)r1;
    r0 = r4;
    r0 = ext_083591ae(r0, r1, r2, r3);
    goto L08359fe2;
L0835a3fe:
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 579));
    { uint64_t _s = (uint64_t)(r0) + (0x00000053u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000053u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r0 = ext_08359d44(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000001u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0835a454;
L0835a40c:
    r3 = 0x00000015u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r6 + 0x0000002Cu;
    r0 = r4;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 32)) = (uint8_t)r3;
    r0 = ext_083594b4(r0, r1, r2, r3);
    r0 = r4;
    r0 = ext_083595c0(r0, r1, r2, r3);
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 156));
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 152));
    r0 = ext_0835e968(r0, r1, r2, r3);
    r3 = 0xB0010000u;
    r2 = 0x00000027u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 784)) = (uint32_t)r2;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 420)) = (uint8_t)r2;
    r0 = r4;
    r0 = ext_08359a78(r0, r1, r2, r3);
    r3 = 0x00000006u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 564));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 28)) = (uint32_t)r3;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000009u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08362030(r0, r1, r2, r3);
    goto L08359fe2;
L0835a454:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 512));
    r1 = 0x060CDB8Fu;
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 512)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 16));
    *(volatile uint32_t *)((_frame + 988)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 8));
    *(volatile uint32_t *)((_frame + 984)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    r2 = 0x00000003u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08366168(r0, r1, r2, r3);
    r3 = 0x00000016u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08359ff8;
L0835a498:
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r4;
    r0 = ext_0835946a(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 16));
    { int64_t _d = (int64_t)(r3) - (r0);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r0)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0835a51e;
L0835a4a6:
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 580));
    { uint64_t _s = (uint64_t)(r0) + (0x00000047u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000047u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r0 = ext_08359d44(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000001u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0835a51e;
L0835a4b4:
    r1 = r6 + 0x00000034u;
    r0 = r4;
    r6 = 0xB0010000u;
    r0 = ext_083594b4(r0, r1, r2, r3);
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 156));
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 152));
    r0 = ext_0835e968(r0, r1, r2, r3);
    r3 = 0x000000EBu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 784)) = (uint32_t)r3;
    r3 = 0x00000002u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 420)) = (uint8_t)r3;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 184));
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 188));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 492)) = (uint32_t)r2;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 496)) = (uint32_t)r3;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 136));
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 140));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 500)) = (uint32_t)r2;
    r0 = r4;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 504)) = (uint32_t)r3;
    r0 = ext_08358c7c(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 3));
    { int64_t _d = (int64_t)(r3) - (0x0000001Au);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x0000001Au)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r3 = sh_lsl(r3, 0x00000004u);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 33)) = (uint8_t)r3;
    r3 = 0x14245A60u;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 268));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3)) = (uint32_t)r2;
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6 + 272));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 4)) = (uint16_t)r2;
    r3 = 0x00000006u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 28)) = (uint32_t)r3;
    r3 = 0x00000014u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08359fde;
L0835a51e:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 512));
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 512)) = (uint32_t)r3;
    r3 = 0x00000018u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08359ff8;
L0835a52c:
    r3 = 0x0000001Cu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000050u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 32)) = (uint8_t)r3;
    r0 = ext_08359d14(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000001u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0835a578;
L0835a53c:
    r6 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 564));
    r7 = 0xB0010000u;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 52));
    r2 = *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r6 + 52)) + 4);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 388)) = (uint32_t)r3;
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 101));
    { uint64_t _s = (uint64_t)(r2) + (0x0000002Cu);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r2) ^ _res) & ((0x0000002Cu) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    r0 = r4 + 0x0000001Cu;
    r0 = ext_083611f6(r0, r1, r2, r3);
    r0 = r4;
    r0 = ext_08359620(r0, r1, r2, r3);
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6 + 40));
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 36));
    r0 = ext_0835e968(r0, r1, r2, r3);
    r3 = 0x00000027u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 784)) = (uint32_t)r3;
    r3 = 0x00000002u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 420)) = (uint8_t)r3;
    r3 = 0x00000006u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 28)) = (uint32_t)r3;
    goto L08359fe2;
L0835a578:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 512));
    r1 = 0x060CDBCAu;
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 512)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 16));
    *(volatile uint32_t *)((_frame + 984)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 8));
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0835a306;
L0835a58e:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 564));
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 10)) = (uint8_t)r2;
    r0 = 0x0000004Bu;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08359d14(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000001u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0835a60a;
L0835a5a0:
    r7 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 564));
    r6 = 0xB0010000u;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 52));
    r2 = *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r7 + 52)) + 4);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 388)) = (uint32_t)r3;
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 101));
    { uint64_t _s = (uint64_t)(r2) + (0x00000034u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r2) ^ _res) & ((0x00000034u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    r0 = r4 + 0x0000001Cu;
    r0 = ext_083611f6(r0, r1, r2, r3);
    r3 = 0x14245FFCu;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 4));
    if (r3 == 0) goto L0835a604;
L0835a5c2:
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 456)) = (uint32_t)r3;
L0835a5c6:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 44));
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r7 + 48));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 492)) = (uint32_t)r2;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 496)) = (uint32_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r7 + 24));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 20));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 500)) = (uint32_t)r2;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 504)) = (uint32_t)r3;
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r7 + 40));
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 36));
    r0 = ext_0835e968(r0, r1, r2, r3);
    r3 = 0x000000EBu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 784)) = (uint32_t)r3;
    r3 = 0x00000002u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 420)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 3));
    { int64_t _d = (int64_t)(r3) - (0x0000001Au);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x0000001Au)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r3 = sh_lsl(r3, 0x00000004u);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 33)) = (uint8_t)r3;
    r3 = 0x00000006u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 28)) = (uint32_t)r3;
    r3 = 0x0000001Bu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08359fde;
L0835a604:
    r0 = ext_0835ebb8(r0, r1, r2, r3);
    goto L0835a5c6;
L0835a60a:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 512));
    r1 = 0x060CDC02u;
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 512)) = (uint32_t)r3;
    r3 = 0x0000001Cu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 32)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 16));
    *(volatile uint32_t *)((_frame + 984)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 8));
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0835a306;
L0835a626:
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 87));
    { int64_t _d = (int64_t)(r1) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000000u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0835a6aa;
L0835a62e:
    r2 = 0xB0010000u;
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2 + 1540));
L0835a634:
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 220)) = (uint16_t)r2;
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 220));
    r2 = sh_lsl(r2, 0x0000001Du);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (fN) goto L0835a6b8;
L0835a640:
    { int64_t _d = (int64_t)(r3) - (0x00000014u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000014u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0835a650;
L0835a644:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 33));
    r7 = sh_lsl(r3, 0x0000001Cu);
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fZ) goto L0835a650;
L0835a64c:
    r0 = ext_08359be4(r0, r1, r2, r3);
L0835a650:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 32));
    { int64_t _d = (int64_t)(r3) - (0x00000014u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000014u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0835a6cc;
L0835a658:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 220));
    r2 = (r3 & 0x00000001u);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0835a67a;
L0835a662:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 336));
    if (r3 == 0) goto L0835a67a;
L0835a668:
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 36));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 13)) = (uint8_t)r2;
    r0 = 0xFFFFFFFFu;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 4)) = (uint32_t)r0;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 216));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 52));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 18)) = (uint16_t)r2;
L0835a67a:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 87));
    if (r3 != 0) goto L0835a6c8;
L0835a680:
    r3 = 0x00000017u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0835a682:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 32)) = (uint8_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 220));
    r6 = sh_lsl(r3, 0x0000001Fu);
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L0835a6d0;
L0835a68e:
    r0 = r4;
    r0 = ext_08359504(r0, r1, r2, r3);
L0835a694:
    r0 = func_08359f4c(r0, r1, r2, r3);
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 220));
    r5 = sh_lsl(r3, 0x0000001Fu);
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L08359fe2;
L0835a6a2:
    r0 = r4;
    r0 = ext_08359cc4(r0, r1, r2, r3);
    goto L08359fe2;
L0835a6aa:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 512));
    { uint64_t _s = (uint64_t)(r2) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r2) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 512)) = (uint32_t)r2;
    r2 = 0x00000004u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0835a634;
L0835a6b8:
    { int64_t _d = (int64_t)(r3) - (0x0000001Bu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x0000001Bu)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0835a650;
L0835a6bc:
    { int64_t _d = (int64_t)(r1) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000000u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0835a650;
L0835a6c0:
    r0 = r4;
    r0 = ext_08359a78(r0, r1, r2, r3);
    goto L0835a650;
L0835a6c8:
    r3 = 0x00000018u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0835a682;
L0835a6cc:
    r3 = 0x0000001Cu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0835a682;
L0835a6d0:
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 325));
    { int64_t _d = (int64_t)(r1) - (0x000000FFu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x000000FFu)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = (r3 & 0x00000010u);
    if (!fZ) goto L0835a6fe;
L0835a6dc:
    if (r2 != 0) goto L0835a6f2;
L0835a6de:
    r2 = 0x4808u;
    _res = (r3 & r2);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0835a6f2;
L0835a6e6:
    r2 = 0x0D77u;
L0835a6ea:
    r1 = 0x083310D0u;
    r0 = 0x0832E881u;
    r0 = ext_08366848(r0, r1, r2, r3);
L0835a6f2:
    r0 = ext_0835ec28(r0, r1, r2, r3);
    r0 = r4;
    r0 = ext_08359d70(r0, r1, r2, r3);
    goto L0835a694;
L0835a6fe:
    { int64_t _d = (int64_t)(r2) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000000u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0835a6f2;
L0835a702:
    r2 = 0x4828u;
    _res = (r3 & r2);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0835a6f2;
L0835a70a:
    r2 = 0x0D79u;
    goto L0835a6ea;
L0835a710:
    { int64_t _d = (int64_t)(r3) - (0x00000015u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000015u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0835a722;
L0835a714:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 87));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* itt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r3 = 0x00000016u;
    }
    if (fZ) {
        *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 32)) = (uint8_t)r3;
    }
L0835a722:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 32));
    r3 = (r3 & 0x000000FDu);
    { int64_t _d = (int64_t)(r3) - (0x00000015u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000015u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0835a75a;
L0835a72e:
    r3 = 0xB0010000u;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 1032));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 64));
    r3 = sh_lsr(r3, 0x00000016u);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r2 = (r2 >> 0) & 0x003FFFFFu;
    r3 = sh_lsl(r3, 0x00000016u);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r3 = (r3 | r2);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 64)) = (uint32_t)r3;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 16));
    r3 = (r3 >> 16) & 0x0000FFFFu;
    r3 = (r3 & ~0x000007C0u) | ((r2 << 6) & 0x000007C0u);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6 + 66)) = (uint16_t)r3;
L0835a750:
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 43));
    if (r1 == 0) goto L0835a780;
L0835a756:
    r3 = 0x00000013u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08359ff8;
L0835a75a:
    r0 = r4;
    r0 = ext_08359a78(r0, r1, r2, r3);
    goto L0835a750;
L0835a780:
    r0 = r4;
    r0 = ext_0835973c(r0, r1, r2, r3);
    r6 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 564));
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0835a814;
L0835a78e:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 16));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 100));
    { int64_t _d = (int64_t)(r2) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r3)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fC) goto L0835a814;
L0835a798:
    r3 = 0x04024490u;
    r0 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)r3 + 0);
    r1 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)r3 + 4);
    r2 = (uint32_t)(uintptr_t)(_frame + 984) + 0x00000008u;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)r2 + 0) = r0;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)r2 + 4) = r1;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 64));
    { int64_t _d = (int64_t)(r3) - (r4);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r4)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0835a810;
L0835a7aa:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 41));
    if (r3 == 0) goto L0835a7c0;
L0835a7b0:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 44));
    { int64_t _d = (int64_t)(r3) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000002u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L0835a7f2;
L0835a7b8:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 348));
    { int64_t _d = (int64_t)(r3) - (0x00000009u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000009u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L0835a7f2;
L0835a7c0:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4));
    r3 = (r3 & 0x0000003Fu);
L0835a7c6:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 32)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1));
    r3 &= ~0x00000010u;
    r1 = r2;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1)) = (uint8_t)r3;
    r0 = r4;
    r0 = ext_08361790(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 16));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 216));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 7));
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((!fC || fZ)) {
        r3 = 0x00000000u;
    }
    if ((fC && !fZ)) {
        r3 = 0x00000001u;
    }
    r1 = (r1 & ~0x00000010u) | ((r3 << 4) & 0x00000010u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 7)) = (uint8_t)r1;
    goto L08359ffc;
L0835a7f2:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 457));
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 457)) = (uint8_t)r3;
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 458)) = (uint8_t)r3;
    r3 = 0x04024498u;
    r0 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)r3 + 0);
    r1 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)r3 + 4);
    r3 = 0x0000001Du;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)r2 + 0) = r0;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)r2 + 4) = r1;
    goto L0835a7c6;
L0835a810:
    r3 = 0x0000001Cu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0835a7c6;
L0835a814:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1));
    r0 = sh_lsl(r2, 0x0000001Fu);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L0835a830;
L0835a81a:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 72));
    if (r3 == 0) goto L0835a830;
L0835a81e:
    r2 = (r2 & 0x00000008u);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 229));
    }
    r1 = 0x0000000Bu;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r6;
    r0 = ext_08362030(r0, r1, r2, r3);
L0835a830:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 564));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 68));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 572));
    { int64_t _d = (int64_t)(r4) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (r3)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0835a84c;
L0835a83e:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 16));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 100));
    { int64_t _d = (int64_t)(r2) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r3)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0835a892;
L0835a848:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6 + 10));
    if (r3 != 0) goto L0835a8a0;
L0835a84c:
    r3 = 0x040244A0u;
    r0 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)r3 + 0);
    r1 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)r3 + 4);
    r3 = 0x0000001Cu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 32)) = (uint8_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 48));
    r6 = (uint32_t)(uintptr_t)(_frame + 984) + 0x00000008u;
    { int64_t _d = (int64_t)(r3) - (r4);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r4)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)r6 + 0) = r0;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)r6 + 4) = r1;
    if (fZ) goto L0835a8b6;
L0835a864:
    r0 = func_08359f4c(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1));
    r3 &= ~0x00000010u;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1)) = (uint8_t)r3;
    r1 = r6;
    r0 = r4;
    r0 = ext_08361790(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 16));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 216));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 7));
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((!fC || fZ)) {
        r3 = 0x00000000u;
    }
    if ((fC && !fZ)) {
        r3 = 0x00000001u;
    }
    r1 = (r1 & ~0x00000010u) | ((r3 << 4) & 0x00000010u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 7)) = (uint8_t)r1;
    goto L08359fe2;
L0835a892:
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r4;
    r0 = ext_0835973c(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0835a848;
L0835a89e:
    goto L0835a84c;
L0835a8a0:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 10));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r3 = 0x0000001Au;
    }
    if (fZ) {
        r3 = 0x00000019u;
    }
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 32)) = (uint8_t)r3;
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 64)) = (uint32_t)r3;
    goto L08359ffc;
L0835a8b6:
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 100));
    { uint64_t _s = (uint64_t)(r1) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r1) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    r2 = r4 + 0x00000088u;
    r1 = r1 & 0xFFu;
    r0 = r4;
    r0 = ext_083599e0(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 564));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 64));
    { int64_t _d = (int64_t)(r2) - (r4);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r4)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* itt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r2 = 0x00000000u;
    }
    if (fZ) {
        *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 64)) = (uint32_t)r2;
    }
    goto L0835a864;
L0835a8d8:
    r0 = r4;
    r0 = ext_083598b8(r0, r1, r2, r3);
    if (r0 == 0) goto L0835a8f0;
L0835a8e0:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1));
    r3 &= ~0x00000002u;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1)) = (uint8_t)r3;
    r0 = ext_0835aad0(r0, r1, r2, r3);
    goto L08359fe2;
L0835a8f0:
    r0 = 0x0000000Eu;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08346828(r0, r1, r2, r3);
    r3 = 0x04026C30u;
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 4));
    { int64_t _d = (int64_t)(r0) - (0x0000001Cu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x0000001Cu)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0835a902;
L0835a8fe:
    r0 = ext_08358b38(r0, r1, r2, r3);
L0835a902:
    r0 = r4;
    r0 = ext_08359ec4(r0, r1, r2, r3);
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4));
    r3 = (r2 & 0x00000006u);
    { int64_t _d = (int64_t)(r3) - (0x00000006u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000006u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0835a942;
L0835a912:
    r0 = r4;
    r0 = ext_08358b82(r0, r1, r2, r3);
    if (r0 == 0) goto L0835a942;
L0835a91a:
    r1 = sh_lsl(r2, 0x0000001Fu);
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L0835a962;
L0835a91e:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 224));
    if (r3 == 0) goto L0835a95e;
L0835a924:
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3));
    r3 = r3 + r2;
    r5 = 0x0000003Eu;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 1)) = (uint8_t)r5;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 224));
    r0 = ext_0836248c(r0, r1, r2, r3);
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 224)) = (uint32_t)r3;
    r1 = r5;
L0835a93c:
    r0 = r4;
    r0 = ext_08358b58(r0, r1, r2, r3);
L0835a942:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4));
    r3 = sh_lsl(r3, 0x0000001Fu);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L08359fe2;
L0835a94a:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 212));
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 8));
    r1 = (r1 >> 1) & 0x00000001u;
    r0 = ext_083578e8(r0, r1, r2, r3);
    goto L08359fe2;
L0835a95e:
    r1 = 0x00000008u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0835a93c;
L0835a962:
    r3 = 0x0802u;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 228)) = (uint16_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 8));
    r2 = (r2 | ~0x0000007Fu);
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4)) = (uint8_t)r2;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 230)) = (uint16_t)r3;
    goto L0835a942;
    return r0;
}

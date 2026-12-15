/*
 * func_082db0b4 — S865 CM4 image, flash 0x082DB0B4, 1106 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x082db0b4  push.w {r0, r1, r2, r4, r5, r6, r7, r8, sb, lr}
 *   0x082db0b8  ldr r4, [pc, #0x29c]
 *   0x082db0ba  ldr r5, [pc, #0x2a0]
 *   0x082db0bc  ldr.w r6, [r4, #0x22c]
 *   0x082db0c0  ldrb.w r3, [r5, #0x20]
 *   0x082db0c4  ldr r7, [r6, #0xc]
 *   0x082db0c6  cmp r3, #4
 *   0x082db0c8  bhi.w #0x82db1ee
 *   0x082db0cc  tbh [pc, r3, lsl #1]
 *   0x082db0da  movs r2, #6
 *   0x082db0dc  adds r1, r7, r2
 *   0x082db0de  ldr r0, [pc, #0x280]
 *   0x082db0e0  ldr.w r8, [pc, #0x288]
 *   0x082db0e4  ldr.w sb, [pc, #0x294]
 *   0x082db0e8  bl #0x8309de0
 *   0x082db0ec  mov r1, r7
 *   0x082db0ee  movs r2, #5
 *   0x082db0f0  ldr r0, [pc, #0x270]
 *   0x082db0f2  bl #0x8309de0
 *   0x082db0f6  ldr r3, [pc, #0x270]
 *   0x082db0f8  ldrb.w r2, [r7, #0x24]
 *   0x082db0fc  strb r2, [r3]
 *   0x082db0fe  bl #0x8309d50
 *   0x082db102  str.w sb, [r8, #0x184]
 *   0x082db106  add.w r0, r7, #0x48
 *   0x082db10a  bl #0x8308be0
 *   0x082db10e  ldrb.w r3, [r6, #0x19c]
 *   0x082db112  cbz r3, #0x82db130
 *   0x082db114  ldr r2, [r5, #0x38]
 *   0x082db116  ldr.w r3, [r8, #0x1b4]
 *   0x082db11a  bfi r3, r2, #0x10, #0xc
 *   0x082db11e  str.w r3, [r8, #0x1b4]
 *   0x082db122  ldrb.w r0, [r6, #0x19c]
 *   0x082db126  movs r3, #3
 *   0x082db128  movs r2, #2
 *   0x082db12a  mov r1, sb
 *   0x082db12c  bl #0x8308ff0
 *   0x082db130  ldr r3, [pc, #0x238]
 *   0x082db132  movs r2, #0xe3
 *   0x082db134  movs r7, #1
 *   0x082db136  str.w r2, [r3, #0x1a0]
 *   0x082db13a  strb.w r7, [r3, #0x1a4]
 *   0x082db13e  ldr.w r2, [r4, #0x2ac]
 *   0x082db142  cbnz r2, #0x82db194
 *   0x082db144  ldr.w r3, [r4, #0x2fc]
 *   0x082db148  cbz r3, #0x82db194
 *   0x082db14a  str.w r3, [r4, #0x2ac]
 *   0x082db14e  str.w r2, [r4, #0x2fc]
 *   0x082db152  ldrh r2, [r3]
 *   0x082db154  add r3, r2
 *   0x082db156  ldrb.w r2, [r4, #0x32c]
 *   0x082db15a  add r2, r7
 *   0x082db15c  strb.w r2, [r4, #0x32c]
 *   0x082db160  ldrb r2, [r3, #5]
 *   0x082db162  and r2, r2, #0xfc
 *   0x082db166  strb r2, [r3, #5]
 *   0x082db168  ldrb.w r1, [r4, #0x32c]
 *   0x082db16c  and r1, r1, #3
 *   0x082db170  orrs r2, r1
 *   0x082db172  strb r2, [r3, #5]
 *   0x082db174  ldr.w r2, [r4, #0x2ac]
 *   0x082db178  movs r1, #2
 *   0x082db17a  strb r1, [r2, #0xc]
 *   0x082db17c  ldrb.w r2, [r6, #0x19c]
 *   0x082db180  cbnz r2, #0x82db194
 *   0x082db182  ldrb r3, [r3, #4]
 *   0x082db184  cmp r3, #0x40
 *   0x082db186  bne #0x82db194
 *   0x082db188  bl #0x82d5294
 *   0x082db18c  lsls r0, r0, #0x1d
 *   0x082db18e  it mi
 *   0x082db190  strb.w r7, [r4, #0x30f]
 *   0x082db194  ldr.w r7, [r4, #0x2ac]
 *   0x082db198  cmp r7, #0
 *   0x082db19a  beq #0x82db206
 *   0x082db19c  ldrb.w r1, [r4, #0x30f]
 *   0x082db1a0  cbz r1, #0x82db1f4
 *   0x082db1a2  ldr r3, [pc, #0x1cc]
 *   0x082db1a4  ldrh r2, [r3, #0x24]
 *   0x082db1a6  strb r2, [r7, #0xd]
 *   0x082db1a8  ldrh r3, [r3, #0x26]
 *   0x082db1aa  strh r3, [r7, #0xe]
 *   0x082db1ac  ldrh r2, [r7, #0xe]
 *   0x082db1ae  movw r3, #0x3fd
 *   0x082db1b2  cmp r2, r3
 *   0x082db1b4  itt eq
 *   0x082db1b6  movw r3, #0x3c1
 *   0x082db1ba  strh r3, [r7, #0xe]
 *   0x082db1bc  ldrb.w r2, [r6, #0x102]
 *   0x082db1c0  ldrb r3, [r7, #0xd]
 *   0x082db1c2  orr.w r3, r3, r2, lsl #5
 *   0x082db1c6  strb r3, [r7, #0xd]
 *   0x082db1c8  ldr r3, [pc, #0x1a8]
 *   0x082db1ca  movs r2, #1
 *   0x082db1cc  strb r2, [r3, #0xb]
 *   0x082db1ce  ldr r3, [pc, #0x1a8]
 *   0x082db1d0  ldr.w r2, [r4, #0x2ac]
 *   0x082db1d4  str.w r2, [r3, #0x3c0]
 *   0x082db1d8  movs r4, #0x60
 *   0x082db1da  mov r0, r4
 *   0x082db1dc  bl #0x82d9670
 *   0x082db1e0  movs r3, #6
 *   0x082db1e2  str r3, [r5, #0x1c]
 *   0x082db1e4  movs r3, #2
 *   0x082db1e6  strb.w r3, [r5, #0x20]
 *   0x082db1ea  strb.w r4, [r5, #0x29]
 *   0x082db1ee  add sp, #0xc
 *   0x082db1f0  pop.w {r4, r5, r6, r7, r8, sb, pc}
 *   0x082db1f4  ldrb.w r3, [r6, #0x19c]
 *   0x082db1f8  cbz r3, #0x82db202
 *   0x082db1fa  mov r0, r6
 *   0x082db1fc  bl #0x82d96c8
 *   0x082db200  b #0x82db1ac
 *   0x082db202  movs r1, #1
 *   0x082db204  b #0x82db1fa
 *   0x082db206  movs r4, #0x10
 *   0x082db208  b #0x82db1da
 *   0x082db20a  ldr.w r8, [pc, #0x160]
 *   0x082db20e  ldrh.w r1, [r8, #0x600]
 *   0x082db212  movs r3, #1
 *   0x082db214  mov r2, r3
 *   0x082db216  uxth r1, r1
 *   0x082db218  mov r0, r6
 *   0x082db21a  bl #0x82dabdc
 *   0x082db21e  ldrb.w r3, [r6, #0x19c]
 *   0x082db222  ldrb r7, [r4]
 *   0x082db224  cbz r3, #0x82db244
 *   0x082db226  ldr.w r2, [r4, #0x320]
 *   0x082db22a  ldr.w r3, [r8, #0x1b4]
 *   0x082db22e  ldr r1, [pc, #0x14c]
 *   0x082db230  bfi r3, r2, #0x10, #0xc
 *   0x082db234  str.w r3, [r8, #0x1b4]
 *   0x082db238  ldrb.w r0, [r6, #0x19c]
 *   0x082db23c  movs r3, #3
 *   0x082db23e  movs r2, #0
 *   0x082db240  bl #0x8308ff0
 *   0x082db244  bl #0x8309650
 *   0x082db248  bl #0x8308ec0
 *   0x082db24c  cmp r7, #0xff
 *   0x082db24e  beq #0x82db26c
 *   0x082db250  mov.w r3, #0x1b4
 *   0x082db254  mla r4, r3, r7, r4
 *   0x082db258  ldr.w r3, [r4, #0x610]
 *   0x082db25c  ldrb r2, [r3]
 *   0x082db25e  cbz r2, #0x82db26c
 *   0x082db260  ldrb.w r3, [r3, #0x21]
 *   0x082db264  cbz r3, #0x82db26c
 *   0x082db266  movs r3, #0xff
 *   0x082db268  str r3, [r5, #0x1c]
 *   0x082db26a  b #0x82db1ee
 *   0x082db26c  ldr r3, [pc, #0xfc]
 *   0x082db26e  ldr.w r2, [r3, #0x668]
 *   0x082db272  movw r1, #0x4e2
 *   0x082db276  bfi r2, r1, #0, #0xc
 *   0x082db27a  str.w r2, [r3, #0x668]
 *   0x082db27e  movs r2, #0xeb
 *   0x082db280  str.w r2, [r3, #0x1a0]
 *   0x082db284  movs r2, #1
 *   0x082db286  strb.w r2, [r3, #0x1a4]
 *   0x082db28a  movs r3, #6
 *   0x082db28c  str r3, [r5, #0x1c]
 *   0x082db28e  strb.w r2, [r5, #0x20]
 *   0x082db292  b #0x82db1ee
 *   0x082db294  ldr r3, [pc, #0xd4]
 *   0x082db296  ldrh.w r1, [r3, #0x600]
 *   0x082db29a  ldr.w r2, [r3, #0x668]
 *   0x082db29e  lsls r1, r1, #0x1f
 *   0x082db2a0  bfc r2, #0, #0xc
 *   0x082db2a4  str.w r2, [r3, #0x668]
 *   0x082db2a8  bpl #0x82db2fc
 *   0x082db2aa  ldrb.w r6, [r4, #0x30d]
 *   0x082db2ae  cbnz r6, #0x82db2fc
 *   0x082db2b0  mov r2, r6
 *   0x082db2b2  movs r0, #1
 *   0x082db2b4  ldr r1, [pc, #0xc8]
 *   0x082db2b6  bl #0x81fd344
 *   0x082db2ba  ldr r3, [pc, #0xc8]
 *   0x082db2bc  ldr.w r0, [r4, #0x2ac]
 *   0x082db2c0  movs r2, #0xff
 *   0x082db2c2  strb r2, [r3]
 *   0x082db2c4  cbz r0, #0x82db2ce
 *   0x082db2c6  bl #0x8309150
 *   0x082db2ca  str.w r6, [r4, #0x2ac]
 *   0x082db2ce  ldr.w r0, [r4, #0x300]
 *   0x082db2d2  cbz r0, #0x82db2de
 *   0x082db2d4  bl #0x8309150
 *   0x082db2d8  movs r3, #0
 *   0x082db2da  str.w r3, [r4, #0x300]
 *   0x082db2de  bl #0x8309650
 *   0x082db2e2  movs r3, #0
 *   0x082db2e4  strb.w r3, [r4, #0x30d]
 *   0x082db2e8  strb.w r3, [r4, #0x30f]
 *   0x082db2ec  strb.w r3, [r4, #0x311]
 *   0x082db2f0  strb.w r3, [r4, #0x304]
 *   0x082db2f4  movs r3, #1
 *   0x082db2f6  strb.w r3, [r4, #0x30b]
 *   0x082db2fa  b #0x82db266
 *   0x082db2fc  bl #0x8309650
 *   0x082db300  movs r2, #6
 *   0x082db302  ldr r1, [pc, #0x84]
 *   0x082db304  adds r0, r7, r2
 *   0x082db306  bl #0x8309de0
 *   0x082db30a  movs r2, #5
 *   0x082db30c  ldr r1, [pc, #0x7c]
 *   0x082db30e  mov r0, r7
 *   0x082db310  bl #0x8309de0
 *   0x082db314  movs r3, #0xd
 *   0x082db316  strb.w r3, [r7, #0x24]
 *   0x082db31a  ldr r3, [pc, #0x5c]
 *   0x082db31c  movs r2, #0
 *   0x082db31e  strb.w r2, [r3, #0x3c8]
 *   0x082db322  ldrb.w r3, [r5, #0x29]
 *   0x082db326  ldr r2, [pc, #0x44]
 *   0x082db328  orr r3, r3, #0xf
 *   0x082db32c  str.w r3, [r2, #0x1a0]
 *   0x082db330  movs r3, #1
 *   0x082db332  strb.w r3, [r2, #0x1a4]
 *   0x082db336  movs r3, #3
 *   0x082db338  strb.w r3, [r5, #0x20]
 *   0x082db33c  b #0x82db1ee
 *   0x082db33e  ldr r3, [pc, #0x38]
 *   0x082db340  movs r2, #0
 *   0x082db342  str.w r2, [r3, #0x3c0]
 *   0x082db346  ldr r3, [pc, #0x24]
 *   0x082db348  movs r2, #0xe7
 *   0x082db34a  str.w r2, [r3, #0x1a0]
 *   0x082db34e  movs r2, #1
 *   0x082db350  strb.w r2, [r3, #0x1a4]
 *   0x082db354  movs r3, #4
 *   0x082db356  b #0x82db338
 *   0x082db390  movs r2, #6
 *   0x082db392  ldr r1, [pc, #0x174]
 *   0x082db394  adds r0, r7, r2
 *   0x082db396  bl #0x8309de0
 *   0x082db39a  ldr r1, [pc, #0x170]
 *   0x082db39c  movs r2, #5
 *   0x082db39e  mov r0, r7
 *   0x082db3a0  bl #0x8309de0
 *   0x082db3a4  ldr r3, [pc, #0x168]
 *   0x082db3a6  ldrb r3, [r3]
 *   0x082db3a8  strb.w r3, [r7, #0x24]
 *   0x082db3ac  add.w r0, r7, #0x48
 *   0x082db3b0  bl #0x8308be0
 *   0x082db3b4  ldr r3, [pc, #0x15c]
 *   0x082db3b6  ldrh.w r2, [r3, #0x600]
 *   0x082db3ba  ldrh.w r8, [r3, #0x610]
 *   0x082db3be  movw r0, #0x1831
 *   0x082db3c2  tst r0, r2
 *   0x082db3c4  uxth r1, r2
 *   0x082db3c6  uxth.w r8, r8
 *   0x082db3ca  beq #0x82db46a
 *   0x082db3cc  ldr.w r2, [r4, #0x2ac]
 *   0x082db3d0  cmp r2, #0
 *   0x082db3d2  beq #0x82db46a
 *   0x082db3d4  lsls r2, r1, #0x1f
 *   0x082db3d6  bpl #0x82db426
 *   0x082db3d8  ldrh.w r3, [r3, #0x608]
 *   0x082db3dc  movw r2, #0x4004
 *   0x082db3e0  tst r2, r3
 *   0x082db3e2  beq #0x82db426
 *   0x082db3e4  bl #0x8309670
 *   0x082db3e8  ldrb r3, [r0, #0xc]
 *   0x082db3ea  and r3, r3, #3
 *   0x082db3ee  cmp r3, #2
 *   0x082db3f0  mov r1, r0
 *   0x082db3f2  bne #0x82db426
 *   0x082db3f4  ldrh r3, [r0, #0xe]
 *   0x082db3f6  cbz r3, #0x82db426
 *   0x082db3f8  ldrh r3, [r0]
 *   0x082db3fa  adds r7, r0, r3
 *   0x082db3fc  ldrh r2, [r0, r3]
 *   0x082db3fe  ldrh r3, [r7, #6]
 *   0x082db400  cmp r2, r3
 *   0x082db402  ldr r3, [pc, #0x114]
 *   0x082db404  mov.w r2, #0
 *   0x082db408  bne #0x82db486
 *   0x082db40a  strb r2, [r0, #0xb]
 *   0x082db40c  movs r2, #1
 *   0x082db40e  strb.w r2, [r3, #0x3c9]
 *   0x082db412  mov r0, r6
 *   0x082db414  bl #0x8309bf0
 *   0x082db418  ldrb r3, [r7, #4]
 *   0x082db41a  cmp r3, #0xd
 *   0x082db41c  bne #0x82db426
 *   0x082db41e  ldr r2, [pc, #0xfc]
 *   0x082db420  ldrb r3, [r2]
 *   0x082db422  adds r3, #1
 *   0x082db424  strb r3, [r2]
 *   0x082db426  tst.w r8, #0x100
 *   0x082db42a  beq #0x82db46a
 *   0x082db42c  ldr.w r6, [r4, #0x2ac]
 *   0x082db430  ldrb r3, [r6, #0xc]
 *   0x082db432  cmp r3, #2
 *   0x082db434  bne #0x82db446
 *   0x082db436  ldrh r3, [r6]
 *   0x082db438  add r3, r6
 *   0x082db43a  ldrb r2, [r3, #4]
 *   0x082db43c  ldr r3, [pc, #0xe0]
 *   0x082db43e  strb r2, [r3]
 *   0x082db440  movs r3, #0
 *   0x082db442  strb.w r3, [r4, #0x30f]
 *   0x082db446  ldrh r2, [r6, #0x10]
 *   0x082db448  ldrh r3, [r6, #0xe]
 *   0x082db44a  cmp r2, r3
 *   0x082db44c  bls #0x82db4ac
 *   0x082db44e  movs r2, #0
 *   0x082db450  ldr r1, [pc, #0xd0]
 *   0x082db452  movs r0, #1
 *   0x082db454  bl #0x81fd344
 *   0x082db458  ldrh r3, [r6, #0xe]
 *   0x082db45a  ldrh r2, [r6, #0x10]
 *   0x082db45c  subs r2, r2, r3
 *   0x082db45e  strh r2, [r6, #0x10]
 *   0x082db460  ldrh r2, [r6]
 *   0x082db462  add r3, r2
 *   0x082db464  strh r3, [r6]
 *   0x082db466  movs r3, #1
 *   0x082db468  strb r3, [r6, #0xc]
 *   0x082db46a  ldrb.w r3, [r4, #0x30d]
 *   0x082db46e  cbz r3, #0x82db480
 *   0x082db470  ldrb.w r3, [r4, #0x32c]
 *   0x082db474  adds r3, #1
 *   0x082db476  strb.w r3, [r4, #0x32c]
 *   0x082db47a  movs r3, #5
 *   0x082db47c  strb.w r3, [r4, #0x304]
 *   0x082db480  bl #0x8309650
 *   0x082db484  b #0x82db266
 *   0x082db486  strb.w r2, [r3, #0x3c9]
 *   0x082db48a  bl #0x8309150
 *   0x082db48e  ldr r2, [pc, #0x98]
 *   0x082db490  ldr r1, [pc, #0x98]
 *   0x082db492  ldrb r3, [r2]
 *   0x082db494  adds r3, #1
 *   0x082db496  strb r3, [r2]
 *   0x082db498  ldrb r2, [r7, #4]
 *   0x082db49a  ldrh r3, [r7]
 *   0x082db49c  str r2, [sp, #4]
 *   0x082db49e  ldrh r2, [r7, #6]
 *   0x082db4a0  str r2, [sp]
 *   0x082db4a2  movs r0, #1
 *   0x082db4a4  movs r2, #3
 *   0x082db4a6  bl #0x81fd344
 *   0x082db4aa  b #0x82db426
 *   0x082db4ac  ldr r7, [pc, #0x70]
 *   0x082db4ae  ldrb r3, [r7]
 *   0x082db4b0  cmp r3, #0x87
 *   0x082db4b2  bne #0x82db4d8
 *   0x082db4b4  ldr r1, [pc, #0x78]
 *   0x082db4b6  movs r2, #0
 *   0x082db4b8  movs r0, #1
 *   0x082db4ba  bl #0x81fd344
 *   0x082db4be  movs r3, #5
 *   0x082db4c0  strb.w r3, [r4, #0x304]
 *   0x082db4c4  movs r3, #0xff
 *   0x082db4c6  ldr.w r0, [r4, #0x2ac]
 *   0x082db4ca  strb r3, [r7]
 *   0x082db4cc  bl #0x8309150
 *   0x082db4d0  movs r3, #0
 *   0x082db4d2  str.w r3, [r4, #0x2ac]
 *   0x082db4d6  b #0x82db46a
 *   0x082db4d8  subs r3, #0x40
 *   0x082db4da  cmp r3, #1
 *   0x082db4dc  bhi #0x82db4c4
 *   0x082db4de  ldr.w r3, [r4, #0x22c]
 *   0x082db4e2  movs r2, #2
 *   0x082db4e4  ldrb r0, [r3]
 *   0x082db4e6  movs r1, #0
 *   0x082db4e8  bl #0x8309d30
 *   0x082db4ec  mov r6, r0
 *   0x082db4ee  cbnz r0, #0x82db4fc
 *   0x082db4f0  ldr r1, [pc, #0x40]
 *   0x082db4f2  ldr r0, [pc, #0x44]
 *   0x082db4f4  movw r2, #0x8ca
 *   0x082db4f8  bl #0x8267dd4
 *   0x082db4fc  movs r1, #0
 *   0x082db4fe  mov r0, r6
 *   0x082db500  bl #0x82e52fc
 *   0x082db504  b #0x82db4c4
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fd344(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08267dd4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d5294(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d9670(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d96c8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082dabdc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082e52fc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08308be0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08308ec0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08308ff0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309150(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309650(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309670(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309bf0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309d30(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309d50(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309de0(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t func_082db0b4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082db0b4;
L082db0b4:
    *(uint32_t *)(_frame + 984) = r0;
    *(uint32_t *)(_frame + 988) = r1;
    *(uint32_t *)(_frame + 992) = r2;
    *(uint32_t *)(_frame + 996) = r4;
    *(uint32_t *)(_frame + 1000) = r5;
    *(uint32_t *)(_frame + 1004) = r6;
    *(uint32_t *)(_frame + 1008) = r7;
    *(uint32_t *)(_frame + 1012) = r8;
    *(uint32_t *)(_frame + 1016) = r9;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = 0x04025B98u;
    r5 = 0x0402445Cu;
    r6 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 556));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 32));
    r7 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 12));
    { int64_t _d = (int64_t)(r3) - (0x00000004u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000004u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L082db1ee;
L082db0cc:
    switch (r3) {
    case 0: goto L082db0da;
    case 1: goto L082db294;
    case 2: goto L082db20a;
    case 3: goto L082db33e;
    case 4: goto L082db390;
    default: return r0; }
L082db0da:
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { uint64_t _s = (uint64_t)(r7) + (r2);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r7) ^ _res) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    r0 = 0x04024486u;
    r8 = 0xB0010000u;
    r9 = 0x0429770Cu;
    r0 = ext_08309de0(r0, r1, r2, r3);
    r1 = r7;
    r2 = 0x00000005u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x0402448Cu;
    r0 = ext_08309de0(r0, r1, r2, r3);
    r3 = 0x14245C59u;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 36));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3)) = (uint8_t)r2;
    r0 = ext_08309d50(r0, r1, r2, r3);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8 + 388)) = (uint32_t)r9;
    r0 = r7 + 0x00000048u;
    r0 = ext_08308be0(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 412));
    if (r3 == 0) goto L082db130;
L082db114:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 56));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8 + 436));
    r3 = (r3 & ~0x0FFF0000u) | ((r2 << 16) & 0x0FFF0000u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8 + 436)) = (uint32_t)r3;
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 412));
    r3 = 0x00000003u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r9;
    r0 = ext_08308ff0(r0, r1, r2, r3);
L082db130:
    r3 = 0xB0010000u;
    r2 = 0x000000E3u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = 0x00000001u;
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 416)) = (uint32_t)r2;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 420)) = (uint8_t)r7;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 684));
    if (r2 != 0) goto L082db194;
L082db144:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 764));
    if (r3 == 0) goto L082db194;
L082db14a:
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 684)) = (uint32_t)r3;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 764)) = (uint32_t)r2;
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3));
    r3 = r3 + r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 812));
    r2 = r2 + r7;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 812)) = (uint8_t)r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 5));
    r2 = (r2 & 0x000000FCu);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 5)) = (uint8_t)r2;
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 812));
    r1 = (r1 & 0x00000003u);
    r2 = (r2 | r1);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 5)) = (uint8_t)r2;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 684));
    r1 = 0x00000002u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 12)) = (uint8_t)r1;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 412));
    if (r2 != 0) goto L082db194;
L082db182:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 4));
    { int64_t _d = (int64_t)(r3) - (0x00000040u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000040u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082db194;
L082db188:
    r0 = ext_082d5294(r0, r1, r2, r3);
    r0 = sh_lsl(r0, 0x0000001Du);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fN) {
        *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 783)) = (uint8_t)r7;
    }
L082db194:
    r7 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 684));
    { int64_t _d = (int64_t)(r7) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000000u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082db206;
L082db19c:
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 783));
    if (r1 == 0) goto L082db1f4;
L082db1a2:
    r3 = 0x14208B88u;
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 36));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 13)) = (uint8_t)r2;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 38));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r7 + 14)) = (uint16_t)r3;
L082db1ac:
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r7 + 14));
    r3 = 0x03FDu;
    { int64_t _d = (int64_t)(r2) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r3)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* itt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r3 = 0x03C1u;
    }
    if (fZ) {
        *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r7 + 14)) = (uint16_t)r3;
    }
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 258));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 13));
    r3 = (r3 | sh_lsl(r2, 5u));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 13)) = (uint8_t)r3;
    r3 = 0x14245CB0u;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 11)) = (uint8_t)r2;
    r3 = 0x04297350u;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 684));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 960)) = (uint32_t)r2;
    r4 = 0x00000060u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082db1da:
    r0 = r4;
    r0 = ext_082d9670(r0, r1, r2, r3);
    r3 = 0x00000006u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 28)) = (uint32_t)r3;
    r3 = 0x00000002u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 32)) = (uint8_t)r3;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 41)) = (uint8_t)r4;
L082db1ee:
    r4 = *(uint32_t *)(_frame + 996);
    r5 = *(uint32_t *)(_frame + 1000);
    r6 = *(uint32_t *)(_frame + 1004);
    r7 = *(uint32_t *)(_frame + 1008);
    r8 = *(uint32_t *)(_frame + 1012);
    r9 = *(uint32_t *)(_frame + 1016);
    return r0;
L082db1f4:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 412));
    if (r3 == 0) goto L082db202;
L082db1fa:
    r0 = r6;
    r0 = ext_082d96c8(r0, r1, r2, r3);
    goto L082db1ac;
L082db202:
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082db1fa;
L082db206:
    r4 = 0x00000010u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082db1da;
L082db20a:
    r8 = 0xB0010000u;
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r8 + 1536));
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = r3;
    r1 = r1 & 0xFFFFu;
    r0 = r6;
    r0 = ext_082dabdc(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 412));
    r7 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4));
    if (r3 == 0) goto L082db244;
L082db226:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 800));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8 + 436));
    r1 = 0x0429770Cu;
    r3 = (r3 & ~0x0FFF0000u) | ((r2 << 16) & 0x0FFF0000u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8 + 436)) = (uint32_t)r3;
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 412));
    r3 = 0x00000003u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08308ff0(r0, r1, r2, r3);
L082db244:
    r0 = ext_08309650(r0, r1, r2, r3);
    r0 = ext_08308ec0(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r7) - (0x000000FFu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x000000FFu)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082db26c;
L082db250:
    r3 = 0x000001B4u;
    r4 = r3 * r7 + r4;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 1552));
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3));
    if (r2 == 0) goto L082db26c;
L082db260:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 33));
    if (r3 == 0) goto L082db26c;
L082db266:
    r3 = 0x000000FFu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 28)) = (uint32_t)r3;
    goto L082db1ee;
L082db26c:
    r3 = 0xB0010000u;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 1640));
    r1 = 0x04E2u;
    r2 = (r2 & ~0x00000FFFu) | ((r1 << 0) & 0x00000FFFu);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 1640)) = (uint32_t)r2;
    r2 = 0x000000EBu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 416)) = (uint32_t)r2;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 420)) = (uint8_t)r2;
    r3 = 0x00000006u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 28)) = (uint32_t)r3;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 32)) = (uint8_t)r2;
    goto L082db1ee;
L082db294:
    r3 = 0xB0010000u;
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 1536));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 1640));
    r1 = sh_lsl(r1, 0x0000001Fu);
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r2 &= ~0x00000FFFu;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 1640)) = (uint32_t)r2;
    if (!fN) goto L082db2fc;
L082db2aa:
    r6 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 781));
    if (r6 != 0) goto L082db2fc;
L082db2b0:
    r2 = r6;
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x060CE5DEu;
    r0 = ext_081fd344(r0, r1, r2, r3);
    r3 = 0x14208C30u;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 684));
    r2 = 0x000000FFu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3)) = (uint8_t)r2;
    if (r0 == 0) goto L082db2ce;
L082db2c6:
    r0 = ext_08309150(r0, r1, r2, r3);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 684)) = (uint32_t)r6;
L082db2ce:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 768));
    if (r0 == 0) goto L082db2de;
L082db2d4:
    r0 = ext_08309150(r0, r1, r2, r3);
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 768)) = (uint32_t)r3;
L082db2de:
    r0 = ext_08309650(r0, r1, r2, r3);
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 781)) = (uint8_t)r3;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 783)) = (uint8_t)r3;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 785)) = (uint8_t)r3;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 772)) = (uint8_t)r3;
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 779)) = (uint8_t)r3;
    goto L082db266;
L082db2fc:
    r0 = ext_08309650(r0, r1, r2, r3);
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x14242F09u;
    { uint64_t _s = (uint64_t)(r7) + (r2);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r7) ^ _res) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r0 = ext_08309de0(r0, r1, r2, r3);
    r2 = 0x00000005u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x14242F0Fu;
    r0 = r7;
    r0 = ext_08309de0(r0, r1, r2, r3);
    r3 = 0x0000000Du;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 36)) = (uint8_t)r3;
    r3 = 0x04297350u;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 968)) = (uint8_t)r2;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 41));
    r2 = 0xB0010000u;
    r3 = (r3 | 0x0000000Fu);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 416)) = (uint32_t)r3;
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 420)) = (uint8_t)r3;
    r3 = 0x00000003u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082db338:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 32)) = (uint8_t)r3;
    goto L082db1ee;
L082db33e:
    r3 = 0x04297350u;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 960)) = (uint32_t)r2;
    r3 = 0xB0010000u;
    r2 = 0x000000E7u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 416)) = (uint32_t)r2;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 420)) = (uint8_t)r2;
    r3 = 0x00000004u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082db338;
L082db390:
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x04024486u;
    { uint64_t _s = (uint64_t)(r7) + (r2);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r7) ^ _res) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r0 = ext_08309de0(r0, r1, r2, r3);
    r1 = 0x0402448Cu;
    r2 = 0x00000005u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r7;
    r0 = ext_08309de0(r0, r1, r2, r3);
    r3 = 0x14245C59u;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 36)) = (uint8_t)r3;
    r0 = r7 + 0x00000048u;
    r0 = ext_08308be0(r0, r1, r2, r3);
    r3 = 0xB0010000u;
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 1536));
    r8 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 1552));
    r0 = 0x1831u;
    _res = (r0 & r2);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r2 & 0xFFFFu;
    r8 = r8 & 0xFFFFu;
    if (fZ) goto L082db46a;
L082db3cc:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 684));
    { int64_t _d = (int64_t)(r2) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000000u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082db46a;
L082db3d4:
    r2 = sh_lsl(r1, 0x0000001Fu);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L082db426;
L082db3d8:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 1544));
    r2 = 0x4004u;
    _res = (r2 & r3);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082db426;
L082db3e4:
    r0 = ext_08309670(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 12));
    r3 = (r3 & 0x00000003u);
    { int64_t _d = (int64_t)(r3) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000002u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r0;
    if (!fZ) goto L082db426;
L082db3f4:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0 + 14));
    if (r3 == 0) goto L082db426;
L082db3f8:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0));
    { uint64_t _s = (uint64_t)(r0) + (r3);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = _res;
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0 + r3));
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r7 + 6));
    { int64_t _d = (int64_t)(r2) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r3)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = 0x04297350u;
    r2 = 0x00000000u;
    if (!fZ) goto L082db486;
L082db40a:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 11)) = (uint8_t)r2;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 969)) = (uint8_t)r2;
    r0 = r6;
    r0 = ext_08309bf0(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 4));
    { int64_t _d = (int64_t)(r3) - (0x0000000Du);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x0000000Du)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082db426;
L082db41e:
    r2 = 0x14245C9Bu;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2));
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2)) = (uint8_t)r3;
L082db426:
    _res = (r8 & 0x00000100u);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082db46a;
L082db42c:
    r6 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 684));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 12));
    { int64_t _d = (int64_t)(r3) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000002u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082db446;
L082db436:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6));
    r3 = r3 + r6;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 4));
    r3 = 0x14208C30u;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3)) = (uint8_t)r2;
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 783)) = (uint8_t)r3;
L082db446:
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6 + 16));
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6 + 14));
    { int64_t _d = (int64_t)(r2) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r3)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L082db4ac;
L082db44e:
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x06058860u;
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fd344(r0, r1, r2, r3);
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6 + 14));
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6 + 16));
    { int64_t _d = (int64_t)(r2) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r3)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6 + 16)) = (uint16_t)r2;
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6));
    r3 = r3 + r2;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6)) = (uint16_t)r3;
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 12)) = (uint8_t)r3;
L082db46a:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 781));
    if (r3 == 0) goto L082db480;
L082db470:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 812));
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 812)) = (uint8_t)r3;
    r3 = 0x00000005u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 772)) = (uint8_t)r3;
L082db480:
    r0 = ext_08309650(r0, r1, r2, r3);
    goto L082db266;
L082db486:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 969)) = (uint8_t)r2;
    r0 = ext_08309150(r0, r1, r2, r3);
    r2 = 0x14245C9Au;
    r1 = 0x060CE625u;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2));
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2)) = (uint8_t)r3;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 4));
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r7));
    *(volatile uint32_t *)((_frame + 988)) = (uint32_t)r2;
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r7 + 6));
    *(volatile uint32_t *)((_frame + 984)) = (uint32_t)r2;
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x00000003u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fd344(r0, r1, r2, r3);
    goto L082db426;
L082db4ac:
    r7 = 0x14208C30u;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7));
    { int64_t _d = (int64_t)(r3) - (0x00000087u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000087u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082db4d8;
L082db4b4:
    r1 = 0x06058832u;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fd344(r0, r1, r2, r3);
    r3 = 0x00000005u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 772)) = (uint8_t)r3;
L082db4c4:
    r3 = 0x000000FFu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 684));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7)) = (uint8_t)r3;
    r0 = ext_08309150(r0, r1, r2, r3);
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 684)) = (uint32_t)r3;
    goto L082db46a;
L082db4d8:
    { int64_t _d = (int64_t)(r3) - (0x00000040u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000040u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L082db4c4;
L082db4de:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 556));
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3));
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309d30(r0, r1, r2, r3);
    r6 = r0;
    if (r0 != 0) goto L082db4fc;
L082db4f0:
    r1 = 0x0833117Bu;
    r0 = 0x0832E881u;
    r2 = 0x08CAu;
    r0 = ext_08267dd4(r0, r1, r2, r3);
L082db4fc:
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r6;
    r0 = ext_082e52fc(r0, r1, r2, r3);
    goto L082db4c4;
    return r0;
}

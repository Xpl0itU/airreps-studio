/*
 * func_0828a3dc — S865 CM4 image, flash 0x0828A3DC, 2256 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x0828a3dc  push.w {r4, r5, r6, r7, r8, sb, lr}
 *   0x0828a3e0  subs r1, #1
 *   0x0828a3e2  sub sp, #0xd4
 *   0x0828a3e4  mov r5, r0
 *   0x0828a3e6  mov r7, r2
 *   0x0828a3e8  cmp r1, #0xb
 *   0x0828a3ea  bhi #0x828a434
 *   0x0828a3ec  tbh [pc, r1, lsl #1]
 *   0x0828a408  movs r4, #0
 *   0x0828a40a  strd r4, r4, [sp, #0x44]
 *   0x0828a40e  str r4, [sp, #0x4c]
 *   0x0828a410  bl #0x8285ea8
 *   0x0828a414  strd r5, r0, [sp, #0x44]
 *   0x0828a418  ldr r0, [pc, #0x2d4]
 *   0x0828a41a  strb.w r4, [sp, #0x4c]
 *   0x0828a41e  add r2, sp, #0x44
 *   0x0828a420  mov r1, r4
 *   0x0828a422  bl #0x81fd558
 *   0x0828a426  b #0x828a436
 *   0x0828a428  str r0, [sp, #0x44]
 *   0x0828a42a  ldr r0, [pc, #0x2c8]
 *   0x0828a42c  add r2, sp, #0x44
 *   0x0828a42e  movs r1, #0
 *   0x0828a430  bl #0x81fd558
 *   0x0828a434  movs r4, #0
 *   0x0828a436  mov r0, r4
 *   0x0828a438  add sp, #0xd4
 *   0x0828a43a  pop.w {r4, r5, r6, r7, r8, sb, pc}
 *   0x0828a43e  bl #0x828ca00
 *   0x0828a442  cmp r0, #1
 *   0x0828a444  ldr r3, [r7]
 *   0x0828a446  bne.w #0x828a7b8
 *   0x0828a44a  mov r4, r3
 *   0x0828a44c  cmp r3, #0
 *   0x0828a44e  bne #0x828a436
 *   0x0828a450  ldrb r2, [r7, #4]
 *   0x0828a452  cmp r2, #0x21
 *   0x0828a454  bhi #0x828a434
 *   0x0828a456  adr r1, #4
 *   0x0828a458  ldr.w pc, [r1, r2, lsl #2]
 *   0x0828a4e4  strh.w r3, [sp, #0x4a]
 *   0x0828a4e8  ldrh r3, [r7, #8]
 *   0x0828a4ea  ldr r0, [pc, #0x20c]
 *   0x0828a4ec  str r5, [sp, #0x44]
 *   0x0828a4ee  strh.w r3, [sp, #0x48]
 *   0x0828a4f2  add r2, sp, #0x44
 *   0x0828a4f4  movs r1, #0
 *   0x0828a4f6  b #0x828a430
 *   0x0828a4f8  strh.w r3, [sp, #0x49]
 *   0x0828a4fc  strb.w r3, [sp, #0x4b]
 *   0x0828a500  ldrb r3, [r7, #8]
 *   0x0828a502  ldr r0, [pc, #0x1f8]
 *   0x0828a504  str r5, [sp, #0x44]
 *   0x0828a506  strb.w r3, [sp, #0x48]
 *   0x0828a50a  add r2, sp, #0x44
 *   0x0828a50c  movs r1, #0
 *   0x0828a50e  b #0x828a430
 *   0x0828a510  ldr r0, [pc, #0x1ec]
 *   0x0828a512  str r5, [sp, #0x44]
 *   0x0828a514  add r2, sp, #0x44
 *   0x0828a516  movs r1, #0
 *   0x0828a518  b #0x828a430
 *   0x0828a51a  strh.w r3, [sp, #0x49]
 *   0x0828a51e  strb.w r3, [sp, #0x4b]
 *   0x0828a522  ldrb r3, [r7, #8]
 *   0x0828a524  ldr r0, [pc, #0x1dc]
 *   0x0828a526  str r5, [sp, #0x44]
 *   0x0828a528  strb.w r3, [sp, #0x48]
 *   0x0828a52c  add r2, sp, #0x44
 *   0x0828a52e  movs r1, #0
 *   0x0828a530  b #0x828a430
 *   0x0828a532  ldr r0, [pc, #0x1d4]
 *   0x0828a534  str r5, [sp, #0x44]
 *   0x0828a536  add r2, sp, #0x44
 *   0x0828a538  movs r1, #0
 *   0x0828a53a  b #0x828a430
 *   0x0828a53c  ldr r0, [pc, #0x1cc]
 *   0x0828a53e  str r5, [sp, #0x44]
 *   0x0828a540  add r2, sp, #0x44
 *   0x0828a542  movs r1, #0
 *   0x0828a544  b #0x828a430
 *   0x0828a546  ldr r0, [pc, #0x1c8]
 *   0x0828a548  str r5, [sp, #0x44]
 *   0x0828a54a  add r2, sp, #0x44
 *   0x0828a54c  movs r1, #0
 *   0x0828a54e  b #0x828a430
 *   0x0828a550  ldr r0, [pc, #0x1c0]
 *   0x0828a552  str r5, [sp, #0x44]
 *   0x0828a554  add r2, sp, #0x44
 *   0x0828a556  movs r1, #0
 *   0x0828a558  b #0x828a430
 *   0x0828a55a  ldr r3, [r7, #8]
 *   0x0828a55c  str r3, [sp, #0x48]
 *   0x0828a55e  ldrh r3, [r7, #0xc]
 *   0x0828a560  ldr r0, [pc, #0x1b4]
 *   0x0828a562  str r5, [sp, #0x44]
 *   0x0828a564  str r3, [sp, #0x4c]
 *   0x0828a566  add r2, sp, #0x44
 *   0x0828a568  movs r1, #0
 *   0x0828a56a  b #0x828a430
 *   0x0828a56c  ldr r3, [r7, #8]
 *   0x0828a56e  str r3, [sp, #0x48]
 *   0x0828a570  ldrh r3, [r7, #0xc]
 *   0x0828a572  ldr r0, [pc, #0x1a8]
 *   0x0828a574  str r5, [sp, #0x44]
 *   0x0828a576  str r3, [sp, #0x4c]
 *   0x0828a578  add r2, sp, #0x44
 *   0x0828a57a  movs r1, #0
 *   0x0828a57c  b #0x828a430
 *   0x0828a57e  ldr r0, [pc, #0x1a0]
 *   0x0828a580  str r5, [sp, #0x44]
 *   0x0828a582  add r2, sp, #0x44
 *   0x0828a584  movs r1, #0
 *   0x0828a586  b #0x828a430
 *   0x0828a588  strh.w r3, [sp, #0x49]
 *   0x0828a58c  strb.w r3, [sp, #0x4b]
 *   0x0828a590  ldrb r3, [r7, #8]
 *   0x0828a592  ldr r0, [pc, #0x190]
 *   0x0828a594  str r5, [sp, #0x44]
 *   0x0828a596  strb.w r3, [sp, #0x48]
 *   0x0828a59a  add r2, sp, #0x44
 *   0x0828a59c  movs r1, #0
 *   0x0828a59e  b #0x828a430
 *   0x0828a5a0  strh.w r3, [sp, #0x49]
 *   0x0828a5a4  strb.w r3, [sp, #0x4b]
 *   0x0828a5a8  ldrb r3, [r7, #8]
 *   0x0828a5aa  ldr r0, [pc, #0x17c]
 *   0x0828a5ac  str r5, [sp, #0x44]
 *   0x0828a5ae  strb.w r3, [sp, #0x48]
 *   0x0828a5b2  add r2, sp, #0x44
 *   0x0828a5b4  movs r1, #0
 *   0x0828a5b6  b #0x828a430
 *   0x0828a5b8  strh.w r3, [sp, #0x49]
 *   0x0828a5bc  strb.w r3, [sp, #0x4b]
 *   0x0828a5c0  ldrb r3, [r7, #8]
 *   0x0828a5c2  ldr r0, [pc, #0x168]
 *   0x0828a5c4  str r5, [sp, #0x44]
 *   0x0828a5c6  strb.w r3, [sp, #0x48]
 *   0x0828a5ca  add r2, sp, #0x44
 *   0x0828a5cc  movs r1, #0
 *   0x0828a5ce  b #0x828a430
 *   0x0828a5d0  ldr r0, [pc, #0x15c]
 *   0x0828a5d2  str r5, [sp, #0x44]
 *   0x0828a5d4  add r2, sp, #0x44
 *   0x0828a5d6  movs r1, #0
 *   0x0828a5d8  b #0x828a430
 *   0x0828a5da  ldr.w r8, [pc, #0x158]
 *   0x0828a5de  strd r5, r3, [sp, #0x44]
 *   0x0828a5e2  movs r4, #0
 *   0x0828a5e4  add.w r5, r7, #9
 *   0x0828a5e8  movs r6, #1
 *   0x0828a5ea  ldrb r3, [r7, #8]
 *   0x0828a5ec  cmp r4, r3
 *   0x0828a5ee  blo #0x828a600
 *   0x0828a5f0  movw r3, #0x2ff
 *   0x0828a5f4  strh.w r3, [sp, #0x48]
 *   0x0828a5f8  ldr r0, [pc, #0x138]
 *   0x0828a5fa  add r2, sp, #0x44
 *   0x0828a5fc  movs r1, #0
 *   0x0828a5fe  b #0x828a430
 *   0x0828a600  lsl.w r3, r6, r4
 *   0x0828a604  strb.w r3, [sp, #0x48]
 *   0x0828a608  add r2, sp, #0x44
 *   0x0828a60a  ldrb r3, [r5], #1
 *   0x0828a60e  strb.w r3, [sp, #0x49]
 *   0x0828a612  movs r1, #0
 *   0x0828a614  mov r0, r8
 *   0x0828a616  bl #0x81fd558
 *   0x0828a61a  adds r4, #1
 *   0x0828a61c  b #0x828a5ea
 *   0x0828a61e  strh.w r3, [sp, #0x49]
 *   0x0828a622  strb.w r3, [sp, #0x4b]
 *   0x0828a626  ldrb r3, [r7, #8]
 *   0x0828a628  ldr r0, [pc, #0x10c]
 *   0x0828a62a  str r5, [sp, #0x44]
 *   0x0828a62c  strb.w r3, [sp, #0x48]
 *   0x0828a630  add r2, sp, #0x44
 *   0x0828a632  movs r1, #0
 *   0x0828a634  b #0x828a430
 *   0x0828a636  strh.w r3, [sp, #0x49]
 *   0x0828a63a  strb.w r3, [sp, #0x4b]
 *   0x0828a63e  ldrb r3, [r7, #8]
 *   0x0828a640  ldr r0, [pc, #0xf8]
 *   0x0828a642  str r5, [sp, #0x44]
 *   0x0828a644  strb.w r3, [sp, #0x48]
 *   0x0828a648  add r2, sp, #0x44
 *   0x0828a64a  movs r1, #0
 *   0x0828a64c  b #0x828a430
 *   0x0828a64e  str r3, [sp, #0x44]
 *   0x0828a650  ldrb r3, [r7, #8]
 *   0x0828a652  strb.w r3, [r5, #0x3b]
 *   0x0828a656  add r2, sp, #0x44
 *   0x0828a658  movs r1, #0x41
 *   0x0828a65a  mov r0, r5
 *   0x0828a65c  bl #0x828c988
 *   0x0828a660  cbz r0, #0x828a66a
 *   0x0828a662  ldrh r3, [r5, #0x34]
 *   0x0828a664  orr r3, r3, #1
 *   0x0828a668  strh r3, [r5, #0x34]
 *   0x0828a66a  movs r2, #0
 *   0x0828a66c  movs r1, #0x42
 *   0x0828a66e  b #0x828a7b0
 *   0x0828a670  strb.w r3, [r5, #0x3b]
 *   0x0828a674  strd r3, r3, [sp, #0x44]
 *   0x0828a678  str r3, [sp, #0x24]
 *   0x0828a67a  ldrb r3, [r7, #8]
 *   0x0828a67c  strb.w r3, [r5, #0x3a]
 *   0x0828a680  add r2, sp, #0x24
 *   0x0828a682  movs r1, #0x41
 *   0x0828a684  mov r0, r5
 *   0x0828a686  bl #0x828c988
 *   0x0828a68a  mov r0, r5
 *   0x0828a68c  bl #0x828ca04
 *   0x0828a690  cmp r0, #0xe
 *   0x0828a692  bne.w #0x828a434
 *   0x0828a696  ldr r0, [pc, #0xa8]
 *   0x0828a698  str r0, [sp, #0x44]
 *   0x0828a69a  bl #0x81cb184
 *   0x0828a69e  add r2, sp, #0x44
 *   0x0828a6a0  strh.w r0, [sp, #0x48]
 *   0x0828a6a4  movs r1, #0x40
 *   0x0828a6a6  mov r0, r5
 *   0x0828a6a8  bl #0x828c988
 *   0x0828a6ac  b #0x828a434
 *   0x0828a6ae  strh.w r3, [sp, #0x49]
 *   0x0828a6b2  strb.w r3, [sp, #0x4b]
 *   0x0828a6b6  ldrb r3, [r7, #8]
 *   0x0828a6b8  ldr r0, [pc, #0x88]
 *   0x0828a6ba  str r5, [sp, #0x44]
 *   0x0828a6bc  strb.w r3, [sp, #0x48]
 *   0x0828a6c0  add r2, sp, #0x44
 *   0x0828a6c2  movs r1, #0
 *   0x0828a6c4  b #0x828a430
 *   0x0828a6c6  ldrh r4, [r7, #8]
 *   0x0828a6c8  cmp r4, #0
 *   0x0828a6ca  beq.w #0x828a436
 *   0x0828a6ce  ldr r3, [r7, #0xc]
 *   0x0828a6d0  ldr r0, [pc, #0x74]
 *   0x0828a6d2  str r5, [sp, #0x44]
 *   0x0828a6d4  str r3, [sp, #0x48]
 *   0x0828a6d6  add r2, sp, #0x44
 *   0x0828a6d8  movs r1, #0
 *   0x0828a6da  b #0x828a430
 *   0x0828a6dc  strh.w r3, [sp, #0x4a]
 *   0x0828a6e0  movs r3, #0xff
 *   0x0828a6e2  strb.w r3, [sp, #0x48]
 *   0x0828a6e6  ldrb r3, [r7, #8]
 *   0x0828a6e8  str r5, [sp, #0x44]
 *   0x0828a6ea  strb.w r3, [sp, #0x49]
 *   0x0828a6ee  b #0x828a5f8
 *   0x0828a74c  movs r4, #0
 *   0x0828a74e  movs r2, #0x20
 *   0x0828a750  movs r1, #0
 *   0x0828a752  add r0, sp, #0x24
 *   0x0828a754  bl #0x82665c0
 *   0x0828a758  mov r1, r4
 *   0x0828a75a  movs r2, #0x88
 *   0x0828a75c  add r0, sp, #0x48
 *   0x0828a75e  str r4, [sp, #0x44]
 *   0x0828a760  bl #0x82665c0
 *   0x0828a764  add r0, sp, #0x24
 *   0x0828a766  strd r4, r4, [sp, #0x1c]
 *   0x0828a76a  str r4, [sp, #0x18]
 *   0x0828a76c  bl #0x828bf78
 *   0x0828a770  ldr r3, [sp, #0x40]
 *   0x0828a772  str r3, [sp, #0x14]
 *   0x0828a774  ldr r3, [sp, #0x3c]
 *   0x0828a776  str r3, [sp, #0x10]
 *   0x0828a778  ldr r3, [sp, #0x38]
 *   0x0828a77a  str r3, [sp, #0xc]
 *   0x0828a77c  ldr r3, [sp, #0x34]
 *   0x0828a77e  str r3, [sp, #8]
 *   0x0828a780  ldr r3, [sp, #0x30]
 *   0x0828a782  str r3, [sp, #4]
 *   0x0828a784  add r4, sp, #0x44
 *   0x0828a786  ldr r3, [sp, #0x2c]
 *   0x0828a788  ldr r2, [pc, #0x29c]
 *   0x0828a78a  str r3, [sp]
 *   0x0828a78c  movs r1, #0x8c
 *   0x0828a78e  ldr r3, [sp, #0x28]
 *   0x0828a790  mov r0, r4
 *   0x0828a792  bl #0x83062e0
 *   0x0828a796  mov r0, r4
 *   0x0828a798  str r4, [sp, #0x1c]
 *   0x0828a79a  bl #0x81cb184
 *   0x0828a79e  add r2, sp, #0x1c
 *   0x0828a7a0  strh.w r0, [sp, #0x20]
 *   0x0828a7a4  movs r1, #0x40
 *   0x0828a7a6  mov r0, r5
 *   0x0828a7a8  bl #0x828c988
 *   0x0828a7ac  add r2, sp, #0x18
 *   0x0828a7ae  movs r1, #0x41
 *   0x0828a7b0  mov r0, r5
 *   0x0828a7b2  bl #0x828c988
 *   0x0828a7b6  b #0x828a9de
 *   0x0828a7b8  movs r1, #0
 *   0x0828a7ba  str r1, [sp, #0x18]
 *   0x0828a7bc  mov r4, r3
 *   0x0828a7be  cmp r3, #0
 *   0x0828a7c0  bne.w #0x828a436
 *   0x0828a7c4  ldrb r2, [r7, #4]
 *   0x0828a7c6  cmp r2, #8
 *   0x0828a7c8  bhi #0x828a84c
 *   0x0828a7ca  tbb [pc, r2]
 *   0x0828a7d8  movs r2, #0x20
 *   0x0828a7da  movs r1, #0
 *   0x0828a7dc  add r0, sp, #0x44
 *   0x0828a7de  bl #0x82665c0
 *   0x0828a7e2  movs r4, #0
 *   0x0828a7e4  movs r0, #0x8c
 *   0x0828a7e6  strd r4, r4, [sp, #0x1c]
 *   0x0828a7ea  bl #0x828bf88
 *   0x0828a7ee  ldr r3, [r7, #8]
 *   0x0828a7f0  strh r3, [r5, #0x38]
 *   0x0828a7f2  ldr r3, [r7, #8]
 *   0x0828a7f4  str r3, [sp, #0x20]
 *   0x0828a7f6  add r2, sp, #0x1c
 *   0x0828a7f8  mov r1, r4
 *   0x0828a7fa  mov r6, r0
 *   0x0828a7fc  ldr r0, [pc, #0x22c]
 *   0x0828a7fe  str r5, [sp, #0x1c]
 *   0x0828a800  strd r4, r4, [sp, #0x24]
 *   0x0828a804  bl #0x81fd558
 *   0x0828a808  add r0, sp, #0x44
 *   0x0828a80a  bl #0x828bf78
 *   0x0828a80e  ldrh.w r3, [sp, #0x44]
 *   0x0828a812  ldr r2, [pc, #0x21c]
 *   0x0828a814  movs r1, #0x8c
 *   0x0828a816  mov r0, r6
 *   0x0828a818  bl #0x83062e0
 *   0x0828a81c  mov r0, r6
 *   0x0828a81e  str r6, [sp, #0x24]
 *   0x0828a820  bl #0x81cb184
 *   0x0828a824  add r2, sp, #0x24
 *   0x0828a826  strh.w r0, [sp, #0x28]
 *   0x0828a82a  movs r1, #0x40
 *   0x0828a82c  mov r0, r5
 *   0x0828a82e  bl #0x828c988
 *   0x0828a832  mov r4, r0
 *   0x0828a834  mov r0, r6
 *   0x0828a836  bl #0x828bfb4
 *   0x0828a83a  cbz r4, #0x828a84c
 *   0x0828a83c  ldrh r3, [r5, #0x34]
 *   0x0828a83e  orr r3, r3, #4
 *   0x0828a842  strh r3, [r5, #0x34]
 *   0x0828a844  b #0x828a84c
 *   0x0828a846  ldrb r3, [r7, #8]
 *   0x0828a848  strb.w r3, [r5, #0x3a]
 *   0x0828a84c  movs r3, #0
 *   0x0828a84e  add r2, sp, #0x18
 *   0x0828a850  movs r1, #0x41
 *   0x0828a852  mov r0, r5
 *   0x0828a854  str r3, [sp, #0x18]
 *   0x0828a856  bl #0x828c988
 *   0x0828a85a  mov r4, r0
 *   0x0828a85c  cmp r0, #0
 *   0x0828a85e  beq.w #0x828a436
 *   0x0828a862  ldrh r3, [r5, #0x34]
 *   0x0828a864  orr r3, r3, #1
 *   0x0828a868  strh r3, [r5, #0x34]
 *   0x0828a86a  b #0x828a436
 *   0x0828a86c  mov r0, r5
 *   0x0828a86e  strd r1, r1, [sp, #0x44]
 *   0x0828a872  bl #0x8285ecc
 *   0x0828a876  ldr.w r8, [pc, #0x1bc]
 *   0x0828a87a  mov r6, r0
 *   0x0828a87c  movs r4, #0
 *   0x0828a87e  sub.w sb, r0, #4
 *   0x0828a882  add.w r7, r4, r8
 *   0x0828a886  mov r0, r7
 *   0x0828a888  bl #0x81cb184
 *   0x0828a88c  adds r0, #4
 *   0x0828a88e  cmp r0, r6
 *   0x0828a890  str r7, [sp, #0x44]
 *   0x0828a892  bhi #0x828a8ae
 *   0x0828a894  ldr r0, [pc, #0x19c]
 *   0x0828a896  bl #0x81cb184
 *   0x0828a89a  subs r0, r0, r4
 *   0x0828a89c  strh.w r0, [sp, #0x48]
 *   0x0828a8a0  add r2, sp, #0x44
 *   0x0828a8a2  movs r1, #0x40
 *   0x0828a8a4  mov r0, r5
 *   0x0828a8a6  bl #0x828c988
 *   0x0828a8aa  mov r4, r0
 *   0x0828a8ac  b #0x828a83a
 *   0x0828a8ae  add r2, sp, #0x44
 *   0x0828a8b0  movs r1, #0x40
 *   0x0828a8b2  mov r0, r5
 *   0x0828a8b4  strh.w sb, [sp, #0x48]
 *   0x0828a8b8  bl #0x828c988
 *   0x0828a8bc  cmp r0, #0
 *   0x0828a8be  bne #0x828a882
 *   0x0828a8c0  ldrh.w r3, [sp, #0x48]
 *   0x0828a8c4  add r4, r3
 *   0x0828a8c6  b #0x828a882
 *   0x0828a8c8  movs r2, #0x20
 *   0x0828a8ca  movs r1, #0
 *   0x0828a8cc  add r0, sp, #0x44
 *   0x0828a8ce  bl #0x82665c0
 *   0x0828a8d2  movs r0, #0x8c
 *   0x0828a8d4  bl #0x828bf88
 *   0x0828a8d8  movs r3, #0
 *   0x0828a8da  strd r3, r3, [sp, #0x24]
 *   0x0828a8de  mov r6, r0
 *   0x0828a8e0  movs r3, #7
 *   0x0828a8e2  add r0, sp, #0x44
 *   0x0828a8e4  str r3, [sp, #0x4c]
 *   0x0828a8e6  bl #0x828bf78
 *   0x0828a8ea  ldr r3, [sp, #0x60]
 *   0x0828a8ec  str r3, [sp, #0x14]
 *   0x0828a8ee  ldr r3, [sp, #0x5c]
 *   0x0828a8f0  str r3, [sp, #0x10]
 *   0x0828a8f2  ldr r3, [sp, #0x58]
 *   0x0828a8f4  str r3, [sp, #0xc]
 *   0x0828a8f6  ldr r3, [sp, #0x54]
 *   0x0828a8f8  str r3, [sp, #8]
 *   0x0828a8fa  ldr r3, [sp, #0x50]
 *   0x0828a8fc  str r3, [sp, #4]
 *   0x0828a8fe  ldr r3, [sp, #0x4c]
 *   0x0828a900  str r3, [sp]
 *   0x0828a902  ldr r2, [pc, #0x124]
 *   0x0828a904  ldr r3, [sp, #0x48]
 *   0x0828a906  movs r1, #0x8c
 *   0x0828a908  mov r0, r6
 *   0x0828a90a  bl #0x83062e0
 *   0x0828a90e  b #0x828a81c
 *   0x0828a910  movs r3, #0xff
 *   0x0828a912  strh.w r1, [sp, #0x4a]
 *   0x0828a916  strb.w r3, [sp, #0x48]
 *   0x0828a91a  add r2, sp, #0x44
 *   0x0828a91c  ldrb r3, [r7, #8]
 *   0x0828a91e  ldr r0, [pc, #0x118]
 *   0x0828a920  str r5, [sp, #0x44]
 *   0x0828a922  movs r1, #0
 *   0x0828a924  strb.w r3, [sp, #0x49]
 *   0x0828a928  bl #0x81fd558
 *   0x0828a92c  b #0x828a84c
 *   0x0828a92e  ldr r0, [pc, #0x10c]
 *   0x0828a930  str r1, [sp, #0x48]
 *   0x0828a932  str r0, [sp, #0x44]
 *   0x0828a934  bl #0x81cb184
 *   0x0828a938  b #0x828a89c
 *   0x0828a93a  ldr r0, [pc, #0x104]
 *   0x0828a93c  str r1, [sp, #0x48]
 *   0x0828a93e  str r0, [sp, #0x44]
 *   0x0828a940  bl #0x81cb184
 *   0x0828a944  add r2, sp, #0x44
 *   0x0828a946  strh.w r0, [sp, #0x48]
 *   0x0828a94a  movs r1, #0x40
 *   0x0828a94c  b #0x828a7b0
 *   0x0828a94e  movs r2, #0x20
 *   0x0828a950  movs r1, #0
 *   0x0828a952  add r0, sp, #0x44
 *   0x0828a954  bl #0x82665c0
 *   0x0828a958  add r0, sp, #0x44
 *   0x0828a95a  bl #0x828bf78
 *   0x0828a95e  mov r0, r5
 *   0x0828a960  bl #0x828ca04
 *   0x0828a964  subs r0, #4
 *   0x0828a966  cmp r0, #7
 *   0x0828a968  bhi #0x828a9c2
 *   0x0828a96a  tbb [pc, r0]
 *   0x0828a976  ldrh r3, [r5, #0x38]
 *   0x0828a978  lsls r0, r3, #0x18
 *   0x0828a97a  bpl #0x828a98a
 *   0x0828a97c  ldrh.w r3, [sp, #0x44]
 *   0x0828a980  lsls r1, r3, #0x16
 *   0x0828a982  bpl #0x828a98a
 *   0x0828a984  movs r3, #5
 *   0x0828a986  strb r3, [r7]
 *   0x0828a988  b #0x828a434
 *   0x0828a98a  movs r3, #6
 *   0x0828a98c  b #0x828a986
 *   0x0828a98e  movs r3, #7
 *   0x0828a990  b #0x828a986
 *   0x0828a992  movs r3, #8
 *   0x0828a994  b #0x828a986
 *   0x0828a996  ldrh r3, [r5, #0x38]
 *   0x0828a998  lsls r2, r3, #0x1e
 *   0x0828a99a  bpl #0x828a9aa
 *   0x0828a99c  ldrh.w r2, [sp, #0x44]
 *   0x0828a9a0  lsls r6, r2, #0x1f
 *   0x0828a9a2  bpl #0x828a9aa
 *   0x0828a9a4  movs r3, #9
 *   0x0828a9a6  b #0x828a986
 *   0x0828a9a8  ldrh r3, [r5, #0x38]
 *   0x0828a9aa  lsls r5, r3, #0x17
 *   0x0828a9ac  bpl #0x828a9c2
 *   0x0828a9ae  ldrh.w r3, [sp, #0x44]
 *   0x0828a9b2  lsls r4, r3, #0x15
 *   0x0828a9b4  bpl #0x828a9c2
 *   0x0828a9b6  movs r3, #0xa
 *   0x0828a9b8  b #0x828a986
 *   0x0828a9ba  movs r3, #0xb
 *   0x0828a9bc  b #0x828a986
 *   0x0828a9be  movs r3, #0xc
 *   0x0828a9c0  b #0x828a986
 *   0x0828a9c2  ldr r4, [pc, #0x80]
 *   0x0828a9c4  b #0x828a436
 *   0x0828a9c6  movs r1, #0
 *   0x0828a9c8  str r0, [sp, #0x44]
 *   0x0828a9ca  ldr r0, [pc, #0x7c]
 *   0x0828a9cc  strh.w r1, [sp, #0x49]
 *   0x0828a9d0  strb.w r1, [sp, #0x4b]
 *   0x0828a9d4  strb.w r1, [sp, #0x48]
 *   0x0828a9d8  add r2, sp, #0x44
 *   0x0828a9da  bl #0x81fd558
 *   0x0828a9de  mov r4, r0
 *   0x0828a9e0  b #0x828a436
 *   0x0828a9e2  str r0, [sp, #0x44]
 *   0x0828a9e4  ldr r1, [r7]
 *   0x0828a9e6  ldr r0, [pc, #0x64]
 *   0x0828a9e8  add r2, sp, #0x44
 *   0x0828a9ea  b #0x828a9da
 *   0x0828a9ec  movs r2, #0x20
 *   0x0828a9ee  movs r1, #0
 *   0x0828a9f0  add r0, sp, #0x44
 *   0x0828a9f2  bl #0x82665c0
 *   0x0828a9f6  add r0, sp, #0x44
 *   0x0828a9f8  bl #0x828bf78
 *   0x0828a9fc  ldrb.w r3, [r5, #0x3b]
 *   0x0828aa00  cbnz r3, #0x828aa1a
 *   0x0828aa02  ldrh r3, [r5, #0x38]
 *   0x0828aa04  lsls r0, r3, #0x18
 *   0x0828aa06  bmi #0x828aa50
 *   0x0828aa08  ldrb.w r3, [r5, #0x3b]
 *   0x0828aa0c  cmp r3, #0
 *   0x0828aa0e  bne.w #0x828a66a
 *   0x0828aa12  movs r3, #1
 *   0x0828aa14  strb.w r3, [r5, #0x3b]
 *   0x0828aa18  b #0x828a66a
 *   0x0828aa1a  ldrh r0, [r5, #0x24]
 *   0x0828aa1c  bl #0x8288a2c
 *   0x0828aa20  cmp r0, #0
 *   0x0828aa22  bne #0x828aa02
 *   0x0828aa24  b #0x828aa08
 *   0x0828aa50  ldrh.w r3, [sp, #0x44]
 *   0x0828aa54  lsls r1, r3, #0x16
 *   0x0828aa56  bpl #0x828aa08
 *   0x0828aa58  movs r3, #0
 *   0x0828aa5a  ldrb.w r2, [sp, #0x47]
 *   0x0828aa5e  str r3, [sp, #0x28]
 *   0x0828aa60  ldrb.w r3, [r5, #0x3a]
 *   0x0828aa64  ldr r0, [pc, #0x244]
 *   0x0828aa66  ands r3, r2
 *   0x0828aa68  tst.w r3, #2
 *   0x0828aa6c  ldr r3, [pc, #0x240]
 *   0x0828aa6e  it eq
 *   0x0828aa70  mov r0, r3
 *   0x0828aa72  str r0, [sp, #0x24]
 *   0x0828aa74  bl #0x81cb184
 *   0x0828aa78  add r2, sp, #0x24
 *   0x0828aa7a  strh.w r0, [sp, #0x28]
 *   0x0828aa7e  movs r1, #0x40
 *   0x0828aa80  mov r0, r5
 *   0x0828aa82  bl #0x828c988
 *   0x0828aa86  mov r4, r0
 *   0x0828aa88  cmp r0, #0
 *   0x0828aa8a  beq.w #0x828a436
 *   0x0828aa8e  ldrh r3, [r5, #0x34]
 *   0x0828aa90  orr r3, r3, #4
 *   0x0828aa94  b #0x828a868
 *   0x0828aa96  movs r3, #0
 *   0x0828aa98  strh.w r3, [sp, #0x49]
 *   0x0828aa9c  strb.w r3, [sp, #0x4b]
 *   0x0828aaa0  ldrb.w r3, [r0, #0x3b]
 *   0x0828aaa4  cbnz r3, #0x828aaac
 *   0x0828aaa6  movs r3, #1
 *   0x0828aaa8  strb.w r3, [r0, #0x3b]
 *   0x0828aaac  ldrb.w r3, [r5, #0x3b]
 *   0x0828aab0  ldr r0, [pc, #0x200]
 *   0x0828aab2  str r5, [sp, #0x44]
 *   0x0828aab4  strb.w r3, [sp, #0x48]
 *   0x0828aab8  add r2, sp, #0x44
 *   0x0828aaba  movs r1, #0
 *   0x0828aabc  b #0x828a430
 *   0x0828aabe  str r0, [sp, #0x44]
 *   0x0828aac0  ldr r1, [r7]
 *   0x0828aac2  ldr r0, [pc, #0x1f4]
 *   0x0828aac4  add r2, sp, #0x44
 *   0x0828aac6  b #0x828a430
 *   0x0828aac8  movs r4, #0
 *   0x0828aaca  ldrb r3, [r2]
 *   0x0828aacc  str r0, [sp, #0x44]
 *   0x0828aace  strh.w r4, [sp, #0x49]
 *   0x0828aad2  ldr r0, [pc, #0x1e8]
 *   0x0828aad4  strb.w r4, [sp, #0x4b]
 *   0x0828aad8  strb.w r3, [sp, #0x48]
 *   0x0828aadc  add r2, sp, #0x44
 *   0x0828aade  mov r1, r4
 *   0x0828aae0  b #0x828a422
 *   0x0828aae2  movs r3, #1
 *   0x0828aae4  strb.w r3, [r0, #0x3b]
 *   0x0828aae8  b #0x828a434
 *   0x0828aaea  ldrh r0, [r0, #0x34]
 *   0x0828aaec  movs r3, #0
 *   0x0828aaee  ands r0, r0, #4
 *   0x0828aaf2  str r3, [sp, #0x18]
 *   0x0828aaf4  beq.w #0x828ac88
 *   0x0828aaf8  mov r0, r5
 *   0x0828aafa  strd r3, r3, [sp, #0x1c]
 *   0x0828aafe  bl #0x828ca04
 *   0x0828ab02  subs r0, #4
 *   0x0828ab04  cmp r0, #0xa
 *   0x0828ab06  bhi #0x828ab18
 *   0x0828ab08  tbb [pc, r0]
 *   0x0828ab18  movs r4, #0
 *   0x0828ab1a  ldrh r3, [r5, #0x34]
 *   0x0828ab1c  bic r3, r3, #4
 *   0x0828ab20  strh r3, [r5, #0x34]
 *   0x0828ab22  ldrh r3, [r5, #0x34]
 *   0x0828ab24  lsls r2, r3, #0x1f
 *   0x0828ab26  bpl.w #0x828ac8c
 *   0x0828ab2a  movs r3, #0
 *   0x0828ab2c  add r2, sp, #0x44
 *   0x0828ab2e  movs r1, #0x41
 *   0x0828ab30  mov r0, r5
 *   0x0828ab32  str r3, [sp, #0x44]
 *   0x0828ab34  bl #0x828c988
 *   0x0828ab38  mov r4, r0
 *   0x0828ab3a  cmp r0, #0
 *   0x0828ab3c  bne #0x828abda
 *   0x0828ab3e  ldrh r3, [r5, #0x34]
 *   0x0828ab40  bic r3, r3, #1
 *   0x0828ab44  strh r3, [r5, #0x34]
 *   0x0828ab46  b #0x828abda
 *   0x0828ab48  movs r2, #0x20
 *   0x0828ab4a  movs r1, #0
 *   0x0828ab4c  add r0, sp, #0x44
 *   0x0828ab4e  bl #0x82665c0
 *   0x0828ab52  movs r3, #0
 *   0x0828ab54  add r0, sp, #0x44
 *   0x0828ab56  strd r3, r3, [sp, #0x24]
 *   0x0828ab5a  bl #0x828bf78
 *   0x0828ab5e  ldrb.w r2, [sp, #0x47]
 *   0x0828ab62  ldrb.w r3, [r5, #0x3a]
 *   0x0828ab66  ldr r0, [pc, #0x144]
 *   0x0828ab68  ands r3, r2
 *   0x0828ab6a  tst.w r3, #2
 *   0x0828ab6e  ldr r3, [pc, #0x140]
 *   0x0828ab70  it eq
 *   0x0828ab72  mov r0, r3
 *   0x0828ab74  str r0, [sp, #0x24]
 *   0x0828ab76  bl #0x81cb184
 *   0x0828ab7a  add r2, sp, #0x24
 *   0x0828ab7c  strh.w r0, [sp, #0x28]
 *   0x0828ab80  movs r1, #0x40
 *   0x0828ab82  mov r0, r5
 *   0x0828ab84  bl #0x828c988
 *   0x0828ab88  mov r4, r0
 *   0x0828ab8a  b #0x828abd6
 *   0x0828ab8c  movs r2, #0x20
 *   0x0828ab8e  movs r1, #0
 *   0x0828ab90  add r0, sp, #0x44
 *   0x0828ab92  bl #0x82665c0
 *   0x0828ab96  movs r0, #0x8c
 *   0x0828ab98  bl #0x828bf88
 *   0x0828ab9c  movs r3, #0
 *   0x0828ab9e  mov r6, r0
 *   0x0828aba0  add r0, sp, #0x44
 *   0x0828aba2  strd r3, r3, [sp, #0x24]
 *   0x0828aba6  bl #0x828bf78
 *   0x0828abaa  ldr r2, [pc, #0x114]
 *   0x0828abac  ldrh.w r3, [sp, #0x44]
 *   0x0828abb0  movs r1, #0x8c
 *   0x0828abb2  mov r0, r6
 *   0x0828abb4  bl #0x83062e0
 *   0x0828abb8  mov r0, r6
 *   0x0828abba  str r6, [sp, #0x24]
 *   0x0828abbc  bl #0x81cb184
 *   0x0828abc0  add r2, sp, #0x24
 *   0x0828abc2  strh.w r0, [sp, #0x28]
 *   0x0828abc6  movs r1, #0x40
 *   0x0828abc8  mov r0, r5
 *   0x0828abca  bl #0x828c988
 *   0x0828abce  mov r4, r0
 *   0x0828abd0  mov r0, r6
 *   0x0828abd2  bl #0x828bfb4
 *   0x0828abd6  cmp r4, #0
 *   0x0828abd8  beq #0x828ab1a
 *   0x0828abda  ldr r0, [pc, #0xe8]
 *   0x0828abdc  str r5, [sp, #0x18]
 *   0x0828abde  add r2, sp, #0x18
 *   0x0828abe0  movs r1, #0
 *   0x0828abe2  b #0x828a422
 *   0x0828abe4  mov r0, r5
 *   0x0828abe6  bl #0x8285ecc
 *   0x0828abea  ldr.w r8, [pc, #0xdc]
 *   0x0828abee  mov r6, r0
 *   0x0828abf0  movs r4, #0
 *   0x0828abf2  sub.w sb, r0, #4
 *   0x0828abf6  add.w r7, r4, r8
 *   0x0828abfa  mov r0, r7
 *   0x0828abfc  bl #0x81cb184
 *   0x0828ac00  adds r0, #4
 *   0x0828ac02  cmp r0, r6
 *   0x0828ac04  str r7, [sp, #0x1c]
 *   0x0828ac06  bhi #0x828ac18
 *   0x0828ac08  ldr r0, [pc, #0xbc]
 *   0x0828ac0a  bl #0x81cb184
 *   0x0828ac0e  subs r0, r0, r4
 *   0x0828ac10  strh.w r0, [sp, #0x20]
 *   0x0828ac14  add r2, sp, #0x1c
 *   0x0828ac16  b #0x828ab80
 *   0x0828ac18  add r2, sp, #0x1c
 *   0x0828ac1a  movs r1, #0x40
 *   0x0828ac1c  mov r0, r5
 *   0x0828ac1e  strh.w sb, [sp, #0x20]
 *   0x0828ac22  bl #0x828c988
 *   0x0828ac26  cmp r0, #0
 *   0x0828ac28  bne #0x828abf6
 *   0x0828ac2a  ldrh.w r3, [sp, #0x20]
 *   0x0828ac2e  add r4, r3
 *   0x0828ac30  b #0x828abf6
 *   0x0828ac32  movs r2, #0x20
 *   0x0828ac34  movs r1, #0
 *   0x0828ac36  add r0, sp, #0x44
 *   0x0828ac38  bl #0x82665c0
 *   0x0828ac3c  movs r0, #0x8c
 *   0x0828ac3e  bl #0x828bf88
 *   0x0828ac42  mov r6, r0
 *   0x0828ac44  add r0, sp, #0x44
 *   0x0828ac46  bl #0x828bf78
 *   0x0828ac4a  ldr r3, [sp, #0x60]
 *   0x0828ac4c  str r3, [sp, #0x14]
 *   0x0828ac4e  ldr r3, [sp, #0x5c]
 *   0x0828ac50  str r3, [sp, #0x10]
 *   0x0828ac52  ldr r3, [sp, #0x58]
 *   0x0828ac54  str r3, [sp, #0xc]
 *   0x0828ac56  ldr r3, [sp, #0x54]
 *   0x0828ac58  str r3, [sp, #8]
 *   0x0828ac5a  ldr r3, [sp, #0x50]
 *   0x0828ac5c  str r3, [sp, #4]
 *   0x0828ac5e  ldr r3, [sp, #0x4c]
 *   0x0828ac60  ldr r2, [pc, #0x68]
 *   0x0828ac62  str r3, [sp]
 *   0x0828ac64  movs r1, #0x8c
 *   0x0828ac66  ldr r3, [sp, #0x48]
 *   0x0828ac68  mov r0, r6
 *   0x0828ac6a  bl #0x83062e0
 *   0x0828ac6e  mov r0, r6
 *   0x0828ac70  str r6, [sp, #0x1c]
 *   0x0828ac72  bl #0x81cb184
 *   0x0828ac76  add r2, sp, #0x1c
 *   0x0828ac78  strh.w r0, [sp, #0x20]
 *   0x0828ac7c  b #0x828abc6
 *   0x0828ac7e  ldr r0, [pc, #0x50]
 *   0x0828ac80  str r0, [sp, #0x1c]
 *   0x0828ac82  bl #0x81cb184
 *   0x0828ac86  b #0x828ac10
 *   0x0828ac88  mov r4, r0
 *   0x0828ac8a  b #0x828ab22
 *   0x0828ac8c  lsls r3, r3, #0x1e
 *   0x0828ac8e  bpl #0x828abda
 *   0x0828ac90  ldr r3, [pc, #0x40]
 *   0x0828ac92  str r3, [sp, #0x44]
 *   0x0828ac94  add r2, sp, #0x44
 *   0x0828ac96  movs r1, #0x41
 *   0x0828ac98  mov r0, r5
 *   0x0828ac9a  bl #0x828c988
 *   0x0828ac9e  mov r4, r0
 *   0x0828aca0  cmp r0, #0
 *   0x0828aca2  bne #0x828abda
 *   0x0828aca4  ldrh r3, [r5, #0x34]
 *   0x0828aca6  bic r3, r3, #2
 *   0x0828acaa  b #0x828ab44
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081cb184(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fd558(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082665c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08285ea8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08285ecc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08288a2c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0828bf78(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0828bf88(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0828bfb4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0828c988(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0828ca00(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0828ca04(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083062e0(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t func_0828a3dc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0828a3dc;
L0828a3dc:
    *(uint32_t *)(_frame + 996) = r4;
    *(uint32_t *)(_frame + 1000) = r5;
    *(uint32_t *)(_frame + 1004) = r6;
    *(uint32_t *)(_frame + 1008) = r7;
    *(uint32_t *)(_frame + 1012) = r8;
    *(uint32_t *)(_frame + 1016) = r9;
    *(uint32_t *)(_frame + 1020) = lr_;
    { int64_t _d = (int64_t)(r1) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000001u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    r5 = r0;
    r7 = r2;
    { int64_t _d = (int64_t)(r1) - (0x0000000Bu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x0000000Bu)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L0828a434;
L0828a3ec:
    switch (r1) {
    case 0: goto L0828a408;
    case 1: goto L0828a428;
    case 2: goto L0828a43e;
    case 3: goto L0828a94e;
    case 4: goto L0828a9c6;
    case 5: goto L0828a9e2;
    case 6: goto L0828a9ec;
    case 7: goto L0828aa96;
    case 8: goto L0828aabe;
    case 9: goto L0828aac8;
    case 10: goto L0828aae2;
    case 11: goto L0828aaea;
    default: return r0; }
L0828a408:
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 852)) = r4;
    *(volatile uint32_t *)((uint8_t *)((_frame + 852)) + 4) = r4;
    *(volatile uint32_t *)((_frame + 860)) = (uint32_t)r4;
    r0 = ext_08285ea8(r0, r1, r2, r3);
    *(volatile uint32_t *)((_frame + 852)) = r5;
    *(volatile uint32_t *)((uint8_t *)((_frame + 852)) + 4) = r0;
    r0 = 0x30000004u;
    *(volatile uint8_t *)((_frame + 860)) = (uint8_t)r4;
    r2 = (uint32_t)(uintptr_t)(_frame + 784) + 0x00000044u;
    r1 = r4;
L0828a422:
    r0 = ext_081fd558(r0, r1, r2, r3);
    goto L0828a436;
L0828a428:
    *(volatile uint32_t *)((_frame + 852)) = (uint32_t)r0;
    r0 = 0x30000002u;
    r2 = (uint32_t)(uintptr_t)(_frame + 784) + 0x00000044u;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0828a430:
    r0 = ext_081fd558(r0, r1, r2, r3);
L0828a434:
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0828a436:
    r0 = r4;
    r4 = *(uint32_t *)(_frame + 996);
    r5 = *(uint32_t *)(_frame + 1000);
    r6 = *(uint32_t *)(_frame + 1004);
    r7 = *(uint32_t *)(_frame + 1008);
    r8 = *(uint32_t *)(_frame + 1012);
    r9 = *(uint32_t *)(_frame + 1016);
    return r0;
L0828a43e:
    r0 = ext_0828ca00(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000001u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7));
    if (!fZ) goto L0828a7b8;
L0828a44a:
    r4 = r3;
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0828a436;
L0828a450:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 4));
    { int64_t _d = (int64_t)(r2) - (0x00000021u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000021u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L0828a434;
L0828a456:
    r1 = 0x0828a45cu;
    switch (r2) {
    case 0: goto L0828a6c6;
    case 1: goto L0828a434;
    case 2: goto L0828a670;
    case 3: goto L0828a434;
    case 4: goto L0828a434;
    case 5: goto L0828a74c;
    case 6: goto L0828a6dc;
    case 7: goto L0828a4e4;
    case 8: goto L0828a434;
    case 9: goto L0828a434;
    case 10: goto L0828a434;
    case 11: goto L0828a434;
    case 12: goto L0828a434;
    case 13: goto L0828a434;
    case 14: goto L0828a4f8;
    case 15: goto L0828a510;
    case 16: goto L0828a51a;
    case 17: goto L0828a53c;
    case 18: goto L0828a546;
    case 19: goto L0828a550;
    case 20: goto L0828a434;
    case 21: goto L0828a55a;
    case 22: goto L0828a56c;
    case 23: goto L0828a57e;
    case 24: goto L0828a588;
    case 25: goto L0828a5a0;
    case 26: goto L0828a5b8;
    case 27: goto L0828a532;
    case 28: goto L0828a5d0;
    case 29: goto L0828a5da;
    case 30: goto L0828a61e;
    case 31: goto L0828a636;
    case 32: goto L0828a64e;
    case 33: goto L0828a6ae;
    default: return r0; }
L0828a4e4:
    *(volatile uint16_t *)((_frame + 858)) = (uint16_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r7 + 8));
    r0 = 0x3000002Du;
    *(volatile uint32_t *)((_frame + 852)) = (uint32_t)r5;
    *(volatile uint16_t *)((_frame + 856)) = (uint16_t)r3;
    r2 = (uint32_t)(uintptr_t)(_frame + 784) + 0x00000044u;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0828a430;
L0828a4f8:
    *(volatile uint16_t *)((_frame + 857)) = (uint16_t)r3;
    *(volatile uint8_t *)((_frame + 859)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 8));
    r0 = 0x3000001Fu;
    *(volatile uint32_t *)((_frame + 852)) = (uint32_t)r5;
    *(volatile uint8_t *)((_frame + 856)) = (uint8_t)r3;
    r2 = (uint32_t)(uintptr_t)(_frame + 784) + 0x00000044u;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0828a430;
L0828a510:
    r0 = 0x30000020u;
    *(volatile uint32_t *)((_frame + 852)) = (uint32_t)r5;
    r2 = (uint32_t)(uintptr_t)(_frame + 784) + 0x00000044u;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0828a430;
L0828a51a:
    *(volatile uint16_t *)((_frame + 857)) = (uint16_t)r3;
    *(volatile uint8_t *)((_frame + 859)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 8));
    r0 = 0x30000021u;
    *(volatile uint32_t *)((_frame + 852)) = (uint32_t)r5;
    *(volatile uint8_t *)((_frame + 856)) = (uint8_t)r3;
    r2 = (uint32_t)(uintptr_t)(_frame + 784) + 0x00000044u;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0828a430;
L0828a532:
    r0 = 0x3000002Bu;
    *(volatile uint32_t *)((_frame + 852)) = (uint32_t)r5;
    r2 = (uint32_t)(uintptr_t)(_frame + 784) + 0x00000044u;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0828a430;
L0828a53c:
    r0 = 0x30000022u;
    *(volatile uint32_t *)((_frame + 852)) = (uint32_t)r5;
    r2 = (uint32_t)(uintptr_t)(_frame + 784) + 0x00000044u;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0828a430;
L0828a546:
    r0 = 0x30000023u;
    *(volatile uint32_t *)((_frame + 852)) = (uint32_t)r5;
    r2 = (uint32_t)(uintptr_t)(_frame + 784) + 0x00000044u;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0828a430;
L0828a550:
    r0 = 0x30000024u;
    *(volatile uint32_t *)((_frame + 852)) = (uint32_t)r5;
    r2 = (uint32_t)(uintptr_t)(_frame + 784) + 0x00000044u;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0828a430;
L0828a55a:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 8));
    *(volatile uint32_t *)((_frame + 856)) = (uint32_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r7 + 12));
    r0 = 0x30000025u;
    *(volatile uint32_t *)((_frame + 852)) = (uint32_t)r5;
    *(volatile uint32_t *)((_frame + 860)) = (uint32_t)r3;
    r2 = (uint32_t)(uintptr_t)(_frame + 784) + 0x00000044u;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0828a430;
L0828a56c:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 8));
    *(volatile uint32_t *)((_frame + 856)) = (uint32_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r7 + 12));
    r0 = 0x30000026u;
    *(volatile uint32_t *)((_frame + 852)) = (uint32_t)r5;
    *(volatile uint32_t *)((_frame + 860)) = (uint32_t)r3;
    r2 = (uint32_t)(uintptr_t)(_frame + 784) + 0x00000044u;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0828a430;
L0828a57e:
    r0 = 0x30000027u;
    *(volatile uint32_t *)((_frame + 852)) = (uint32_t)r5;
    r2 = (uint32_t)(uintptr_t)(_frame + 784) + 0x00000044u;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0828a430;
L0828a588:
    *(volatile uint16_t *)((_frame + 857)) = (uint16_t)r3;
    *(volatile uint8_t *)((_frame + 859)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 8));
    r0 = 0x30000028u;
    *(volatile uint32_t *)((_frame + 852)) = (uint32_t)r5;
    *(volatile uint8_t *)((_frame + 856)) = (uint8_t)r3;
    r2 = (uint32_t)(uintptr_t)(_frame + 784) + 0x00000044u;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0828a430;
L0828a5a0:
    *(volatile uint16_t *)((_frame + 857)) = (uint16_t)r3;
    *(volatile uint8_t *)((_frame + 859)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 8));
    r0 = 0x30000029u;
    *(volatile uint32_t *)((_frame + 852)) = (uint32_t)r5;
    *(volatile uint8_t *)((_frame + 856)) = (uint8_t)r3;
    r2 = (uint32_t)(uintptr_t)(_frame + 784) + 0x00000044u;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0828a430;
L0828a5b8:
    *(volatile uint16_t *)((_frame + 857)) = (uint16_t)r3;
    *(volatile uint8_t *)((_frame + 859)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 8));
    r0 = 0x3000002Au;
    *(volatile uint32_t *)((_frame + 852)) = (uint32_t)r5;
    *(volatile uint8_t *)((_frame + 856)) = (uint8_t)r3;
    r2 = (uint32_t)(uintptr_t)(_frame + 784) + 0x00000044u;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0828a430;
L0828a5d0:
    r0 = 0x3000002Cu;
    *(volatile uint32_t *)((_frame + 852)) = (uint32_t)r5;
    r2 = (uint32_t)(uintptr_t)(_frame + 784) + 0x00000044u;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0828a430;
L0828a5da:
    r8 = 0x3000001Eu;
    *(volatile uint32_t *)((_frame + 852)) = r5;
    *(volatile uint32_t *)((uint8_t *)((_frame + 852)) + 4) = r3;
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = r7 + 0x00000009u;
    r6 = 0x00000001u;
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0828a5ea:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 8));
    { int64_t _d = (int64_t)(r4) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (r3)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fC) goto L0828a600;
L0828a5f0:
    r3 = 0x02FFu;
    *(volatile uint16_t *)((_frame + 856)) = (uint16_t)r3;
L0828a5f8:
    r0 = 0x3000001Eu;
    r2 = (uint32_t)(uintptr_t)(_frame + 784) + 0x00000044u;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0828a430;
L0828a600:
    r3 = r6 << (r4 & 0xFFu);
    *(volatile uint8_t *)((_frame + 856)) = (uint8_t)r3;
    r2 = (uint32_t)(uintptr_t)(_frame + 784) + 0x00000044u;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5));
    r5 += 1;
    *(volatile uint8_t *)((_frame + 857)) = (uint8_t)r3;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r8;
    r0 = ext_081fd558(r0, r1, r2, r3);
    { uint64_t _s = (uint64_t)(r4) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    goto L0828a5ea;
L0828a61e:
    *(volatile uint16_t *)((_frame + 857)) = (uint16_t)r3;
    *(volatile uint8_t *)((_frame + 859)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 8));
    r0 = 0x30000016u;
    *(volatile uint32_t *)((_frame + 852)) = (uint32_t)r5;
    *(volatile uint8_t *)((_frame + 856)) = (uint8_t)r3;
    r2 = (uint32_t)(uintptr_t)(_frame + 784) + 0x00000044u;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0828a430;
L0828a636:
    *(volatile uint16_t *)((_frame + 857)) = (uint16_t)r3;
    *(volatile uint8_t *)((_frame + 859)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 8));
    r0 = 0x30000017u;
    *(volatile uint32_t *)((_frame + 852)) = (uint32_t)r5;
    *(volatile uint8_t *)((_frame + 856)) = (uint8_t)r3;
    r2 = (uint32_t)(uintptr_t)(_frame + 784) + 0x00000044u;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0828a430;
L0828a64e:
    *(volatile uint32_t *)((_frame + 852)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 8));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 59)) = (uint8_t)r3;
    r2 = (uint32_t)(uintptr_t)(_frame + 784) + 0x00000044u;
    r1 = 0x00000041u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r5;
    r0 = ext_0828c988(r0, r1, r2, r3);
    if (r0 == 0) goto L0828a66a;
L0828a662:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 52));
    r3 = (r3 | 0x00000001u);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 52)) = (uint16_t)r3;
L0828a66a:
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000042u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0828a7b0;
L0828a670:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 59)) = (uint8_t)r3;
    *(volatile uint32_t *)((_frame + 852)) = r3;
    *(volatile uint32_t *)((uint8_t *)((_frame + 852)) + 4) = r3;
    *(volatile uint32_t *)((_frame + 820)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 8));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 58)) = (uint8_t)r3;
    r2 = (uint32_t)(uintptr_t)(_frame + 784) + 0x00000024u;
    r1 = 0x00000041u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r5;
    r0 = ext_0828c988(r0, r1, r2, r3);
    r0 = r5;
    r0 = ext_0828ca04(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x0000000Eu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x0000000Eu)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0828a434;
L0828a696:
    r0 = 0x0832D717u;
    *(volatile uint32_t *)((_frame + 852)) = (uint32_t)r0;
    r0 = ext_081cb184(r0, r1, r2, r3);
    r2 = (uint32_t)(uintptr_t)(_frame + 784) + 0x00000044u;
    *(volatile uint16_t *)((_frame + 856)) = (uint16_t)r0;
    r1 = 0x00000040u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r5;
    r0 = ext_0828c988(r0, r1, r2, r3);
    goto L0828a434;
L0828a6ae:
    *(volatile uint16_t *)((_frame + 857)) = (uint16_t)r3;
    *(volatile uint8_t *)((_frame + 859)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 8));
    r0 = 0x30000015u;
    *(volatile uint32_t *)((_frame + 852)) = (uint32_t)r5;
    *(volatile uint8_t *)((_frame + 856)) = (uint8_t)r3;
    r2 = (uint32_t)(uintptr_t)(_frame + 784) + 0x00000044u;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0828a430;
L0828a6c6:
    r4 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r7 + 8));
    { int64_t _d = (int64_t)(r4) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000000u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0828a436;
L0828a6ce:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 12));
    r0 = 0x3000001Bu;
    *(volatile uint32_t *)((_frame + 852)) = (uint32_t)r5;
    *(volatile uint32_t *)((_frame + 856)) = (uint32_t)r3;
    r2 = (uint32_t)(uintptr_t)(_frame + 784) + 0x00000044u;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0828a430;
L0828a6dc:
    *(volatile uint16_t *)((_frame + 858)) = (uint16_t)r3;
    r3 = 0x000000FFu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)((_frame + 856)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 8));
    *(volatile uint32_t *)((_frame + 852)) = (uint32_t)r5;
    *(volatile uint8_t *)((_frame + 857)) = (uint8_t)r3;
    goto L0828a5f8;
L0828a74c:
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x00000020u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 784) + 0x00000024u;
    r0 = ext_082665c0(r0, r1, r2, r3);
    r1 = r4;
    r2 = 0x00000088u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 784) + 0x00000048u;
    *(volatile uint32_t *)((_frame + 852)) = (uint32_t)r4;
    r0 = ext_082665c0(r0, r1, r2, r3);
    r0 = (uint32_t)(uintptr_t)(_frame + 784) + 0x00000024u;
    *(volatile uint32_t *)((_frame + 812)) = r4;
    *(volatile uint32_t *)((uint8_t *)((_frame + 812)) + 4) = r4;
    *(volatile uint32_t *)((_frame + 808)) = (uint32_t)r4;
    r0 = ext_0828bf78(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)((_frame + 848));
    *(volatile uint32_t *)((_frame + 804)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)((_frame + 844));
    *(volatile uint32_t *)((_frame + 800)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)((_frame + 840));
    *(volatile uint32_t *)((_frame + 796)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)((_frame + 836));
    *(volatile uint32_t *)((_frame + 792)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)((_frame + 832));
    *(volatile uint32_t *)((_frame + 788)) = (uint32_t)r3;
    r4 = (uint32_t)(uintptr_t)(_frame + 784) + 0x00000044u;
    r3 = *(volatile uint32_t *)((_frame + 828));
    r2 = 0x0832D71Eu;
    *(volatile uint32_t *)((_frame + 784)) = (uint32_t)r3;
    r1 = 0x0000008Cu;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = *(volatile uint32_t *)((_frame + 824));
    r0 = r4;
    r0 = ext_083062e0(r0, r1, r2, r3);
    r0 = r4;
    *(volatile uint32_t *)((_frame + 812)) = (uint32_t)r4;
    r0 = ext_081cb184(r0, r1, r2, r3);
    r2 = (uint32_t)(uintptr_t)(_frame + 784) + 0x0000001Cu;
    *(volatile uint16_t *)((_frame + 816)) = (uint16_t)r0;
    r1 = 0x00000040u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r5;
    r0 = ext_0828c988(r0, r1, r2, r3);
    r2 = (uint32_t)(uintptr_t)(_frame + 784) + 0x00000018u;
    r1 = 0x00000041u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0828a7b0:
    r0 = r5;
    r0 = ext_0828c988(r0, r1, r2, r3);
    goto L0828a9de;
L0828a7b8:
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 808)) = (uint32_t)r1;
    r4 = r3;
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0828a436;
L0828a7c4:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 4));
    { int64_t _d = (int64_t)(r2) - (0x00000008u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000008u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L0828a84c;
L0828a7ca:
    switch (r2) {
    case 0: goto L0828a93a;
    case 1: goto L0828a7d8;
    case 2: goto L0828a846;
    case 3: goto L0828a84c;
    case 4: goto L0828a86c;
    case 5: goto L0828a8c8;
    case 6: goto L0828a910;
    case 7: goto L0828a84c;
    case 8: goto L0828a92e;
    default: return r0; }
L0828a7d8:
    r2 = 0x00000020u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 784) + 0x00000044u;
    r0 = ext_082665c0(r0, r1, r2, r3);
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x0000008Cu;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 812)) = r4;
    *(volatile uint32_t *)((uint8_t *)((_frame + 812)) + 4) = r4;
    r0 = ext_0828bf88(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 8));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 56)) = (uint16_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 8));
    *(volatile uint32_t *)((_frame + 816)) = (uint32_t)r3;
    r2 = (uint32_t)(uintptr_t)(_frame + 784) + 0x0000001Cu;
    r1 = r4;
    r6 = r0;
    r0 = 0x30000008u;
    *(volatile uint32_t *)((_frame + 812)) = (uint32_t)r5;
    *(volatile uint32_t *)((_frame + 820)) = r4;
    *(volatile uint32_t *)((uint8_t *)((_frame + 820)) + 4) = r4;
    r0 = ext_081fd558(r0, r1, r2, r3);
    r0 = (uint32_t)(uintptr_t)(_frame + 784) + 0x00000044u;
    r0 = ext_0828bf78(r0, r1, r2, r3);
    r3 = *(volatile uint16_t *)((_frame + 852));
    r2 = 0x0832D739u;
    r1 = 0x0000008Cu;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r6;
    r0 = ext_083062e0(r0, r1, r2, r3);
L0828a81c:
    r0 = r6;
    *(volatile uint32_t *)((_frame + 820)) = (uint32_t)r6;
    r0 = ext_081cb184(r0, r1, r2, r3);
    r2 = (uint32_t)(uintptr_t)(_frame + 784) + 0x00000024u;
    *(volatile uint16_t *)((_frame + 824)) = (uint16_t)r0;
    r1 = 0x00000040u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r5;
    r0 = ext_0828c988(r0, r1, r2, r3);
    r4 = r0;
    r0 = r6;
    r0 = ext_0828bfb4(r0, r1, r2, r3);
L0828a83a:
    if (r4 == 0) goto L0828a84c;
L0828a83c:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 52));
    r3 = (r3 | 0x00000004u);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 52)) = (uint16_t)r3;
    goto L0828a84c;
L0828a846:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 8));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 58)) = (uint8_t)r3;
L0828a84c:
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = (uint32_t)(uintptr_t)(_frame + 784) + 0x00000018u;
    r1 = 0x00000041u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r5;
    *(volatile uint32_t *)((_frame + 808)) = (uint32_t)r3;
    r0 = ext_0828c988(r0, r1, r2, r3);
    r4 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0828a436;
L0828a862:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 52));
    r3 = (r3 | 0x00000001u);
L0828a868:
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 52)) = (uint16_t)r3;
    goto L0828a436;
L0828a86c:
    r0 = r5;
    *(volatile uint32_t *)((_frame + 852)) = r1;
    *(volatile uint32_t *)((uint8_t *)((_frame + 852)) + 4) = r1;
    r0 = ext_08285ecc(r0, r1, r2, r3);
    r8 = 0x0832D742u;
    r6 = r0;
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r9 = r0 - 0x00000004u;
L0828a882:
    r7 = r4 + r8;
    r0 = r7;
    r0 = ext_081cb184(r0, r1, r2, r3);
    { uint64_t _s = (uint64_t)(r0) + (0x00000004u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000004u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    { int64_t _d = (int64_t)(r0) - (r6);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (r6)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 852)) = (uint32_t)r7;
    if ((fC && !fZ)) goto L0828a8ae;
L0828a894:
    r0 = 0x0832D742u;
    r0 = ext_081cb184(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (r4);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (r4)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
L0828a89c:
    *(volatile uint16_t *)((_frame + 856)) = (uint16_t)r0;
    r2 = (uint32_t)(uintptr_t)(_frame + 784) + 0x00000044u;
    r1 = 0x00000040u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r5;
    r0 = ext_0828c988(r0, r1, r2, r3);
    r4 = r0;
    goto L0828a83a;
L0828a8ae:
    r2 = (uint32_t)(uintptr_t)(_frame + 784) + 0x00000044u;
    r1 = 0x00000040u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r5;
    *(volatile uint16_t *)((_frame + 856)) = (uint16_t)r9;
    r0 = ext_0828c988(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0828a882;
L0828a8c0:
    r3 = *(volatile uint16_t *)((_frame + 856));
    r4 = r4 + r3;
    goto L0828a882;
L0828a8c8:
    r2 = 0x00000020u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 784) + 0x00000044u;
    r0 = ext_082665c0(r0, r1, r2, r3);
    r0 = 0x0000008Cu;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0828bf88(r0, r1, r2, r3);
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 820)) = r3;
    *(volatile uint32_t *)((uint8_t *)((_frame + 820)) + 4) = r3;
    r6 = r0;
    r3 = 0x00000007u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 784) + 0x00000044u;
    *(volatile uint32_t *)((_frame + 860)) = (uint32_t)r3;
    r0 = ext_0828bf78(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)((_frame + 880));
    *(volatile uint32_t *)((_frame + 804)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)((_frame + 876));
    *(volatile uint32_t *)((_frame + 800)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)((_frame + 872));
    *(volatile uint32_t *)((_frame + 796)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)((_frame + 868));
    *(volatile uint32_t *)((_frame + 792)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)((_frame + 864));
    *(volatile uint32_t *)((_frame + 788)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)((_frame + 860));
    *(volatile uint32_t *)((_frame + 784)) = (uint32_t)r3;
    r2 = 0x0832D71Eu;
    r3 = *(volatile uint32_t *)((_frame + 856));
    r1 = 0x0000008Cu;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r6;
    r0 = ext_083062e0(r0, r1, r2, r3);
    goto L0828a81c;
L0828a910:
    r3 = 0x000000FFu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)((_frame + 858)) = (uint16_t)r1;
    *(volatile uint8_t *)((_frame + 856)) = (uint8_t)r3;
    r2 = (uint32_t)(uintptr_t)(_frame + 784) + 0x00000044u;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 8));
    r0 = 0x3000001Eu;
    *(volatile uint32_t *)((_frame + 852)) = (uint32_t)r5;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)((_frame + 857)) = (uint8_t)r3;
    r0 = ext_081fd558(r0, r1, r2, r3);
    goto L0828a84c;
L0828a92e:
    r0 = 0x0832D7C3u;
    *(volatile uint32_t *)((_frame + 856)) = (uint32_t)r1;
    *(volatile uint32_t *)((_frame + 852)) = (uint32_t)r0;
    r0 = ext_081cb184(r0, r1, r2, r3);
    goto L0828a89c;
L0828a93a:
    r0 = 0x0830E857u;
    *(volatile uint32_t *)((_frame + 856)) = (uint32_t)r1;
    *(volatile uint32_t *)((_frame + 852)) = (uint32_t)r0;
    r0 = ext_081cb184(r0, r1, r2, r3);
    r2 = (uint32_t)(uintptr_t)(_frame + 784) + 0x00000044u;
    *(volatile uint16_t *)((_frame + 856)) = (uint16_t)r0;
    r1 = 0x00000040u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0828a7b0;
L0828a94e:
    r2 = 0x00000020u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 784) + 0x00000044u;
    r0 = ext_082665c0(r0, r1, r2, r3);
    r0 = (uint32_t)(uintptr_t)(_frame + 784) + 0x00000044u;
    r0 = ext_0828bf78(r0, r1, r2, r3);
    r0 = r5;
    r0 = ext_0828ca04(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000004u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000004u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    { int64_t _d = (int64_t)(r0) - (0x00000007u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000007u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L0828a9c2;
L0828a96a:
    switch (r0) {
    case 0: goto L0828a976;
    case 1: goto L0828a98a;
    case 2: goto L0828a98e;
    case 3: goto L0828a992;
    case 4: goto L0828a996;
    case 5: goto L0828a9a8;
    case 6: goto L0828a9ba;
    case 7: goto L0828a9be;
    default: return r0; }
L0828a976:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 56));
    r0 = sh_lsl(r3, 0x00000018u);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L0828a98a;
L0828a97c:
    r3 = *(volatile uint16_t *)((_frame + 852));
    r1 = sh_lsl(r3, 0x00000016u);
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L0828a98a;
L0828a984:
    r3 = 0x00000005u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0828a986:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7)) = (uint8_t)r3;
    goto L0828a434;
L0828a98a:
    r3 = 0x00000006u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0828a986;
L0828a98e:
    r3 = 0x00000007u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0828a986;
L0828a992:
    r3 = 0x00000008u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0828a986;
L0828a996:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 56));
    r2 = sh_lsl(r3, 0x0000001Eu);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L0828a9aa;
L0828a99c:
    r2 = *(volatile uint16_t *)((_frame + 852));
    r6 = sh_lsl(r2, 0x0000001Fu);
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L0828a9aa;
L0828a9a4:
    r3 = 0x00000009u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0828a986;
L0828a9a8:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 56));
L0828a9aa:
    r5 = sh_lsl(r3, 0x00000017u);
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L0828a9c2;
L0828a9ae:
    r3 = *(volatile uint16_t *)((_frame + 852));
    r4 = sh_lsl(r3, 0x00000015u);
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L0828a9c2;
L0828a9b6:
    r3 = 0x0000000Au;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0828a986;
L0828a9ba:
    r3 = 0x0000000Bu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0828a986;
L0828a9be:
    r3 = 0x0000000Cu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0828a986;
L0828a9c2:
    r4 = 0x03FFFFF1u;
    goto L0828a436;
L0828a9c6:
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 852)) = (uint32_t)r0;
    r0 = 0x30000003u;
    *(volatile uint16_t *)((_frame + 857)) = (uint16_t)r1;
    *(volatile uint8_t *)((_frame + 859)) = (uint8_t)r1;
    *(volatile uint8_t *)((_frame + 856)) = (uint8_t)r1;
    r2 = (uint32_t)(uintptr_t)(_frame + 784) + 0x00000044u;
L0828a9da:
    r0 = ext_081fd558(r0, r1, r2, r3);
L0828a9de:
    r4 = r0;
    goto L0828a436;
L0828a9e2:
    *(volatile uint32_t *)((_frame + 852)) = (uint32_t)r0;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7));
    r0 = 0x30000005u;
    r2 = (uint32_t)(uintptr_t)(_frame + 784) + 0x00000044u;
    goto L0828a9da;
L0828a9ec:
    r2 = 0x00000020u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 784) + 0x00000044u;
    r0 = ext_082665c0(r0, r1, r2, r3);
    r0 = (uint32_t)(uintptr_t)(_frame + 784) + 0x00000044u;
    r0 = ext_0828bf78(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 59));
    if (r3 != 0) goto L0828aa1a;
L0828aa02:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 56));
    r0 = sh_lsl(r3, 0x00000018u);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (fN) goto L0828aa50;
L0828aa08:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 59));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0828a66a;
L0828aa12:
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 59)) = (uint8_t)r3;
    goto L0828a66a;
L0828aa1a:
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 36));
    r0 = ext_08288a2c(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0828aa02;
L0828aa24:
    goto L0828aa08;
L0828aa50:
    r3 = *(volatile uint16_t *)((_frame + 852));
    r1 = sh_lsl(r3, 0x00000016u);
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L0828aa08;
L0828aa58:
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = *(volatile uint8_t *)((_frame + 855));
    *(volatile uint32_t *)((_frame + 824)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 58));
    r0 = 0x0832D710u;
    r3 = (r3 & r2);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    _res = (r3 & 0x00000002u);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = 0x0832D717u;
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r0 = r3;
    }
    *(volatile uint32_t *)((_frame + 820)) = (uint32_t)r0;
    r0 = ext_081cb184(r0, r1, r2, r3);
    r2 = (uint32_t)(uintptr_t)(_frame + 784) + 0x00000024u;
    *(volatile uint16_t *)((_frame + 824)) = (uint16_t)r0;
    r1 = 0x00000040u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r5;
    r0 = ext_0828c988(r0, r1, r2, r3);
    r4 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0828a436;
L0828aa8e:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 52));
    r3 = (r3 | 0x00000004u);
    goto L0828a868;
L0828aa96:
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)((_frame + 857)) = (uint16_t)r3;
    *(volatile uint8_t *)((_frame + 859)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 59));
    if (r3 != 0) goto L0828aaac;
L0828aaa6:
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 59)) = (uint8_t)r3;
L0828aaac:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 59));
    r0 = 0x30000006u;
    *(volatile uint32_t *)((_frame + 852)) = (uint32_t)r5;
    *(volatile uint8_t *)((_frame + 856)) = (uint8_t)r3;
    r2 = (uint32_t)(uintptr_t)(_frame + 784) + 0x00000044u;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0828a430;
L0828aabe:
    *(volatile uint32_t *)((_frame + 852)) = (uint32_t)r0;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7));
    r0 = 0x30000007u;
    r2 = (uint32_t)(uintptr_t)(_frame + 784) + 0x00000044u;
    goto L0828a430;
L0828aac8:
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2));
    *(volatile uint32_t *)((_frame + 852)) = (uint32_t)r0;
    *(volatile uint16_t *)((_frame + 857)) = (uint16_t)r4;
    r0 = 0x3000001Au;
    *(volatile uint8_t *)((_frame + 859)) = (uint8_t)r4;
    *(volatile uint8_t *)((_frame + 856)) = (uint8_t)r3;
    r2 = (uint32_t)(uintptr_t)(_frame + 784) + 0x00000044u;
    r1 = r4;
    goto L0828a422;
L0828aae2:
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 59)) = (uint8_t)r3;
    goto L0828a434;
L0828aaea:
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0 + 52));
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (r0 & 0x00000004u);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 808)) = (uint32_t)r3;
    if (fZ) goto L0828ac88;
L0828aaf8:
    r0 = r5;
    *(volatile uint32_t *)((_frame + 812)) = r3;
    *(volatile uint32_t *)((uint8_t *)((_frame + 812)) + 4) = r3;
    r0 = ext_0828ca04(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000004u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000004u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    { int64_t _d = (int64_t)(r0) - (0x0000000Au);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x0000000Au)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L0828ab18;
L0828ab08:
    switch (r0) {
    case 0: goto L0828ab8c;
    case 1: goto L0828ab18;
    case 2: goto L0828abe4;
    case 3: goto L0828ac32;
    case 4: goto L0828ab18;
    case 5: goto L0828ac7e;
    case 6: goto L0828ab18;
    case 7: goto L0828ab18;
    case 8: goto L0828ab18;
    case 9: goto L0828ab18;
    case 10: goto L0828ab48;
    default: return r0; }
L0828ab18:
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0828ab1a:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 52));
    r3 = (r3 & ~0x00000004u);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 52)) = (uint16_t)r3;
L0828ab22:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 52));
    r2 = sh_lsl(r3, 0x0000001Fu);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L0828ac8c;
L0828ab2a:
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = (uint32_t)(uintptr_t)(_frame + 784) + 0x00000044u;
    r1 = 0x00000041u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r5;
    *(volatile uint32_t *)((_frame + 852)) = (uint32_t)r3;
    r0 = ext_0828c988(r0, r1, r2, r3);
    r4 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0828abda;
L0828ab3e:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 52));
    r3 = (r3 & ~0x00000001u);
L0828ab44:
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 52)) = (uint16_t)r3;
    goto L0828abda;
L0828ab48:
    r2 = 0x00000020u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 784) + 0x00000044u;
    r0 = ext_082665c0(r0, r1, r2, r3);
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 784) + 0x00000044u;
    *(volatile uint32_t *)((_frame + 820)) = r3;
    *(volatile uint32_t *)((uint8_t *)((_frame + 820)) + 4) = r3;
    r0 = ext_0828bf78(r0, r1, r2, r3);
    r2 = *(volatile uint8_t *)((_frame + 855));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 58));
    r0 = 0x0832D710u;
    r3 = (r3 & r2);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    _res = (r3 & 0x00000002u);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = 0x0832D717u;
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r0 = r3;
    }
    *(volatile uint32_t *)((_frame + 820)) = (uint32_t)r0;
    r0 = ext_081cb184(r0, r1, r2, r3);
    r2 = (uint32_t)(uintptr_t)(_frame + 784) + 0x00000024u;
    *(volatile uint16_t *)((_frame + 824)) = (uint16_t)r0;
L0828ab80:
    r1 = 0x00000040u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r5;
    r0 = ext_0828c988(r0, r1, r2, r3);
    r4 = r0;
    goto L0828abd6;
L0828ab8c:
    r2 = 0x00000020u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 784) + 0x00000044u;
    r0 = ext_082665c0(r0, r1, r2, r3);
    r0 = 0x0000008Cu;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0828bf88(r0, r1, r2, r3);
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = r0;
    r0 = (uint32_t)(uintptr_t)(_frame + 784) + 0x00000044u;
    *(volatile uint32_t *)((_frame + 820)) = r3;
    *(volatile uint32_t *)((uint8_t *)((_frame + 820)) + 4) = r3;
    r0 = ext_0828bf78(r0, r1, r2, r3);
    r2 = 0x0832D739u;
    r3 = *(volatile uint16_t *)((_frame + 852));
    r1 = 0x0000008Cu;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r6;
    r0 = ext_083062e0(r0, r1, r2, r3);
    r0 = r6;
    *(volatile uint32_t *)((_frame + 820)) = (uint32_t)r6;
    r0 = ext_081cb184(r0, r1, r2, r3);
    r2 = (uint32_t)(uintptr_t)(_frame + 784) + 0x00000024u;
    *(volatile uint16_t *)((_frame + 824)) = (uint16_t)r0;
L0828abc6:
    r1 = 0x00000040u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r5;
    r0 = ext_0828c988(r0, r1, r2, r3);
    r4 = r0;
    r0 = r6;
    r0 = ext_0828bfb4(r0, r1, r2, r3);
L0828abd6:
    { int64_t _d = (int64_t)(r4) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000000u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0828ab1a;
L0828abda:
    r0 = 0x3000002Eu;
    *(volatile uint32_t *)((_frame + 808)) = (uint32_t)r5;
    r2 = (uint32_t)(uintptr_t)(_frame + 784) + 0x00000018u;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0828a422;
L0828abe4:
    r0 = r5;
    r0 = ext_08285ecc(r0, r1, r2, r3);
    r8 = 0x0832D742u;
    r6 = r0;
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r9 = r0 - 0x00000004u;
L0828abf6:
    r7 = r4 + r8;
    r0 = r7;
    r0 = ext_081cb184(r0, r1, r2, r3);
    { uint64_t _s = (uint64_t)(r0) + (0x00000004u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000004u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    { int64_t _d = (int64_t)(r0) - (r6);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (r6)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 812)) = (uint32_t)r7;
    if ((fC && !fZ)) goto L0828ac18;
L0828ac08:
    r0 = 0x0832D742u;
    r0 = ext_081cb184(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (r4);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (r4)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
L0828ac10:
    *(volatile uint16_t *)((_frame + 816)) = (uint16_t)r0;
    r2 = (uint32_t)(uintptr_t)(_frame + 784) + 0x0000001Cu;
    goto L0828ab80;
L0828ac18:
    r2 = (uint32_t)(uintptr_t)(_frame + 784) + 0x0000001Cu;
    r1 = 0x00000040u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r5;
    *(volatile uint16_t *)((_frame + 816)) = (uint16_t)r9;
    r0 = ext_0828c988(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0828abf6;
L0828ac2a:
    r3 = *(volatile uint16_t *)((_frame + 816));
    r4 = r4 + r3;
    goto L0828abf6;
L0828ac32:
    r2 = 0x00000020u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 784) + 0x00000044u;
    r0 = ext_082665c0(r0, r1, r2, r3);
    r0 = 0x0000008Cu;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0828bf88(r0, r1, r2, r3);
    r6 = r0;
    r0 = (uint32_t)(uintptr_t)(_frame + 784) + 0x00000044u;
    r0 = ext_0828bf78(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)((_frame + 880));
    *(volatile uint32_t *)((_frame + 804)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)((_frame + 876));
    *(volatile uint32_t *)((_frame + 800)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)((_frame + 872));
    *(volatile uint32_t *)((_frame + 796)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)((_frame + 868));
    *(volatile uint32_t *)((_frame + 792)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)((_frame + 864));
    *(volatile uint32_t *)((_frame + 788)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)((_frame + 860));
    r2 = 0x0832D71Eu;
    *(volatile uint32_t *)((_frame + 784)) = (uint32_t)r3;
    r1 = 0x0000008Cu;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = *(volatile uint32_t *)((_frame + 856));
    r0 = r6;
    r0 = ext_083062e0(r0, r1, r2, r3);
    r0 = r6;
    *(volatile uint32_t *)((_frame + 812)) = (uint32_t)r6;
    r0 = ext_081cb184(r0, r1, r2, r3);
    r2 = (uint32_t)(uintptr_t)(_frame + 784) + 0x0000001Cu;
    *(volatile uint16_t *)((_frame + 816)) = (uint16_t)r0;
    goto L0828abc6;
L0828ac7e:
    r0 = 0x0832D7C3u;
    *(volatile uint32_t *)((_frame + 812)) = (uint32_t)r0;
    r0 = ext_081cb184(r0, r1, r2, r3);
    goto L0828ac10;
L0828ac88:
    r4 = r0;
    goto L0828ab22;
L0828ac8c:
    r3 = sh_lsl(r3, 0x0000001Eu);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L0828abda;
L0828ac90:
    r3 = 0x03FFFFF1u;
    *(volatile uint32_t *)((_frame + 852)) = (uint32_t)r3;
    r2 = (uint32_t)(uintptr_t)(_frame + 784) + 0x00000044u;
    r1 = 0x00000041u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r5;
    r0 = ext_0828c988(r0, r1, r2, r3);
    r4 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0828abda;
L0828aca4:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 52));
    r3 = (r3 & ~0x00000002u);
    goto L0828ab44;
    return r0;
}

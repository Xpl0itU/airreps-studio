/*
 * fn_082ac164 — S865 CM4 image, flash 0x082AC164, 8790 bytes.
 * GENERATED candidate (tools/gen_band.py, sim backend) from
 * the original:
 *   0x082ac164  push {r3, r4, r5, lr}
 *   0x082ac166  movs r2, #0
 *   0x082ac168  mov r4, r0
 *   0x082ac16a  ldr r1, [pc, #0x2b8]
 *   0x082ac16c  mov r0, r2
 *   0x082ac16e  bl #0x81fd344
 *   0x082ac172  ldrh r3, [r4]
 *   0x082ac174  ldr r1, [pc, #0x2b0]
 *   0x082ac176  ldrh r2, [r4, r3]
 *   0x082ac178  ldrb r3, [r4, r3]
 *   0x082ac17a  and r2, r2, #0x3c0
 *   0x082ac17e  and r3, r3, #0x3f
 *   0x082ac182  orr.w r5, r3, r2
 *   0x082ac186  mov r3, r5
 *   0x082ac188  movs r2, #1
 *   0x082ac18a  movs r0, #0
 *   0x082ac18c  bl #0x81fd344
 *   0x082ac190  cmp r5, #0x7a
 *   0x082ac192  beq.w #0x82ac314
 *   0x082ac196  bgt.w #0x82ac2b4
 *   0x082ac19a  cmp r5, #0x1a
 *   0x082ac19c  bgt #0x82ac29c
 *   0x082ac19e  cmp r5, #0
 *   0x082ac1a0  bne #0x82ac228
 *   0x082ac1a2  mov r0, r4
 *   0x082ac1a4  pop.w {r3, r4, r5, lr}
 *   0x082ac1a8  b.w #0x82abcce
 *   0x082ac1ac  sub.w r5, r5, #0x1ba
 *   0x082ac1b0  cmp r5, #0x1a
 *   0x082ac1b2  bhi #0x82ac1a2
 *   0x082ac1b4  adr r3, #4
 *   0x082ac1b6  ldr.w pc, [r3, r5, lsl #2]
 *   0x082ac228  subs r5, #1
 *   0x082ac22a  cmp r5, #0x19
 *   0x082ac22c  bhi #0x82ac1a2
 *   0x082ac22e  adr r3, #4
 *   0x082ac230  ldr.w pc, [r3, r5, lsl #2]
 *   0x082ac29c  cmp r5, #0x66
 *   0x082ac29e  beq #0x82ac300
 *   0x082ac2a0  cmp r5, #0x79
 *   0x082ac2a2  beq #0x82ac30a
 *   0x082ac2a4  cmp r5, #0x61
 *   0x082ac2a6  bne.w #0x82ac1a2
 *   0x082ac2aa  mov r0, r4
 *   0x082ac2ac  pop.w {r3, r4, r5, lr}
 *   0x082ac2b0  b.w #0x82ad304
 *   0x082ac2b4  cmp.w r5, #0x1d4
 *   0x082ac2b8  bgt #0x82ac2e2
 *   0x082ac2ba  cmp.w r5, #0x1ba
 *   0x082ac2be  bge.w #0x82ac1ac
 *   0x082ac2c2  cmp.w r5, #0x17a
 *   0x082ac2c6  beq #0x82ac31e
 *   0x082ac2c8  cmp.w r5, #0x180
 *   0x082ac2cc  beq #0x82ac328
 *   0x082ac2ce  movw r3, #0x179
 *   0x082ac2d2  cmp r5, r3
 *   0x082ac2d4  bne.w #0x82ac1a2
 *   0x082ac2d8  mov r0, r4
 *   0x082ac2da  pop.w {r3, r4, r5, lr}
 *   0x082ac2de  b.w #0x82ad898
 *   0x082ac2e2  movw r3, #0x223
 *   0x082ac2e6  cmp r5, r3
 *   0x082ac2e8  bne.w #0x82ac1a2
 *   0x082ac2ec  mov r0, r4
 *   0x082ac2ee  pop.w {r3, r4, r5, lr}
 *   0x082ac2f2  b.w #0x82ae368
 *   0x082ac2f6  mov r0, r4
 *   0x082ac2f8  pop.w {r3, r4, r5, lr}
 *   0x082ac2fc  b.w #0x82ad2dc
 *   0x082ac300  mov r0, r4
 *   0x082ac302  pop.w {r3, r4, r5, lr}
 *   0x082ac306  b.w #0x82ad460
 *   0x082ac30a  mov r0, r4
 *   0x082ac30c  pop.w {r3, r4, r5, lr}
 *   0x082ac310  b.w #0x82ad514
 *   0x082ac314  mov r0, r4
 *   0x082ac316  pop.w {r3, r4, r5, lr}
 *   0x082ac31a  b.w #0x82ad84c
 *   0x082ac31e  mov r0, r4
 *   0x082ac320  pop.w {r3, r4, r5, lr}
 *   0x082ac324  b.w #0x82ad8e4
 *   0x082ac328  mov r0, r4
 *   0x082ac32a  pop.w {r3, r4, r5, lr}
 *   0x082ac32e  b.w #0x82ad94c
 *   0x082ac332  mov r0, r4
 *   0x082ac334  pop.w {r3, r4, r5, lr}
 *   0x082ac338  b.w #0x82add34
 *   0x082ac33c  mov r0, r4
 *   0x082ac33e  pop.w {r3, r4, r5, lr}
 *   0x082ac342  b.w #0x82adf80
 *   0x082ac346  mov r0, r4
 *   0x082ac348  pop.w {r3, r4, r5, lr}
 *   0x082ac34c  b.w #0x82ae088
 *   0x082ac350  mov r0, r4
 *   0x082ac352  pop.w {r3, r4, r5, lr}
 *   0x082ac356  b.w #0x82adbe8
 *   0x082ac35a  mov r0, r4
 *   0x082ac35c  pop.w {r3, r4, r5, lr}
 *   0x082ac360  b.w #0x82ae0f8
 *   0x082ac364  mov r0, r4
 *   0x082ac366  pop.w {r3, r4, r5, lr}
 *   0x082ac36a  b.w #0x82ae120
 *   0x082ac36e  mov r0, r4
 *   0x082ac370  pop.w {r3, r4, r5, lr}
 *   0x082ac374  b.w #0x82ae1e4
 *   0x082ac378  mov r0, r4
 *   0x082ac37a  pop.w {r3, r4, r5, lr}
 *   0x082ac37e  b.w #0x82ae228
 *   0x082ac382  mov r0, r4
 *   0x082ac384  pop.w {r3, r4, r5, lr}
 *   0x082ac388  b.w #0x82accb0
 *   0x082ac38c  mov r0, r4
 *   0x082ac38e  pop.w {r3, r4, r5, lr}
 *   0x082ac392  b.w #0x82ace2c
 *   0x082ac396  mov r0, r4
 *   0x082ac398  pop.w {r3, r4, r5, lr}
 *   0x082ac39c  b.w #0x82ace90
 *   0x082ac3a0  mov r0, r4
 *   0x082ac3a2  pop.w {r3, r4, r5, lr}
 *   0x082ac3a6  b.w #0x82acef0
 *   0x082ac3aa  mov r0, r4
 *   0x082ac3ac  pop.w {r3, r4, r5, lr}
 *   0x082ac3b0  b.w #0x82acc3c
 *   0x082ac3b4  mov r0, r4
 *   0x082ac3b6  pop.w {r3, r4, r5, lr}
 *   0x082ac3ba  b.w #0x82ae63c
 *   0x082ac3be  mov r0, r4
 *   0x082ac3c0  pop.w {r3, r4, r5, lr}
 *   0x082ac3c4  b.w #0x82ac500
 *   0x082ac3c8  mov r0, r4
 *   0x082ac3ca  pop.w {r3, r4, r5, lr}
 *   0x082ac3ce  b.w #0x82ac5a0
 *   0x082ac3d2  mov r0, r4
 *   0x082ac3d4  pop.w {r3, r4, r5, lr}
 *   0x082ac3d8  b.w #0x82ac5fc
 *   0x082ac3dc  mov r0, r4
 *   0x082ac3de  pop.w {r3, r4, r5, lr}
 *   0x082ac3e2  b.w #0x82ac630
 *   0x082ac3e6  mov r0, r4
 *   0x082ac3e8  pop.w {r3, r4, r5, lr}
 *   0x082ac3ec  b.w #0x82ac664
 *   0x082ac3f0  mov r0, r4
 *   0x082ac3f2  pop.w {r3, r4, r5, lr}
 *   0x082ac3f6  b.w #0x82ac75c
 *   0x082ac3fa  mov r0, r4
 *   0x082ac3fc  pop.w {r3, r4, r5, lr}
 *   0x082ac400  b.w #0x82ac798
 *   0x082ac404  mov r0, r4
 *   0x082ac406  pop.w {r3, r4, r5, lr}
 *   0x082ac40a  b.w #0x82ac7f4
 *   0x082ac40e  mov r0, r4
 *   0x082ac410  pop.w {r3, r4, r5, lr}
 *   0x082ac414  b.w #0x82ac830
 *   0x082ac418  mov r0, r4
 *   0x082ac41a  pop.w {r3, r4, r5, lr}
 *   0x082ac41e  b.w #0x82ac868
 *   0x082ac500  push.w {r4, r5, r6, r7, r8, sb, sl, lr}
 *   0x082ac504  movs r1, #5
 *   0x082ac506  ldrh r4, [r0]
 *   0x082ac508  mov r6, r0
 *   0x082ac50a  movw r0, #0xfc01
 *   0x082ac50e  bl #0x82abdb2
 *   0x082ac512  mov r5, r0
 *   0x082ac514  cmp r0, #0
 *   0x082ac516  beq #0x82ac59c
 *   0x082ac518  adds r2, r6, r4
 *   0x082ac51a  ldrh r7, [r0]
 *   0x082ac51c  ldr.w r3, [r2, #3]
 *   0x082ac520  ldrb r2, [r2, #7]
 *   0x082ac522  add r7, r0
 *   0x082ac524  rev r3, r3
 *   0x082ac526  cbz r2, #0x82ac57c
 *   0x082ac528  uxth r4, r3
 *   0x082ac52a  mov r0, r4
 *   0x082ac52c  bl #0x830a130
 *   0x082ac530  mov sl, r0
 *   0x082ac532  mov r0, r4
 *   0x082ac534  bl #0x830a130
 *   0x082ac538  mov sb, r0
 *   0x082ac53a  mov r0, r4
 *   0x082ac53c  bl #0x830a130
 *   0x082ac540  mov r8, r0
 *   0x082ac542  mov r0, r4
 *   0x082ac544  bl #0x830a130
 *   0x082ac548  lsl.w sb, sb, #8
 *   0x082ac54c  lsrs r2, r0, #0x18
 *   0x082ac54e  orr.w r3, r2, sl, lsl #24
 *   0x082ac552  and sb, sb, #0xff0000
 *   0x082ac556  lsr.w r8, r8, #8
 *   0x082ac55a  orr.w r3, r3, sb
 *   0x082ac55e  and r8, r8, #0xff00
 *   0x082ac562  orr.w r3, r3, r8
 *   0x082ac566  str.w r3, [r7, #6]
 *   0x082ac56a  mov r0, r6
 *   0x082ac56c  bl #0x8309150
 *   0x082ac570  mov r0, r5
 *   0x082ac572  bl #0x82abc2c
 *   0x082ac576  movs r0, #0
 *   0x082ac578  pop.w {r4, r5, r6, r7, r8, sb, sl, pc}
 *   0x082ac57c  ldr r0, [r3]
 *   0x082ac57e  ldr r1, [r3]
 *   0x082ac580  ldr r2, [r3]
 *   0x082ac582  ldr r3, [r3]
 *   0x082ac584  lsls r1, r1, #8
 *   0x082ac586  lsrs r3, r3, #0x18
 *   0x082ac588  orr.w r3, r3, r0, lsl #24
 *   0x082ac58c  and r1, r1, #0xff0000
 *   0x082ac590  lsrs r2, r2, #8
 *   0x082ac592  orrs r3, r1
 *   0x082ac594  and r2, r2, #0xff00
 *   0x082ac598  orrs r3, r2
 *   0x082ac59a  b #0x82ac566
 *   0x082ac59c  movs r0, #1
 *   0x082ac59e  b #0x82ac578
 *   0x082ac5a0  push {r3, r4, r5, r6, r7, lr}
 *   0x082ac5a2  movs r1, #9
 *   0x082ac5a4  ldrh r4, [r0]
 *   0x082ac5a6  mov r7, r0
 *   0x082ac5a8  movw r0, #0xfc02
 *   0x082ac5ac  bl #0x82abdb2
 *   0x082ac5b0  mov r5, r0
 *   0x082ac5b2  cbz r0, #0x82ac5f6
 *   0x082ac5b4  add r4, r7
 *   0x082ac5b6  ldrh r6, [r0]
 *   0x082ac5b8  ldr.w r1, [r4, #7]
 *   0x082ac5bc  ldrb r3, [r4, #0xb]
 *   0x082ac5be  add r6, r0
 *   0x082ac5c0  ldr.w r0, [r4, #3]
 *   0x082ac5c4  rev r1, r1
 *   0x082ac5c6  rev r0, r0
 *   0x082ac5c8  cbz r3, #0x82ac5f2
 *   0x082ac5ca  uxtb r1, r1
 *   0x082ac5cc  uxth r0, r0
 *   0x082ac5ce  bl #0x8309c10
 *   0x082ac5d2  ldr.w r3, [r4, #3]
 *   0x082ac5d6  str.w r3, [r6, #6]
 *   0x082ac5da  ldr.w r3, [r4, #7]
 *   0x082ac5de  str.w r3, [r6, #0xa]
 *   0x082ac5e2  mov r0, r7
 *   0x082ac5e4  bl #0x8309150
 *   0x082ac5e8  mov r0, r5
 *   0x082ac5ea  bl #0x82abc2c
 *   0x082ac5ee  movs r0, #0
 *   0x082ac5f0  pop {r3, r4, r5, r6, r7, pc}
 *   0x082ac5f2  str r1, [r0]
 *   0x082ac5f4  b #0x82ac5d2
 *   0x082ac5f6  movs r0, #1
 *   0x082ac5f8  b #0x82ac5f0
 *   0x082ac5fc  push {r3, r4, r5, lr}
 *   0x082ac5fe  movs r1, #2
 *   0x082ac600  mov r5, r0
 *   0x082ac602  movw r0, #0xfc03
 *   0x082ac606  bl #0x82abdb2
 *   0x082ac60a  mov r4, r0
 *   0x082ac60c  cbz r0, #0x82ac628
 *   0x082ac60e  ldrh r3, [r0]
 *   0x082ac610  ldr r2, [pc, #0x18]
 *   0x082ac612  add r3, r0
 *   0x082ac614  ldrb r2, [r2]
 *   0x082ac616  strb r2, [r3, #6]
 *   0x082ac618  mov r0, r5
 *   0x082ac61a  bl #0x8309150
 *   0x082ac61e  mov r0, r4
 *   0x082ac620  bl #0x82abc2c
 *   0x082ac624  movs r0, #0
 *   0x082ac626  pop {r3, r4, r5, pc}
 *   0x082ac628  movs r0, #1
 *   0x082ac62a  b #0x82ac626
 *   0x082ac630  push {r4, r5, r6, lr}
 *   0x082ac632  movs r1, #1
 *   0x082ac634  ldrh r6, [r0]
 *   0x082ac636  mov r4, r0
 *   0x082ac638  movw r0, #0xfc04
 *   0x082ac63c  bl #0x82abdb2
 *   0x082ac640  mov r5, r0
 *   0x082ac642  cbz r0, #0x82ac65c
 *   0x082ac644  add r6, r4
 *   0x082ac646  ldr r3, [pc, #0x18]
 *   0x082ac648  ldrb r2, [r6, #3]
 *   0x082ac64a  strb r2, [r3]
 *   0x082ac64c  mov r0, r4
 *   0x082ac64e  bl #0x8309150
 *   0x082ac652  mov r0, r5
 *   0x082ac654  bl #0x82abc2c
 *   0x082ac658  movs r0, #0
 *   0x082ac65a  pop {r4, r5, r6, pc}
 *   0x082ac65c  movs r0, #1
 *   0x082ac65e  b #0x82ac65a
 *   0x082ac664  push.w {r3, r4, r5, r6, r7, r8, sb, lr}
 *   0x082ac668  movs r1, #1
 *   0x082ac66a  ldrh r4, [r0]
 *   0x082ac66c  mov r5, r0
 *   0x082ac66e  movw r0, #0xfc05
 *   0x082ac672  bl #0x82abdb2
 *   0x082ac676  mov r8, r0
 *   0x082ac678  cmp r0, #0
 *   0x082ac67a  beq #0x82ac74e
 *   0x082ac67c  adds r3, r5, r4
 *   0x082ac67e  ldr r2, [pc, #0xd4]
 *   0x082ac680  ldrb r1, [r3, #3]
 *   0x082ac682  cbnz r1, #0x82ac6dc
 *   0x082ac684  strh r1, [r2]
 *   0x082ac686  ldrb r0, [r3, #8]
 *   0x082ac688  ldrb r1, [r3, #7]
 *   0x082ac68a  ldr r7, [pc, #0xcc]
 *   0x082ac68c  orr.w r1, r1, r0, lsl #8
 *   0x082ac690  strh r1, [r2, #0xa]
 *   0x082ac692  ldrb r0, [r3, #0xa]
 *   0x082ac694  ldrb r1, [r3, #9]
 *   0x082ac696  orr.w r1, r1, r0, lsl #8
 *   0x082ac69a  strh r1, [r2, #0xc]
 *   0x082ac69c  ldrb r1, [r3, #0xb]
 *   0x082ac69e  ldrb r0, [r3, #0xc]
 *   0x082ac6a0  orr.w r1, r1, r0, lsl #8
 *   0x082ac6a4  strh r1, [r2, #0xe]
 *   0x082ac6a6  ldrh r1, [r3, #0xe]
 *   0x082ac6a8  strh r1, [r2, #0x12]
 *   0x082ac6aa  ldrb r1, [r3, #0x10]
 *   0x082ac6ac  strb r1, [r2, #0x14]
 *   0x082ac6ae  ldrh.w r1, [r3, #0x11]
 *   0x082ac6b2  strh r1, [r2, #0x16]
 *   0x082ac6b4  ldrh.w r1, [r3, #0x13]
 *   0x082ac6b8  strh r1, [r2, #0x18]
 *   0x082ac6ba  ldrb r3, [r3, #0xd]
 *   0x082ac6bc  strb r3, [r7, #0xd]
 *   0x082ac6be  movs r6, #5
 *   0x082ac6c0  mov.w sb, #1
 *   0x082ac6c4  cmp r6, #8
 *   0x082ac6c6  uxtb r0, r6
 *   0x082ac6c8  bne #0x82ac70e
 *   0x082ac6ca  mov r0, r5
 *   0x082ac6cc  bl #0x8309150
 *   0x082ac6d0  mov r0, r8
 *   0x082ac6d2  bl #0x82abc2c
 *   0x082ac6d6  movs r0, #0
 *   0x082ac6d8  pop.w {r3, r4, r5, r6, r7, r8, sb, pc}
 *   0x082ac6dc  cmp r1, #1
 *   0x082ac6de  bne #0x82ac6f2
 *   0x082ac6e0  ldrb r0, [r3, #4]
 *   0x082ac6e2  strb r0, [r2, #3]
 *   0x082ac6e4  ldrb r0, [r3, #5]
 *   0x082ac6e6  strb r0, [r2, #4]
 *   0x082ac6e8  ldrb r0, [r3, #6]
 *   0x082ac6ea  strb r1, [r2]
 *   0x082ac6ec  strb r0, [r2, #5]
 *   0x082ac6ee  strb r1, [r2, #2]
 *   0x082ac6f0  b #0x82ac686
 *   0x082ac6f2  cmp r1, #2
 *   0x082ac6f4  bne #0x82ac686
 *   0x082ac6f6  ldrsb.w r0, [r3, #4]
 *   0x082ac6fa  strb r0, [r2, #6]
 *   0x082ac6fc  ldrsb.w r0, [r3, #5]
 *   0x082ac700  strb r0, [r2, #7]
 *   0x082ac702  ldrsb.w r0, [r3, #6]
 *   0x082ac706  strb r0, [r2, #8]
 *   0x082ac708  movs r1, #1
 *   0x082ac70a  strb r1, [r2, #1]
 *   0x082ac70c  b #0x82ac6ee
 *   0x082ac70e  ldr r2, [r7, #4]
 *   0x082ac710  lsl.w r3, sb, r6
 *   0x082ac714  tst r3, r2
 *   0x082ac716  beq #0x82ac74a
 *   0x082ac718  bl #0x82d0ab0
 *   0x082ac71c  mov r4, r0
 *   0x082ac71e  cbz r0, #0x82ac74a
 *   0x082ac720  ldrb r3, [r7, #0xd]
 *   0x082ac722  strb.w r3, [r0, #0x50]
 *   0x082ac726  bl #0x82af910
 *   0x082ac72a  cbz r0, #0x82ac74a
 *   0x082ac72c  ldrb r3, [r4, #5]
 *   0x082ac72e  cbnz r3, #0x82ac74a
 *   0x082ac730  ldrb.w r0, [r4, #0x4c]
 *   0x082ac734  cbnz r0, #0x82ac74a
 *   0x082ac736  bl #0x82af5d8
 *   0x082ac73a  mov r2, r0
 *   0x082ac73c  cbz r0, #0x82ac74a
 *   0x082ac73e  movs r1, #3
 *   0x082ac740  mov r0, r4
 *   0x082ac742  bl #0x82d0d90
 *   0x082ac746  strb.w sb, [r4, #0x4c]
 *   0x082ac74a  adds r6, #1
 *   0x082ac74c  b #0x82ac6c4
 *   0x082ac74e  movs r0, #1
 *   0x082ac750  b #0x82ac6d8
 *   0x082ac75c  push {r4, r5, r6, lr}
 *   0x082ac75e  movs r1, #1
 *   0x082ac760  ldrh r6, [r0]
 *   0x082ac762  mov r4, r0
 *   0x082ac764  movw r0, #0xfc06
 *   0x082ac768  bl #0x82abdb2
 *   0x082ac76c  movs r3, #1
 *   0x082ac76e  mov r5, r0
 *   0x082ac770  cbz r0, #0x82ac790
 *   0x082ac772  ldr r1, [pc, #0x20]
 *   0x082ac774  adds r2, r4, r6
 *   0x082ac776  strb r3, [r1]
 *   0x082ac778  ldrb r3, [r2, #4]
 *   0x082ac77a  strb r3, [r1, #1]
 *   0x082ac77c  mov r0, r4
 *   0x082ac77e  ldrb r3, [r2, #5]
 *   0x082ac780  strb r3, [r1, #2]
 *   0x082ac782  bl #0x8309150
 *   0x082ac786  mov r0, r5
 *   0x082ac788  bl #0x82abc2c
 *   0x082ac78c  movs r0, #0
 *   0x082ac78e  pop {r4, r5, r6, pc}
 *   0x082ac790  mov r0, r3
 *   0x082ac792  b #0x82ac78e
 *   0x082ac798  push {r3, r4, r5, r6, r7, lr}
 *   0x082ac79a  movs r1, #1
 *   0x082ac79c  ldrh r7, [r0]
 *   0x082ac79e  mov r5, r0
 *   0x082ac7a0  movw r0, #0xfc07
 *   0x082ac7a4  bl #0x82abdb2
 *   0x082ac7a8  mov r4, r0
 *   0x082ac7aa  cbz r0, #0x82ac7ec
 *   0x082ac7ac  ldrh r6, [r0]
 *   0x082ac7ae  add r7, r5
 *   0x082ac7b0  add r6, r0
 *   0x082ac7b2  ldrh.w r0, [r7, #3]
 *   0x082ac7b6  bl #0x82d0d34
 *   0x082ac7ba  ldr r2, [pc, #0x34]
 *   0x082ac7bc  ldrb r2, [r2, #4]
 *   0x082ac7be  lsls r2, r2, #0x1e
 *   0x082ac7c0  bmi #0x82ac7d6
 *   0x082ac7c2  movs r3, #0x11
 *   0x082ac7c4  strb r3, [r6, #5]
 *   0x082ac7c6  mov r0, r5
 *   0x082ac7c8  bl #0x8309150
 *   0x082ac7cc  mov r0, r4
 *   0x082ac7ce  bl #0x82abc2c
 *   0x082ac7d2  movs r0, #0
 *   0x082ac7d4  pop {r3, r4, r5, r6, r7, pc}
 *   0x082ac7d6  cbz r0, #0x82ac7de
 *   0x082ac7d8  ldrb r3, [r0]
 *   0x082ac7da  cmp r3, #1
 *   0x082ac7dc  beq #0x82ac7e2
 *   0x082ac7de  movs r3, #2
 *   0x082ac7e0  b #0x82ac7c4
 *   0x082ac7e2  mov r2, r5
 *   0x082ac7e4  movs r1, #0x1a
 *   0x082ac7e6  bl #0x82d0d90
 *   0x082ac7ea  b #0x82ac7cc
 *   0x082ac7ec  movs r0, #1
 *   0x082ac7ee  b #0x82ac7d4
 *   0x082ac7f4  push {r4, r5, r6, lr}
 *   0x082ac7f6  movs r1, #1
 *   0x082ac7f8  ldrh r6, [r0]
 *   0x082ac7fa  mov r4, r0
 *   0x082ac7fc  movw r0, #0xfc08
 *   0x082ac800  bl #0x82abdb2
 *   0x082ac804  mov r5, r0
 *   0x082ac806  cbz r0, #0x82ac824
 *   0x082ac808  adds r3, r4, r6
 *   0x082ac80a  ldr r2, [pc, #0x1c]
 *   0x082ac80c  ldrb r1, [r3, #4]
 *   0x082ac80e  ldrb r3, [r3, #3]
 *   0x082ac810  strb r1, [r2, #1]
 *   0x082ac812  mov r0, r4
 *   0x082ac814  strb r3, [r2]
 *   0x082ac816  bl #0x8309150
 *   0x082ac81a  mov r0, r5
 *   0x082ac81c  bl #0x82abc2c
 *   0x082ac820  movs r0, #0
 *   0x082ac822  pop {r4, r5, r6, pc}
 *   0x082ac824  movs r0, #1
 *   0x082ac826  b #0x82ac822
 *   0x082ac830  push {r3, r4, r5, lr}
 *   0x082ac832  movs r1, #1
 *   0x082ac834  mov r5, r0
 *   0x082ac836  movw r0, #0xfc09
 *   0x082ac83a  bl #0x82abdb2
 *   0x082ac83e  mov r4, r0
 *   0x082ac840  cbz r0, #0x82ac860
 *   0x082ac842  bl #0x82ac82c
 *   0x082ac846  mov r2, r0
 *   0x082ac848  cbnz r0, #0x82ac850
 *   0x082ac84a  ldr r1, [pc, #0x18]
 *   0x082ac84c  bl #0x81fd344
 *   0x082ac850  mov r0, r5
 *   0x082ac852  bl #0x8309150
 *   0x082ac856  mov r0, r4
 *   0x082ac858  bl #0x82abc2c
 *   0x082ac85c  movs r0, #0
 *   0x082ac85e  pop {r3, r4, r5, pc}
 *   0x082ac860  movs r0, #1
 *   0x082ac862  b #0x82ac85e
 *   0x082ac868  push {r3, lr}
 *   0x082ac86a  ldrh r3, [r0]
 *   0x082ac86c  add r3, r0
 *   0x082ac86e  ldrb r2, [r3, #3]
 *   0x082ac870  ldr r3, [pc, #8]
 *   0x082ac872  strb r2, [r3]
 *   0x082ac874  bl #0x8309150
 *   0x082ac878  movs r0, #0
 *   0x082ac87a  pop {r3, pc}
 *   0x082acc3c  push.w {r0, r1, r4, r5, r6, r7, r8, sb, sl, lr}
 *   0x082acc40  ldrh r6, [r0]
 *   0x082acc42  ldr r7, [pc, #0x64]
 *   0x082acc44  ldr.w sl, [pc, #0x64]
 *   0x082acc48  add r6, r0
 *   0x082acc4a  movs r4, #0
 *   0x082acc4c  ldrb.w r8, [r6, #3]
 *   0x082acc50  mov r5, r0
 *   0x082acc52  mov sb, r4
 *   0x082acc54  cmp r4, #3
 *   0x082acc56  bne #0x82acc7a
 *   0x082acc58  movs r1, #1
 *   0x082acc5a  movw r0, #0xfdd4
 *   0x082acc5e  bl #0x82abdb2
 *   0x082acc62  mov r4, r0
 *   0x082acc64  cbz r0, #0x82acca2
 *   0x082acc66  mov r0, r5
 *   0x082acc68  bl #0x8309150
 *   0x082acc6c  mov r0, r4
 *   0x082acc6e  bl #0x82abc2c
 *   0x082acc72  movs r0, #0
 *   0x082acc74  add sp, #8
 *   0x082acc76  pop.w {r4, r5, r6, r7, r8, sb, sl, pc}
 *   0x082acc7a  uxtb r3, r4
 *   0x082acc7c  cmp r8, r3
 *   0x082acc7e  itett hi
 *   0x082acc80  add.w r3, r6, r4, lsl #1
 *   0x082acc84  strh.w sb, [r7]
 *   0x082acc88  ldrh r3, [r3, #4]
 *   0x082acc8a  strh r3, [r7]
 *   0x082acc8c  ldrh r3, [r7], #2
 *   0x082acc90  str r3, [sp]
 *   0x082acc92  movs r2, #2
 *   0x082acc94  mov r3, r8
 *   0x082acc96  mov r1, sl
 *   0x082acc98  movs r0, #0
 *   0x082acc9a  bl #0x81fd344
 *   0x082acc9e  adds r4, #1
 *   0x082acca0  b #0x82acc54
 *   0x082acca2  movs r0, #1
 *   0x082acca4  b #0x82acc74
 *   0x082accb0  push.w {r0, r1, r4, r5, r6, r7, r8, sb, sl, lr}
 *   0x082accb4  mov r7, r0
 *   0x082accb6  ldrh.w sl, [r0]
 *   0x082accba  movs r1, #1
 *   0x082accbc  movw r0, #0xfdba
 *   0x082accc0  bl #0x82abdb2
 *   0x082accc4  mov r6, r0
 *   0x082accc6  cmp r0, #0
 *   0x082accc8  beq.w #0x82ace0c
 *   0x082acccc  ldrh.w r8, [r0]
 *   0x082accd0  add.w sb, r7, sl
 *   0x082accd4  add r8, r0
 *   0x082accd6  ldrh.w r0, [sb, #3]
 *   0x082accda  bl #0x82d0d34
 *   0x082accde  mov r5, r0
 *   0x082acce0  cmp r0, #0
 *   0x082acce2  beq.w #0x82ace08
 *   0x082acce6  ldrb.w r3, [sb, #5]
 *   0x082accea  cbz r3, #0x82acd44
 *   0x082accec  add.w r1, r0, #0x2b0
 *   0x082accf0  movs r0, #0x49
 *   0x082accf2  bl #0x82d2fdc
 *   0x082accf6  ldr r3, [pc, #0x118]
 *   0x082accf8  cbz r0, #0x82acd32
 *   0x082accfa  ldrb.w r4, [r3, #0x80]
 *   0x082accfe  cbnz r4, #0x82acd32
 *   0x082acd00  ldr r1, [pc, #0x110]
 *   0x082acd02  mov r2, r4
 *   0x082acd04  mov r0, r4
 *   0x082acd06  bl #0x81fd344
 *   0x082acd0a  mvn r3, #0x2c
 *   0x082acd0e  strb.w r3, [r7, sl]
 *   0x082acd12  mvn r3, #2
 *   0x082acd16  strb.w r3, [sb, #1]
 *   0x082acd1a  mov r2, r7
 *   0x082acd1c  mov r1, r4
 *   0x082acd1e  mov r0, r5
 *   0x082acd20  bl #0x82d0d90
 *   0x082acd24  mov r0, r6
 *   0x082acd26  bl #0x8309150
 *   0x082acd2a  movs r0, #0
 *   0x082acd2c  add sp, #8
 *   0x082acd2e  pop.w {r4, r5, r6, r7, r8, sb, sl, pc}
 *   0x082acd32  ldrb.w r3, [r3, #0x80]
 *   0x082acd36  ldr r1, [pc, #0xe0]
 *   0x082acd38  movs r2, #1
 *   0x082acd3a  movs r0, #0
 *   0x082acd3c  bl #0x81fd344
 *   0x082acd40  movs r3, #0xc
 *   0x082acd42  b #0x82acdf6
 *   0x082acd44  ldrb.w r3, [r0, #0x50]
 *   0x082acd48  cmp r3, #2
 *   0x082acd4a  bne #0x82acd7c
 *   0x082acd4c  ldrb.w r3, [r5, #0x50]
 *   0x082acd50  cmp r3, #2
 *   0x082acd52  beq #0x82acdf4
 *   0x082acd54  mov r0, r5
 *   0x082acd56  bl #0x82d0ff4
 *   0x082acd5a  cmp r0, #0
 *   0x082acd5c  beq #0x82acdf4
 *   0x082acd5e  add.w r1, r5, #0x2b0
 *   0x082acd62  movs r0, #7
 *   0x082acd64  bl #0x82d2fdc
 *   0x082acd68  cmp r0, #0
 *   0x082acd6a  bne #0x82acdf4
 *   0x082acd6c  ldr r2, [pc, #0xac]
 *   0x082acd6e  movw r3, #0x100d
 *   0x082acd72  ldrb r3, [r2, r3]
 *   0x082acd74  cmp r3, #2
 *   0x082acd76  bls #0x82acd40
 *   0x082acd78  movs r3, #9
 *   0x082acd7a  b #0x82acdf6
 *   0x082acd7c  ldr r3, [pc, #0xa0]
 *   0x082acd7e  ldrb r3, [r3]
 *   0x082acd80  cmp r3, #0
 *   0x082acd82  bne #0x82acd4c
 *   0x082acd84  ldr r3, [pc, #0x88]
 *   0x082acd86  ldr r3, [r3, #0x38]
 *   0x082acd88  cmp r3, #0
 *   0x082acd8a  beq #0x82acd4c
 *   0x082acd8c  ldrb r3, [r3, #5]
 *   0x082acd8e  and r3, r3, #0xf0
 *   0x082acd92  cmp r3, #0x60
 *   0x082acd94  bne #0x82acd4c
 *   0x082acd96  bl #0x82d0ff4
 *   0x082acd9a  cmp r0, #0
 *   0x082acd9c  beq #0x82acd4c
 *   0x082acd9e  ldr r2, [pc, #0x7c]
 *   0x082acda0  movw r3, #0x100d
 *   0x082acda4  ldrb r3, [r2, r3]
 *   0x082acda6  cmp r3, #2
 *   0x082acda8  bhi #0x82acd4c
 *   0x082acdaa  add.w r1, r5, #0x2b0
 *   0x082acdae  movs r0, #0x46
 *   0x082acdb0  str r1, [sp, #4]
 *   0x082acdb2  bl #0x82d2fdc
 *   0x082acdb6  cmp r0, #0
 *   0x082acdb8  bne #0x82acd4c
 *   0x082acdba  ldr r1, [sp, #4]
 *   0x082acdbc  movs r0, #7
 *   0x082acdbe  bl #0x82d2fdc
 *   0x082acdc2  cmp r0, #0
 *   0x082acdc4  bne #0x82acd4c
 *   0x082acdc6  ldr r3, [pc, #0x5c]
 *   0x082acdc8  movs r0, #1
 *   0x082acdca  strb r0, [r3]
 *   0x082acdcc  bl #0x81fd28a
 *   0x082acdd0  movs r2, #6
 *   0x082acdd2  add.w r1, sb, #5
 *   0x082acdd6  ldr r0, [pc, #0x50]
 *   0x082acdd8  bl #0x8309de0
 *   0x082acddc  mov r2, r7
 *   0x082acdde  movs r1, #0x49
 *   0x082acde0  mov r0, r5
 *   0x082acde2  bl #0x82d0d90
 *   0x082acde6  ldrb.w r3, [r5, #0x390]
 *   0x082acdea  orr r3, r3, #1
 *   0x082acdee  strb.w r3, [r5, #0x390]
 *   0x082acdf2  b #0x82acd24
 *   0x082acdf4  movs r3, #0x81
 *   0x082acdf6  mov r0, r7
 *   0x082acdf8  strb.w r3, [r8, #5]
 *   0x082acdfc  bl #0x8309150
 *   0x082ace00  mov r0, r6
 *   0x082ace02  bl #0x82abc2c
 *   0x082ace06  b #0x82acd2a
 *   0x082ace08  movs r3, #2
 *   0x082ace0a  b #0x82acdf6
 *   0x082ace0c  movs r0, #1
 *   0x082ace0e  b #0x82acd2c
 *   0x082ace2c  push {r3, r4, r5, r6, r7, lr}
 *   0x082ace2e  movs r1, #1
 *   0x082ace30  ldrh r7, [r0]
 *   0x082ace32  mov r5, r0
 *   0x082ace34  movw r0, #0xfdd2
 *   0x082ace38  bl #0x82abdb2
 *   0x082ace3c  mov r4, r0
 *   0x082ace3e  cbz r0, #0x82ace86
 *   0x082ace40  ldrh r6, [r0]
 *   0x082ace42  add r7, r5
 *   0x082ace44  add r6, r0
 *   0x082ace46  ldrh.w r0, [r7, #3]
 *   0x082ace4a  bl #0x82d0d34
 *   0x082ace4e  cbz r0, #0x82ace82
 *   0x082ace50  ldr r3, [pc, #0x38]
 *   0x082ace52  ldr r3, [r3, #0x38]
 *   0x082ace54  ldrb r3, [r3, #5]
 *   0x082ace56  and r3, r3, #0xf0
 *   0x082ace5a  cmp r3, #0x30
 *   0x082ace5c  bne #0x82ace70
 *   0x082ace5e  mov r2, r5
 *   0x082ace60  movs r1, #0
 *   0x082ace62  bl #0x82d0d90
 *   0x082ace66  mov r0, r4
 *   0x082ace68  bl #0x8309150
 *   0x082ace6c  movs r0, #0
 *   0x082ace6e  pop {r3, r4, r5, r6, r7, pc}
 *   0x082ace70  movs r3, #0xc
 *   0x082ace72  mov r0, r5
 *   0x082ace74  strb r3, [r6, #5]
 *   0x082ace76  bl #0x8309150
 *   0x082ace7a  mov r0, r4
 *   0x082ace7c  bl #0x82abc2c
 *   0x082ace80  b #0x82ace6c
 *   0x082ace82  movs r3, #2
 *   0x082ace84  b #0x82ace72
 *   0x082ace86  movs r0, #1
 *   0x082ace88  b #0x82ace6e
 *   0x082ace90  push {r3, r4, r5, r6, r7, lr}
 *   0x082ace92  movs r1, #1
 *   0x082ace94  ldrh r6, [r0]
 *   0x082ace96  mov r5, r0
 *   0x082ace98  movw r0, #0xfdd3
 *   0x082ace9c  bl #0x82abdb2
 *   0x082acea0  mov r4, r0
 *   0x082acea2  cbz r0, #0x82aceec
 *   0x082acea4  ldrh r7, [r0]
 *   0x082acea6  add r6, r5
 *   0x082acea8  add r7, r0
 *   0x082aceaa  ldrh.w r0, [r6, #3]
 *   0x082aceae  bl #0x82d0d34
 *   0x082aceb2  mov r6, r0
 *   0x082aceb4  cbz r0, #0x82acee8
 *   0x082aceb6  add.w r1, r0, #0x2b0
 *   0x082aceba  movs r0, #0x49
 *   0x082acebc  bl #0x82d2fdc
 *   0x082acec0  cbz r0, #0x82aced6
 *   0x082acec2  mov r0, r6
 *   0x082acec4  mov r2, r5
 *   0x082acec6  movs r1, #0
 *   0x082acec8  bl #0x82d0d90
 *   0x082acecc  mov r0, r4
 *   0x082acece  bl #0x8309150
 *   0x082aced2  movs r0, #0
 *   0x082aced4  pop {r3, r4, r5, r6, r7, pc}
 *   0x082aced6  movs r3, #0xc
 *   0x082aced8  mov r0, r5
 *   0x082aceda  strb r3, [r7, #5]
 *   0x082acedc  bl #0x8309150
 *   0x082acee0  mov r0, r4
 *   0x082acee2  bl #0x82abc2c
 *   0x082acee6  b #0x82aced2
 *   0x082acee8  movs r3, #2
 *   0x082aceea  b #0x82aced8
 *   0x082aceec  movs r0, #1
 *   0x082aceee  b #0x82aced4
 *   0x082acef0  push.w {r0, r1, r2, r4, r5, r6, r7, r8, sb, lr}
 *   0x082acef4  mov r7, r0
 *   0x082acef6  ldrh r4, [r0]
 *   0x082acef8  movs r1, #1
 *   0x082acefa  movw r0, #0xfc1a
 *   0x082acefe  bl #0x82abdb2
 *   0x082acf02  mov r6, r0
 *   0x082acf04  cbnz r0, #0x82acf0e
 *   0x082acf06  movs r0, #1
 *   0x082acf08  add sp, #0xc
 *   0x082acf0a  pop.w {r4, r5, r6, r7, r8, sb, pc}
 *   0x082acf0e  movs r2, #0
 *   0x082acf10  ldr r1, [pc, #0x114]
 *   0x082acf12  mov r0, r2
 *   0x082acf14  bl #0x81fd344
 *   0x082acf18  ldr r3, [pc, #0x110]
 *   0x082acf1a  movs r5, #0
 *   0x082acf1c  strb r5, [r3]
 *   0x082acf1e  ldr r3, [pc, #0x110]
 *   0x082acf20  strb r5, [r3]
 *   0x082acf22  ldrh.w sb, [r6]
 *   0x082acf26  add r4, r7
 *   0x082acf28  bl #0x82d1064
 *   0x082acf2c  cbnz r0, #0x82acf6a
 *   0x082acf2e  mov r0, r6
 *   0x082acf30  bl #0x8309150
 *   0x082acf34  adds r1, r4, #3
 *   0x082acf36  mov r0, r1
 *   0x082acf38  str r1, [sp, #4]
 *   0x082acf3a  bl #0x829bb70
 *   0x082acf3e  ldr r1, [sp, #4]
 *   0x082acf40  cmp r0, #0
 *   0x082acf42  beq #0x82acf06
 *   0x082acf44  ldr r0, [pc, #0xec]
 *   0x082acf46  movs r2, #6
 *   0x082acf48  bl #0x8309de0
 *   0x082acf4c  ldr r1, [sp, #4]
 *   0x082acf4e  ldr r0, [pc, #0xe8]
 *   0x082acf50  movs r2, #6
 *   0x082acf52  bl #0x8309de0
 *   0x082acf56  ldr r1, [pc, #0xe0]
 *   0x082acf58  ldr r0, [pc, #0xe0]
 *   0x082acf5a  movs r2, #6
 *   0x082acf5c  bl #0x8309de0
 *   0x082acf60  mov r0, r7
 *   0x082acf62  bl #0x8309150
 *   0x082acf66  movs r0, #0
 *   0x082acf68  b #0x82acf08
 *   0x082acf6a  ldr.w r8, [pc, #0xe8]
 *   0x082acf6e  ldr.w r3, [r8, #0x38]
 *   0x082acf72  cmp r3, #0
 *   0x082acf74  bne #0x82acff6
 *   0x082acf76  ldr r2, [pc, #0xc8]
 *   0x082acf78  b #0x82acf7c
 *   0x082acf7a  adds r3, #1
 *   0x082acf7c  cmp r3, #5
 *   0x082acf7e  beq #0x82acf96
 *   0x082acf80  ldrb.w r0, [r2, r3, lsl #3]
 *   0x082acf84  add.w r1, r2, r3, lsl #3
 *   0x082acf88  cmp r0, #0
 *   0x082acf8a  beq #0x82acf7a
 *   0x082acf8c  ldr.w r8, [r1, #4]
 *   0x082acf90  cmp.w r8, #0
 *   0x082acf94  bne #0x82acfba
 *   0x082acf96  movs r2, #0
 *   0x082acf98  mov r0, r2
 *   0x082acf9a  ldr r1, [pc, #0xa8]
 *   0x082acf9c  bl #0x81fd344
 *   0x082acfa0  ldr r1, [pc, #0xa4]
 *   0x082acfa2  ldr r0, [pc, #0xa8]
 *   0x082acfa4  mov.w r2, #0x1de
 *   0x082acfa8  bl #0x8267dd4
 *   0x082acfac  mov r0, r7
 *   0x082acfae  bl #0x8309150
 *   0x082acfb2  mov r0, r6
 *   0x082acfb4  bl #0x82abc2c
 *   0x082acfb8  b #0x82acf66
 *   0x082acfba  ldr.w r5, [r8, #0x2a8]
 *   0x082acfbe  cmp r5, #0
 *   0x082acfc0  bne #0x82acf96
 *   0x082acfc2  movs r0, #8
 *   0x082acfc4  bl #0x829b5d8
 *   0x082acfc8  movs r1, #2
 *   0x082acfca  bl #0x8309bb0
 *   0x082acfce  mov.w sb, #1
 *   0x082acfd2  mov r1, r0
 *   0x082acfd4  cbnz r0, #0x82acfde
 *   0x082acfd6  mov r0, r6
 *   0x082acfd8  bl #0x8309150
 *   0x082acfdc  b #0x82acf06
 *   0x082acfde  mov r0, r8
 *   0x082acfe0  strh.w sb, [r8, #0xaa]
 *   0x082acfe4  bl #0x829b870
 *   0x082acfe8  ldr r1, [pc, #0x64]
 *   0x082acfea  mov r3, r8
 *   0x082acfec  mov r2, sb
 *   0x082acfee  mov r0, r5
 *   0x082acff0  bl #0x81fd344
 *   0x082acff4  b #0x82acf2e
 *   0x082acff6  ldrb r3, [r3, #5]
 *   0x082acff8  cmp r3, #0x30
 *   0x082acffa  bne #0x82ad01c
 *   0x082acffc  mov r0, r6
 *   0x082acffe  bl #0x8309150
 *   0x082ad002  adds r1, r4, #3
 *   0x082ad004  mov r0, r1
 *   0x082ad006  str r1, [sp, #4]
 *   0x082ad008  bl #0x829bb70
 *   0x082ad00c  ldr r1, [sp, #4]
 *   0x082ad00e  cmp r0, #0
 *   0x082ad010  beq.w #0x82acf06
 *   0x082ad014  movs r2, #6
 *   0x082ad016  add.w r0, r8, #0x78
 *   0x082ad01a  b #0x82acf48
 *   0x082ad01c  add sb, r6
 *   0x082ad01e  movs r3, #0xc
 *   0x082ad020  strb.w r3, [sb, #5]
 *   0x082ad024  b #0x82acfac
 *   0x082ad2dc  push {r3, r4, r5, lr}
 *   0x082ad2de  movs r1, #3
 *   0x082ad2e0  mov r5, r0
 *   0x082ad2e2  movw r0, #0xfc17
 *   0x082ad2e6  bl #0x82abdb2
 *   0x082ad2ea  mov r4, r0
 *   0x082ad2ec  cbz r0, #0x82ad2fe
 *   0x082ad2ee  mov r0, r5
 *   0x082ad2f0  bl #0x8309150
 *   0x082ad2f4  mov r0, r4
 *   0x082ad2f6  bl #0x82abc2c
 *   0x082ad2fa  movs r0, #0
 *   0x082ad2fc  pop {r3, r4, r5, pc}
 *   0x082ad2fe  movs r0, #1
 *   0x082ad300  b #0x82ad2fc
 *   0x082ad304  push.w {r4, r5, r6, r7, r8, sb, lr}
 *   0x082ad308  movs r1, #4
 *   0x082ad30a  ldrh r4, [r0]
 *   0x082ad30c  sub sp, #0x14
 *   0x082ad30e  mov r8, r0
 *   0x082ad310  movw r0, #0xfc61
 *   0x082ad314  bl #0x82abdb2
 *   0x082ad318  mov r5, r0
 *   0x082ad31a  cmp r0, #0
 *   0x082ad31c  beq #0x82ad400
 *   0x082ad31e  ldrh r6, [r0]
 *   0x082ad320  ldr r1, [pc, #0x120]
 *   0x082ad322  add r4, r8
 *   0x082ad324  add r6, r0
 *   0x082ad326  ldrh.w r3, [r4, #3]
 *   0x082ad32a  strh r3, [r6, #6]
 *   0x082ad32c  ldrh.w r3, [r4, #3]
 *   0x082ad330  movs r2, #1
 *   0x082ad332  movs r0, #2
 *   0x082ad334  bl #0x81fd344
 *   0x082ad338  ldrh.w r0, [r4, #3]
 *   0x082ad33c  bl #0x82d0d34
 *   0x082ad340  mov r7, r0
 *   0x082ad342  cmp r0, #0
 *   0x082ad344  beq #0x82ad404
 *   0x082ad346  ldrb r4, [r0]
 *   0x082ad348  cmp r4, #0
 *   0x082ad34a  bne #0x82ad3cc
 *   0x082ad34c  ldr r4, [pc, #0xf8]
 *   0x082ad34e  ldr r0, [r4, #0x38]
 *   0x082ad350  mov sb, r4
 *   0x082ad352  cbz r0, #0x82ad3ac
 *   0x082ad354  cmp r0, r7
 *   0x082ad356  bne #0x82ad38c
 *   0x082ad358  movs r2, #6
 *   0x082ad35a  ldr r1, [pc, #0xf0]
 *   0x082ad35c  add r0, r2
 *   0x082ad35e  bl #0x83056a8
 *   0x082ad362  cbnz r0, #0x82ad38c
 *   0x082ad364  ldr r3, [pc, #0xe8]
 *   0x082ad366  strb r0, [r6, #5]
 *   0x082ad368  ldrsb.w r3, [r3, #0x336]
 *   0x082ad36c  strb r3, [r6, #8]
 *   0x082ad36e  ldr r2, [r4, #0x38]
 *   0x082ad370  ldr r1, [pc, #0xe0]
 *   0x082ad372  ldrb r2, [r2, #5]
 *   0x082ad374  str r2, [sp]
 *   0x082ad376  movs r2, #2
 *   0x082ad378  mov r0, r2
 *   0x082ad37a  bl #0x81fd344
 *   0x082ad37e  mov r0, r8
 *   0x082ad380  bl #0x8309150
 *   0x082ad384  mov r0, r5
 *   0x082ad386  bl #0x82abc2c
 *   0x082ad38a  b #0x82ad3c4
 *   0x082ad38c  add.w r1, r7, #0x2b0
 *   0x082ad390  movs r0, #0x49
 *   0x082ad392  str r1, [sp, #0xc]
 *   0x082ad394  bl #0x82d2fdc
 *   0x082ad398  ldr r1, [sp, #0xc]
 *   0x082ad39a  cbz r0, #0x82ad3a2
 *   0x082ad39c  movs r3, #0xc
 *   0x082ad39e  strb r3, [r6, #5]
 *   0x082ad3a0  b #0x82ad37e
 *   0x082ad3a2  movs r0, #0x4a
 *   0x082ad3a4  bl #0x82d2fdc
 *   0x082ad3a8  cmp r0, #0
 *   0x082ad3aa  bne #0x82ad39c
 *   0x082ad3ac  ldrb r0, [r7, #4]
 *   0x082ad3ae  movs r3, #2
 *   0x082ad3b0  movs r2, #0x31
 *   0x082ad3b2  movs r1, #1
 *   0x082ad3b4  bl #0x829b58a
 *   0x082ad3b8  cbz r0, #0x82ad3fa
 *   0x082ad3ba  str.w r5, [sb, #0x84]
 *   0x082ad3be  mov r0, r8
 *   0x082ad3c0  bl #0x8309150
 *   0x082ad3c4  movs r0, #0
 *   0x082ad3c6  add sp, #0x14
 *   0x082ad3c8  pop.w {r4, r5, r6, r7, r8, sb, pc}
 *   0x082ad3cc  cmp r4, #1
 *   0x082ad3ce  bne #0x82ad43e
 *   0x082ad3d0  movs r2, #8
 *   0x082ad3d2  movs r1, #3
 *   0x082ad3d4  movs r0, #0xff
 *   0x082ad3d6  bl #0x829b5b2
 *   0x082ad3da  cbz r0, #0x82ad3fa
 *   0x082ad3dc  ldrb.w r3, [r7, #0x112]
 *   0x082ad3e0  subs r3, #1
 *   0x082ad3e2  uxtb r3, r3
 *   0x082ad3e4  str r3, [sp]
 *   0x082ad3e6  movs r2, #2
 *   0x082ad3e8  movs r3, #0
 *   0x082ad3ea  mov r1, r7
 *   0x082ad3ec  bl #0x829d4fc
 *   0x082ad3f0  mov r0, r8
 *   0x082ad3f2  bl #0x8309150
 *   0x082ad3f6  mov r0, r5
 *   0x082ad3f8  b #0x82ad3c0
 *   0x082ad3fa  mov r0, r5
 *   0x082ad3fc  bl #0x8309150
 *   0x082ad400  movs r0, #1
 *   0x082ad402  b #0x82ad3c6
 *   0x082ad404  ldrh.w r3, [r4, #3]
 *   0x082ad408  subs r3, #0x80
 *   0x082ad40a  cmp r3, #1
 *   0x082ad40c  bhi #0x82ad43e
 *   0x082ad40e  ldr r2, [pc, #0x38]
 *   0x082ad410  ldr r3, [r2, #0x38]
 *   0x082ad412  cbz r3, #0x82ad430
 *   0x082ad414  ldr r3, [pc, #0x38]
 *   0x082ad416  ldr r1, [pc, #0x3c]
 *   0x082ad418  ldrsb.w r3, [r3, #0x336]
 *   0x082ad41c  strb r3, [r6, #8]
 *   0x082ad41e  ldr r2, [r2, #0x38]
 *   0x082ad420  ldrb r2, [r2, #5]
 *   0x082ad422  str r2, [sp]
 *   0x082ad424  movs r2, #2
 *   0x082ad426  mov r0, r2
 *   0x082ad428  bl #0x81fd344
 *   0x082ad42c  movs r3, #0
 *   0x082ad42e  b #0x82ad39e
 *   0x082ad430  ldr r1, [pc, #0x24]
 *   0x082ad432  ldr r0, [pc, #0x28]
 *   0x082ad434  movw r2, #0x4e4
 *   0x082ad438  bl #0x8267dd4
 *   0x082ad43c  b #0x82ad42c
 *   0x082ad43e  movs r3, #2
 *   0x082ad440  b #0x82ad39e
 *   0x082ad460  push {r3, r4, r5, r6, r7, lr}
 *   0x082ad462  ldrh r3, [r0]
 *   0x082ad464  add r3, r0
 *   0x082ad466  mov r7, r0
 *   0x082ad468  movs r1, #1
 *   0x082ad46a  movw r0, #0xfc66
 *   0x082ad46e  ldrh.w r5, [r3, #3]
 *   0x082ad472  ldrh.w r4, [r3, #5]
 *   0x082ad476  bl #0x82abdb2
 *   0x082ad47a  mov r6, r0
 *   0x082ad47c  cmp r0, #0
 *   0x082ad47e  beq #0x82ad4f8
 *   0x082ad480  cbnz r5, #0x82ad4c4
 *   0x082ad482  ldr r3, [pc, #0x78]
 *   0x082ad484  ldrh r5, [r3]
 *   0x082ad486  cbnz r4, #0x82ad4ce
 *   0x082ad488  ldr r3, [pc, #0x74]
 *   0x082ad48a  ldrh r4, [r3]
 *   0x082ad48c  add.w r5, r5, r5, lsl #2
 *   0x082ad490  movw r1, #0x7530
 *   0x082ad494  cmp.w r1, r5, asr #3
 *   0x082ad498  asr.w r3, r5, #3
 *   0x082ad49c  blo #0x82ad4ac
 *   0x082ad49e  add.w r4, r4, r4, lsl #2
 *   0x082ad4a2  cmp.w r1, r4, asr #3
 *   0x082ad4a6  asr.w r2, r4, #3
 *   0x082ad4aa  bhs #0x82ad4da
 *   0x082ad4ac  ldrh r3, [r6]
 *   0x082ad4ae  add r3, r6
 *   0x082ad4b0  movs r2, #0x12
 *   0x082ad4b2  strb r2, [r3, #5]
 *   0x082ad4b4  mov r0, r7
 *   0x082ad4b6  bl #0x8309150
 *   0x082ad4ba  mov r0, r6
 *   0x082ad4bc  bl #0x82abc2c
 *   0x082ad4c0  movs r0, #0
 *   0x082ad4c2  pop {r3, r4, r5, r6, r7, pc}
 *   0x082ad4c4  cmp r5, #1
 *   0x082ad4c6  it eq
 *   0x082ad4c8  mov.w r5, #0x2800
 *   0x082ad4cc  b #0x82ad486
 *   0x082ad4ce  movw r3, #0x7530
 *   0x082ad4d2  cmp r4, #1
 *   0x082ad4d4  it eq
 *   0x082ad4d6  mov r4, r3
 *   0x082ad4d8  b #0x82ad48c
 *   0x082ad4da  ldr r1, [pc, #0x20]
 *   0x082ad4dc  str r3, [r1]
 *   0x082ad4de  ldr r1, [pc, #0x20]
 *   0x082ad4e0  str r2, [r1]
 *   0x082ad4e2  ldr r1, [pc, #0x20]
 *   0x082ad4e4  str r2, [r1]
 *   0x082ad4e6  ldr r1, [pc, #0x20]
 *   0x082ad4e8  str r2, [r1]
 *   0x082ad4ea  ldr r2, [pc, #0x20]
 *   0x082ad4ec  ldr r2, [r2]
 *   0x082ad4ee  add r3, r2
 *   0x082ad4f0  ldr r2, [pc, #0x1c]
 *   0x082ad4f2  lsls r3, r3, #1
 *   0x082ad4f4  str r3, [r2]
 *   0x082ad4f6  b #0x82ad4b4
 *   0x082ad4f8  movs r0, #1
 *   0x082ad4fa  b #0x82ad4c2
 *   0x082ad514  push.w {r4, r5, r6, r7, r8, sb, sl, fp, lr}
 *   0x082ad518  movs r1, #1
 *   0x082ad51a  ldrh r5, [r0]
 *   0x082ad51c  sub sp, #0x2c
 *   0x082ad51e  mov r6, r0
 *   0x082ad520  movw r0, #0xfc79
 *   0x082ad524  bl #0x82abdb2
 *   0x082ad528  str r0, [sp, #4]
 *   0x082ad52a  cmp r0, #0
 *   0x082ad52c  beq.w #0x82ad834
 *   0x082ad530  add r5, r6
 *   0x082ad532  ldr r4, [pc, #0x304]
 *   0x082ad534  ldrb r3, [r5, #8]
 *   0x082ad536  strb r3, [r4]
 *   0x082ad538  add r0, sp, #0xc
 *   0x082ad53a  bl #0x8299e80
 *   0x082ad53e  ldrb.w ip, [r5, #4]
 *   0x082ad542  ldrh.w r2, [sp, #0xc]
 *   0x082ad546  ldrh.w sl, [sp, #0xe]
 *   0x082ad54a  ldrh.w r0, [sp, #0x10]
 *   0x082ad54e  ldrh.w r8, [sp, #0x12]
 *   0x082ad552  ldr r3, [pc, #0x2e8]
 *   0x082ad554  ldrb r1, [r5, #3]
 *   0x082ad556  sub.w r2, r2, ip
 *   0x082ad55a  sub.w r0, r0, ip
 *   0x082ad55e  sub.w sl, sl, ip
 *   0x082ad562  sub.w r8, r8, ip
 *   0x082ad566  ldrb.w ip, [r3]
 *   0x082ad56a  uxth.w sl, sl
 *   0x082ad56e  sdiv r3, sl, ip
 *   0x082ad572  mls sl, ip, r3, sl
 *   0x082ad576  ldrb r3, [r5, #7]
 *   0x082ad578  uxth.w sb, r0
 *   0x082ad57c  uxth.w fp, r2
 *   0x082ad580  uxth.w r8, r8
 *   0x082ad584  mul r1, r1, ip
 *   0x082ad588  mul r3, r3, ip
 *   0x082ad58c  sdiv r0, sb, ip
 *   0x082ad590  sdiv r2, fp, ip
 *   0x082ad594  mls r0, ip, r0, sb
 *   0x082ad598  mls r2, ip, r2, fp
 *   0x082ad59c  mov lr, ip
 *   0x082ad59e  sdiv sb, r8, ip
 *   0x082ad5a2  mls ip, ip, sb, r8
 *   0x082ad5a6  add r2, r1
 *   0x082ad5a8  add r0, r3
 *   0x082ad5aa  add r1, sl
 *   0x082ad5ac  add r3, ip
 *   0x082ad5ae  uxth r2, r2
 *   0x082ad5b0  uxth r1, r1
 *   0x082ad5b2  uxth r0, r0
 *   0x082ad5b4  uxth r3, r3
 *   0x082ad5b6  ldrb.w ip, [r4]
 *   0x082ad5ba  strh.w r2, [sp, #0xc]
 *   0x082ad5be  strh.w r1, [sp, #0xe]
 *   0x082ad5c2  strh.w r0, [sp, #0x10]
 *   0x082ad5c6  strh.w r3, [sp, #0x12]
 *   0x082ad5ca  movs r4, #0
 *   0x082ad5cc  cmp ip, r2
 *   0x082ad5ce  blo.w #0x82ad7c0
 *   0x082ad5d2  cbz r4, #0x82ad5d8
 *   0x082ad5d4  strh.w r2, [sp, #0xc]
 *   0x082ad5d8  movs r4, #0
 *   0x082ad5da  cmp ip, r1
 *   0x082ad5dc  blo.w #0x82ad7ca
 *   0x082ad5e0  cbz r4, #0x82ad5e6
 *   0x082ad5e2  strh.w r1, [sp, #0xe]
 *   0x082ad5e6  movs r1, #0
 *   0x082ad5e8  cmp ip, r0
 *   0x082ad5ea  blo.w #0x82ad7d4
 *   0x082ad5ee  cbz r1, #0x82ad5f4
 *   0x082ad5f0  strh.w r0, [sp, #0x10]
 *   0x082ad5f4  movs r1, #0
 *   0x082ad5f6  cmp ip, r3
 *   0x082ad5f8  blo.w #0x82ad7de
 *   0x082ad5fc  cbz r1, #0x82ad602
 *   0x082ad5fe  strh.w r3, [sp, #0x12]
 *   0x082ad602  ldr r3, [pc, #0x23c]
 *   0x082ad604  ldr r1, [r3]
 *   0x082ad606  strh r2, [r1]
 *   0x082ad608  ldr r2, [r3]
 *   0x082ad60a  ldrh.w r1, [sp, #0xe]
 *   0x082ad60e  strh r1, [r2, #2]
 *   0x082ad610  ldr r4, [r3]
 *   0x082ad612  ldrh.w r3, [sp, #0x10]
 *   0x082ad616  strh r3, [r4, #4]
 *   0x082ad618  ldrh.w r3, [sp, #0x12]
 *   0x082ad61c  strh r3, [r4, #6]
 *   0x082ad61e  ldrh.w r3, [sp, #0x22]
 *   0x082ad622  strh r3, [r4, #0x16]
 *   0x082ad624  ldrh.w r3, [sp, #0x24]
 *   0x082ad628  strh r3, [r4, #0x18]
 *   0x082ad62a  ldrb r1, [r5, #4]
 *   0x082ad62c  ldrh.w fp, [sp, #0x16]
 *   0x082ad630  ldrh.w sl, [sp, #0x18]
 *   0x082ad634  ldrh.w sb, [sp, #0x14]
 *   0x082ad638  ldrh.w r8, [sp, #0x1a]
 *   0x082ad63c  ldrh.w lr, [sp, #0x1c]
 *   0x082ad640  ldrh.w ip, [sp, #0x1e]
 *   0x082ad644  ldrh.w r3, [sp, #0x20]
 *   0x082ad648  ldrb r2, [r5, #3]
 *   0x082ad64a  sub.w fp, fp, r1
 *   0x082ad64e  sub.w sl, sl, r1
 *   0x082ad652  sub.w sb, sb, r1
 *   0x082ad656  sub.w r8, r8, r1
 *   0x082ad65a  sub.w lr, lr, r1
 *   0x082ad65e  sub.w ip, ip, r1
 *   0x082ad662  subs r1, r3, r1
 *   0x082ad664  uxth r3, r1
 *   0x082ad666  str r3, [sp]
 *   0x082ad668  ldr r3, [pc, #0x1d0]
 *   0x082ad66a  ldrb r1, [r3]
 *   0x082ad66c  uxth.w fp, fp
 *   0x082ad670  uxth.w sl, sl
 *   0x082ad674  smulbb r2, r2, r1
 *   0x082ad678  sdiv r3, fp, r1
 *   0x082ad67c  mls r3, r1, r3, fp
 *   0x082ad680  sdiv fp, sl, r1
 *   0x082ad684  mls sl, r1, fp, sl
 *   0x082ad688  add r3, r2
 *   0x082ad68a  add r2, sl
 *   0x082ad68c  uxth r3, r3
 *   0x082ad68e  uxth r2, r2
 *   0x082ad690  strh.w r3, [sp, #0x16]
 *   0x082ad694  strh.w r2, [sp, #0x18]
 *   0x082ad698  ldrb r5, [r5, #7]
 *   0x082ad69a  uxth.w sb, sb
 *   0x082ad69e  uxth.w r8, r8
 *   0x082ad6a2  uxth.w lr, lr
 *   0x082ad6a6  uxth.w ip, ip
 *   0x082ad6aa  smulbb r5, r5, r1
 *   0x082ad6ae  sdiv sl, sb, r1
 *   0x082ad6b2  mls sb, r1, sl, sb
 *   0x082ad6b6  sdiv sl, r8, r1
 *   0x082ad6ba  mls r8, r1, sl, r8
 *   0x082ad6be  sdiv sl, lr, r1
 *   0x082ad6c2  mls lr, r1, sl, lr
 *   0x082ad6c6  sdiv sl, ip, r1
 *   0x082ad6ca  mls ip, r1, sl, ip
 *   0x082ad6ce  add sb, r5
 *   0x082ad6d0  add r8, r5
 *   0x082ad6d2  add lr, r5
 *   0x082ad6d4  add ip, r5
 *   0x082ad6d6  uxth.w sb, sb
 *   0x082ad6da  uxth.w r8, r8
 *   0x082ad6de  uxth.w lr, lr
 *   0x082ad6e2  uxth.w ip, ip
 *   0x082ad6e6  strh.w sb, [sp, #0x14]
 *   0x082ad6ea  strh.w r8, [sp, #0x1a]
 *   0x082ad6ee  strh.w lr, [sp, #0x1c]
 *   0x082ad6f2  strh.w ip, [sp, #0x1e]
 *   0x082ad6f6  ldr r7, [sp]
 *   0x082ad6f8  sdiv sl, r7, r1
 *   0x082ad6fc  mov r0, r1
 *   0x082ad6fe  mls r1, r1, sl, r7
 *   0x082ad702  add r1, r5
 *   0x082ad704  ldr r5, [pc, #0x130]
 *   0x082ad706  uxth r1, r1
 *   0x082ad708  ldrb r5, [r5]
 *   0x082ad70a  strh.w r1, [sp, #0x20]
 *   0x082ad70e  mov.w sl, #0
 *   0x082ad712  cmp r5, r3
 *   0x082ad714  blo #0x82ad7e8
 *   0x082ad716  cmp.w sl, #0
 *   0x082ad71a  beq #0x82ad720
 *   0x082ad71c  strh.w r3, [sp, #0x16]
 *   0x082ad720  mov.w sl, #0
 *   0x082ad724  cmp r5, r2
 *   0x082ad726  blo #0x82ad7f2
 *   0x082ad728  cmp.w sl, #0
 *   0x082ad72c  beq #0x82ad732
 *   0x082ad72e  strh.w r2, [sp, #0x18]
 *   0x082ad732  movs r2, #0
 *   0x082ad734  cmp r5, sb
 *   0x082ad736  blo #0x82ad7fc
 *   0x082ad738  cbz r2, #0x82ad73e
 *   0x082ad73a  strh.w sb, [sp, #0x14]
 *   0x082ad73e  movs r2, #0
 *   0x082ad740  cmp r5, r8
 *   0x082ad742  blo #0x82ad808
 *   0x082ad744  cbz r2, #0x82ad74a
 *   0x082ad746  strh.w r8, [sp, #0x1a]
 *   0x082ad74a  movs r2, #0
 *   0x082ad74c  cmp r5, lr
 *   0x082ad74e  blo #0x82ad814
 *   0x082ad750  cbz r2, #0x82ad756
 *   0x082ad752  strh.w lr, [sp, #0x1c]
 *   0x082ad756  movs r2, #0
 *   0x082ad758  cmp r5, ip
 *   0x082ad75a  blo #0x82ad820
 *   0x082ad75c  cbz r2, #0x82ad762
 *   0x082ad75e  strh.w ip, [sp, #0x1e]
 *   0x082ad762  movs r2, #0
 *   0x082ad764  cmp r5, r1
 *   0x082ad766  blo #0x82ad82c
 *   0x082ad768  cbz r2, #0x82ad76e
 *   0x082ad76a  strh.w r1, [sp, #0x20]
 *   0x082ad76e  strh r3, [r4, #0xa]
 *   0x082ad770  ldrh.w r3, [sp, #0x18]
 *   0x082ad774  strh r3, [r4, #0xc]
 *   0x082ad776  strh.w sb, [r4, #8]
 *   0x082ad77a  ldrh.w r3, [sp, #0x1a]
 *   0x082ad77e  strh r3, [r4, #0xe]
 *   0x082ad780  ldrh.w r3, [sp, #0x1c]
 *   0x082ad784  strh r3, [r4, #0x10]
 *   0x082ad786  ldrh.w r3, [sp, #0x1e]
 *   0x082ad78a  strh r3, [r4, #0x12]
 *   0x082ad78c  ldrh.w r3, [sp, #0x20]
 *   0x082ad790  strh r3, [r4, #0x14]
 *   0x082ad792  add r0, sp, #0xc
 *   0x082ad794  bl #0x829acc0
 *   0x082ad798  mov r0, r6
 *   0x082ad79a  bl #0x8309150
 *   0x082ad79e  bl #0x829db88
 *   0x082ad7a2  cmp r0, #1
 *   0x082ad7a4  beq #0x82ad7b2
 *   0x082ad7a6  ldr r1, [pc, #0x9c]
 *   0x082ad7a8  ldr r0, [pc, #0x9c]
 *   0x082ad7aa  movw r2, #0x5df
 *   0x082ad7ae  bl #0x8267dd4
 *   0x082ad7b2  ldr r0, [sp, #4]
 *   0x082ad7b4  bl #0x82abc2c
 *   0x082ad7b8  movs r0, #0
 *   0x082ad7ba  add sp, #0x2c
 *   0x082ad7bc  pop.w {r4, r5, r6, r7, r8, sb, sl, fp, pc}
 *   0x082ad7c0  sub.w r2, r2, lr
 *   0x082ad7c4  uxth r2, r2
 *   0x082ad7c6  movs r4, #1
 *   0x082ad7c8  b #0x82ad5cc
 *   0x082ad7ca  sub.w r1, r1, lr
 *   0x082ad7ce  uxth r1, r1
 *   0x082ad7d0  movs r4, #1
 *   0x082ad7d2  b #0x82ad5da
 *   0x082ad7d4  sub.w r0, r0, lr
 *   0x082ad7d8  uxth r0, r0
 *   0x082ad7da  movs r1, #1
 *   0x082ad7dc  b #0x82ad5e8
 *   0x082ad7de  sub.w r3, r3, lr
 *   0x082ad7e2  uxth r3, r3
 *   0x082ad7e4  movs r1, #1
 *   0x082ad7e6  b #0x82ad5f6
 *   0x082ad7e8  subs r3, r3, r0
 *   0x082ad7ea  uxth r3, r3
 *   0x082ad7ec  mov.w sl, #1
 *   0x082ad7f0  b #0x82ad712
 *   0x082ad7f2  subs r2, r2, r0
 *   0x082ad7f4  uxth r2, r2
 *   0x082ad7f6  mov.w sl, #1
 *   0x082ad7fa  b #0x82ad724
 *   0x082ad7fc  sub.w sb, sb, r0
 *   0x082ad800  uxth.w sb, sb
 *   0x082ad804  movs r2, #1
 *   0x082ad806  b #0x82ad734
 *   0x082ad808  sub.w r8, r8, r0
 *   0x082ad80c  uxth.w r8, r8
 *   0x082ad810  movs r2, #1
 *   0x082ad812  b #0x82ad740
 *   0x082ad814  sub.w lr, lr, r0
 *   0x082ad818  uxth.w lr, lr
 *   0x082ad81c  movs r2, #1
 *   0x082ad81e  b #0x82ad74c
 *   0x082ad820  sub.w ip, ip, r0
 *   0x082ad824  uxth.w ip, ip
 *   0x082ad828  movs r2, #1
 *   0x082ad82a  b #0x82ad758
 *   0x082ad82c  subs r1, r1, r0
 *   0x082ad82e  uxth r1, r1
 *   0x082ad830  movs r2, #1
 *   0x082ad832  b #0x82ad764
 *   0x082ad834  movs r0, #1
 *   0x082ad836  b #0x82ad7ba
 *   0x082ad84c  push {r3, r4, r5, lr}
 *   0x082ad84e  ldrh r3, [r0]
 *   0x082ad850  ldr r2, [pc, #0x3c]
 *   0x082ad852  add r3, r0
 *   0x082ad854  mov r4, r0
 *   0x082ad856  ldrb r0, [r3, #3]
 *   0x082ad858  cmp r0, #0
 *   0x082ad85a  ite ne
 *   0x082ad85c  movs r3, #1
 *   0x082ad85e  movs r3, #0
 *   0x082ad860  strb r3, [r2]
 *   0x082ad862  bne #0x82ad86c
 *   0x082ad864  ldr r1, [pc, #0x2c]
 *   0x082ad866  movs r2, #1
 *   0x082ad868  bl #0x81fd344
 *   0x082ad86c  movs r1, #1
 *   0x082ad86e  movw r0, #0xfc7a
 *   0x082ad872  bl #0x82abdb2
 *   0x082ad876  mov r5, r0
 *   0x082ad878  cbz r0, #0x82ad88a
 *   0x082ad87a  mov r0, r4
 *   0x082ad87c  bl #0x8309150
 *   0x082ad880  mov r0, r5
 *   0x082ad882  bl #0x82abc2c
 *   0x082ad886  movs r0, #0
 *   0x082ad888  pop {r3, r4, r5, pc}
 *   0x082ad88a  movs r0, #1
 *   0x082ad88c  b #0x82ad888
 *   0x082ad898  push {r4, r5, r6, lr}
 *   0x082ad89a  ldrh r3, [r0]
 *   0x082ad89c  add r3, r0
 *   0x082ad89e  mov r5, r0
 *   0x082ad8a0  ldrb r0, [r3, #3]
 *   0x082ad8a2  cmp r0, #1
 *   0x082ad8a4  bhi #0x82ad8da
 *   0x082ad8a6  ldrb r1, [r3, #4]
 *   0x082ad8a8  sub.w r3, r1, #0xc
 *   0x082ad8ac  cmp r3, #0x44
 *   0x082ad8ae  bhi #0x82ad8da
 *   0x082ad8b0  bl #0x829b8ca
 *   0x082ad8b4  movs r6, #0
 *   0x082ad8b6  movs r1, #1
 *   0x082ad8b8  movw r0, #0xfd79
 *   0x082ad8bc  bl #0x82abdb2
 *   0x082ad8c0  mov r4, r0
 *   0x082ad8c2  cbz r0, #0x82ad8de
 *   0x082ad8c4  ldrh r3, [r0]
 *   0x082ad8c6  add r3, r0
 *   0x082ad8c8  mov r0, r5
 *   0x082ad8ca  strb r6, [r3, #5]
 *   0x082ad8cc  bl #0x8309150
 *   0x082ad8d0  mov r0, r4
 *   0x082ad8d2  bl #0x82abc2c
 *   0x082ad8d6  movs r0, #0
 *   0x082ad8d8  pop {r4, r5, r6, pc}
 *   0x082ad8da  movs r6, #0x12
 *   0x082ad8dc  b #0x82ad8b6
 *   0x082ad8de  movs r0, #1
 *   0x082ad8e0  b #0x82ad8d8
 *   0x082ad8e4  push {r4, r5, r6, lr}
 *   0x082ad8e6  ldrh r4, [r0]
 *   0x082ad8e8  add r4, r0
 *   0x082ad8ea  mov r5, r0
 *   0x082ad8ec  ldrb r3, [r4, #5]
 *   0x082ad8ee  cmp r3, #4
 *   0x082ad8f0  bhi #0x82ad93c
 *   0x082ad8f2  ldrh.w r0, [r4, #3]
 *   0x082ad8f6  movw r3, #0xffff
 *   0x082ad8fa  cmp r0, r3
 *   0x082ad8fc  beq #0x82ad932
 *   0x082ad8fe  bl #0x82d0d34
 *   0x082ad902  cbz r0, #0x82ad940
 *   0x082ad904  ldrb r1, [r4, #5]
 *   0x082ad906  ldrb r0, [r0, #4]
 *   0x082ad908  bl #0x829b8f4
 *   0x082ad90c  movs r6, #0
 *   0x082ad90e  movs r1, #1
 *   0x082ad910  movw r0, #0xfd7a
 *   0x082ad914  bl #0x82abdb2
 *   0x082ad918  mov r4, r0
 *   0x082ad91a  cbz r0, #0x82ad944
 *   0x082ad91c  ldrh r3, [r0]
 *   0x082ad91e  add r3, r0
 *   0x082ad920  mov r0, r5
 *   0x082ad922  strb r6, [r3, #5]
 *   0x082ad924  bl #0x8309150
 *   0x082ad928  mov r0, r4
 *   0x082ad92a  bl #0x82abc2c
 *   0x082ad92e  movs r0, #0
 *   0x082ad930  pop {r4, r5, r6, pc}
 *   0x082ad932  ldr r3, [pc, #0x14]
 *   0x082ad934  ldrb r0, [r3]
 *   0x082ad936  bl #0x82d0ab0
 *   0x082ad93a  b #0x82ad902
 *   0x082ad93c  movs r6, #0x12
 *   0x082ad93e  b #0x82ad90e
 *   0x082ad940  movs r6, #0xc
 *   0x082ad942  b #0x82ad90e
 *   0x082ad944  movs r0, #1
 *   0x082ad946  b #0x82ad930
 *   0x082ad94c  push.w {r4, r5, r6, r7, r8, sb, sl, fp, lr}
 *   0x082ad950  ldrh r6, [r0]
 *   0x082ad952  ldr r1, [pc, #0x278]
 *   0x082ad954  add r6, r0
 *   0x082ad956  sub sp, #0x1c
 *   0x082ad958  ldrb r3, [r6, #5]
 *   0x082ad95a  str r0, [sp, #0xc]
 *   0x082ad95c  str r3, [sp]
 *   0x082ad95e  ldrh.w r3, [r6, #3]
 *   0x082ad962  movs r2, #2
 *   0x082ad964  movs r0, #0
 *   0x082ad966  bl #0x81fd344
 *   0x082ad96a  movs r1, #4
 *   0x082ad96c  movw r0, #0xfd80
 *   0x082ad970  bl #0x82abdb2
 *   0x082ad974  mov sb, r0
 *   0x082ad976  cmp r0, #0
 *   0x082ad978  beq.w #0x82adbc6
 *   0x082ad97c  ldrh.w r8, [r0]
 *   0x082ad980  ldr r1, [pc, #0x24c]
 *   0x082ad982  add r8, r0
 *   0x082ad984  movs r0, #0
 *   0x082ad986  strb.w r0, [r8, #5]
 *   0x082ad98a  ldrh.w r3, [r6, #3]
 *   0x082ad98e  strh.w r3, [r8, #6]
 *   0x082ad992  ldrb.w sl, [r6, #5]
 *   0x082ad996  and sl, sl, #0x7f
 *   0x082ad99a  strb.w sl, [r8, #8]
 *   0x082ad99e  uxth r3, r3
 *   0x082ad9a0  movs r2, #2
 *   0x082ad9a2  str.w sl, [sp]
 *   0x082ad9a6  bl #0x81fd344
 *   0x082ad9aa  ldrh.w r0, [r6, #3]
 *   0x082ad9ae  bl #0x82d0d34
 *   0x082ad9b2  mov r7, r0
 *   0x082ad9b4  cbz r0, #0x82ad9c2
 *   0x082ad9b6  ldr r4, [r0, #4]
 *   0x082ad9b8  cbz r4, #0x82ad9c2
 *   0x082ad9ba  ldrb r3, [r0]
 *   0x082ad9bc  subs r3, #2
 *   0x082ad9be  cmp r3, #1
 *   0x082ad9c0  bls #0x82ad9e8
 *   0x082ad9c2  movs r3, #2
 *   0x082ad9c4  strb.w r3, [r8, #5]
 *   0x082ad9c8  movs r4, #0
 *   0x082ad9ca  ldr r0, [sp, #0xc]
 *   0x082ad9cc  bl #0x8309150
 *   0x082ad9d0  ldrb.w r3, [r8, #5]
 *   0x082ad9d4  mov r0, sb
 *   0x082ad9d6  cmp r3, #0
 *   0x082ad9d8  beq.w #0x82adbc0
 *   0x082ad9dc  bl #0x82abc2c
 *   0x082ad9e0  mov r0, r4
 *   0x082ad9e2  add sp, #0x1c
 *   0x082ad9e4  pop.w {r4, r5, r6, r7, r8, sb, sl, fp, pc}
 *   0x082ad9e8  ldr r3, [pc, #0x1e8]
 *   0x082ad9ea  str r3, [sp, #8]
 *   0x082ad9ec  movw r2, #0x100e
 *   0x082ad9f0  ldrb r2, [r3, r2]
 *   0x082ad9f2  cbnz r2, #0x82ad9f8
 *   0x082ad9f4  movs r3, #0xc
 *   0x082ad9f6  b #0x82ad9c4
 *   0x082ad9f8  ldrb r3, [r6, #5]
 *   0x082ad9fa  cmp r3, #1
 *   0x082ad9fc  bne #0x82adad6
 *   0x082ad9fe  ldr r3, [sp, #8]
 *   0x082ada00  ldrb r2, [r3]
 *   0x082ada02  ldrb r3, [r4, #4]
 *   0x082ada04  cmp r2, r3
 *   0x082ada06  beq #0x82ad9f4
 *   0x082ada08  add.w r1, r4, #0x2b0
 *   0x082ada0c  movs r0, #0x3e
 *   0x082ada0e  bl #0x82d2fdc
 *   0x082ada12  cmp r0, #0
 *   0x082ada14  bne #0x82ad9f4
 *   0x082ada16  ldr r5, [pc, #0x1c0]
 *   0x082ada18  ldr r2, [r5, #0x38]
 *   0x082ada1a  cmp r2, #0
 *   0x082ada1c  beq #0x82adae6
 *   0x082ada1e  ldrb r3, [r2, #5]
 *   0x082ada20  and r3, r3, #0xf0
 *   0x082ada24  cmp r3, #0x60
 *   0x082ada26  ite eq
 *   0x082ada28  mov.w fp, #1
 *   0x082ada2c  mov.w fp, #0
 *   0x082ada30  bne #0x82ada3c
 *   0x082ada32  ldrb r3, [r2, #4]
 *   0x082ada34  ldrb r0, [r4, #4]
 *   0x082ada36  subs r0, r3, r0
 *   0x082ada38  it ne
 *   0x082ada3a  movs r0, #1
 *   0x082ada3c  ldr r1, [sp, #8]
 *   0x082ada3e  ldrb r3, [r6, #5]
 *   0x082ada40  ldrb r1, [r1]
 *   0x082ada42  str r3, [sp, #0x10]
 *   0x082ada44  cmp r1, #0xff
 *   0x082ada46  uxtb r3, r0
 *   0x082ada48  beq #0x82ada66
 *   0x082ada4a  ldr r0, [sp, #0x10]
 *   0x082ada4c  lsls r0, r0, #0x18
 *   0x082ada4e  bmi #0x82ada66
 *   0x082ada50  ldrb r2, [r2, #4]
 *   0x082ada52  cmp r2, r1
 *   0x082ada54  beq #0x82ada66
 *   0x082ada56  ldr r1, [pc, #0x184]
 *   0x082ada58  ldr r0, [pc, #0x184]
 *   0x082ada5a  str r3, [sp, #0x14]
 *   0x082ada5c  movw r2, #0x721
 *   0x082ada60  bl #0x8267dd4
 *   0x082ada64  ldr r3, [sp, #0x14]
 *   0x082ada66  cmp r3, #1
 *   0x082ada68  bne #0x82ada80
 *   0x082ada6a  ldr r2, [sp, #0x10]
 *   0x082ada6c  lsls r2, r2, #0x18
 *   0x082ada6e  bmi #0x82ada80
 *   0x082ada70  ldr r1, [pc, #0x168]
 *   0x082ada72  ldr r0, [pc, #0x16c]
 *   0x082ada74  str r3, [sp, #0x10]
 *   0x082ada76  movw r2, #0x72b
 *   0x082ada7a  bl #0x8267dd4
 *   0x082ada7e  ldr r3, [sp, #0x10]
 *   0x082ada80  cmp.w sl, #0
 *   0x082ada84  beq #0x82adb6e
 *   0x082ada86  cmp r3, #0
 *   0x082ada88  beq #0x82adb22
 *   0x082ada8a  ldrb.w r3, [r5, #0x34]
 *   0x082ada8e  and r3, r3, #0xfd
 *   0x082ada92  cmp r3, #1
 *   0x082ada94  bne #0x82adb02
 *   0x082ada96  ldr r3, [r7, #8]
 *   0x082ada98  ldrh r2, [r5, #0x36]
 *   0x082ada9a  ldrh r3, [r3]
 *   0x082ada9c  cmp r2, r3
 *   0x082ada9e  beq #0x82adb02
 *   0x082adaa0  ldr r3, [sp, #8]
 *   0x082adaa2  ldrb r2, [r3]
 *   0x082adaa4  ldrb r3, [r4, #4]
 *   0x082adaa6  cmp r2, r3
 *   0x082adaa8  bne #0x82adab6
 *   0x082adaaa  ldr r1, [pc, #0x130]
 *   0x082adaac  ldr r0, [pc, #0x130]
 *   0x082adaae  movw r2, #0x735
 *   0x082adab2  bl #0x8267dd4
 *   0x082adab6  ldr r0, [r5, #0x38]
 *   0x082adab8  movs r3, #0
 *   0x082adaba  ldrb r0, [r0, #4]
 *   0x082adabc  movs r2, #1
 *   0x082adabe  movs r1, #8
 *   0x082adac0  bl #0x82d487c
 *   0x082adac4  cbnz r0, #0x82adaec
 *   0x082adac6  movs r4, #1
 *   0x082adac8  movs r3, #1
 *   0x082adaca  strb.w r3, [r5, #0x34]
 *   0x082adace  ldr r3, [r7, #8]
 *   0x082adad0  ldrh r3, [r3]
 *   0x082adad2  strh r3, [r5, #0x36]
 *   0x082adad4  b #0x82ad9ca
 *   0x082adad6  cmp r3, #0
 *   0x082adad8  bne #0x82ada08
 *   0x082adada  ldr r3, [sp, #8]
 *   0x082adadc  ldrb r2, [r3]
 *   0x082adade  ldrb r3, [r4, #4]
 *   0x082adae0  cmp r2, r3
 *   0x082adae2  bne #0x82ad9f4
 *   0x082adae4  b #0x82ada08
 *   0x082adae6  mov fp, r2
 *   0x082adae8  mov r3, r2
 *   0x082adaea  b #0x82ada80
 *   0x082adaec  ldrh r3, [r0]
 *   0x082adaee  add r3, r0
 *   0x082adaf0  movs r2, #9
 *   0x082adaf2  strb r2, [r3, #2]
 *   0x082adaf4  movs r2, #0
 *   0x082adaf6  strb r2, [r3, #3]
 *   0x082adaf8  movs r1, #0x11
 *   0x082adafa  mov r2, r0
 *   0x082adafc  ldr r0, [r5, #0x38]
 *   0x082adafe  bl #0x82d49f8
 *   0x082adb02  movs r3, #2
 *   0x082adb04  strb.w r3, [r5, #0x34]
 *   0x082adb08  ldrh.w r3, [r6, #3]
 *   0x082adb0c  ldrb r0, [r4, #4]
 *   0x082adb0e  str r3, [sp]
 *   0x082adb10  movs r2, #1
 *   0x082adb12  movs r3, #0
 *   0x082adb14  mov r1, r2
 *   0x082adb16  bl #0x829b988
 *   0x082adb1a  clz r4, r0
 *   0x082adb1e  lsrs r4, r4, #5
 *   0x082adb20  b #0x82adac8
 *   0x082adb22  cmp.w fp, #0
 *   0x082adb26  beq #0x82adb4c
 *   0x082adb28  ldrb r2, [r7]
 *   0x082adb2a  ldrb r0, [r4, #4]
 *   0x082adb2c  cmp r2, #3
 *   0x082adb2e  ite eq
 *   0x082adb30  movs r1, #0x1b
 *   0x082adb32  movs r1, #0x14
 *   0x082adb34  movs r2, #1
 *   0x082adb36  bl #0x82d487c
 *   0x082adb3a  mov r1, r0
 *   0x082adb3c  cmp r0, #0
 *   0x082adb3e  beq #0x82adac6
 *   0x082adb40  ldrb r3, [r7]
 *   0x082adb42  cmp r3, #3
 *   0x082adb44  mov r0, r4
 *   0x082adb46  bne #0x82adb68
 *   0x082adb48  bl #0x82d4914
 *   0x082adb4c  ldrb r3, [r7]
 *   0x082adb4e  ldrb r0, [r4, #4]
 *   0x082adb50  cmp r3, #3
 *   0x082adb52  ldrh.w r3, [r6, #3]
 *   0x082adb56  str r3, [sp]
 *   0x082adb58  mov.w r2, #1
 *   0x082adb5c  eor r3, fp, #1
 *   0x082adb60  ite eq
 *   0x082adb62  movs r1, #3
 *   0x082adb64  movs r1, #2
 *   0x082adb66  b #0x82adb16
 *   0x082adb68  bl #0x82d4994
 *   0x082adb6c  b #0x82adb4c
 *   0x082adb6e  cmp.w fp, #0
 *   0x082adb72  beq #0x82adb98
 *   0x082adb74  movs r2, #1
 *   0x082adb76  ldrb r0, [r4, #4]
 *   0x082adb78  mov r3, sl
 *   0x082adb7a  movs r1, #8
 *   0x082adb7c  bl #0x82d487c
 *   0x082adb80  mov r2, r0
 *   0x082adb82  cbz r0, #0x82adbbc
 *   0x082adb84  movs r1, #0x11
 *   0x082adb86  mov r0, r4
 *   0x082adb88  bl #0x82d49f8
 *   0x082adb8c  ldrb r3, [r4, #4]
 *   0x082adb8e  ldr r1, [pc, #0x54]
 *   0x082adb90  movs r2, #1
 *   0x082adb92  mov r0, sl
 *   0x082adb94  bl #0x81fd344
 *   0x082adb98  ldrh.w r3, [r6, #3]
 *   0x082adb9c  ldrb r0, [r4, #4]
 *   0x082adb9e  str r3, [sp]
 *   0x082adba0  movs r2, #0
 *   0x082adba2  eor r3, fp, #1
 *   0x082adba6  movs r1, #4
 *   0x082adba8  bl #0x829b988
 *   0x082adbac  clz r4, r0
 *   0x082adbb0  lsrs r4, r4, #5
 *   0x082adbb2  movs r3, #4
 *   0x082adbb4  strb.w r3, [r5, #0x34]
 *   0x082adbb8  movs r3, #0
 *   0x082adbba  b #0x82adad2
 *   0x082adbbc  movs r4, #1
 *   0x082adbbe  b #0x82adbb2
 *   0x082adbc0  bl #0x8309150
 *   0x082adbc4  b #0x82ad9e0
 *   0x082adbc6  movs r4, #1
 *   0x082adbc8  b #0x82ad9e0
 *   0x082adbe8  push {r0, r1, r2, r3, r4, r5, r6, lr}
 *   0x082adbea  mov r6, r0
 *   0x082adbec  ldrh r4, [r0]
 *   0x082adbee  movs r1, #1
 *   0x082adbf0  movw r0, #0xfdc5
 *   0x082adbf4  bl #0x82abdb2
 *   0x082adbf8  mov r5, r0
 *   0x082adbfa  cbz r0, #0x82adc12
 *   0x082adbfc  add r4, r6
 *   0x082adbfe  ldr.w r0, [r4, #3]
 *   0x082adc02  bl #0x81df5cc
 *   0x082adc06  bl #0x829ba9c
 *   0x082adc0a  cbnz r0, #0x82adc16
 *   0x082adc0c  mov r0, r5
 *   0x082adc0e  bl #0x8309150
 *   0x082adc12  movs r0, #1
 *   0x082adc14  b #0x82adcc0
 *   0x082adc16  ldr.w r2, [r4, #7]
 *   0x082adc1a  ldr.w r3, [r4, #0xb]
 *   0x082adc1e  ldr r2, [r2, #0x1c]
 *   0x082adc20  ldr r4, [pc, #0xa0]
 *   0x082adc22  ldr r1, [pc, #0xa4]
 *   0x082adc24  ldr r3, [r3, #0x1c]
 *   0x082adc26  str r2, [r1, #0x18]
 *   0x082adc28  str r3, [r1, #0x28]
 *   0x082adc2a  str.w r2, [r4, #0x564]
 *   0x082adc2e  adds r2, #0x78
 *   0x082adc30  str.w r2, [r4, #0x568]
 *   0x082adc34  str.w r3, [r4, #0x578]
 *   0x082adc38  adds r3, #0x8c
 *   0x082adc3a  str.w r3, [r4, #0x57c]
 *   0x082adc3e  ldr.w r3, [r4, #0x580]
 *   0x082adc42  movs r2, #0x14
 *   0x082adc44  bfi r3, r2, #0, #0x10
 *   0x082adc48  str.w r3, [r4, #0x580]
 *   0x082adc4c  ldr.w r0, [r4, #0x564]
 *   0x082adc50  bl #0x81df5cc
 *   0x082adc54  str.w r0, [r4, #0x564]
 *   0x082adc58  ldr.w r0, [r4, #0x568]
 *   0x082adc5c  bl #0x81df5cc
 *   0x082adc60  str.w r0, [r4, #0x568]
 *   0x082adc64  ldr.w r0, [r4, #0x578]
 *   0x082adc68  bl #0x81df5cc
 *   0x082adc6c  str.w r0, [r4, #0x578]
 *   0x082adc70  ldr.w r0, [r4, #0x57c]
 *   0x082adc74  bl #0x81df5cc
 *   0x082adc78  str.w r0, [r4, #0x57c]
 *   0x082adc7c  ldr.w r3, [r4, #0x578]
 *   0x082adc80  ldr.w r2, [r4, #0x57c]
 *   0x082adc84  ldr.w r1, [r4, #0x564]
 *   0x082adc88  ldr.w r0, [r4, #0x568]
 *   0x082adc8c  str r2, [sp]
 *   0x082adc8e  strd r1, r0, [sp, #4]
 *   0x082adc92  movs r2, #4
 *   0x082adc94  ldr r1, [pc, #0x34]
 *   0x082adc96  movs r0, #0
 *   0x082adc98  bl #0x81fd344
 *   0x082adc9c  ldr r3, [pc, #0x30]
 *   0x082adc9e  movs r4, #0
 *   0x082adca0  strb r4, [r3]
 *   0x082adca2  ldr r3, [pc, #0x30]
 *   0x082adca4  strb r4, [r3]
 *   0x082adca6  ldr r3, [pc, #0x30]
 *   0x082adca8  ldr r3, [r3]
 *   0x082adcaa  ldr r2, [r3]
 *   0x082adcac  mov.w r2, #-1
 *   0x082adcb0  str r2, [r3]
 *   0x082adcb2  mov r0, r6
 *   0x082adcb4  bl #0x8309150
 *   0x082adcb8  mov r0, r5
 *   0x082adcba  bl #0x82abc2c
 *   0x082adcbe  mov r0, r4
 *   0x082adcc0  add sp, #0x10
 *   0x082adcc2  pop {r4, r5, r6, pc}
 *   0x082add34  push.w {r0, r1, r4, r5, r6, r7, r8, lr}
 *   0x082add38  mov r7, r0
 *   0x082add3a  ldrh r4, [r0]
 *   0x082add3c  movs r1, #1
 *   0x082add3e  movw r0, #0xfdc1
 *   0x082add42  bl #0x82abdb2
 *   0x082add46  mov r5, r0
 *   0x082add48  cmp r0, #0
 *   0x082add4a  beq #0x82ade12
 *   0x082add4c  add r4, r7
 *   0x082add4e  ldrh.w r8, [r0]
 *   0x082add52  ldrh.w r0, [r4, #3]
 *   0x082add56  bl #0x82d0d34
 *   0x082add5a  mov r6, r0
 *   0x082add5c  cbnz r0, #0x82add7a
 *   0x082add5e  add r8, r5
 *   0x082add60  movs r3, #2
 *   0x082add62  strb.w r3, [r8, #5]
 *   0x082add66  mov r0, r7
 *   0x082add68  bl #0x8309150
 *   0x082add6c  mov r0, r5
 *   0x082add6e  bl #0x82abc2c
 *   0x082add72  movs r0, #0
 *   0x082add74  add sp, #8
 *   0x082add76  pop.w {r4, r5, r6, r7, r8, pc}
 *   0x082add7a  ldrb r3, [r4, #7]
 *   0x082add7c  cmp r3, #1
 *   0x082add7e  itttt eq
 *   0x082add80  movw r3, #0x1039
 *   0x082add84  ldr r2, [pc, #0x90]
 *   0x082add86  ldrh.w r1, [r4, #3]
 *   0x082add8a  strh r1, [r2, r3]
 *   0x082add8c  ldr r3, [pc, #0x8c]
 *   0x082add8e  ldr r3, [r3, #0x38]
 *   0x082add90  cmp r3, #0
 *   0x082add92  beq #0x82addfa
 *   0x082add94  ldrb r2, [r3, #5]
 *   0x082add96  and r2, r2, #0xf0
 *   0x082add9a  subs r2, #0x30
 *   0x082add9c  it ne
 *   0x082add9e  movs r2, #1
 *   0x082adda0  ldrb r0, [r4, #7]
 *   0x082adda2  ldrb r1, [r6, #4]
 *   0x082adda4  cbnz r0, #0x82addfe
 *   0x082adda6  ldr r3, [pc, #0x78]
 *   0x082adda8  ldrb r3, [r3]
 *   0x082addaa  cbz r3, #0x82addfe
 *   0x082addac  ldr.w ip, [pc, #0x7c]
 *   0x082addb0  ldrb.w ip, [ip]
 *   0x082addb4  cmp ip, r1
 *   0x082addb6  beq #0x82addfe
 *   0x082addb8  cbz r2, #0x82addfe
 *   0x082addba  ldr r1, [pc, #0x68]
 *   0x082addbc  str.w ip, [sp]
 *   0x082addc0  movs r2, #2
 *   0x082addc2  bl #0x81fd344
 *   0x082addc6  ldrb r3, [r6, #4]
 *   0x082addc8  ldr r1, [pc, #0x4c]
 *   0x082addca  ldrh.w r2, [r4, #5]
 *   0x082addce  mov.w r0, #0x1b4
 *   0x082addd2  mla r3, r0, r3, r1
 *   0x082addd6  strh.w r2, [r3, #0x71c]
 *   0x082addda  ldrb r2, [r4, #7]
 *   0x082adddc  strb.w r2, [r3, #0x71e]
 *   0x082adde0  ldrb r3, [r4, #7]
 *   0x082adde2  str r3, [sp, #4]
 *   0x082adde4  ldrh.w r3, [r4, #5]
 *   0x082adde8  str r3, [sp]
 *   0x082addea  ldrh.w r3, [r4, #3]
 *   0x082addee  ldr r1, [pc, #0x38]
 *   0x082addf0  movs r2, #3
 *   0x082addf2  movs r0, #1
 *   0x082addf4  bl #0x81fd344
 *   0x082addf8  b #0x82add66
 *   0x082addfa  movs r2, #1
 *   0x082addfc  b #0x82adda0
 *   0x082addfe  ldrh.w r3, [r4, #5]
 *   0x082ade02  adds r2, r6, #6
 *   0x082ade04  bl #0x829ba58
 *   0x082ade08  cmp r0, #0
 *   0x082ade0a  bne #0x82adde0
 *   0x082ade0c  mov r0, r5
 *   0x082ade0e  bl #0x8309150
 *   0x082ade12  movs r0, #1
 *   0x082ade14  b #0x82add74
 *   0x082adf80  push {r0, r1, r2, r4, r5, r6, r7, lr}
 *   0x082adf82  mov r6, r0
 *   0x082adf84  ldrh r5, [r0]
 *   0x082adf86  movs r1, #1
 *   0x082adf88  movw r0, #0xfdc2
 *   0x082adf8c  bl #0x82abdb2
 *   0x082adf90  mov r7, r0
 *   0x082adf92  cmp r0, #0
 *   0x082adf94  beq #0x82ae05a
 *   0x082adf96  ldr r4, [pc, #0xc8]
 *   0x082adf98  ldr r1, [pc, #0xc8]
 *   0x082adf9a  movw r3, #0x101c
 *   0x082adf9e  movw r2, #0x102f
 *   0x082adfa2  ldr r3, [r4, r3]
 *   0x082adfa4  ldrb r2, [r4, r2]
 *   0x082adfa6  ldrh r3, [r3, #6]
 *   0x082adfa8  str r2, [sp]
 *   0x082adfaa  add r5, r6
 *   0x082adfac  movs r2, #2
 *   0x082adfae  movs r0, #1
 *   0x082adfb0  bl #0x81fd344
 *   0x082adfb4  ldrb r2, [r5, #6]
 *   0x082adfb6  ldr r1, [pc, #0xb0]
 *   0x082adfb8  ldr r0, [pc, #0xb0]
 *   0x082adfba  ubfx r3, r2, #6, #1
 *   0x082adfbe  strb r3, [r1]
 *   0x082adfc0  ldr r1, [pc, #0xac]
 *   0x082adfc2  ubfx r2, r2, #5, #1
 *   0x082adfc6  strb r2, [r1]
 *   0x082adfc8  movs r1, #0
 *   0x082adfca  strb r1, [r0]
 *   0x082adfcc  ldr r0, [pc, #0xa4]
 *   0x082adfce  strh r1, [r0]
 *   0x082adfd0  ldr r0, [pc, #0xa4]
 *   0x082adfd2  strh r1, [r0]
 *   0x082adfd4  mov.w r1, #-1
 *   0x082adfd8  str.w r1, [r4, #0x228]
 *   0x082adfdc  ldrb r1, [r5, #6]
 *   0x082adfde  ldr r0, [pc, #0x9c]
 *   0x082adfe0  ands r1, r1, #0x10
 *   0x082adfe4  ittte ne
 *   0x082adfe6  movs r1, #1
 *   0x082adfe8  strb r1, [r0]
 *   0x082adfea  ldr r1, [pc, #0x94]
 *   0x082adfec  strb r1, [r0]
 *   0x082adfee  itttt ne
 *   0x082adff0  ldr.w r1, [r1, #0x104]
 *   0x082adff4  add.w r1, r1, #0xc80
 *   0x082adff8  bic r1, r1, #0xf0000000
 *   0x082adffc  str.w r1, [r4, #0x228]
 *   0x082ae000  ldrb r1, [r0]
 *   0x082ae002  movs r0, #0
 *   0x082ae004  strd r2, r1, [sp]
 *   0x082ae008  ldr r1, [pc, #0x78]
 *   0x082ae00a  movs r2, #3
 *   0x082ae00c  bl #0x81fd344
 *   0x082ae010  bl #0x82ade88
 *   0x082ae014  movw r3, #0x102f
 *   0x082ae018  ldrb r2, [r5, #5]
 *   0x082ae01a  strb r2, [r4, r3]
 *   0x082ae01c  movw r3, #0x1039
 *   0x082ae020  ldrh.w r2, [r5, #3]
 *   0x082ae024  strh r2, [r4, r3]
 *   0x082ae026  movw r3, #0x101c
 *   0x082ae02a  movs r5, #0
 *   0x082ae02c  ldr r2, [r4, r3]
 *   0x082ae02e  strh r5, [r2, #4]
 *   0x082ae030  ldr r3, [r4, r3]
 *   0x082ae032  strh r5, [r3, #6]
 *   0x082ae034  bl #0x82d5760
 *   0x082ae038  bl #0x81d9c68
 *   0x082ae03c  bl #0x82d57f4
 *   0x082ae040  bl #0x81d9c58
 *   0x082ae044  bl #0x82d5804
 *   0x082ae048  mov r0, r6
 *   0x082ae04a  bl #0x8309150
 *   0x082ae04e  mov r0, r7
 *   0x082ae050  bl #0x82abc2c
 *   0x082ae054  mov r0, r5
 *   0x082ae056  add sp, #0xc
 *   0x082ae058  pop {r4, r5, r6, r7, pc}
 *   0x082ae05a  movs r0, #1
 *   0x082ae05c  b #0x82ae056
 *   0x082ae088  push {r4, r5, r6, lr}
 *   0x082ae08a  ldrh r3, [r0]
 *   0x082ae08c  add r3, r0
 *   0x082ae08e  mov r5, r0
 *   0x082ae090  ldrh.w r0, [r3, #3]
 *   0x082ae094  bl #0x82d0d34
 *   0x082ae098  movs r1, #1
 *   0x082ae09a  mov r6, r0
 *   0x082ae09c  movw r0, #0xfdc4
 *   0x082ae0a0  bl #0x82abdb2
 *   0x082ae0a4  mov r4, r0
 *   0x082ae0a6  cbz r0, #0x82ae0e2
 *   0x082ae0a8  cbnz r6, #0x82ae0c2
 *   0x082ae0aa  ldrh r3, [r0]
 *   0x082ae0ac  add r3, r0
 *   0x082ae0ae  movs r2, #0xc
 *   0x082ae0b0  strb r2, [r3, #5]
 *   0x082ae0b2  mov r0, r5
 *   0x082ae0b4  bl #0x8309150
 *   0x082ae0b8  mov r0, r4
 *   0x082ae0ba  bl #0x82abc2c
 *   0x082ae0be  movs r0, #0
 *   0x082ae0c0  pop {r4, r5, r6, pc}
 *   0x082ae0c2  ldr r3, [pc, #0x24]
 *   0x082ae0c4  ldrb r2, [r3]
 *   0x082ae0c6  cmp r2, #0
 *   0x082ae0c8  bne #0x82ae0b2
 *   0x082ae0ca  mov r0, r2
 *   0x082ae0cc  ldr r1, [pc, #0x1c]
 *   0x082ae0ce  bl #0x81fd344
 *   0x082ae0d2  ldr r2, [pc, #0x1c]
 *   0x082ae0d4  movs r3, #1
 *   0x082ae0d6  strb r3, [r2]
 *   0x082ae0d8  ldr r2, [pc, #0x18]
 *   0x082ae0da  strb r3, [r2]
 *   0x082ae0dc  bl #0x82d57d4
 *   0x082ae0e0  b #0x82ae0b2
 *   0x082ae0e2  movs r0, #1
 *   0x082ae0e4  b #0x82ae0c0
 *   0x082ae0f8  push {r3, r4, r5, lr}
 *   0x082ae0fa  movs r1, #1
 *   0x082ae0fc  mov r5, r0
 *   0x082ae0fe  movw r0, #0xfdc6
 *   0x082ae102  bl #0x82abdb2
 *   0x082ae106  mov r4, r0
 *   0x082ae108  cbz r0, #0x82ae11a
 *   0x082ae10a  mov r0, r5
 *   0x082ae10c  bl #0x8309150
 *   0x082ae110  mov r0, r4
 *   0x082ae112  bl #0x82abc2c
 *   0x082ae116  movs r0, #0
 *   0x082ae118  pop {r3, r4, r5, pc}
 *   0x082ae11a  movs r0, #1
 *   0x082ae11c  b #0x82ae118
 *   0x082ae120  push.w {r0, r1, r2, r4, r5, r6, r7, r8, sb, sl, fp, lr}
 *   0x082ae124  mov r4, r0
 *   0x082ae126  ldrh r5, [r0]
 *   0x082ae128  movs r1, #1
 *   0x082ae12a  movw r0, #0xfdc7
 *   0x082ae12e  bl #0x82abdb2
 *   0x082ae132  mov r7, r0
 *   0x082ae134  cmp r0, #0
 *   0x082ae136  beq #0x82ae1ce
 *   0x082ae138  add r5, r4
 *   0x082ae13a  ldr r1, [pc, #0x98]
 *   0x082ae13c  ldrh.w r3, [r5, #3]
 *   0x082ae140  ldr.w sl, [pc, #0x98]
 *   0x082ae144  ldr.w fp, [pc, #0x98]
 *   0x082ae148  movs r2, #1
 *   0x082ae14a  movs r0, #0
 *   0x082ae14c  bl #0x81fd344
 *   0x082ae150  mov.w r8, #0
 *   0x082ae154  ldrh.w r2, [r5, #3]
 *   0x082ae158  uxtb.w r6, r8
 *   0x082ae15c  cmp r6, r2
 *   0x082ae15e  blo #0x82ae174
 *   0x082ae160  mov r0, r4
 *   0x082ae162  bl #0x8309150
 *   0x082ae166  mov r0, r7
 *   0x082ae168  bl #0x82abc2c
 *   0x082ae16c  movs r0, #0
 *   0x082ae16e  add sp, #0xc
 *   0x082ae170  pop.w {r4, r5, r6, r7, r8, sb, sl, fp, pc}
 *   0x082ae174  add.w r1, r5, r6, lsl #3
 *   0x082ae178  addw r2, r6, #0x56a
 *   0x082ae17c  add.w r2, sl, r2, lsl #2
 *   0x082ae180  ldr.w r3, [r1, #5]
 *   0x082ae184  str r3, [r2, #4]
 *   0x082ae186  addw sb, r6, #0x56e
 *   0x082ae18a  add.w r2, sl, sb, lsl #2
 *   0x082ae18e  ldr.w r1, [r1, #9]
 *   0x082ae192  str r1, [r2, #4]
 *   0x082ae194  cbz r3, #0x82ae1aa
 *   0x082ae196  ldr r2, [r3, #0x14]
 *   0x082ae198  str r2, [sp, #4]
 *   0x082ae19a  ldr r3, [r3]
 *   0x082ae19c  str r3, [sp]
 *   0x082ae19e  movs r2, #3
 *   0x082ae1a0  mov r3, r6
 *   0x082ae1a2  mov r1, fp
 *   0x082ae1a4  movs r0, #0
 *   0x082ae1a6  bl #0x81fd344
 *   0x082ae1aa  add.w sb, sl, sb, lsl #2
 *   0x082ae1ae  ldr.w r3, [sb, #4]
 *   0x082ae1b2  cbz r3, #0x82ae1c8
 *   0x082ae1b4  ldr r2, [r3, #0x14]
 *   0x082ae1b6  str r2, [sp, #4]
 *   0x082ae1b8  ldr r3, [r3]
 *   0x082ae1ba  str r3, [sp]
 *   0x082ae1bc  ldr r1, [pc, #0x18]
 *   0x082ae1be  mov r3, r6
 *   0x082ae1c0  movs r2, #3
 *   0x082ae1c2  movs r0, #0
 *   0x082ae1c4  bl #0x81fd344
 *   0x082ae1c8  add.w r8, r8, #1
 *   0x082ae1cc  b #0x82ae154
 *   0x082ae1ce  movs r0, #1
 *   0x082ae1d0  b #0x82ae16e
 *   0x082ae1e4  push {r4, r5, r6, lr}
 *   0x082ae1e6  movs r1, #1
 *   0x082ae1e8  ldrh r6, [r0]
 *   0x082ae1ea  mov r4, r0
 *   0x082ae1ec  movw r0, #0xfdcc
 *   0x082ae1f0  bl #0x82abdb2
 *   0x082ae1f4  mov r5, r0
 *   0x082ae1f6  cbz r0, #0x82ae21a
 *   0x082ae1f8  add r6, r4
 *   0x082ae1fa  ldr r2, [pc, #0x24]
 *   0x082ae1fc  ldrb r3, [r6, #3]
 *   0x082ae1fe  strb r3, [r2]
 *   0x082ae200  ldr r1, [pc, #0x20]
 *   0x082ae202  movs r2, #1
 *   0x082ae204  movs r0, #0
 *   0x082ae206  bl #0x81fd344
 *   0x082ae20a  mov r0, r4
 *   0x082ae20c  bl #0x8309150
 *   0x082ae210  mov r0, r5
 *   0x082ae212  bl #0x82abc2c
 *   0x082ae216  movs r0, #0
 *   0x082ae218  pop {r4, r5, r6, pc}
 *   0x082ae21a  movs r0, #1
 *   0x082ae21c  b #0x82ae218
 *   0x082ae228  push {r0, r1, r2, r4, r5, r6, r7, lr}
 *   0x082ae22a  mov r6, r0
 *   0x082ae22c  ldrh r4, [r0]
 *   0x082ae22e  movs r1, #1
 *   0x082ae230  movw r0, #0xfdce
 *   0x082ae234  bl #0x82abdb2
 *   0x082ae238  mov r5, r0
 *   0x082ae23a  cbz r0, #0x82ae29a
 *   0x082ae23c  add r4, r6
 *   0x082ae23e  ldrh r7, [r0]
 *   0x082ae240  ldrb r3, [r4, #5]
 *   0x082ae242  str r3, [sp, #4]
 *   0x082ae244  ldrb r3, [r4, #6]
 *   0x082ae246  str r3, [sp]
 *   0x082ae248  ldrh.w r3, [r4, #3]
 *   0x082ae24c  ldr r1, [pc, #0x50]
 *   0x082ae24e  movs r2, #3
 *   0x082ae250  movs r0, #0
 *   0x082ae252  bl #0x81fd344
 *   0x082ae256  ldrh.w r0, [r4, #3]
 *   0x082ae25a  bl #0x82d0d34
 *   0x082ae25e  mov r3, r0
 *   0x082ae260  cbnz r0, #0x82ae27a
 *   0x082ae262  add r7, r5
 *   0x082ae264  movs r3, #2
 *   0x082ae266  strb r3, [r7, #5]
 *   0x082ae268  mov r0, r6
 *   0x082ae26a  bl #0x8309150
 *   0x082ae26e  mov r0, r5
 *   0x082ae270  bl #0x82abc2c
 *   0x082ae274  movs r0, #0
 *   0x082ae276  add sp, #0xc
 *   0x082ae278  pop {r4, r5, r6, r7, pc}
 *   0x082ae27a  ldrb.w r2, [r0, #0x1ac]
 *   0x082ae27e  cmp r2, #0
 *   0x082ae280  beq #0x82ae268
 *   0x082ae282  ldrb.w r2, [r0, #0x1af]
 *   0x082ae286  ldrb r0, [r4, #6]
 *   0x082ae288  ldrb r1, [r4, #5]
 *   0x082ae28a  cbz r0, #0x82ae294
 *   0x082ae28c  orrs r2, r1
 *   0x082ae28e  strb.w r2, [r3, #0x1af]
 *   0x082ae292  b #0x82ae268
 *   0x082ae294  bic.w r2, r2, r1
 *   0x082ae298  b #0x82ae28e
 *   0x082ae29a  movs r0, #1
 *   0x082ae29c  b #0x82ae276
 *   0x082ae368  push {r0, r1, r2, r4, r5, r6, r7, lr}
 *   0x082ae36a  mov r5, r0
 *   0x082ae36c  ldrh r7, [r0]
 *   0x082ae36e  movs r1, #1
 *   0x082ae370  movw r0, #0xfe23
 *   0x082ae374  bl #0x82abdb2
 *   0x082ae378  mov r6, r0
 *   0x082ae37a  cbz r0, #0x82ae3b6
 *   0x082ae37c  ldr r4, [pc, #0x3c]
 *   0x082ae37e  ldrb r3, [r4]
 *   0x082ae380  add r7, r5
 *   0x082ae382  cbz r3, #0x82ae390
 *   0x082ae384  movs r3, #1
 *   0x082ae386  strb r3, [r4, #3]
 *   0x082ae388  ldrb r0, [r7, #3]
 *   0x082ae38a  strb r0, [r4, #4]
 *   0x082ae38c  bl #0x82ae2a4
 *   0x082ae390  ldrb r3, [r4]
 *   0x082ae392  str r3, [sp, #4]
 *   0x082ae394  ldrb r3, [r4, #1]
 *   0x082ae396  str r3, [sp]
 *   0x082ae398  ldrb r3, [r7, #3]
 *   0x082ae39a  ldr r1, [pc, #0x24]
 *   0x082ae39c  movs r2, #3
 *   0x082ae39e  movs r0, #0
 *   0x082ae3a0  bl #0x81fd344
 *   0x082ae3a4  mov r0, r5
 *   0x082ae3a6  bl #0x8309150
 *   0x082ae3aa  mov r0, r6
 *   0x082ae3ac  bl #0x82abc2c
 *   0x082ae3b0  movs r0, #0
 *   0x082ae3b2  add sp, #0xc
 *   0x082ae3b4  pop {r4, r5, r6, r7, pc}
 *   0x082ae3b6  movs r0, #1
 *   0x082ae3b8  b #0x82ae3b2
 * Proof decides: this file converts nothing until the ae2_probe
 * ladder records C-byte or C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081d9c58(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081d9c68(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081df5cc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fd28a(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fd344(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08267dd4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08299e80(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0829acc0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0829b58a(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0829b5b2(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0829b5d8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0829b870(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0829b8ca(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0829b8f4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0829b988(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0829ba58(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0829ba9c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0829bb70(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0829d4fc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0829db88(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082abc2c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082abdb2(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082ac82c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082ade88(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082ae2a4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082af5d8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082af910(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d0ab0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d0d34(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d0d90(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d0ff4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d1064(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d2fdc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d487c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d4914(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d4994(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d49f8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d5760(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d57d4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d57f4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d5804(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083056a8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309150(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309bb0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309c10(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309de0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0830a130(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t fn_082ac164(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082ac164;
L082ac164:
    *(uint32_t *)(_frame + 1008) = r3;
    *(uint32_t *)(_frame + 1012) = r4;
    *(uint32_t *)(_frame + 1016) = r5;
    *(uint32_t *)(_frame + 1020) = lr_;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = r0;
    r1 = 0x0605B0B0u;
    r0 = r2;
    r0 = ext_081fd344(r0, r1, r2, r3);
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4));
    r1 = 0x0605B087u;
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + r3));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + r3));
    r2 = (r2 & 0x000003C0u);
    r3 = (r3 & 0x0000003Fu);
    r5 = (r3 | r2);
    r3 = r5;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fd344(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r5) - (0x0000007Au);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x0000007Au)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082ac314;
L082ac196:
    if ((!fZ && (fN == fV))) goto L082ac2b4;
L082ac19a:
    { int64_t _d = (int64_t)(r5) - (0x0000001Au);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x0000001Au)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fZ && (fN == fV))) goto L082ac29c;
L082ac19e:
    { int64_t _d = (int64_t)(r5) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000000u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082ac228;
L082ac1a2:
    r0 = r4;
    r3 = *(uint32_t *)(_frame + 1008);
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    lr_ = *(uint32_t *)(_frame + 1020);
    return r0;
L082ac1ac:
    r5 = r5 - 0x000001BAu;
    { int64_t _d = (int64_t)(r5) - (0x0000001Au);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x0000001Au)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L082ac1a2;
L082ac1b4:
    r3 = 0x082ac1bcu;
    switch (r5) {
    case 0: goto L082ac382;
    case 1: goto L082ac1a2;
    case 2: goto L082ac1a2;
    case 3: goto L082ac1a2;
    case 4: goto L082ac1a2;
    case 5: goto L082ac1a2;
    case 6: goto L082ac1a2;
    case 7: goto L082ac332;
    case 8: goto L082ac33c;
    case 9: goto L082ac1a2;
    case 10: goto L082ac346;
    case 11: goto L082ac350;
    case 12: goto L082ac35a;
    case 13: goto L082ac364;
    case 14: goto L082ac1a2;
    case 15: goto L082ac1a2;
    case 16: goto L082ac1a2;
    case 17: goto L082ac1a2;
    case 18: goto L082ac36e;
    case 19: goto L082ac1a2;
    case 20: goto L082ac378;
    case 21: goto L082ac1a2;
    case 22: goto L082ac1a2;
    case 23: goto L082ac1a2;
    case 24: goto L082ac38c;
    case 25: goto L082ac396;
    case 26: goto L082ac3aa;
    default: return r0; }
L082ac228:
    { int64_t _d = (int64_t)(r5) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000001u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    { int64_t _d = (int64_t)(r5) - (0x00000019u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000019u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L082ac1a2;
L082ac22e:
    r3 = 0x082ac234u;
    switch (r5) {
    case 0: goto L082ac3be;
    case 1: goto L082ac3c8;
    case 2: goto L082ac3d2;
    case 3: goto L082ac3dc;
    case 4: goto L082ac3e6;
    case 5: goto L082ac3f0;
    case 6: goto L082ac3fa;
    case 7: goto L082ac404;
    case 8: goto L082ac40e;
    case 9: goto L082ac418;
    case 10: goto L082ac1a2;
    case 11: goto L082ac1a2;
    case 12: goto L082ac3b4;
    case 13: goto L082ac1a2;
    case 14: goto L082ac1a2;
    case 15: goto L082ac1a2;
    case 16: goto L082ac1a2;
    case 17: goto L082ac1a2;
    case 18: goto L082ac1a2;
    case 19: goto L082ac1a2;
    case 20: goto L082ac1a2;
    case 21: goto L082ac1a2;
    case 22: goto L082ac2f6;
    case 23: goto L082ac1a2;
    case 24: goto L082ac1a2;
    case 25: goto L082ac3a0;
    default: return r0; }
L082ac29c:
    { int64_t _d = (int64_t)(r5) - (0x00000066u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000066u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082ac300;
L082ac2a0:
    { int64_t _d = (int64_t)(r5) - (0x00000079u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000079u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082ac30a;
L082ac2a4:
    { int64_t _d = (int64_t)(r5) - (0x00000061u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000061u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082ac1a2;
L082ac2aa:
    r0 = r4;
    r3 = *(uint32_t *)(_frame + 1008);
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    lr_ = *(uint32_t *)(_frame + 1020);
    goto L082ad304;
L082ac2b4:
    { int64_t _d = (int64_t)(r5) - (0x000001D4u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x000001D4u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fZ && (fN == fV))) goto L082ac2e2;
L082ac2ba:
    { int64_t _d = (int64_t)(r5) - (0x000001BAu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x000001BAu)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fN == fV)) goto L082ac1ac;
L082ac2c2:
    { int64_t _d = (int64_t)(r5) - (0x0000017Au);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x0000017Au)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082ac31e;
L082ac2c8:
    { int64_t _d = (int64_t)(r5) - (0x00000180u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000180u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082ac328;
L082ac2ce:
    r3 = 0x0179u;
    { int64_t _d = (int64_t)(r5) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (r3)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082ac1a2;
L082ac2d8:
    r0 = r4;
    r3 = *(uint32_t *)(_frame + 1008);
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    lr_ = *(uint32_t *)(_frame + 1020);
    goto L082ad898;
L082ac2e2:
    r3 = 0x0223u;
    { int64_t _d = (int64_t)(r5) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (r3)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082ac1a2;
L082ac2ec:
    r0 = r4;
    r3 = *(uint32_t *)(_frame + 1008);
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    lr_ = *(uint32_t *)(_frame + 1020);
    goto L082ae368;
L082ac2f6:
    r0 = r4;
    r3 = *(uint32_t *)(_frame + 1008);
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    lr_ = *(uint32_t *)(_frame + 1020);
    goto L082ad2dc;
L082ac300:
    r0 = r4;
    r3 = *(uint32_t *)(_frame + 1008);
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    lr_ = *(uint32_t *)(_frame + 1020);
    goto L082ad460;
L082ac30a:
    r0 = r4;
    r3 = *(uint32_t *)(_frame + 1008);
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    lr_ = *(uint32_t *)(_frame + 1020);
    goto L082ad514;
L082ac314:
    r0 = r4;
    r3 = *(uint32_t *)(_frame + 1008);
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    lr_ = *(uint32_t *)(_frame + 1020);
    goto L082ad84c;
L082ac31e:
    r0 = r4;
    r3 = *(uint32_t *)(_frame + 1008);
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    lr_ = *(uint32_t *)(_frame + 1020);
    goto L082ad8e4;
L082ac328:
    r0 = r4;
    r3 = *(uint32_t *)(_frame + 1008);
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    lr_ = *(uint32_t *)(_frame + 1020);
    goto L082ad94c;
L082ac332:
    r0 = r4;
    r3 = *(uint32_t *)(_frame + 1008);
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    lr_ = *(uint32_t *)(_frame + 1020);
    goto L082add34;
L082ac33c:
    r0 = r4;
    r3 = *(uint32_t *)(_frame + 1008);
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    lr_ = *(uint32_t *)(_frame + 1020);
    goto L082adf80;
L082ac346:
    r0 = r4;
    r3 = *(uint32_t *)(_frame + 1008);
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    lr_ = *(uint32_t *)(_frame + 1020);
    goto L082ae088;
L082ac350:
    r0 = r4;
    r3 = *(uint32_t *)(_frame + 1008);
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    lr_ = *(uint32_t *)(_frame + 1020);
    goto L082adbe8;
L082ac35a:
    r0 = r4;
    r3 = *(uint32_t *)(_frame + 1008);
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    lr_ = *(uint32_t *)(_frame + 1020);
    goto L082ae0f8;
L082ac364:
    r0 = r4;
    r3 = *(uint32_t *)(_frame + 1008);
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    lr_ = *(uint32_t *)(_frame + 1020);
    goto L082ae120;
L082ac36e:
    r0 = r4;
    r3 = *(uint32_t *)(_frame + 1008);
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    lr_ = *(uint32_t *)(_frame + 1020);
    goto L082ae1e4;
L082ac378:
    r0 = r4;
    r3 = *(uint32_t *)(_frame + 1008);
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    lr_ = *(uint32_t *)(_frame + 1020);
    goto L082ae228;
L082ac382:
    r0 = r4;
    r3 = *(uint32_t *)(_frame + 1008);
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    lr_ = *(uint32_t *)(_frame + 1020);
    goto L082accb0;
L082ac38c:
    r0 = r4;
    r3 = *(uint32_t *)(_frame + 1008);
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    lr_ = *(uint32_t *)(_frame + 1020);
    goto L082ace2c;
L082ac396:
    r0 = r4;
    r3 = *(uint32_t *)(_frame + 1008);
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    lr_ = *(uint32_t *)(_frame + 1020);
    goto L082ace90;
L082ac3a0:
    r0 = r4;
    r3 = *(uint32_t *)(_frame + 1008);
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    lr_ = *(uint32_t *)(_frame + 1020);
    goto L082acef0;
L082ac3aa:
    r0 = r4;
    r3 = *(uint32_t *)(_frame + 1008);
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    lr_ = *(uint32_t *)(_frame + 1020);
    goto L082acc3c;
L082ac3b4:
    r0 = r4;
    r3 = *(uint32_t *)(_frame + 1008);
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    lr_ = *(uint32_t *)(_frame + 1020);
    return r0;
L082ac3be:
    r0 = r4;
    r3 = *(uint32_t *)(_frame + 1008);
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    lr_ = *(uint32_t *)(_frame + 1020);
    goto L082ac500;
L082ac3c8:
    r0 = r4;
    r3 = *(uint32_t *)(_frame + 1008);
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    lr_ = *(uint32_t *)(_frame + 1020);
    goto L082ac5a0;
L082ac3d2:
    r0 = r4;
    r3 = *(uint32_t *)(_frame + 1008);
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    lr_ = *(uint32_t *)(_frame + 1020);
    goto L082ac5fc;
L082ac3dc:
    r0 = r4;
    r3 = *(uint32_t *)(_frame + 1008);
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    lr_ = *(uint32_t *)(_frame + 1020);
    goto L082ac630;
L082ac3e6:
    r0 = r4;
    r3 = *(uint32_t *)(_frame + 1008);
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    lr_ = *(uint32_t *)(_frame + 1020);
    goto L082ac664;
L082ac3f0:
    r0 = r4;
    r3 = *(uint32_t *)(_frame + 1008);
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    lr_ = *(uint32_t *)(_frame + 1020);
    goto L082ac75c;
L082ac3fa:
    r0 = r4;
    r3 = *(uint32_t *)(_frame + 1008);
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    lr_ = *(uint32_t *)(_frame + 1020);
    goto L082ac798;
L082ac404:
    r0 = r4;
    r3 = *(uint32_t *)(_frame + 1008);
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    lr_ = *(uint32_t *)(_frame + 1020);
    goto L082ac7f4;
L082ac40e:
    r0 = r4;
    r3 = *(uint32_t *)(_frame + 1008);
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    lr_ = *(uint32_t *)(_frame + 1020);
    goto L082ac830;
L082ac418:
    r0 = r4;
    r3 = *(uint32_t *)(_frame + 1008);
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    lr_ = *(uint32_t *)(_frame + 1020);
    goto L082ac868;
L082ac500:
    *(uint32_t *)(_frame + 992) = r4;
    *(uint32_t *)(_frame + 996) = r5;
    *(uint32_t *)(_frame + 1000) = r6;
    *(uint32_t *)(_frame + 1004) = r7;
    *(uint32_t *)(_frame + 1008) = r8;
    *(uint32_t *)(_frame + 1012) = r9;
    *(uint32_t *)(_frame + 1016) = r10;
    *(uint32_t *)(_frame + 1020) = lr_;
    r1 = 0x00000005u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0));
    r6 = r0;
    r0 = 0xFC01u;
    r0 = ext_082abdb2(r0, r1, r2, r3);
    r5 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082ac59c;
L082ac518:
    { uint64_t _s = (uint64_t)(r6) + (r4);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r6) ^ _res) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    r7 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 3));
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 7));
    r7 = r7 + r0;
    r3 = __builtin_bswap32(r3);
    if (r2 == 0) goto L082ac57c;
L082ac528:
    r4 = r3 & 0xFFFFu;
    r0 = r4;
    r0 = ext_0830a130(r0, r1, r2, r3);
    r10 = r0;
    r0 = r4;
    r0 = ext_0830a130(r0, r1, r2, r3);
    r9 = r0;
    r0 = r4;
    r0 = ext_0830a130(r0, r1, r2, r3);
    r8 = r0;
    r0 = r4;
    r0 = ext_0830a130(r0, r1, r2, r3);
    r9 = r9 << (0x00000008u & 0xFFu);
    r2 = sh_lsr(r0, 0x00000018u);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r3 = (r2 | sh_lsl(r10, 24u));
    r9 = (r9 & 0x00FF0000u);
    r8 = r8 >> (0x00000008u & 0xFFu);
    r3 = (r3 | r9);
    r8 = (r8 & 0x0000FF00u);
    r3 = (r3 | r8);
L082ac566:
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 6)) = (uint32_t)r3;
    r0 = r6;
    r0 = ext_08309150(r0, r1, r2, r3);
    r0 = r5;
    r0 = ext_082abc2c(r0, r1, r2, r3);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082ac578:
    r4 = *(uint32_t *)(_frame + 992);
    r5 = *(uint32_t *)(_frame + 996);
    r6 = *(uint32_t *)(_frame + 1000);
    r7 = *(uint32_t *)(_frame + 1004);
    r8 = *(uint32_t *)(_frame + 1008);
    r9 = *(uint32_t *)(_frame + 1012);
    r10 = *(uint32_t *)(_frame + 1016);
    return r0;
L082ac57c:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    r1 = sh_lsl(r1, 0x00000008u);
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r3 = sh_lsr(r3, 0x00000018u);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r3 = (r3 | sh_lsl(r0, 24u));
    r1 = (r1 & 0x00FF0000u);
    r2 = sh_lsr(r2, 0x00000008u);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r3 = (r3 | r1);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = (r2 & 0x0000FF00u);
    r3 = (r3 | r2);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082ac566;
L082ac59c:
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082ac578;
L082ac5a0:
    *(uint32_t *)(_frame + 1000) = r3;
    *(uint32_t *)(_frame + 1004) = r4;
    *(uint32_t *)(_frame + 1008) = r5;
    *(uint32_t *)(_frame + 1012) = r6;
    *(uint32_t *)(_frame + 1016) = r7;
    *(uint32_t *)(_frame + 1020) = lr_;
    r1 = 0x00000009u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0));
    r7 = r0;
    r0 = 0xFC02u;
    r0 = ext_082abdb2(r0, r1, r2, r3);
    r5 = r0;
    if (r0 == 0) goto L082ac5f6;
L082ac5b4:
    r4 = r4 + r7;
    r6 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0));
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 7));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 11));
    r6 = r6 + r0;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 3));
    r1 = __builtin_bswap32(r1);
    r0 = __builtin_bswap32(r0);
    if (r3 == 0) goto L082ac5f2;
L082ac5ca:
    r1 = r1 & 0xFFu;
    r0 = r0 & 0xFFFFu;
    r0 = ext_08309c10(r0, r1, r2, r3);
L082ac5d2:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 3));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 6)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 7));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 10)) = (uint32_t)r3;
    r0 = r7;
    r0 = ext_08309150(r0, r1, r2, r3);
    r0 = r5;
    r0 = ext_082abc2c(r0, r1, r2, r3);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082ac5f0:
    r3 = *(uint32_t *)(_frame + 1000);
    r4 = *(uint32_t *)(_frame + 1004);
    r5 = *(uint32_t *)(_frame + 1008);
    r6 = *(uint32_t *)(_frame + 1012);
    r7 = *(uint32_t *)(_frame + 1016);
    return r0;
L082ac5f2:
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0)) = (uint32_t)r1;
    goto L082ac5d2;
L082ac5f6:
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082ac5f0;
L082ac5fc:
    *(uint32_t *)(_frame + 1008) = r3;
    *(uint32_t *)(_frame + 1012) = r4;
    *(uint32_t *)(_frame + 1016) = r5;
    *(uint32_t *)(_frame + 1020) = lr_;
    r1 = 0x00000002u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = r0;
    r0 = 0xFC03u;
    r0 = ext_082abdb2(r0, r1, r2, r3);
    r4 = r0;
    if (r0 == 0) goto L082ac628;
L082ac60e:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0));
    r2 = 0x14208AE4u;
    r3 = r3 + r0;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 6)) = (uint8_t)r2;
    r0 = r5;
    r0 = ext_08309150(r0, r1, r2, r3);
    r0 = r4;
    r0 = ext_082abc2c(r0, r1, r2, r3);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082ac626:
    r3 = *(uint32_t *)(_frame + 1008);
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    return r0;
L082ac628:
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082ac626;
L082ac630:
    *(uint32_t *)(_frame + 1008) = r4;
    *(uint32_t *)(_frame + 1012) = r5;
    *(uint32_t *)(_frame + 1016) = r6;
    *(uint32_t *)(_frame + 1020) = lr_;
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0));
    r4 = r0;
    r0 = 0xFC04u;
    r0 = ext_082abdb2(r0, r1, r2, r3);
    r5 = r0;
    if (r0 == 0) goto L082ac65c;
L082ac644:
    r6 = r6 + r4;
    r3 = 0x14242F66u;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 3));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3)) = (uint8_t)r2;
    r0 = r4;
    r0 = ext_08309150(r0, r1, r2, r3);
    r0 = r5;
    r0 = ext_082abc2c(r0, r1, r2, r3);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082ac65a:
    r4 = *(uint32_t *)(_frame + 1008);
    r5 = *(uint32_t *)(_frame + 1012);
    r6 = *(uint32_t *)(_frame + 1016);
    return r0;
L082ac65c:
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082ac65a;
L082ac664:
    *(uint32_t *)(_frame + 992) = r3;
    *(uint32_t *)(_frame + 996) = r4;
    *(uint32_t *)(_frame + 1000) = r5;
    *(uint32_t *)(_frame + 1004) = r6;
    *(uint32_t *)(_frame + 1008) = r7;
    *(uint32_t *)(_frame + 1012) = r8;
    *(uint32_t *)(_frame + 1016) = r9;
    *(uint32_t *)(_frame + 1020) = lr_;
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0));
    r5 = r0;
    r0 = 0xFC05u;
    r0 = ext_082abdb2(r0, r1, r2, r3);
    r8 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082ac74e;
L082ac67c:
    { uint64_t _s = (uint64_t)(r5) + (r4);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r2 = 0x14242F6Eu;
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 3));
    if (r1 != 0) goto L082ac6dc;
L082ac684:
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2)) = (uint16_t)r1;
L082ac686:
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 8));
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 7));
    r7 = 0x14242404u;
    r1 = (r1 | sh_lsl(r0, 8u));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2 + 10)) = (uint16_t)r1;
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 10));
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 9));
    r1 = (r1 | sh_lsl(r0, 8u));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2 + 12)) = (uint16_t)r1;
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 11));
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 12));
    r1 = (r1 | sh_lsl(r0, 8u));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2 + 14)) = (uint16_t)r1;
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 14));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2 + 18)) = (uint16_t)r1;
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 16));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 20)) = (uint8_t)r1;
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 17));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2 + 22)) = (uint16_t)r1;
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 19));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2 + 24)) = (uint16_t)r1;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 13));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 13)) = (uint8_t)r3;
    r6 = 0x00000005u;
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r9 = 0x00000001u;
L082ac6c4:
    { int64_t _d = (int64_t)(r6) - (0x00000008u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000008u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r6 & 0xFFu;
    if (!fZ) goto L082ac70e;
L082ac6ca:
    r0 = r5;
    r0 = ext_08309150(r0, r1, r2, r3);
    r0 = r8;
    r0 = ext_082abc2c(r0, r1, r2, r3);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082ac6d8:
    r3 = *(uint32_t *)(_frame + 992);
    r4 = *(uint32_t *)(_frame + 996);
    r5 = *(uint32_t *)(_frame + 1000);
    r6 = *(uint32_t *)(_frame + 1004);
    r7 = *(uint32_t *)(_frame + 1008);
    r8 = *(uint32_t *)(_frame + 1012);
    r9 = *(uint32_t *)(_frame + 1016);
    return r0;
L082ac6dc:
    { int64_t _d = (int64_t)(r1) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000001u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082ac6f2;
L082ac6e0:
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 4));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 3)) = (uint8_t)r0;
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 5));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 4)) = (uint8_t)r0;
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 6));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2)) = (uint8_t)r1;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 5)) = (uint8_t)r0;
L082ac6ee:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 2)) = (uint8_t)r1;
    goto L082ac686;
L082ac6f2:
    { int64_t _d = (int64_t)(r1) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000002u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082ac686;
L082ac6f6:
    r0 = (uint32_t)(int32_t)(*(volatile int8_t *)(((uint8_t *)(uintptr_t)r3 + 4)));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 6)) = (uint8_t)r0;
    r0 = (uint32_t)(int32_t)(*(volatile int8_t *)(((uint8_t *)(uintptr_t)r3 + 5)));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 7)) = (uint8_t)r0;
    r0 = (uint32_t)(int32_t)(*(volatile int8_t *)(((uint8_t *)(uintptr_t)r3 + 6)));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 8)) = (uint8_t)r0;
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 1)) = (uint8_t)r1;
    goto L082ac6ee;
L082ac70e:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 4));
    r3 = r9 << (r6 & 0xFFu);
    _res = (r3 & r2);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082ac74a;
L082ac718:
    r0 = ext_082d0ab0(r0, r1, r2, r3);
    r4 = r0;
    if (r0 == 0) goto L082ac74a;
L082ac720:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 13));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 80)) = (uint8_t)r3;
    r0 = ext_082af910(r0, r1, r2, r3);
    if (r0 == 0) goto L082ac74a;
L082ac72c:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 5));
    if (r3 != 0) goto L082ac74a;
L082ac730:
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 76));
    if (r0 != 0) goto L082ac74a;
L082ac736:
    r0 = ext_082af5d8(r0, r1, r2, r3);
    r2 = r0;
    if (r0 == 0) goto L082ac74a;
L082ac73e:
    r1 = 0x00000003u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r4;
    r0 = ext_082d0d90(r0, r1, r2, r3);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 76)) = (uint8_t)r9;
L082ac74a:
    { uint64_t _s = (uint64_t)(r6) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r6) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
    goto L082ac6c4;
L082ac74e:
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082ac6d8;
L082ac75c:
    *(uint32_t *)(_frame + 1008) = r4;
    *(uint32_t *)(_frame + 1012) = r5;
    *(uint32_t *)(_frame + 1016) = r6;
    *(uint32_t *)(_frame + 1020) = lr_;
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0));
    r4 = r0;
    r0 = 0xFC06u;
    r0 = ext_082abdb2(r0, r1, r2, r3);
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = r0;
    if (r0 == 0) goto L082ac790;
L082ac772:
    r1 = 0x14242F88u;
    { uint64_t _s = (uint64_t)(r4) + (r6);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 4));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + 1)) = (uint8_t)r3;
    r0 = r4;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 5));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + 2)) = (uint8_t)r3;
    r0 = ext_08309150(r0, r1, r2, r3);
    r0 = r5;
    r0 = ext_082abc2c(r0, r1, r2, r3);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082ac78e:
    r4 = *(uint32_t *)(_frame + 1008);
    r5 = *(uint32_t *)(_frame + 1012);
    r6 = *(uint32_t *)(_frame + 1016);
    return r0;
L082ac790:
    r0 = r3;
    goto L082ac78e;
L082ac798:
    *(uint32_t *)(_frame + 1000) = r3;
    *(uint32_t *)(_frame + 1004) = r4;
    *(uint32_t *)(_frame + 1008) = r5;
    *(uint32_t *)(_frame + 1012) = r6;
    *(uint32_t *)(_frame + 1016) = r7;
    *(uint32_t *)(_frame + 1020) = lr_;
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0));
    r5 = r0;
    r0 = 0xFC07u;
    r0 = ext_082abdb2(r0, r1, r2, r3);
    r4 = r0;
    if (r0 == 0) goto L082ac7ec;
L082ac7ac:
    r6 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0));
    r7 = r7 + r5;
    r6 = r6 + r0;
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r7 + 3));
    r0 = ext_082d0d34(r0, r1, r2, r3);
    r2 = 0x142423C4u;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 4));
    r2 = sh_lsl(r2, 0x0000001Eu);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (fN) goto L082ac7d6;
L082ac7c2:
    r3 = 0x00000011u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082ac7c4:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 5)) = (uint8_t)r3;
    r0 = r5;
    r0 = ext_08309150(r0, r1, r2, r3);
L082ac7cc:
    r0 = r4;
    r0 = ext_082abc2c(r0, r1, r2, r3);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082ac7d4:
    r3 = *(uint32_t *)(_frame + 1000);
    r4 = *(uint32_t *)(_frame + 1004);
    r5 = *(uint32_t *)(_frame + 1008);
    r6 = *(uint32_t *)(_frame + 1012);
    r7 = *(uint32_t *)(_frame + 1016);
    return r0;
L082ac7d6:
    if (r0 == 0) goto L082ac7de;
L082ac7d8:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082ac7e2;
L082ac7de:
    r3 = 0x00000002u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082ac7c4;
L082ac7e2:
    r2 = r5;
    r1 = 0x0000001Au;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082d0d90(r0, r1, r2, r3);
    goto L082ac7cc;
L082ac7ec:
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082ac7d4;
L082ac7f4:
    *(uint32_t *)(_frame + 1008) = r4;
    *(uint32_t *)(_frame + 1012) = r5;
    *(uint32_t *)(_frame + 1016) = r6;
    *(uint32_t *)(_frame + 1020) = lr_;
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0));
    r4 = r0;
    r0 = 0xFC08u;
    r0 = ext_082abdb2(r0, r1, r2, r3);
    r5 = r0;
    if (r0 == 0) goto L082ac824;
L082ac808:
    { uint64_t _s = (uint64_t)(r4) + (r6);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r2 = 0x14242F6Bu;
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 4));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 3));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 1)) = (uint8_t)r1;
    r0 = r4;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2)) = (uint8_t)r3;
    r0 = ext_08309150(r0, r1, r2, r3);
    r0 = r5;
    r0 = ext_082abc2c(r0, r1, r2, r3);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082ac822:
    r4 = *(uint32_t *)(_frame + 1008);
    r5 = *(uint32_t *)(_frame + 1012);
    r6 = *(uint32_t *)(_frame + 1016);
    return r0;
L082ac824:
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082ac822;
L082ac830:
    *(uint32_t *)(_frame + 1008) = r3;
    *(uint32_t *)(_frame + 1012) = r4;
    *(uint32_t *)(_frame + 1016) = r5;
    *(uint32_t *)(_frame + 1020) = lr_;
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = r0;
    r0 = 0xFC09u;
    r0 = ext_082abdb2(r0, r1, r2, r3);
    r4 = r0;
    if (r0 == 0) goto L082ac860;
L082ac842:
    r0 = ext_082ac82c(r0, r1, r2, r3);
    r2 = r0;
    if (r0 != 0) goto L082ac850;
L082ac84a:
    r1 = 0x060C5A48u;
    r0 = ext_081fd344(r0, r1, r2, r3);
L082ac850:
    r0 = r5;
    r0 = ext_08309150(r0, r1, r2, r3);
    r0 = r4;
    r0 = ext_082abc2c(r0, r1, r2, r3);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082ac85e:
    r3 = *(uint32_t *)(_frame + 1008);
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    return r0;
L082ac860:
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082ac85e;
L082ac868:
    *(uint32_t *)(_frame + 1016) = r3;
    *(uint32_t *)(_frame + 1020) = lr_;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0));
    r3 = r3 + r0;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 3));
    r3 = 0x142423EAu;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3)) = (uint8_t)r2;
    r0 = ext_08309150(r0, r1, r2, r3);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = *(uint32_t *)(_frame + 1016);
    return r0;
L082acc3c:
    *(uint32_t *)(_frame + 984) = r0;
    *(uint32_t *)(_frame + 988) = r1;
    *(uint32_t *)(_frame + 992) = r4;
    *(uint32_t *)(_frame + 996) = r5;
    *(uint32_t *)(_frame + 1000) = r6;
    *(uint32_t *)(_frame + 1004) = r7;
    *(uint32_t *)(_frame + 1008) = r8;
    *(uint32_t *)(_frame + 1012) = r9;
    *(uint32_t *)(_frame + 1016) = r10;
    *(uint32_t *)(_frame + 1020) = lr_;
    r6 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0));
    r7 = 0x14242E38u;
    r10 = 0x060C5A92u;
    r6 = r6 + r0;
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r8 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 3));
    r5 = r0;
    r9 = r4;
L082acc54:
    { int64_t _d = (int64_t)(r4) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000003u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082acc7a;
L082acc58:
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0xFDD4u;
    r0 = ext_082abdb2(r0, r1, r2, r3);
    r4 = r0;
    if (r0 == 0) goto L082acca2;
L082acc66:
    r0 = r5;
    r0 = ext_08309150(r0, r1, r2, r3);
    r0 = r4;
    r0 = ext_082abc2c(r0, r1, r2, r3);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082acc74:
    r4 = *(uint32_t *)(_frame + 992);
    r5 = *(uint32_t *)(_frame + 996);
    r6 = *(uint32_t *)(_frame + 1000);
    r7 = *(uint32_t *)(_frame + 1004);
    r8 = *(uint32_t *)(_frame + 1008);
    r9 = *(uint32_t *)(_frame + 1012);
    r10 = *(uint32_t *)(_frame + 1016);
    return r0;
L082acc7a:
    r3 = r4 & 0xFFu;
    { int64_t _d = (int64_t)(r8) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (r3)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* itett: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((fC && !fZ)) {
        r3 = r6 + sh_lsl(r4, 1u);
    }
    if ((!fC || fZ)) {
        *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r7)) = (uint16_t)r9;
    }
    if ((fC && !fZ)) {
        r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 4));
    }
    if ((fC && !fZ)) {
        *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r7)) = (uint16_t)r3;
    }
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r7));
    r7 += 2;
    *(volatile uint32_t *)((_frame + 984)) = (uint32_t)r3;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r8;
    r1 = r10;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fd344(r0, r1, r2, r3);
    { uint64_t _s = (uint64_t)(r4) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    goto L082acc54;
L082acca2:
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082acc74;
L082accb0:
    *(uint32_t *)(_frame + 984) = r0;
    *(uint32_t *)(_frame + 988) = r1;
    *(uint32_t *)(_frame + 992) = r4;
    *(uint32_t *)(_frame + 996) = r5;
    *(uint32_t *)(_frame + 1000) = r6;
    *(uint32_t *)(_frame + 1004) = r7;
    *(uint32_t *)(_frame + 1008) = r8;
    *(uint32_t *)(_frame + 1012) = r9;
    *(uint32_t *)(_frame + 1016) = r10;
    *(uint32_t *)(_frame + 1020) = lr_;
    r7 = r0;
    r10 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0));
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0xFDBAu;
    r0 = ext_082abdb2(r0, r1, r2, r3);
    r6 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082ace0c;
L082acccc:
    r8 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0));
    r9 = r7 + r10;
    r8 = r8 + r0;
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r9 + 3));
    r0 = ext_082d0d34(r0, r1, r2, r3);
    r5 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082ace08;
L082acce6:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r9 + 5));
    if (r3 == 0) goto L082acd44;
L082accec:
    r1 = r0 + 0x000002B0u;
    r0 = 0x00000049u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082d2fdc(r0, r1, r2, r3);
    r3 = 0x14242DCCu;
    if (r0 == 0) goto L082acd32;
L082accfa:
    r4 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 128));
    if (r4 != 0) goto L082acd32;
L082acd00:
    r1 = 0x0605A7C7u;
    r2 = r4;
    r0 = r4;
    r0 = ext_081fd344(r0, r1, r2, r3);
    r3 = ~0x0000002Cu;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + r10)) = (uint8_t)r3;
    r3 = ~0x00000002u;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r9 + 1)) = (uint8_t)r3;
    r2 = r7;
    r1 = r4;
    r0 = r5;
    r0 = ext_082d0d90(r0, r1, r2, r3);
L082acd24:
    r0 = r6;
    r0 = ext_08309150(r0, r1, r2, r3);
L082acd2a:
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082acd2c:
    r4 = *(uint32_t *)(_frame + 992);
    r5 = *(uint32_t *)(_frame + 996);
    r6 = *(uint32_t *)(_frame + 1000);
    r7 = *(uint32_t *)(_frame + 1004);
    r8 = *(uint32_t *)(_frame + 1008);
    r9 = *(uint32_t *)(_frame + 1012);
    r10 = *(uint32_t *)(_frame + 1016);
    return r0;
L082acd32:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 128));
    r1 = 0x060C5AEAu;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fd344(r0, r1, r2, r3);
L082acd40:
    r3 = 0x0000000Cu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082acdf6;
L082acd44:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 80));
    { int64_t _d = (int64_t)(r3) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000002u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082acd7c;
L082acd4c:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 80));
    { int64_t _d = (int64_t)(r3) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000002u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082acdf4;
L082acd54:
    r0 = r5;
    r0 = ext_082d0ff4(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082acdf4;
L082acd5e:
    r1 = r5 + 0x000002B0u;
    r0 = 0x00000007u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082d2fdc(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082acdf4;
L082acd6c:
    r2 = 0x04025B98u;
    r3 = 0x100Du;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + r3));
    { int64_t _d = (int64_t)(r3) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000002u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L082acd40;
L082acd78:
    r3 = 0x00000009u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082acdf6;
L082acd7c:
    r3 = 0x142422A4u;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082acd4c;
L082acd84:
    r3 = 0x14242DCCu;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 56));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082acd4c;
L082acd8c:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 5));
    r3 = (r3 & 0x000000F0u);
    { int64_t _d = (int64_t)(r3) - (0x00000060u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000060u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082acd4c;
L082acd96:
    r0 = ext_082d0ff4(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082acd4c;
L082acd9e:
    r2 = 0x04025B98u;
    r3 = 0x100Du;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + r3));
    { int64_t _d = (int64_t)(r3) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000002u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L082acd4c;
L082acdaa:
    r1 = r5 + 0x000002B0u;
    r0 = 0x00000046u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 988)) = (uint32_t)r1;
    r0 = ext_082d2fdc(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082acd4c;
L082acdba:
    r1 = *(volatile uint32_t *)((_frame + 988));
    r0 = 0x00000007u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082d2fdc(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082acd4c;
L082acdc6:
    r3 = 0x142423EEu;
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3)) = (uint8_t)r0;
    r0 = ext_081fd28a(r0, r1, r2, r3);
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r9 + 0x00000005u;
    r0 = 0x14242E44u;
    r0 = ext_08309de0(r0, r1, r2, r3);
    r2 = r7;
    r1 = 0x00000049u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r5;
    r0 = ext_082d0d90(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 912));
    r3 = (r3 | 0x00000001u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 912)) = (uint8_t)r3;
    goto L082acd24;
L082acdf4:
    r3 = 0x00000081u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082acdf6:
    r0 = r7;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + 5)) = (uint8_t)r3;
    r0 = ext_08309150(r0, r1, r2, r3);
    r0 = r6;
    r0 = ext_082abc2c(r0, r1, r2, r3);
    goto L082acd2a;
L082ace08:
    r3 = 0x00000002u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082acdf6;
L082ace0c:
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082acd2c;
L082ace2c:
    *(uint32_t *)(_frame + 1000) = r3;
    *(uint32_t *)(_frame + 1004) = r4;
    *(uint32_t *)(_frame + 1008) = r5;
    *(uint32_t *)(_frame + 1012) = r6;
    *(uint32_t *)(_frame + 1016) = r7;
    *(uint32_t *)(_frame + 1020) = lr_;
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0));
    r5 = r0;
    r0 = 0xFDD2u;
    r0 = ext_082abdb2(r0, r1, r2, r3);
    r4 = r0;
    if (r0 == 0) goto L082ace86;
L082ace40:
    r6 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0));
    r7 = r7 + r5;
    r6 = r6 + r0;
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r7 + 3));
    r0 = ext_082d0d34(r0, r1, r2, r3);
    if (r0 == 0) goto L082ace82;
L082ace50:
    r3 = 0x14242DCCu;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 56));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 5));
    r3 = (r3 & 0x000000F0u);
    { int64_t _d = (int64_t)(r3) - (0x00000030u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000030u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082ace70;
L082ace5e:
    r2 = r5;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082d0d90(r0, r1, r2, r3);
    r0 = r4;
    r0 = ext_08309150(r0, r1, r2, r3);
L082ace6c:
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082ace6e:
    r3 = *(uint32_t *)(_frame + 1000);
    r4 = *(uint32_t *)(_frame + 1004);
    r5 = *(uint32_t *)(_frame + 1008);
    r6 = *(uint32_t *)(_frame + 1012);
    r7 = *(uint32_t *)(_frame + 1016);
    return r0;
L082ace70:
    r3 = 0x0000000Cu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082ace72:
    r0 = r5;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 5)) = (uint8_t)r3;
    r0 = ext_08309150(r0, r1, r2, r3);
    r0 = r4;
    r0 = ext_082abc2c(r0, r1, r2, r3);
    goto L082ace6c;
L082ace82:
    r3 = 0x00000002u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082ace72;
L082ace86:
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082ace6e;
L082ace90:
    *(uint32_t *)(_frame + 1000) = r3;
    *(uint32_t *)(_frame + 1004) = r4;
    *(uint32_t *)(_frame + 1008) = r5;
    *(uint32_t *)(_frame + 1012) = r6;
    *(uint32_t *)(_frame + 1016) = r7;
    *(uint32_t *)(_frame + 1020) = lr_;
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0));
    r5 = r0;
    r0 = 0xFDD3u;
    r0 = ext_082abdb2(r0, r1, r2, r3);
    r4 = r0;
    if (r0 == 0) goto L082aceec;
L082acea4:
    r7 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0));
    r6 = r6 + r5;
    r7 = r7 + r0;
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6 + 3));
    r0 = ext_082d0d34(r0, r1, r2, r3);
    r6 = r0;
    if (r0 == 0) goto L082acee8;
L082aceb6:
    r1 = r0 + 0x000002B0u;
    r0 = 0x00000049u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082d2fdc(r0, r1, r2, r3);
    if (r0 == 0) goto L082aced6;
L082acec2:
    r0 = r6;
    r2 = r5;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082d0d90(r0, r1, r2, r3);
    r0 = r4;
    r0 = ext_08309150(r0, r1, r2, r3);
L082aced2:
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082aced4:
    r3 = *(uint32_t *)(_frame + 1000);
    r4 = *(uint32_t *)(_frame + 1004);
    r5 = *(uint32_t *)(_frame + 1008);
    r6 = *(uint32_t *)(_frame + 1012);
    r7 = *(uint32_t *)(_frame + 1016);
    return r0;
L082aced6:
    r3 = 0x0000000Cu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082aced8:
    r0 = r5;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 5)) = (uint8_t)r3;
    r0 = ext_08309150(r0, r1, r2, r3);
    r0 = r4;
    r0 = ext_082abc2c(r0, r1, r2, r3);
    goto L082aced2;
L082acee8:
    r3 = 0x00000002u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082aced8;
L082aceec:
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082aced4;
L082acef0:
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
    r7 = r0;
    r4 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0));
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0xFC1Au;
    r0 = ext_082abdb2(r0, r1, r2, r3);
    r6 = r0;
    if (r0 != 0) goto L082acf0e;
L082acf06:
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082acf08:
    r4 = *(uint32_t *)(_frame + 996);
    r5 = *(uint32_t *)(_frame + 1000);
    r6 = *(uint32_t *)(_frame + 1004);
    r7 = *(uint32_t *)(_frame + 1008);
    r8 = *(uint32_t *)(_frame + 1012);
    r9 = *(uint32_t *)(_frame + 1016);
    return r0;
L082acf0e:
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x060C5B35u;
    r0 = r2;
    r0 = ext_081fd344(r0, r1, r2, r3);
    r3 = 0x142465FDu;
    r5 = 0x00000000u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3)) = (uint8_t)r5;
    r3 = 0x14245373u;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3)) = (uint8_t)r5;
    r9 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6));
    r4 = r4 + r7;
    r0 = ext_082d1064(r0, r1, r2, r3);
    if (r0 != 0) goto L082acf6a;
L082acf2e:
    r0 = r6;
    r0 = ext_08309150(r0, r1, r2, r3);
    { uint64_t _s = (uint64_t)(r4) + (0x00000003u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000003u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    r0 = r1;
    *(volatile uint32_t *)((_frame + 988)) = (uint32_t)r1;
    r0 = ext_0829bb70(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)((_frame + 988));
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082acf06;
L082acf44:
    r0 = 0x14242E44u;
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082acf48:
    r0 = ext_08309de0(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)((_frame + 988));
    r0 = 0x14242F14u;
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309de0(r0, r1, r2, r3);
    r1 = 0x14242F14u;
    r0 = 0xB0010300u;
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309de0(r0, r1, r2, r3);
    r0 = r7;
    r0 = ext_08309150(r0, r1, r2, r3);
L082acf66:
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082acf08;
L082acf6a:
    r8 = 0x14242DCCu;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8 + 56));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082acff6;
L082acf76:
    r2 = 0x14242F8Cu;
    goto L082acf7c;
L082acf7a:
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
L082acf7c:
    { int64_t _d = (int64_t)(r3) - (0x00000005u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000005u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082acf96;
L082acf80:
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + (r3 << 3)));
    r1 = r2 + sh_lsl(r3, 3u);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082acf7a;
L082acf8c:
    r8 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 4));
    { int64_t _d = (int64_t)(r8) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (0x00000000u)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082acfba;
L082acf96:
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r2;
    r1 = 0x060C5BCAu;
    r0 = ext_081fd344(r0, r1, r2, r3);
    r1 = 0x0832F928u;
    r0 = 0x0832E881u;
    r2 = 0x000001DEu;
    r0 = ext_08267dd4(r0, r1, r2, r3);
L082acfac:
    r0 = r7;
    r0 = ext_08309150(r0, r1, r2, r3);
    r0 = r6;
    r0 = ext_082abc2c(r0, r1, r2, r3);
    goto L082acf66;
L082acfba:
    r5 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8 + 680));
    { int64_t _d = (int64_t)(r5) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000000u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082acf96;
L082acfc2:
    r0 = 0x00000008u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0829b5d8(r0, r1, r2, r3);
    r1 = 0x00000002u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309bb0(r0, r1, r2, r3);
    r9 = 0x00000001u;
    r1 = r0;
    if (r0 != 0) goto L082acfde;
L082acfd6:
    r0 = r6;
    r0 = ext_08309150(r0, r1, r2, r3);
    goto L082acf06;
L082acfde:
    r0 = r8;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r8 + 170)) = (uint16_t)r9;
    r0 = ext_0829b870(r0, r1, r2, r3);
    r1 = 0x060C5B6Fu;
    r3 = r8;
    r2 = r9;
    r0 = r5;
    r0 = ext_081fd344(r0, r1, r2, r3);
    goto L082acf2e;
L082acff6:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 5));
    { int64_t _d = (int64_t)(r3) - (0x00000030u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000030u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082ad01c;
L082acffc:
    r0 = r6;
    r0 = ext_08309150(r0, r1, r2, r3);
    { uint64_t _s = (uint64_t)(r4) + (0x00000003u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000003u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    r0 = r1;
    *(volatile uint32_t *)((_frame + 988)) = (uint32_t)r1;
    r0 = ext_0829bb70(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)((_frame + 988));
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082acf06;
L082ad014:
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r8 + 0x00000078u;
    goto L082acf48;
L082ad01c:
    r9 = r9 + r6;
    r3 = 0x0000000Cu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r9 + 5)) = (uint8_t)r3;
    goto L082acfac;
L082ad2dc:
    *(uint32_t *)(_frame + 1008) = r3;
    *(uint32_t *)(_frame + 1012) = r4;
    *(uint32_t *)(_frame + 1016) = r5;
    *(uint32_t *)(_frame + 1020) = lr_;
    r1 = 0x00000003u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = r0;
    r0 = 0xFC17u;
    r0 = ext_082abdb2(r0, r1, r2, r3);
    r4 = r0;
    if (r0 == 0) goto L082ad2fe;
L082ad2ee:
    r0 = r5;
    r0 = ext_08309150(r0, r1, r2, r3);
    r0 = r4;
    r0 = ext_082abc2c(r0, r1, r2, r3);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082ad2fc:
    r3 = *(uint32_t *)(_frame + 1008);
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    return r0;
L082ad2fe:
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082ad2fc;
L082ad304:
    *(uint32_t *)(_frame + 996) = r4;
    *(uint32_t *)(_frame + 1000) = r5;
    *(uint32_t *)(_frame + 1004) = r6;
    *(uint32_t *)(_frame + 1008) = r7;
    *(uint32_t *)(_frame + 1012) = r8;
    *(uint32_t *)(_frame + 1016) = r9;
    *(uint32_t *)(_frame + 1020) = lr_;
    r1 = 0x00000004u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0));
    r8 = r0;
    r0 = 0xFC61u;
    r0 = ext_082abdb2(r0, r1, r2, r3);
    r5 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082ad400;
L082ad31e:
    r6 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0));
    r1 = 0x06055AF1u;
    r4 = r4 + r8;
    r6 = r6 + r0;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 3));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6 + 6)) = (uint16_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 3));
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000002u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fd344(r0, r1, r2, r3);
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 3));
    r0 = ext_082d0d34(r0, r1, r2, r3);
    r7 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082ad404;
L082ad346:
    r4 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0));
    { int64_t _d = (int64_t)(r4) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000000u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082ad3cc;
L082ad34c:
    r4 = 0x14242DCCu;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 56));
    r9 = r4;
    if (r0 == 0) goto L082ad3ac;
L082ad354:
    { int64_t _d = (int64_t)(r0) - (r7);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (r7)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082ad38c;
L082ad358:
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x14242F14u;
    r0 = r0 + r2;
    r0 = ext_083056a8(r0, r1, r2, r3);
    if (r0 != 0) goto L082ad38c;
L082ad364:
    r3 = 0x04025B98u;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 5)) = (uint8_t)r0;
    r3 = (uint32_t)(int32_t)(*(volatile int8_t *)(((uint8_t *)(uintptr_t)r3 + 822)));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 8)) = (uint8_t)r3;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 56));
    r1 = 0x06055AA5u;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 5));
    *(volatile uint32_t *)((_frame + 976)) = (uint32_t)r2;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r2;
    r0 = ext_081fd344(r0, r1, r2, r3);
L082ad37e:
    r0 = r8;
    r0 = ext_08309150(r0, r1, r2, r3);
    r0 = r5;
    r0 = ext_082abc2c(r0, r1, r2, r3);
    goto L082ad3c4;
L082ad38c:
    r1 = r7 + 0x000002B0u;
    r0 = 0x00000049u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 988)) = (uint32_t)r1;
    r0 = ext_082d2fdc(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)((_frame + 988));
    if (r0 == 0) goto L082ad3a2;
L082ad39c:
    r3 = 0x0000000Cu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082ad39e:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 5)) = (uint8_t)r3;
    goto L082ad37e;
L082ad3a2:
    r0 = 0x0000004Au;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082d2fdc(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082ad39c;
L082ad3ac:
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 4));
    r3 = 0x00000002u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x00000031u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0829b58a(r0, r1, r2, r3);
    if (r0 == 0) goto L082ad3fa;
L082ad3ba:
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r9 + 132)) = (uint32_t)r5;
    r0 = r8;
L082ad3c0:
    r0 = ext_08309150(r0, r1, r2, r3);
L082ad3c4:
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082ad3c6:
    r4 = *(uint32_t *)(_frame + 996);
    r5 = *(uint32_t *)(_frame + 1000);
    r6 = *(uint32_t *)(_frame + 1004);
    r7 = *(uint32_t *)(_frame + 1008);
    r8 = *(uint32_t *)(_frame + 1012);
    r9 = *(uint32_t *)(_frame + 1016);
    return r0;
L082ad3cc:
    { int64_t _d = (int64_t)(r4) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000001u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082ad43e;
L082ad3d0:
    r2 = 0x00000008u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000003u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x000000FFu;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0829b5b2(r0, r1, r2, r3);
    if (r0 == 0) goto L082ad3fa;
L082ad3dc:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 274));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r3 = r3 & 0xFFu;
    *(volatile uint32_t *)((_frame + 976)) = (uint32_t)r3;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r7;
    r0 = ext_0829d4fc(r0, r1, r2, r3);
    r0 = r8;
    r0 = ext_08309150(r0, r1, r2, r3);
    r0 = r5;
    goto L082ad3c0;
L082ad3fa:
    r0 = r5;
    r0 = ext_08309150(r0, r1, r2, r3);
L082ad400:
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082ad3c6;
L082ad404:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 3));
    { int64_t _d = (int64_t)(r3) - (0x00000080u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000080u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L082ad43e;
L082ad40e:
    r2 = 0x14242DCCu;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 56));
    if (r3 == 0) goto L082ad430;
L082ad414:
    r3 = 0x04025B98u;
    r1 = 0x06055AA5u;
    r3 = (uint32_t)(int32_t)(*(volatile int8_t *)(((uint8_t *)(uintptr_t)r3 + 822)));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 8)) = (uint8_t)r3;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 56));
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 5));
    *(volatile uint32_t *)((_frame + 976)) = (uint32_t)r2;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r2;
    r0 = ext_081fd344(r0, r1, r2, r3);
L082ad42c:
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082ad39e;
L082ad430:
    r1 = 0x0832F928u;
    r0 = 0x0832E881u;
    r2 = 0x04E4u;
    r0 = ext_08267dd4(r0, r1, r2, r3);
    goto L082ad42c;
L082ad43e:
    r3 = 0x00000002u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082ad39e;
L082ad460:
    *(uint32_t *)(_frame + 1000) = r3;
    *(uint32_t *)(_frame + 1004) = r4;
    *(uint32_t *)(_frame + 1008) = r5;
    *(uint32_t *)(_frame + 1012) = r6;
    *(uint32_t *)(_frame + 1016) = r7;
    *(uint32_t *)(_frame + 1020) = lr_;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0));
    r3 = r3 + r0;
    r7 = r0;
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0xFC66u;
    r5 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 3));
    r4 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 5));
    r0 = ext_082abdb2(r0, r1, r2, r3);
    r6 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082ad4f8;
L082ad480:
    if (r5 != 0) goto L082ad4c4;
L082ad482:
    r3 = 0x14208AF4u;
    r5 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3));
L082ad486:
    if (r4 != 0) goto L082ad4ce;
L082ad488:
    r3 = 0x14208AF8u;
    r4 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3));
L082ad48c:
    r5 = r5 + sh_lsl(r5, 2u);
    r1 = 0x7530u;
    { int64_t _d = (int64_t)(r1) - (sh_asr(r5, 3u));
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (sh_asr(r5, 3u))) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = (uint32_t)((int32_t)r5 >> (0x00000003u & 0xFFu));
    if (!fC) goto L082ad4ac;
L082ad49e:
    r4 = r4 + sh_lsl(r4, 2u);
    { int64_t _d = (int64_t)(r1) - (sh_asr(r4, 3u));
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (sh_asr(r4, 3u))) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = (uint32_t)((int32_t)r4 >> (0x00000003u & 0xFFu));
    if (fC) goto L082ad4da;
L082ad4ac:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6));
    r3 = r3 + r6;
    r2 = 0x00000012u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 5)) = (uint8_t)r2;
L082ad4b4:
    r0 = r7;
    r0 = ext_08309150(r0, r1, r2, r3);
    r0 = r6;
    r0 = ext_082abc2c(r0, r1, r2, r3);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082ad4c2:
    r3 = *(uint32_t *)(_frame + 1000);
    r4 = *(uint32_t *)(_frame + 1004);
    r5 = *(uint32_t *)(_frame + 1008);
    r6 = *(uint32_t *)(_frame + 1012);
    r7 = *(uint32_t *)(_frame + 1016);
    return r0;
L082ad4c4:
    { int64_t _d = (int64_t)(r5) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000001u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r5 = 0x00002800u;
    }
    goto L082ad486;
L082ad4ce:
    r3 = 0x7530u;
    { int64_t _d = (int64_t)(r4) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000001u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r4 = r3;
    }
    goto L082ad48c;
L082ad4da:
    r1 = 0x14208AF4u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1)) = (uint32_t)r3;
    r1 = 0x14208AF8u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1)) = (uint32_t)r2;
    r1 = 0x14208AFCu;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1)) = (uint32_t)r2;
    r1 = 0x14208B00u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1)) = (uint32_t)r2;
    r2 = 0x14208AF0u;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2));
    r3 = r3 + r2;
    r2 = 0x14242EE0u;
    r3 = sh_lsl(r3, 0x00000001u);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2)) = (uint32_t)r3;
    goto L082ad4b4;
L082ad4f8:
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082ad4c2;
L082ad514:
    *(uint32_t *)(_frame + 988) = r4;
    *(uint32_t *)(_frame + 992) = r5;
    *(uint32_t *)(_frame + 996) = r6;
    *(uint32_t *)(_frame + 1000) = r7;
    *(uint32_t *)(_frame + 1004) = r8;
    *(uint32_t *)(_frame + 1008) = r9;
    *(uint32_t *)(_frame + 1012) = r10;
    *(uint32_t *)(_frame + 1016) = r11;
    *(uint32_t *)(_frame + 1020) = lr_;
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0));
    r6 = r0;
    r0 = 0xFC79u;
    r0 = ext_082abdb2(r0, r1, r2, r3);
    *(volatile uint32_t *)((_frame + 948)) = (uint32_t)r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082ad834;
L082ad530:
    r5 = r5 + r6;
    r4 = 0x1420891Cu;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 8));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4)) = (uint8_t)r3;
    r0 = (uint32_t)(uintptr_t)(_frame + 944) + 0x0000000Cu;
    r0 = ext_08299e80(r0, r1, r2, r3);
    r12 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    r2 = *(volatile uint16_t *)((_frame + 956));
    r10 = *(volatile uint16_t *)((_frame + 958));
    r0 = *(volatile uint16_t *)((_frame + 960));
    r8 = *(volatile uint16_t *)((_frame + 962));
    r3 = 0x1420891Du;
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 3));
    r2 = r2 - r12;
    r0 = r0 - r12;
    r10 = r10 - r12;
    r8 = r8 - r12;
    r12 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3));
    r10 = r10 & 0xFFFFu;
    r3 = (uint32_t)(r12 == 0 ? 0 : ((int32_t)r10 == (-2147483647 - 1) && (int32_t)r12 == -1) ? (-2147483647 - 1) : (int32_t)r10 / (int32_t)r12);
    r10 = r10 - r12 * r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 7));
    r9 = r0 & 0xFFFFu;
    r11 = r2 & 0xFFFFu;
    r8 = r8 & 0xFFFFu;
    r1 = r1 * r12;
    r3 = r3 * r12;
    r0 = (uint32_t)(r12 == 0 ? 0 : ((int32_t)r9 == (-2147483647 - 1) && (int32_t)r12 == -1) ? (-2147483647 - 1) : (int32_t)r9 / (int32_t)r12);
    r2 = (uint32_t)(r12 == 0 ? 0 : ((int32_t)r11 == (-2147483647 - 1) && (int32_t)r12 == -1) ? (-2147483647 - 1) : (int32_t)r11 / (int32_t)r12);
    r0 = r9 - r12 * r0;
    r2 = r11 - r12 * r2;
    lr_ = r12;
    r9 = (uint32_t)(r12 == 0 ? 0 : ((int32_t)r8 == (-2147483647 - 1) && (int32_t)r12 == -1) ? (-2147483647 - 1) : (int32_t)r8 / (int32_t)r12);
    r12 = r8 - r12 * r9;
    r2 = r2 + r1;
    r0 = r0 + r3;
    r1 = r1 + r10;
    r3 = r3 + r12;
    r2 = r2 & 0xFFFFu;
    r1 = r1 & 0xFFFFu;
    r0 = r0 & 0xFFFFu;
    r3 = r3 & 0xFFFFu;
    r12 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4));
    *(volatile uint16_t *)((_frame + 956)) = (uint16_t)r2;
    *(volatile uint16_t *)((_frame + 958)) = (uint16_t)r1;
    *(volatile uint16_t *)((_frame + 960)) = (uint16_t)r0;
    *(volatile uint16_t *)((_frame + 962)) = (uint16_t)r3;
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082ad5cc:
    { int64_t _d = (int64_t)(r12) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r12) ^ (r2)) & ((r12) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fC) goto L082ad7c0;
L082ad5d2:
    if (r4 == 0) goto L082ad5d8;
L082ad5d4:
    *(volatile uint16_t *)((_frame + 956)) = (uint16_t)r2;
L082ad5d8:
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082ad5da:
    { int64_t _d = (int64_t)(r12) - (r1);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r12) ^ (r1)) & ((r12) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fC) goto L082ad7ca;
L082ad5e0:
    if (r4 == 0) goto L082ad5e6;
L082ad5e2:
    *(volatile uint16_t *)((_frame + 958)) = (uint16_t)r1;
L082ad5e6:
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082ad5e8:
    { int64_t _d = (int64_t)(r12) - (r0);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r12) ^ (r0)) & ((r12) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fC) goto L082ad7d4;
L082ad5ee:
    if (r1 == 0) goto L082ad5f4;
L082ad5f0:
    *(volatile uint16_t *)((_frame + 960)) = (uint16_t)r0;
L082ad5f4:
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082ad5f6:
    { int64_t _d = (int64_t)(r12) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r12) ^ (r3)) & ((r12) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fC) goto L082ad7de;
L082ad5fc:
    if (r1 == 0) goto L082ad602;
L082ad5fe:
    *(volatile uint16_t *)((_frame + 962)) = (uint16_t)r3;
L082ad602:
    r3 = 0x14242F00u;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r1)) = (uint16_t)r2;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    r1 = *(volatile uint16_t *)((_frame + 958));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2 + 2)) = (uint16_t)r1;
    r4 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    r3 = *(volatile uint16_t *)((_frame + 960));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 4)) = (uint16_t)r3;
    r3 = *(volatile uint16_t *)((_frame + 962));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 6)) = (uint16_t)r3;
    r3 = *(volatile uint16_t *)((_frame + 978));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 22)) = (uint16_t)r3;
    r3 = *(volatile uint16_t *)((_frame + 980));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 24)) = (uint16_t)r3;
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    r11 = *(volatile uint16_t *)((_frame + 966));
    r10 = *(volatile uint16_t *)((_frame + 968));
    r9 = *(volatile uint16_t *)((_frame + 964));
    r8 = *(volatile uint16_t *)((_frame + 970));
    lr_ = *(volatile uint16_t *)((_frame + 972));
    r12 = *(volatile uint16_t *)((_frame + 974));
    r3 = *(volatile uint16_t *)((_frame + 976));
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 3));
    r11 = r11 - r1;
    r10 = r10 - r1;
    r9 = r9 - r1;
    r8 = r8 - r1;
    lr_ = lr_ - r1;
    r12 = r12 - r1;
    { int64_t _d = (int64_t)(r3) - (r1);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r1)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    r3 = r1 & 0xFFFFu;
    *(volatile uint32_t *)((_frame + 944)) = (uint32_t)r3;
    r3 = 0x1420891Du;
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3));
    r11 = r11 & 0xFFFFu;
    r10 = r10 & 0xFFFFu;
    r2 = (uint32_t)((int32_t)(int16_t)(r2 & 0xFFFFu) * (int32_t)(int16_t)(r1 & 0xFFFFu));
    r3 = (uint32_t)(r1 == 0 ? 0 : ((int32_t)r11 == (-2147483647 - 1) && (int32_t)r1 == -1) ? (-2147483647 - 1) : (int32_t)r11 / (int32_t)r1);
    r3 = r11 - r1 * r3;
    r11 = (uint32_t)(r1 == 0 ? 0 : ((int32_t)r10 == (-2147483647 - 1) && (int32_t)r1 == -1) ? (-2147483647 - 1) : (int32_t)r10 / (int32_t)r1);
    r10 = r10 - r1 * r11;
    r3 = r3 + r2;
    r2 = r2 + r10;
    r3 = r3 & 0xFFFFu;
    r2 = r2 & 0xFFFFu;
    *(volatile uint16_t *)((_frame + 966)) = (uint16_t)r3;
    *(volatile uint16_t *)((_frame + 968)) = (uint16_t)r2;
    r5 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 7));
    r9 = r9 & 0xFFFFu;
    r8 = r8 & 0xFFFFu;
    lr_ = lr_ & 0xFFFFu;
    r12 = r12 & 0xFFFFu;
    r5 = (uint32_t)((int32_t)(int16_t)(r5 & 0xFFFFu) * (int32_t)(int16_t)(r1 & 0xFFFFu));
    r10 = (uint32_t)(r1 == 0 ? 0 : ((int32_t)r9 == (-2147483647 - 1) && (int32_t)r1 == -1) ? (-2147483647 - 1) : (int32_t)r9 / (int32_t)r1);
    r9 = r9 - r1 * r10;
    r10 = (uint32_t)(r1 == 0 ? 0 : ((int32_t)r8 == (-2147483647 - 1) && (int32_t)r1 == -1) ? (-2147483647 - 1) : (int32_t)r8 / (int32_t)r1);
    r8 = r8 - r1 * r10;
    r10 = (uint32_t)(r1 == 0 ? 0 : ((int32_t)lr_ == (-2147483647 - 1) && (int32_t)r1 == -1) ? (-2147483647 - 1) : (int32_t)lr_ / (int32_t)r1);
    lr_ = lr_ - r1 * r10;
    r10 = (uint32_t)(r1 == 0 ? 0 : ((int32_t)r12 == (-2147483647 - 1) && (int32_t)r1 == -1) ? (-2147483647 - 1) : (int32_t)r12 / (int32_t)r1);
    r12 = r12 - r1 * r10;
    r9 = r9 + r5;
    r8 = r8 + r5;
    lr_ = lr_ + r5;
    r12 = r12 + r5;
    r9 = r9 & 0xFFFFu;
    r8 = r8 & 0xFFFFu;
    lr_ = lr_ & 0xFFFFu;
    r12 = r12 & 0xFFFFu;
    *(volatile uint16_t *)((_frame + 964)) = (uint16_t)r9;
    *(volatile uint16_t *)((_frame + 970)) = (uint16_t)r8;
    *(volatile uint16_t *)((_frame + 972)) = (uint16_t)lr_;
    *(volatile uint16_t *)((_frame + 974)) = (uint16_t)r12;
    r7 = *(volatile uint32_t *)((_frame + 944));
    r10 = (uint32_t)(r1 == 0 ? 0 : ((int32_t)r7 == (-2147483647 - 1) && (int32_t)r1 == -1) ? (-2147483647 - 1) : (int32_t)r7 / (int32_t)r1);
    r0 = r1;
    r1 = r7 - r1 * r10;
    r1 = r1 + r5;
    r5 = 0x1420891Cu;
    r1 = r1 & 0xFFFFu;
    r5 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5));
    *(volatile uint16_t *)((_frame + 976)) = (uint16_t)r1;
    r10 = 0x00000000u;
L082ad712:
    { int64_t _d = (int64_t)(r5) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (r3)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fC) goto L082ad7e8;
L082ad716:
    { int64_t _d = (int64_t)(r10) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r10) ^ (0x00000000u)) & ((r10) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082ad720;
L082ad71c:
    *(volatile uint16_t *)((_frame + 966)) = (uint16_t)r3;
L082ad720:
    r10 = 0x00000000u;
L082ad724:
    { int64_t _d = (int64_t)(r5) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (r2)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fC) goto L082ad7f2;
L082ad728:
    { int64_t _d = (int64_t)(r10) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r10) ^ (0x00000000u)) & ((r10) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082ad732;
L082ad72e:
    *(volatile uint16_t *)((_frame + 968)) = (uint16_t)r2;
L082ad732:
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082ad734:
    { int64_t _d = (int64_t)(r5) - (r9);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (r9)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fC) goto L082ad7fc;
L082ad738:
    if (r2 == 0) goto L082ad73e;
L082ad73a:
    *(volatile uint16_t *)((_frame + 964)) = (uint16_t)r9;
L082ad73e:
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082ad740:
    { int64_t _d = (int64_t)(r5) - (r8);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (r8)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fC) goto L082ad808;
L082ad744:
    if (r2 == 0) goto L082ad74a;
L082ad746:
    *(volatile uint16_t *)((_frame + 970)) = (uint16_t)r8;
L082ad74a:
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082ad74c:
    { int64_t _d = (int64_t)(r5) - (lr_);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (lr_)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fC) goto L082ad814;
L082ad750:
    if (r2 == 0) goto L082ad756;
L082ad752:
    *(volatile uint16_t *)((_frame + 972)) = (uint16_t)lr_;
L082ad756:
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082ad758:
    { int64_t _d = (int64_t)(r5) - (r12);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (r12)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fC) goto L082ad820;
L082ad75c:
    if (r2 == 0) goto L082ad762;
L082ad75e:
    *(volatile uint16_t *)((_frame + 974)) = (uint16_t)r12;
L082ad762:
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082ad764:
    { int64_t _d = (int64_t)(r5) - (r1);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (r1)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fC) goto L082ad82c;
L082ad768:
    if (r2 == 0) goto L082ad76e;
L082ad76a:
    *(volatile uint16_t *)((_frame + 976)) = (uint16_t)r1;
L082ad76e:
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 10)) = (uint16_t)r3;
    r3 = *(volatile uint16_t *)((_frame + 968));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 12)) = (uint16_t)r3;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 8)) = (uint16_t)r9;
    r3 = *(volatile uint16_t *)((_frame + 970));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 14)) = (uint16_t)r3;
    r3 = *(volatile uint16_t *)((_frame + 972));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 16)) = (uint16_t)r3;
    r3 = *(volatile uint16_t *)((_frame + 974));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 18)) = (uint16_t)r3;
    r3 = *(volatile uint16_t *)((_frame + 976));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 20)) = (uint16_t)r3;
    r0 = (uint32_t)(uintptr_t)(_frame + 944) + 0x0000000Cu;
    r0 = ext_0829acc0(r0, r1, r2, r3);
    r0 = r6;
    r0 = ext_08309150(r0, r1, r2, r3);
    r0 = ext_0829db88(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000001u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082ad7b2;
L082ad7a6:
    r1 = 0x0832F928u;
    r0 = 0x0832E881u;
    r2 = 0x05DFu;
    r0 = ext_08267dd4(r0, r1, r2, r3);
L082ad7b2:
    r0 = *(volatile uint32_t *)((_frame + 948));
    r0 = ext_082abc2c(r0, r1, r2, r3);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082ad7ba:
    r4 = *(uint32_t *)(_frame + 988);
    r5 = *(uint32_t *)(_frame + 992);
    r6 = *(uint32_t *)(_frame + 996);
    r7 = *(uint32_t *)(_frame + 1000);
    r8 = *(uint32_t *)(_frame + 1004);
    r9 = *(uint32_t *)(_frame + 1008);
    r10 = *(uint32_t *)(_frame + 1012);
    r11 = *(uint32_t *)(_frame + 1016);
    return r0;
L082ad7c0:
    r2 = r2 - lr_;
    r2 = r2 & 0xFFFFu;
    r4 = 0x00000001u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082ad5cc;
L082ad7ca:
    r1 = r1 - lr_;
    r1 = r1 & 0xFFFFu;
    r4 = 0x00000001u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082ad5da;
L082ad7d4:
    r0 = r0 - lr_;
    r0 = r0 & 0xFFFFu;
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082ad5e8;
L082ad7de:
    r3 = r3 - lr_;
    r3 = r3 & 0xFFFFu;
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082ad5f6;
L082ad7e8:
    { int64_t _d = (int64_t)(r3) - (r0);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r0)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r3 = r3 & 0xFFFFu;
    r10 = 0x00000001u;
    goto L082ad712;
L082ad7f2:
    { int64_t _d = (int64_t)(r2) - (r0);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r0)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    r2 = r2 & 0xFFFFu;
    r10 = 0x00000001u;
    goto L082ad724;
L082ad7fc:
    r9 = r9 - r0;
    r9 = r9 & 0xFFFFu;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082ad734;
L082ad808:
    r8 = r8 - r0;
    r8 = r8 & 0xFFFFu;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082ad740;
L082ad814:
    lr_ = lr_ - r0;
    lr_ = lr_ & 0xFFFFu;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082ad74c;
L082ad820:
    r12 = r12 - r0;
    r12 = r12 & 0xFFFFu;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082ad758;
L082ad82c:
    { int64_t _d = (int64_t)(r1) - (r0);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (r0)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    r1 = r1 & 0xFFFFu;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082ad764;
L082ad834:
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082ad7ba;
L082ad84c:
    *(uint32_t *)(_frame + 1008) = r3;
    *(uint32_t *)(_frame + 1012) = r4;
    *(uint32_t *)(_frame + 1016) = r5;
    *(uint32_t *)(_frame + 1020) = lr_;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0));
    r2 = 0x14208D05u;
    r3 = r3 + r0;
    r4 = r0;
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 3));
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r3 = 0x00000001u;
    }
    if (fZ) {
        r3 = 0x00000000u;
    }
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2)) = (uint8_t)r3;
    if (!fZ) goto L082ad86c;
L082ad864:
    r1 = 0x060C5D38u;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fd344(r0, r1, r2, r3);
L082ad86c:
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0xFC7Au;
    r0 = ext_082abdb2(r0, r1, r2, r3);
    r5 = r0;
    if (r0 == 0) goto L082ad88a;
L082ad87a:
    r0 = r4;
    r0 = ext_08309150(r0, r1, r2, r3);
    r0 = r5;
    r0 = ext_082abc2c(r0, r1, r2, r3);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082ad888:
    r3 = *(uint32_t *)(_frame + 1008);
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    return r0;
L082ad88a:
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082ad888;
L082ad898:
    *(uint32_t *)(_frame + 1008) = r4;
    *(uint32_t *)(_frame + 1012) = r5;
    *(uint32_t *)(_frame + 1016) = r6;
    *(uint32_t *)(_frame + 1020) = lr_;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0));
    r3 = r3 + r0;
    r5 = r0;
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 3));
    { int64_t _d = (int64_t)(r0) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000001u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L082ad8da;
L082ad8a6:
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 4));
    r3 = r1 - 0x0000000Cu;
    { int64_t _d = (int64_t)(r3) - (0x00000044u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000044u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L082ad8da;
L082ad8b0:
    r0 = ext_0829b8ca(r0, r1, r2, r3);
    r6 = 0x00000000u;
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082ad8b6:
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0xFD79u;
    r0 = ext_082abdb2(r0, r1, r2, r3);
    r4 = r0;
    if (r0 == 0) goto L082ad8de;
L082ad8c4:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0));
    r3 = r3 + r0;
    r0 = r5;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 5)) = (uint8_t)r6;
    r0 = ext_08309150(r0, r1, r2, r3);
    r0 = r4;
    r0 = ext_082abc2c(r0, r1, r2, r3);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082ad8d8:
    r4 = *(uint32_t *)(_frame + 1008);
    r5 = *(uint32_t *)(_frame + 1012);
    r6 = *(uint32_t *)(_frame + 1016);
    return r0;
L082ad8da:
    r6 = 0x00000012u;
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082ad8b6;
L082ad8de:
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082ad8d8;
L082ad8e4:
    *(uint32_t *)(_frame + 1008) = r4;
    *(uint32_t *)(_frame + 1012) = r5;
    *(uint32_t *)(_frame + 1016) = r6;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0));
    r4 = r4 + r0;
    r5 = r0;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 5));
    { int64_t _d = (int64_t)(r3) - (0x00000004u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000004u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L082ad93c;
L082ad8f2:
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 3));
    r3 = 0xFFFFu;
    { int64_t _d = (int64_t)(r0) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (r3)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082ad932;
L082ad8fe:
    r0 = ext_082d0d34(r0, r1, r2, r3);
L082ad902:
    if (r0 == 0) goto L082ad940;
L082ad904:
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 5));
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 4));
    r0 = ext_0829b8f4(r0, r1, r2, r3);
    r6 = 0x00000000u;
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082ad90e:
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0xFD7Au;
    r0 = ext_082abdb2(r0, r1, r2, r3);
    r4 = r0;
    if (r0 == 0) goto L082ad944;
L082ad91c:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0));
    r3 = r3 + r0;
    r0 = r5;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 5)) = (uint8_t)r6;
    r0 = ext_08309150(r0, r1, r2, r3);
    r0 = r4;
    r0 = ext_082abc2c(r0, r1, r2, r3);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082ad930:
    r4 = *(uint32_t *)(_frame + 1008);
    r5 = *(uint32_t *)(_frame + 1012);
    r6 = *(uint32_t *)(_frame + 1016);
    return r0;
L082ad932:
    r3 = 0x14208ADCu;
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3));
    r0 = ext_082d0ab0(r0, r1, r2, r3);
    goto L082ad902;
L082ad93c:
    r6 = 0x00000012u;
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082ad90e;
L082ad940:
    r6 = 0x0000000Cu;
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082ad90e;
L082ad944:
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082ad930;
L082ad94c:
    *(uint32_t *)(_frame + 988) = r4;
    *(uint32_t *)(_frame + 992) = r5;
    *(uint32_t *)(_frame + 996) = r6;
    *(uint32_t *)(_frame + 1000) = r7;
    *(uint32_t *)(_frame + 1004) = r8;
    *(uint32_t *)(_frame + 1008) = r9;
    *(uint32_t *)(_frame + 1012) = r10;
    *(uint32_t *)(_frame + 1016) = r11;
    *(uint32_t *)(_frame + 1020) = lr_;
    r6 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0));
    r1 = 0x060C5D90u;
    r6 = r6 + r0;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 5));
    *(volatile uint32_t *)((_frame + 972)) = (uint32_t)r0;
    *(volatile uint32_t *)((_frame + 960)) = (uint32_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6 + 3));
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fd344(r0, r1, r2, r3);
    r1 = 0x00000004u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0xFD80u;
    r0 = ext_082abdb2(r0, r1, r2, r3);
    r9 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082adbc6;
L082ad97c:
    r8 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0));
    r1 = 0x060C5DCDu;
    r8 = r8 + r0;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + 5)) = (uint8_t)r0;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6 + 3));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r8 + 6)) = (uint16_t)r3;
    r10 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 5));
    r10 = (r10 & 0x0000007Fu);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + 8)) = (uint8_t)r10;
    r3 = r3 & 0xFFFFu;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 960)) = (uint32_t)r10;
    r0 = ext_081fd344(r0, r1, r2, r3);
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6 + 3));
    r0 = ext_082d0d34(r0, r1, r2, r3);
    r7 = r0;
    if (r0 == 0) goto L082ad9c2;
L082ad9b6:
    r4 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 4));
    if (r4 == 0) goto L082ad9c2;
L082ad9ba:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0));
    { int64_t _d = (int64_t)(r3) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000002u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L082ad9e8;
L082ad9c2:
    r3 = 0x00000002u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082ad9c4:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + 5)) = (uint8_t)r3;
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082ad9ca:
    r0 = *(volatile uint32_t *)((_frame + 972));
    r0 = ext_08309150(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + 5));
    r0 = r9;
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082adbc0;
L082ad9dc:
    r0 = ext_082abc2c(r0, r1, r2, r3);
L082ad9e0:
    r0 = r4;
    r4 = *(uint32_t *)(_frame + 988);
    r5 = *(uint32_t *)(_frame + 992);
    r6 = *(uint32_t *)(_frame + 996);
    r7 = *(uint32_t *)(_frame + 1000);
    r8 = *(uint32_t *)(_frame + 1004);
    r9 = *(uint32_t *)(_frame + 1008);
    r10 = *(uint32_t *)(_frame + 1012);
    r11 = *(uint32_t *)(_frame + 1016);
    return r0;
L082ad9e8:
    r3 = 0x04025B98u;
    *(volatile uint32_t *)((_frame + 968)) = (uint32_t)r3;
    r2 = 0x100Eu;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + r2));
    if (r2 != 0) goto L082ad9f8;
L082ad9f4:
    r3 = 0x0000000Cu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082ad9c4;
L082ad9f8:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 5));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082adad6;
L082ad9fe:
    r3 = *(volatile uint32_t *)((_frame + 968));
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    { int64_t _d = (int64_t)(r2) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r3)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082ad9f4;
L082ada08:
    r1 = r4 + 0x000002B0u;
    r0 = 0x0000003Eu;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082d2fdc(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082ad9f4;
L082ada16:
    r5 = 0x14242DCCu;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 56));
    { int64_t _d = (int64_t)(r2) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000000u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082adae6;
L082ada1e:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 5));
    r3 = (r3 & 0x000000F0u);
    { int64_t _d = (int64_t)(r3) - (0x00000060u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000060u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r11 = 0x00000001u;
    }
    if (!fZ) {
        r11 = 0x00000000u;
    }
    if (!fZ) goto L082ada3c;
L082ada32:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 4));
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    { int64_t _d = (int64_t)(r3) - (r0);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r0)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r0 = 0x00000001u;
    }
L082ada3c:
    r1 = *(volatile uint32_t *)((_frame + 968));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 5));
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1));
    *(volatile uint32_t *)((_frame + 976)) = (uint32_t)r3;
    { int64_t _d = (int64_t)(r1) - (0x000000FFu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x000000FFu)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r0 & 0xFFu;
    if (fZ) goto L082ada66;
L082ada4a:
    r0 = *(volatile uint32_t *)((_frame + 976));
    r0 = sh_lsl(r0, 0x00000018u);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (fN) goto L082ada66;
L082ada50:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 4));
    { int64_t _d = (int64_t)(r2) - (r1);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r1)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082ada66;
L082ada56:
    r1 = 0x0832F928u;
    r0 = 0x0832E881u;
    *(volatile uint32_t *)((_frame + 980)) = (uint32_t)r3;
    r2 = 0x0721u;
    r0 = ext_08267dd4(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)((_frame + 980));
L082ada66:
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082ada80;
L082ada6a:
    r2 = *(volatile uint32_t *)((_frame + 976));
    r2 = sh_lsl(r2, 0x00000018u);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (fN) goto L082ada80;
L082ada70:
    r1 = 0x0832F928u;
    r0 = 0x0832E881u;
    *(volatile uint32_t *)((_frame + 976)) = (uint32_t)r3;
    r2 = 0x072Bu;
    r0 = ext_08267dd4(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)((_frame + 976));
L082ada80:
    { int64_t _d = (int64_t)(r10) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r10) ^ (0x00000000u)) & ((r10) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082adb6e;
L082ada86:
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082adb22;
L082ada8a:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 52));
    r3 = (r3 & 0x000000FDu);
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082adb02;
L082ada96:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 8));
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 54));
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3));
    { int64_t _d = (int64_t)(r2) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r3)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082adb02;
L082adaa0:
    r3 = *(volatile uint32_t *)((_frame + 968));
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    { int64_t _d = (int64_t)(r2) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r3)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082adab6;
L082adaaa:
    r1 = 0x0832F928u;
    r0 = 0x0832E881u;
    r2 = 0x0735u;
    r0 = ext_08267dd4(r0, r1, r2, r3);
L082adab6:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 56));
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 4));
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000008u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082d487c(r0, r1, r2, r3);
    if (r0 != 0) goto L082adaec;
L082adac6:
    r4 = 0x00000001u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082adac8:
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 52)) = (uint8_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 8));
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3));
L082adad2:
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 54)) = (uint16_t)r3;
    goto L082ad9ca;
L082adad6:
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082ada08;
L082adada:
    r3 = *(volatile uint32_t *)((_frame + 968));
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    { int64_t _d = (int64_t)(r2) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r3)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082ad9f4;
L082adae4:
    goto L082ada08;
L082adae6:
    r11 = r2;
    r3 = r2;
    goto L082ada80;
L082adaec:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0));
    r3 = r3 + r0;
    r2 = 0x00000009u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 2)) = (uint8_t)r2;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 3)) = (uint8_t)r2;
    r1 = 0x00000011u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = r0;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 56));
    r0 = ext_082d49f8(r0, r1, r2, r3);
L082adb02:
    r3 = 0x00000002u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 52)) = (uint8_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6 + 3));
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    *(volatile uint32_t *)((_frame + 960)) = (uint32_t)r3;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r2;
L082adb16:
    r0 = ext_0829b988(r0, r1, r2, r3);
    r4 = r0 ? (uint32_t)__builtin_clz(r0) : 32u;
    r4 = sh_lsr(r4, 0x00000005u);
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    goto L082adac8;
L082adb22:
    { int64_t _d = (int64_t)(r11) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r11) ^ (0x00000000u)) & ((r11) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082adb4c;
L082adb28:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7));
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    { int64_t _d = (int64_t)(r2) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000003u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r1 = 0x0000001Bu;
    }
    if (!fZ) {
        r1 = 0x00000014u;
    }
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082d487c(r0, r1, r2, r3);
    r1 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082adac6;
L082adb40:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7));
    { int64_t _d = (int64_t)(r3) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000003u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r4;
    if (!fZ) goto L082adb68;
L082adb48:
    r0 = ext_082d4914(r0, r1, r2, r3);
L082adb4c:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7));
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    { int64_t _d = (int64_t)(r3) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000003u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6 + 3));
    *(volatile uint32_t *)((_frame + 960)) = (uint32_t)r3;
    r2 = 0x00000001u;
    r3 = (r11 ^ 0x00000001u);
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r1 = 0x00000003u;
    }
    if (!fZ) {
        r1 = 0x00000002u;
    }
    goto L082adb16;
L082adb68:
    r0 = ext_082d4994(r0, r1, r2, r3);
    goto L082adb4c;
L082adb6e:
    { int64_t _d = (int64_t)(r11) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r11) ^ (0x00000000u)) & ((r11) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082adb98;
L082adb74:
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    r3 = r10;
    r1 = 0x00000008u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082d487c(r0, r1, r2, r3);
    r2 = r0;
    if (r0 == 0) goto L082adbbc;
L082adb84:
    r1 = 0x00000011u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r4;
    r0 = ext_082d49f8(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    r1 = 0x060C5E0Au;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r10;
    r0 = ext_081fd344(r0, r1, r2, r3);
L082adb98:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6 + 3));
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    *(volatile uint32_t *)((_frame + 960)) = (uint32_t)r3;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = (r11 ^ 0x00000001u);
    r1 = 0x00000004u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0829b988(r0, r1, r2, r3);
    r4 = r0 ? (uint32_t)__builtin_clz(r0) : 32u;
    r4 = sh_lsr(r4, 0x00000005u);
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
L082adbb2:
    r3 = 0x00000004u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 52)) = (uint8_t)r3;
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082adad2;
L082adbbc:
    r4 = 0x00000001u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082adbb2;
L082adbc0:
    r0 = ext_08309150(r0, r1, r2, r3);
    goto L082ad9e0;
L082adbc6:
    r4 = 0x00000001u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082ad9e0;
L082adbe8:
    *(uint32_t *)(_frame + 992) = r0;
    *(uint32_t *)(_frame + 996) = r1;
    *(uint32_t *)(_frame + 1000) = r2;
    *(uint32_t *)(_frame + 1004) = r3;
    *(uint32_t *)(_frame + 1008) = r4;
    *(uint32_t *)(_frame + 1012) = r5;
    *(uint32_t *)(_frame + 1016) = r6;
    *(uint32_t *)(_frame + 1020) = lr_;
    r6 = r0;
    r4 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0));
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0xFDC5u;
    r0 = ext_082abdb2(r0, r1, r2, r3);
    r5 = r0;
    if (r0 == 0) goto L082adc12;
L082adbfc:
    r4 = r4 + r6;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 3));
    r0 = ext_081df5cc(r0, r1, r2, r3);
    r0 = ext_0829ba9c(r0, r1, r2, r3);
    if (r0 != 0) goto L082adc16;
L082adc0c:
    r0 = r5;
    r0 = ext_08309150(r0, r1, r2, r3);
L082adc12:
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082adcc0;
L082adc16:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 7));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 11));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 28));
    r4 = 0xB0010000u;
    r1 = 0x14242DCCu;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 28));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 24)) = (uint32_t)r2;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 40)) = (uint32_t)r3;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 1380)) = (uint32_t)r2;
    { uint64_t _s = (uint64_t)(r2) + (0x00000078u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r2) ^ _res) & ((0x00000078u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 1384)) = (uint32_t)r2;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 1400)) = (uint32_t)r3;
    { uint64_t _s = (uint64_t)(r3) + (0x0000008Cu);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x0000008Cu) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 1404)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 1408));
    r2 = 0x00000014u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = (r3 & ~0x0000FFFFu) | ((r2 << 0) & 0x0000FFFFu);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 1408)) = (uint32_t)r3;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 1380));
    r0 = ext_081df5cc(r0, r1, r2, r3);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 1380)) = (uint32_t)r0;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 1384));
    r0 = ext_081df5cc(r0, r1, r2, r3);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 1384)) = (uint32_t)r0;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 1400));
    r0 = ext_081df5cc(r0, r1, r2, r3);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 1400)) = (uint32_t)r0;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 1404));
    r0 = ext_081df5cc(r0, r1, r2, r3);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 1404)) = (uint32_t)r0;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 1400));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 1404));
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 1380));
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 1384));
    *(volatile uint32_t *)((_frame + 992)) = (uint32_t)r2;
    *(volatile uint32_t *)((_frame + 996)) = r1;
    *(volatile uint32_t *)((uint8_t *)((_frame + 996)) + 4) = r0;
    r2 = 0x00000004u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x060C5E5Cu;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fd344(r0, r1, r2, r3);
    r3 = 0x142423F3u;
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3)) = (uint8_t)r4;
    r3 = 0x142423EFu;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3)) = (uint8_t)r4;
    r3 = 0x14208AE0u;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    r2 = 0xFFFFFFFFu;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3)) = (uint32_t)r2;
    r0 = r6;
    r0 = ext_08309150(r0, r1, r2, r3);
    r0 = r5;
    r0 = ext_082abc2c(r0, r1, r2, r3);
    r0 = r4;
L082adcc0:
    r4 = *(uint32_t *)(_frame + 1008);
    r5 = *(uint32_t *)(_frame + 1012);
    r6 = *(uint32_t *)(_frame + 1016);
    return r0;
L082add34:
    *(uint32_t *)(_frame + 992) = r0;
    *(uint32_t *)(_frame + 996) = r1;
    *(uint32_t *)(_frame + 1000) = r4;
    *(uint32_t *)(_frame + 1004) = r5;
    *(uint32_t *)(_frame + 1008) = r6;
    *(uint32_t *)(_frame + 1012) = r7;
    *(uint32_t *)(_frame + 1016) = r8;
    *(uint32_t *)(_frame + 1020) = lr_;
    r7 = r0;
    r4 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0));
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0xFDC1u;
    r0 = ext_082abdb2(r0, r1, r2, r3);
    r5 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082ade12;
L082add4c:
    r4 = r4 + r7;
    r8 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0));
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 3));
    r0 = ext_082d0d34(r0, r1, r2, r3);
    r6 = r0;
    if (r0 != 0) goto L082add7a;
L082add5e:
    r8 = r8 + r5;
    r3 = 0x00000002u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + 5)) = (uint8_t)r3;
L082add66:
    r0 = r7;
    r0 = ext_08309150(r0, r1, r2, r3);
    r0 = r5;
    r0 = ext_082abc2c(r0, r1, r2, r3);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082add74:
    r4 = *(uint32_t *)(_frame + 1000);
    r5 = *(uint32_t *)(_frame + 1004);
    r6 = *(uint32_t *)(_frame + 1008);
    r7 = *(uint32_t *)(_frame + 1012);
    r8 = *(uint32_t *)(_frame + 1016);
    return r0;
L082add7a:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 7));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* itttt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r3 = 0x1039u;
    }
    if (fZ) {
        r2 = 0x04025B98u;
    }
    if (fZ) {
        r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 3));
    }
    if (fZ) {
        *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2 + r3)) = (uint16_t)r1;
    }
    r3 = 0x14242DCCu;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 56));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082addfa;
L082add94:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 5));
    r2 = (r2 & 0x000000F0u);
    { int64_t _d = (int64_t)(r2) - (0x00000030u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000030u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r2 = 0x00000001u;
    }
L082adda0:
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 7));
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 4));
    if (r0 != 0) goto L082addfe;
L082adda6:
    r3 = 0x142423EFu;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3));
    if (r3 == 0) goto L082addfe;
L082addac:
    r12 = 0x14208ADCu;
    r12 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r12));
    { int64_t _d = (int64_t)(r12) - (r1);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r12) ^ (r1)) & ((r12) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082addfe;
L082addb8:
    if (r2 == 0) goto L082addfe;
L082addba:
    r1 = 0x060C5EB0u;
    *(volatile uint32_t *)((_frame + 992)) = (uint32_t)r12;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fd344(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 4));
    r1 = 0x04025B98u;
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 5));
    r0 = 0x000001B4u;
    r3 = r0 * r3 + r1;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 1820)) = (uint16_t)r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 7));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 1822)) = (uint8_t)r2;
L082adde0:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 7));
    *(volatile uint32_t *)((_frame + 996)) = (uint32_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 5));
    *(volatile uint32_t *)((_frame + 992)) = (uint32_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 3));
    r1 = 0x060C5EF3u;
    r2 = 0x00000003u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fd344(r0, r1, r2, r3);
    goto L082add66;
L082addfa:
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082adda0;
L082addfe:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 5));
    { uint64_t _s = (uint64_t)(r6) + (0x00000006u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r6) ^ _res) & ((0x00000006u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    r0 = ext_0829ba58(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082adde0;
L082ade0c:
    r0 = r5;
    r0 = ext_08309150(r0, r1, r2, r3);
L082ade12:
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082add74;
L082adf80:
    *(uint32_t *)(_frame + 992) = r0;
    *(uint32_t *)(_frame + 996) = r1;
    *(uint32_t *)(_frame + 1000) = r2;
    *(uint32_t *)(_frame + 1004) = r4;
    *(uint32_t *)(_frame + 1008) = r5;
    *(uint32_t *)(_frame + 1012) = r6;
    *(uint32_t *)(_frame + 1016) = r7;
    *(uint32_t *)(_frame + 1020) = lr_;
    r6 = r0;
    r5 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0));
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0xFDC2u;
    r0 = ext_082abdb2(r0, r1, r2, r3);
    r7 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082ae05a;
L082adf96:
    r4 = 0x04025B98u;
    r1 = 0x060C5FC7u;
    r3 = 0x101Cu;
    r2 = 0x102Fu;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + r3));
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + r2));
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 6));
    *(volatile uint32_t *)((_frame + 992)) = (uint32_t)r2;
    r5 = r5 + r6;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fd344(r0, r1, r2, r3);
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 6));
    r1 = 0x142423F1u;
    r0 = 0x1424535Eu;
    r3 = (r2 >> 6) & 0x00000001u;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1)) = (uint8_t)r3;
    r1 = 0x142423F2u;
    r2 = (r2 >> 5) & 0x00000001u;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1)) = (uint8_t)r2;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0)) = (uint8_t)r1;
    r0 = 0x14245386u;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0)) = (uint16_t)r1;
    r0 = 0x14245384u;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0)) = (uint16_t)r1;
    r1 = 0xFFFFFFFFu;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 552)) = (uint32_t)r1;
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 6));
    r0 = 0x1424535Fu;
    r1 = (r1 & 0x00000010u);
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ittte: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r1 = 0x00000001u;
    }
    if (!fZ) {
        *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0)) = (uint8_t)r1;
    }
    if (!fZ) {
        r1 = 0xB0010000u;
    }
    if (fZ) {
        *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0)) = (uint8_t)r1;
    }
    /* itttt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 260));
    }
    if (!fZ) {
        r1 = r1 + 0x00000C80u;
    }
    if (!fZ) {
        r1 = (r1 & ~0xF0000000u);
    }
    if (!fZ) {
        *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 552)) = (uint32_t)r1;
    }
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0));
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 992)) = r2;
    *(volatile uint32_t *)((uint8_t *)((_frame + 992)) + 4) = r1;
    r1 = 0x060C6017u;
    r2 = 0x00000003u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fd344(r0, r1, r2, r3);
    r0 = ext_082ade88(r0, r1, r2, r3);
    r3 = 0x102Fu;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 5));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + r3)) = (uint8_t)r2;
    r3 = 0x1039u;
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 3));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + r3)) = (uint16_t)r2;
    r3 = 0x101Cu;
    r5 = 0x00000000u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + r3));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2 + 4)) = (uint16_t)r5;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + r3));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 6)) = (uint16_t)r5;
    r0 = ext_082d5760(r0, r1, r2, r3);
    r0 = ext_081d9c68(r0, r1, r2, r3);
    r0 = ext_082d57f4(r0, r1, r2, r3);
    r0 = ext_081d9c58(r0, r1, r2, r3);
    r0 = ext_082d5804(r0, r1, r2, r3);
    r0 = r6;
    r0 = ext_08309150(r0, r1, r2, r3);
    r0 = r7;
    r0 = ext_082abc2c(r0, r1, r2, r3);
    r0 = r5;
L082ae056:
    r4 = *(uint32_t *)(_frame + 1004);
    r5 = *(uint32_t *)(_frame + 1008);
    r6 = *(uint32_t *)(_frame + 1012);
    r7 = *(uint32_t *)(_frame + 1016);
    return r0;
L082ae05a:
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082ae056;
L082ae088:
    *(uint32_t *)(_frame + 1008) = r4;
    *(uint32_t *)(_frame + 1012) = r5;
    *(uint32_t *)(_frame + 1016) = r6;
    *(uint32_t *)(_frame + 1020) = lr_;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0));
    r3 = r3 + r0;
    r5 = r0;
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 3));
    r0 = ext_082d0d34(r0, r1, r2, r3);
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = r0;
    r0 = 0xFDC4u;
    r0 = ext_082abdb2(r0, r1, r2, r3);
    r4 = r0;
    if (r0 == 0) goto L082ae0e2;
L082ae0a8:
    if (r6 != 0) goto L082ae0c2;
L082ae0aa:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0));
    r3 = r3 + r0;
    r2 = 0x0000000Cu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 5)) = (uint8_t)r2;
L082ae0b2:
    r0 = r5;
    r0 = ext_08309150(r0, r1, r2, r3);
    r0 = r4;
    r0 = ext_082abc2c(r0, r1, r2, r3);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082ae0c0:
    r4 = *(uint32_t *)(_frame + 1008);
    r5 = *(uint32_t *)(_frame + 1012);
    r6 = *(uint32_t *)(_frame + 1016);
    return r0;
L082ae0c2:
    r3 = 0x142423F5u;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3));
    { int64_t _d = (int64_t)(r2) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000000u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082ae0b2;
L082ae0ca:
    r0 = r2;
    r1 = 0x0605B4F2u;
    r0 = ext_081fd344(r0, r1, r2, r3);
    r2 = 0x142423F3u;
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2)) = (uint8_t)r3;
    r2 = 0x142423F0u;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2)) = (uint8_t)r3;
    r0 = ext_082d57d4(r0, r1, r2, r3);
    goto L082ae0b2;
L082ae0e2:
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082ae0c0;
L082ae0f8:
    *(uint32_t *)(_frame + 1008) = r3;
    *(uint32_t *)(_frame + 1012) = r4;
    *(uint32_t *)(_frame + 1016) = r5;
    *(uint32_t *)(_frame + 1020) = lr_;
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = r0;
    r0 = 0xFDC6u;
    r0 = ext_082abdb2(r0, r1, r2, r3);
    r4 = r0;
    if (r0 == 0) goto L082ae11a;
L082ae10a:
    r0 = r5;
    r0 = ext_08309150(r0, r1, r2, r3);
    r0 = r4;
    r0 = ext_082abc2c(r0, r1, r2, r3);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082ae118:
    r3 = *(uint32_t *)(_frame + 1008);
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    return r0;
L082ae11a:
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082ae118;
L082ae120:
    *(uint32_t *)(_frame + 976) = r0;
    *(uint32_t *)(_frame + 980) = r1;
    *(uint32_t *)(_frame + 984) = r2;
    *(uint32_t *)(_frame + 988) = r4;
    *(uint32_t *)(_frame + 992) = r5;
    *(uint32_t *)(_frame + 996) = r6;
    *(uint32_t *)(_frame + 1000) = r7;
    *(uint32_t *)(_frame + 1004) = r8;
    *(uint32_t *)(_frame + 1008) = r9;
    *(uint32_t *)(_frame + 1012) = r10;
    *(uint32_t *)(_frame + 1016) = r11;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = r0;
    r5 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0));
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0xFDC7u;
    r0 = ext_082abdb2(r0, r1, r2, r3);
    r7 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082ae1ce;
L082ae138:
    r5 = r5 + r4;
    r1 = 0x0605BA40u;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 3));
    r10 = 0x04026C30u;
    r11 = 0x060C6081u;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fd344(r0, r1, r2, r3);
    r8 = 0x00000000u;
L082ae154:
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 3));
    r6 = r8 & 0xFFu;
    { int64_t _d = (int64_t)(r6) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (r2)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fC) goto L082ae174;
L082ae160:
    r0 = r4;
    r0 = ext_08309150(r0, r1, r2, r3);
    r0 = r7;
    r0 = ext_082abc2c(r0, r1, r2, r3);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082ae16e:
    r4 = *(uint32_t *)(_frame + 988);
    r5 = *(uint32_t *)(_frame + 992);
    r6 = *(uint32_t *)(_frame + 996);
    r7 = *(uint32_t *)(_frame + 1000);
    r8 = *(uint32_t *)(_frame + 1004);
    r9 = *(uint32_t *)(_frame + 1008);
    r10 = *(uint32_t *)(_frame + 1012);
    r11 = *(uint32_t *)(_frame + 1016);
    return r0;
L082ae174:
    r1 = r5 + sh_lsl(r6, 3u);
    r2 = r6 + 0x0000056Au;
    r2 = r10 + sh_lsl(r2, 2u);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 5));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 4)) = (uint32_t)r3;
    r9 = r6 + 0x0000056Eu;
    r2 = r10 + sh_lsl(r9, 2u);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 9));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 4)) = (uint32_t)r1;
    if (r3 == 0) goto L082ae1aa;
L082ae196:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 20));
    *(volatile uint32_t *)((_frame + 980)) = (uint32_t)r2;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    *(volatile uint32_t *)((_frame + 976)) = (uint32_t)r3;
    r2 = 0x00000003u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r6;
    r1 = r11;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fd344(r0, r1, r2, r3);
L082ae1aa:
    r9 = r10 + sh_lsl(r9, 2u);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r9 + 4));
    if (r3 == 0) goto L082ae1c8;
L082ae1b4:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 20));
    *(volatile uint32_t *)((_frame + 980)) = (uint32_t)r2;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    *(volatile uint32_t *)((_frame + 976)) = (uint32_t)r3;
    r1 = 0x060C60D8u;
    r3 = r6;
    r2 = 0x00000003u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fd344(r0, r1, r2, r3);
L082ae1c8:
    r8 = r8 + 0x00000001u;
    goto L082ae154;
L082ae1ce:
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082ae16e;
L082ae1e4:
    *(uint32_t *)(_frame + 1008) = r4;
    *(uint32_t *)(_frame + 1012) = r5;
    *(uint32_t *)(_frame + 1016) = r6;
    *(uint32_t *)(_frame + 1020) = lr_;
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0));
    r4 = r0;
    r0 = 0xFDCCu;
    r0 = ext_082abdb2(r0, r1, r2, r3);
    r5 = r0;
    if (r0 == 0) goto L082ae21a;
L082ae1f8:
    r6 = r6 + r4;
    r2 = 0x14245EB5u;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 3));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2)) = (uint8_t)r3;
    r1 = 0x060C612Fu;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fd344(r0, r1, r2, r3);
    r0 = r4;
    r0 = ext_08309150(r0, r1, r2, r3);
    r0 = r5;
    r0 = ext_082abc2c(r0, r1, r2, r3);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082ae218:
    r4 = *(uint32_t *)(_frame + 1008);
    r5 = *(uint32_t *)(_frame + 1012);
    r6 = *(uint32_t *)(_frame + 1016);
    return r0;
L082ae21a:
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082ae218;
L082ae228:
    *(uint32_t *)(_frame + 992) = r0;
    *(uint32_t *)(_frame + 996) = r1;
    *(uint32_t *)(_frame + 1000) = r2;
    *(uint32_t *)(_frame + 1004) = r4;
    *(uint32_t *)(_frame + 1008) = r5;
    *(uint32_t *)(_frame + 1012) = r6;
    *(uint32_t *)(_frame + 1016) = r7;
    *(uint32_t *)(_frame + 1020) = lr_;
    r6 = r0;
    r4 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0));
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0xFDCEu;
    r0 = ext_082abdb2(r0, r1, r2, r3);
    r5 = r0;
    if (r0 == 0) goto L082ae29a;
L082ae23c:
    r4 = r4 + r6;
    r7 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 5));
    *(volatile uint32_t *)((_frame + 996)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 6));
    *(volatile uint32_t *)((_frame + 992)) = (uint32_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 3));
    r1 = 0x060C6162u;
    r2 = 0x00000003u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fd344(r0, r1, r2, r3);
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 3));
    r0 = ext_082d0d34(r0, r1, r2, r3);
    r3 = r0;
    if (r0 != 0) goto L082ae27a;
L082ae262:
    r7 = r7 + r5;
    r3 = 0x00000002u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 5)) = (uint8_t)r3;
L082ae268:
    r0 = r6;
    r0 = ext_08309150(r0, r1, r2, r3);
    r0 = r5;
    r0 = ext_082abc2c(r0, r1, r2, r3);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082ae276:
    r4 = *(uint32_t *)(_frame + 1004);
    r5 = *(uint32_t *)(_frame + 1008);
    r6 = *(uint32_t *)(_frame + 1012);
    r7 = *(uint32_t *)(_frame + 1016);
    return r0;
L082ae27a:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 428));
    { int64_t _d = (int64_t)(r2) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000000u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082ae268;
L082ae282:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 431));
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 6));
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 5));
    if (r0 == 0) goto L082ae294;
L082ae28c:
    r2 = (r2 | r1);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082ae28e:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 431)) = (uint8_t)r2;
    goto L082ae268;
L082ae294:
    r2 = (r2 & ~r1);
    goto L082ae28e;
L082ae29a:
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082ae276;
L082ae368:
    *(uint32_t *)(_frame + 992) = r0;
    *(uint32_t *)(_frame + 996) = r1;
    *(uint32_t *)(_frame + 1000) = r2;
    *(uint32_t *)(_frame + 1004) = r4;
    *(uint32_t *)(_frame + 1008) = r5;
    *(uint32_t *)(_frame + 1012) = r6;
    *(uint32_t *)(_frame + 1016) = r7;
    *(uint32_t *)(_frame + 1020) = lr_;
    r5 = r0;
    r7 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0));
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0xFE23u;
    r0 = ext_082abdb2(r0, r1, r2, r3);
    r6 = r0;
    if (r0 == 0) goto L082ae3b6;
L082ae37c:
    r4 = 0x14245CA4u;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4));
    r7 = r7 + r5;
    if (r3 == 0) goto L082ae390;
L082ae384:
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 3)) = (uint8_t)r3;
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 3));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 4)) = (uint8_t)r0;
    r0 = ext_082ae2a4(r0, r1, r2, r3);
L082ae390:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4));
    *(volatile uint32_t *)((_frame + 996)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1));
    *(volatile uint32_t *)((_frame + 992)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 3));
    r1 = 0x060C6228u;
    r2 = 0x00000003u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fd344(r0, r1, r2, r3);
    r0 = r5;
    r0 = ext_08309150(r0, r1, r2, r3);
    r0 = r6;
    r0 = ext_082abc2c(r0, r1, r2, r3);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082ae3b2:
    r4 = *(uint32_t *)(_frame + 1004);
    r5 = *(uint32_t *)(_frame + 1008);
    r6 = *(uint32_t *)(_frame + 1012);
    r7 = *(uint32_t *)(_frame + 1016);
    return r0;
L082ae3b6:
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082ae3b2;
    return r0;
}

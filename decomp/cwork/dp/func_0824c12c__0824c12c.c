/*
 * func_0824c12c — S865 CM4 image, flash 0x0824C12C, 1928 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x0824c12c  push.w {r4, r5, r6, r7, r8, sb, sl, fp, lr}
 *   0x0824c130  sub sp, #0x44
 *   0x0824c132  mov r7, r0
 *   0x0824c134  ldr r4, [sp, #0x68]
 *   0x0824c136  mov r5, r2
 *   0x0824c138  mov r6, r3
 *   0x0824c13a  cmp r1, #0x10
 *   0x0824c13c  bhi.w #0x824c382
 *   0x0824c140  tbh [pc, r1, lsl #1]
 *   0x0824c166  cbnz r2, #0x824c18e
 *   0x0824c168  ldr r1, [pc, #0x2c0]
 *   0x0824c16a  ldr r0, [pc, #0x2c4]
 *   0x0824c16c  bl #0x8309260
 *   0x0824c170  ldr r0, [pc, #0x2c0]
 *   0x0824c172  str r0, [r7]
 *   0x0824c174  movs r2, #0x40
 *   0x0824c176  mov r1, r5
 *   0x0824c178  bl #0x82665c0
 *   0x0824c17c  ldr r3, [r7]
 *   0x0824c17e  movs r2, #0xfe
 *   0x0824c180  str r5, [r3]
 *   0x0824c182  strb r2, [r3, #9]
 *   0x0824c184  strb r5, [r3, #7]
 *   0x0824c186  bl #0x8255548
 *   0x0824c18a  bl #0x824d278
 *   0x0824c18e  movs r4, #1
 *   0x0824c190  b #0x824c2ae
 *   0x0824c192  mov r2, r6
 *   0x0824c194  mov r1, r5
 *   0x0824c196  mov r0, r7
 *   0x0824c198  bl #0x824b9d8
 *   0x0824c19c  b #0x824c1b6
 *   0x0824c19e  mov r3, r2
 *   0x0824c1a0  ldr r1, [pc, #0x294]
 *   0x0824c1a2  ldr r0, [pc, #0x28c]
 *   0x0824c1a4  movs r2, #1
 *   0x0824c1a6  bl #0x8309260
 *   0x0824c1aa  mov r3, r4
 *   0x0824c1ac  mov r2, r6
 *   0x0824c1ae  mov r1, r5
 *   0x0824c1b0  mov r0, r7
 *   0x0824c1b2  bl #0x824c924
 *   0x0824c1b6  mov r4, r0
 *   0x0824c1b8  b #0x824c2ae
 *   0x0824c1ba  ldr r0, [r0]
 *   0x0824c1bc  cmp r0, #0
 *   0x0824c1be  beq #0x824c1b6
 *   0x0824c1c0  bl #0x824b884
 *   0x0824c1c4  mov r3, r4
 *   0x0824c1c6  mov r2, r6
 *   0x0824c1c8  mov r1, r5
 *   0x0824c1ca  mov r8, r0
 *   0x0824c1cc  mov r0, r7
 *   0x0824c1ce  bl #0x824ca10
 *   0x0824c1d2  mov r4, r0
 *   0x0824c1d4  bl #0x8221b84
 *   0x0824c1d8  movs r1, #0x14
 *   0x0824c1da  mov r0, r6
 *   0x0824c1dc  bl #0x82522b4
 *   0x0824c1e0  ldr r3, [pc, #0x258]
 *   0x0824c1e2  cmp r5, r3
 *   0x0824c1e4  beq #0x824c282
 *   0x0824c1e6  adds r3, #2
 *   0x0824c1e8  cmp r5, r3
 *   0x0824c1ea  bne #0x824c2ae
 *   0x0824c1ec  cmp r6, #0
 *   0x0824c1ee  beq #0x824c2ae
 *   0x0824c1f0  ldrb r3, [r0]
 *   0x0824c1f2  lsls r3, r3, #0x19
 *   0x0824c1f4  bpl #0x824c22c
 *   0x0824c1f6  bl #0x821e998
 *   0x0824c1fa  movs r2, #6
 *   0x0824c1fc  mov r1, r0
 *   0x0824c1fe  mov r0, r6
 *   0x0824c200  bl #0x83056a8
 *   0x0824c204  cmp r0, #0
 *   0x0824c206  beq #0x824c2ae
 *   0x0824c208  ldrb r3, [r6, #6]
 *   0x0824c20a  cbz r3, #0x824c21a
 *   0x0824c20c  subs r2, r3, #2
 *   0x0824c20e  cmp r2, #1
 *   0x0824c210  bls #0x824c216
 *   0x0824c212  ldrb r2, [r6, #7]
 *   0x0824c214  cbz r2, #0x824c266
 *   0x0824c216  cmp r3, #5
 *   0x0824c218  beq #0x824c2ae
 *   0x0824c21a  ldrb r0, [r6, #7]
 *   0x0824c21c  cmp r0, #5
 *   0x0824c21e  ite ne
 *   0x0824c220  movs r0, #0
 *   0x0824c222  movs r0, #1
 *   0x0824c224  cmp r0, #0
 *   0x0824c226  beq #0x824c2ae
 *   0x0824c228  movs r1, #0x18
 *   0x0824c22a  b #0x824c296
 *   0x0824c22c  ldrd r2, r3, [r6, #8]
 *   0x0824c230  lsls r7, r2, #0x17
 *   0x0824c232  bmi #0x824c240
 *   0x0824c234  lsls r6, r3, #0x17
 *   0x0824c236  bpl #0x824c240
 *   0x0824c238  bl #0x81fe100
 *   0x0824c23c  cmp r0, #2
 *   0x0824c23e  b #0x824c21e
 *   0x0824c240  bic.w r3, r3, r2
 *   0x0824c244  lsls r0, r3, #0x17
 *   0x0824c246  bpl #0x824c2ae
 *   0x0824c248  sub.w r1, r8, #3
 *   0x0824c24c  ldr r3, [pc, #0x1f0]
 *   0x0824c24e  rsbs r5, r1, #0
 *   0x0824c250  adcs r5, r1
 *   0x0824c252  ldrb r1, [r3]
 *   0x0824c254  movs r2, #0
 *   0x0824c256  cbz r1, #0x824c264
 *   0x0824c258  strb r2, [r3]
 *   0x0824c25a  mov r1, r2
 *   0x0824c25c  movs r3, #1
 *   0x0824c25e  mov r0, r2
 *   0x0824c260  bl #0x82480d8
 *   0x0824c264  cbz r5, #0x824c2ae
 *   0x0824c266  movs r1, #0x1b
 *   0x0824c268  movs r0, #1
 *   0x0824c26a  bl #0x8240854
 *   0x0824c26e  ldr r3, [pc, #0x1d4]
 *   0x0824c270  movs r0, #0
 *   0x0824c272  strd r0, r3, [sp, #8]
 *   0x0824c276  strd r0, r0, [sp]
 *   0x0824c27a  movs r3, #0x1b
 *   0x0824c27c  movs r2, #1
 *   0x0824c27e  movs r1, #4
 *   0x0824c280  b #0x824c2f2
 *   0x0824c282  cbz r6, #0x824c2ae
 *   0x0824c284  ldrb r3, [r6]
 *   0x0824c286  cmp r3, #2
 *   0x0824c288  beq #0x824c29e
 *   0x0824c28a  cbnz r3, #0x824c2ae
 *   0x0824c28c  movs r1, #0x18
 *   0x0824c28e  movs r0, #1
 *   0x0824c290  bl #0x8240854
 *   0x0824c294  movs r1, #0x1b
 *   0x0824c296  movs r0, #1
 *   0x0824c298  bl #0x8240854
 *   0x0824c29c  b #0x824c2ae
 *   0x0824c29e  bl #0x821f5e4
 *   0x0824c2a2  cbnz r0, #0x824c2b6
 *   0x0824c2a4  movs r1, #1
 *   0x0824c2a6  ldr r2, [pc, #0x19c]
 *   0x0824c2a8  mov r0, r1
 *   0x0824c2aa  bl #0x8248154
 *   0x0824c2ae  mov r0, r4
 *   0x0824c2b0  add sp, #0x44
 *   0x0824c2b2  pop.w {r4, r5, r6, r7, r8, sb, sl, fp, pc}
 *   0x0824c2b6  movs r1, #0x18
 *   0x0824c2b8  movs r0, #1
 *   0x0824c2ba  bl #0x8240854
 *   0x0824c2be  movs r1, #0x1b
 *   0x0824c2c0  movs r0, #1
 *   0x0824c2c2  bl #0x8240854
 *   0x0824c2c6  movs r5, #0
 *   0x0824c2c8  movw r3, #0x2710
 *   0x0824c2cc  strd r5, r3, [sp, #8]
 *   0x0824c2d0  movs r2, #1
 *   0x0824c2d2  movs r3, #0x18
 *   0x0824c2d4  movs r1, #4
 *   0x0824c2d6  strd r5, r5, [sp]
 *   0x0824c2da  mov r0, r5
 *   0x0824c2dc  bl #0x824079c
 *   0x0824c2e0  ldr r3, [pc, #0x164]
 *   0x0824c2e2  strd r5, r5, [sp]
 *   0x0824c2e6  strd r5, r3, [sp, #8]
 *   0x0824c2ea  movs r2, #1
 *   0x0824c2ec  movs r3, #0x1b
 *   0x0824c2ee  movs r1, #4
 *   0x0824c2f0  mov r0, r5
 *   0x0824c2f2  bl #0x824079c
 *   0x0824c2f6  b #0x824c2ae
 *   0x0824c2f8  ldr r0, [r0]
 *   0x0824c2fa  cmp r0, #0
 *   0x0824c2fc  beq.w #0x824c1b6
 *   0x0824c300  add r2, sp, #0x2c
 *   0x0824c302  add r1, sp, #0x1c
 *   0x0824c304  mov r0, r5
 *   0x0824c306  bl #0x8252500
 *   0x0824c30a  mov r3, r4
 *   0x0824c30c  mov r2, r6
 *   0x0824c30e  mov r1, r5
 *   0x0824c310  mov r0, r7
 *   0x0824c312  bl #0x824cec0
 *   0x0824c316  ldrb.w r3, [sp, #0x1c]
 *   0x0824c31a  cmp r3, #4
 *   0x0824c31c  mov r4, r0
 *   0x0824c31e  bne #0x824c2ae
 *   0x0824c320  ldrb.w r3, [sp, #0x2c]
 *   0x0824c324  cmp r3, #0
 *   0x0824c326  bne #0x824c2ae
 *   0x0824c328  ldr r0, [r7]
 *   0x0824c32a  bl #0x824b8a4
 *   0x0824c32e  b #0x824c2ae
 *   0x0824c330  ldr r3, [pc, #0x118]
 *   0x0824c332  cmp r2, r3
 *   0x0824c334  bne #0x824c382
 *   0x0824c336  cbz r6, #0x824c382
 *   0x0824c338  movs r2, #1
 *   0x0824c33a  ldrb r3, [r6]
 *   0x0824c33c  ldr r1, [pc, #0x110]
 *   0x0824c33e  ldr r0, [pc, #0xf0]
 *   0x0824c340  bl #0x8309260
 *   0x0824c344  movs r0, #0
 *   0x0824c346  bl #0x82482a4
 *   0x0824c34a  ldrb r2, [r6]
 *   0x0824c34c  cbz r2, #0x824c386
 *   0x0824c34e  ldr r1, [pc, #0x104]
 *   0x0824c350  ldr r0, [pc, #0xdc]
 *   0x0824c352  movs r2, #0
 *   0x0824c354  bl #0x8309260
 *   0x0824c358  movs r1, #1
 *   0x0824c35a  ldr r2, [pc, #0xe8]
 *   0x0824c35c  mov r0, r1
 *   0x0824c35e  bl #0x8248154
 *   0x0824c362  movs r2, #0
 *   0x0824c364  movs r1, #0x1e
 *   0x0824c366  movs r0, #0x11
 *   0x0824c368  bl #0x8253976
 *   0x0824c36c  movs r1, #0
 *   0x0824c36e  movs r2, #0x10
 *   0x0824c370  add r0, sp, #0x2c
 *   0x0824c372  bl #0x82665c0
 *   0x0824c376  movs r3, #0xa
 *   0x0824c378  movs r1, #0
 *   0x0824c37a  add r0, sp, #0x2c
 *   0x0824c37c  str r3, [sp, #0x2c]
 *   0x0824c37e  bl #0x8256ac0
 *   0x0824c382  movs r4, #0
 *   0x0824c384  b #0x824c2ae
 *   0x0824c386  movs r1, #0x1e
 *   0x0824c388  movs r0, #0x12
 *   0x0824c38a  bl #0x8253976
 *   0x0824c38e  bl #0x8256c74
 *   0x0824c392  b #0x824c382
 *   0x0824c394  ldr.w r8, [r0]
 *   0x0824c398  bl #0x8221b84
 *   0x0824c39c  mov r3, r4
 *   0x0824c39e  mov sb, r0
 *   0x0824c3a0  mov r2, r6
 *   0x0824c3a2  mov r1, r5
 *   0x0824c3a4  mov r0, r7
 *   0x0824c3a6  bl #0x824c928
 *   0x0824c3aa  cmp r5, #0x1b
 *   0x0824c3ac  mov r4, r0
 *   0x0824c3ae  beq.w #0x824c5d0
 *   0x0824c3b2  bhi #0x824c45c
 *   0x0824c3b4  cmp r5, #0xf
 *   0x0824c3b6  beq.w #0x824c5ac
 *   0x0824c3ba  bhi #0x824c416
 *   0x0824c3bc  cmp r5, #3
 *   0x0824c3be  beq.w #0x824c4ca
 *   0x0824c3c2  cmp r5, #4
 *   0x0824c3c4  beq.w #0x824c53a
 *   0x0824c3c8  subs r3, r5, #5
 *   0x0824c3ca  cmp r3, #6
 *   0x0824c3cc  bhi.w #0x824c2ae
 *   0x0824c3d0  bl #0x8221220
 *   0x0824c3d4  mov r4, r0
 *   0x0824c3d6  cbz r0, #0x824c3ec
 *   0x0824c3d8  bl #0x8221220
 *   0x0824c3dc  cmp r0, #1
 *   0x0824c3de  bne.w #0x824c716
 *   0x0824c3e2  bl #0x8220fc4
 *   0x0824c3e6  subs r4, r0, #1
 *   0x0824c3e8  it ne
 *   0x0824c3ea  movs r4, #1
 *   0x0824c3ec  ldr r1, [pc, #0x68]
 *   0x0824c3ee  ldr r0, [pc, #0x40]
 *   0x0824c3f0  mov r3, r5
 *   0x0824c3f2  movs r2, #1
 *   0x0824c3f4  bl #0x8309260
 *   0x0824c3f8  cmp r4, #0
 *   0x0824c3fa  bne.w #0x824c18e
 *   0x0824c3fe  cmp r5, #5
 *   0x0824c400  bne.w #0x824c71e
 *   0x0824c404  cmp r6, #0
 *   0x0824c406  beq.w #0x824c71a
 *   0x0824c40a  ldrb r2, [r6]
 *   0x0824c40c  movs r1, #1
 *   0x0824c40e  ldr r0, [r7]
 *   0x0824c410  bl #0x824b90c
 *   0x0824c414  b #0x824c18e
 *   0x0824c416  cmp r5, #0x10
 *   0x0824c418  beq.w #0x824c55e
 *   0x0824c41c  cmp r5, #0x18
 *   0x0824c41e  bne #0x824c3c8
 *   0x0824c420  movs r1, #1
 *   0x0824c422  ldr r2, [pc, #0x20]
 *   0x0824c424  mov r0, r1
 *   0x0824c426  bl #0x8248154
 *   0x0824c42a  b #0x824c55a
 *   0x0824c45c  cmp r5, #0x49
 *   0x0824c45e  beq.w #0x824c6c8
 *   0x0824c462  bhi #0x824c494
 *   0x0824c464  cmp r5, #0x2a
 *   0x0824c466  beq.w #0x824c5b8
 *   0x0824c46a  cmp r5, #0x2b
 *   0x0824c46c  bne #0x824c3c8
 *   0x0824c46e  ldr.w sb, [pc, #0x324]
 *   0x0824c472  ldr r1, [pc, #0x2f8]
 *   0x0824c474  ldrh.w r3, [sb]
 *   0x0824c478  ldr r0, [pc, #0x2f4]
 *   0x0824c47a  movs r2, #1
 *   0x0824c47c  bl #0x8309260
 *   0x0824c480  bl #0x8249ea0
 *   0x0824c484  ldr r3, [pc, #0x2ec]
 *   0x0824c486  cmp r0, #0
 *   0x0824c488  bne.w #0x824c636
 *   0x0824c48c  ldr r2, [pc, #0x2e8]
 *   0x0824c48e  ldrh r2, [r2]
 *   0x0824c490  strh r2, [r3]
 *   0x0824c492  b #0x824c3c8
 *   0x0824c494  cmp r5, #0x5e
 *   0x0824c496  beq #0x824c552
 *   0x0824c498  cmp r5, #0x71
 *   0x0824c49a  bne #0x824c3c8
 *   0x0824c49c  bl #0x82e65f4
 *   0x0824c4a0  ldrd r2, r1, [r0]
 *   0x0824c4a4  adds r2, r1, r2
 *   0x0824c4a6  beq.w #0x824c6fe
 *   0x0824c4aa  movs r3, #0x64
 *   0x0824c4ac  muls r3, r1, r3
 *   0x0824c4ae  udiv r3, r3, r2
 *   0x0824c4b2  uxtb r3, r3
 *   0x0824c4b4  lsls r3, r3, #8
 *   0x0824c4b6  orr r3, r3, #2
 *   0x0824c4ba  movs r2, #2
 *   0x0824c4bc  add r1, sp, #0x2c
 *   0x0824c4be  movs r0, #0x18
 *   0x0824c4c0  strh.w r3, [sp, #0x2c]
 *   0x0824c4c4  bl #0x8253080
 *   0x0824c4c8  b #0x824c3c8
 *   0x0824c4ca  bl #0x8253b3c
 *   0x0824c4ce  cbnz r0, #0x824c4f2
 *   0x0824c4d0  ldrb.w r3, [r8, #5]
 *   0x0824c4d4  cbz r3, #0x824c4f2
 *   0x0824c4d6  ands r1, r6, #0xff
 *   0x0824c4da  bne #0x824c534
 *   0x0824c4dc  movs r2, #0x10
 *   0x0824c4de  add r0, sp, #0x1c
 *   0x0824c4e0  str r1, [sp, #0x10]
 *   0x0824c4e2  bl #0x82665c0
 *   0x0824c4e6  movs r3, #0xa
 *   0x0824c4e8  ldr r1, [sp, #0x10]
 *   0x0824c4ea  str r3, [sp, #0x1c]
 *   0x0824c4ec  add r0, sp, #0x1c
 *   0x0824c4ee  bl #0x8256ac0
 *   0x0824c4f2  bl #0x824e350
 *   0x0824c4f6  cmp r0, #0
 *   0x0824c4f8  beq.w #0x824c3c8
 *   0x0824c4fc  movs r2, #0x12
 *   0x0824c4fe  movs r1, #0
 *   0x0824c500  add r0, sp, #0x2c
 *   0x0824c502  bl #0x82665c0
 *   0x0824c506  movs r1, #3
 *   0x0824c508  add r0, sp, #0x2c
 *   0x0824c50a  bl #0x8248914
 *   0x0824c50e  cmp r0, #2
 *   0x0824c510  bne.w #0x824c3c8
 *   0x0824c514  movs r1, #0x1b
 *   0x0824c516  movs r0, #1
 *   0x0824c518  bl #0x8240854
 *   0x0824c51c  movs r0, #0
 *   0x0824c51e  ldr r3, [pc, #0x25c]
 *   0x0824c520  strd r0, r0, [sp]
 *   0x0824c524  strd r0, r3, [sp, #8]
 *   0x0824c528  movs r3, #0x1b
 *   0x0824c52a  movs r2, #1
 *   0x0824c52c  movs r1, #4
 *   0x0824c52e  bl #0x824079c
 *   0x0824c532  b #0x824c3c8
 *   0x0824c534  bl #0x8256c74
 *   0x0824c538  b #0x824c4f2
 *   0x0824c53a  ldrb.w r3, [r8]
 *   0x0824c53e  cmp r3, #0
 *   0x0824c540  beq.w #0x824c3c8
 *   0x0824c544  movs r3, #0
 *   0x0824c546  strb.w r3, [r8, #4]
 *   0x0824c54a  mov r0, r8
 *   0x0824c54c  bl #0x824b8a4
 *   0x0824c550  b #0x824c55a
 *   0x0824c552  ldrb.w r3, [r8]
 *   0x0824c556  cmp r3, #0
 *   0x0824c558  bne #0x824c54a
 *   0x0824c55a  movs r4, #1
 *   0x0824c55c  b #0x824c3c8
 *   0x0824c55e  ldrb.w r2, [r8, #7]
 *   0x0824c562  ldrb.w r3, [r8, #3]
 *   0x0824c566  ldr r1, [pc, #0x218]
 *   0x0824c568  str r2, [sp]
 *   0x0824c56a  ldr r0, [pc, #0x204]
 *   0x0824c56c  movs r2, #2
 *   0x0824c56e  bl #0x8309260
 *   0x0824c572  ldrb.w r1, [r8, #7]
 *   0x0824c576  cbz r1, #0x824c584
 *   0x0824c578  movs r2, #3
 *   0x0824c57a  movs r1, #1
 *   0x0824c57c  mov r0, r1
 *   0x0824c57e  bl #0x8253972
 *   0x0824c582  b #0x824c55a
 *   0x0824c584  ldr r0, [r7]
 *   0x0824c586  bl #0x824b884
 *   0x0824c58a  cmp r0, #1
 *   0x0824c58c  mov r4, r0
 *   0x0824c58e  beq #0x824c5a0
 *   0x0824c590  cmp r0, #3
 *   0x0824c592  beq #0x824c59a
 *   0x0824c594  cmp r0, #0
 *   0x0824c596  bne.w #0x824c712
 *   0x0824c59a  movs r2, #1
 *   0x0824c59c  movs r1, #0
 *   0x0824c59e  b #0x824c57c
 *   0x0824c5a0  mov r1, r0
 *   0x0824c5a2  movs r2, #2
 *   0x0824c5a4  movs r0, #0xb
 *   0x0824c5a6  bl #0x8253972
 *   0x0824c5aa  b #0x824c3c8
 *   0x0824c5ac  ldr r0, [r7]
 *   0x0824c5ae  bl #0x824b884
 *   0x0824c5b2  bl #0x82536bc
 *   0x0824c5b6  b #0x824c55a
 *   0x0824c5b8  ldr r3, [pc, #0x1b8]
 *   0x0824c5ba  ldrh r3, [r3]
 *   0x0824c5bc  cmp r3, #0
 *   0x0824c5be  beq.w #0x824c3c8
 *   0x0824c5c2  movs r0, #0
 *   0x0824c5c4  strd r0, r0, [sp, #8]
 *   0x0824c5c8  strd r0, r0, [sp]
 *   0x0824c5cc  movs r3, #0x2b
 *   0x0824c5ce  b #0x824c52a
 *   0x0824c5d0  ldr r1, [pc, #0x1b0]
 *   0x0824c5d2  ldr r0, [pc, #0x19c]
 *   0x0824c5d4  movs r2, #0
 *   0x0824c5d6  bl #0x830a300
 *   0x0824c5da  movs r2, #0x12
 *   0x0824c5dc  movs r1, #0
 *   0x0824c5de  add r0, sp, #0x2c
 *   0x0824c5e0  bl #0x82665c0
 *   0x0824c5e4  movs r2, #3
 *   0x0824c5e6  add r1, sp, #0x2c
 *   0x0824c5e8  mvn r0, #0x100
 *   0x0824c5ec  bl #0x81ff740
 *   0x0824c5f0  ldr r3, [pc, #0x194]
 *   0x0824c5f2  str r0, [sp, #0x10]
 *   0x0824c5f4  ldm.w r3, {r0, r1, r2}
 *   0x0824c5f8  add.w sb, sp, #0x1c
 *   0x0824c5fc  stm.w sb, {r0, r1, r2}
 *   0x0824c600  mov.w sl, #0
 *   0x0824c604  mov.w fp, #6
 *   0x0824c608  ldr r3, [sp, #0x10]
 *   0x0824c60a  cmp r3, sl
 *   0x0824c60c  beq.w #0x824c3c8
 *   0x0824c610  add r3, sp, #0x2c
 *   0x0824c612  mla r1, fp, sl, r3
 *   0x0824c616  mov r0, r1
 *   0x0824c618  str r1, [sp, #0x14]
 *   0x0824c61a  bl #0x81ff2b0
 *   0x0824c61e  ldr r1, [sp, #0x14]
 *   0x0824c620  cbnz r0, #0x824c630
 *   0x0824c622  movs r2, #6
 *   0x0824c624  mov r0, sb
 *   0x0824c626  bl #0x8309de0
 *   0x0824c62a  mov r0, sb
 *   0x0824c62c  bl #0x81ff3cc
 *   0x0824c630  add.w sl, sl, #1
 *   0x0824c634  b #0x824c608
 *   0x0824c636  movs r2, #0
 *   0x0824c638  strh r2, [r3]
 *   0x0824c63a  ldrh.w r3, [sb]
 *   0x0824c63e  cmp r3, #0
 *   0x0824c640  bne.w #0x824c3c8
 *   0x0824c644  ldr r2, [pc, #0x130]
 *   0x0824c646  movs r3, #1
 *   0x0824c648  ldrh r1, [r2]
 *   0x0824c64a  strh.w r3, [sb]
 *   0x0824c64e  ldrb.w r3, [r8, #6]
 *   0x0824c652  str r3, [sp, #0x10]
 *   0x0824c654  cmp r1, #0x95
 *   0x0824c656  ite eq
 *   0x0824c658  mov.w sl, #7
 *   0x0824c65c  mov.w sl, #5
 *   0x0824c660  cbnz r3, #0x824c66e
 *   0x0824c662  bl #0x8256c74
 *   0x0824c666  ldr r3, [sp, #0x10]
 *   0x0824c668  strh.w r3, [sb]
 *   0x0824c66c  b #0x824c3c8
 *   0x0824c66e  bl #0x8221b84
 *   0x0824c672  cmp r0, #0x40
 *   0x0824c674  ldr r2, [pc, #0x100]
 *   0x0824c676  bne #0x824c68e
 *   0x0824c678  ldrh r1, [r2]
 *   0x0824c67a  movs r0, #2
 *   0x0824c67c  bl #0x82556fc
 *   0x0824c680  cbz r0, #0x824c68e
 *   0x0824c682  bl #0x8256c74
 *   0x0824c686  movs r3, #0
 *   0x0824c688  strh.w r3, [sb]
 *   0x0824c68c  b #0x824c3c8
 *   0x0824c68e  movs r0, #0x55
 *   0x0824c690  bl #0x824b828
 *   0x0824c694  bl #0x8221b84
 *   0x0824c698  cmp r0, #0x40
 *   0x0824c69a  bne #0x824c6b6
 *   0x0824c69c  movs r2, #0x10
 *   0x0824c69e  movs r1, #0
 *   0x0824c6a0  add r0, sp, #0x1c
 *   0x0824c6a2  bl #0x82665c0
 *   0x0824c6a6  ldr r3, [pc, #0xe4]
 *   0x0824c6a8  movs r2, #1
 *   0x0824c6aa  movs r1, #0
 *   0x0824c6ac  add r0, sp, #0x1c
 *   0x0824c6ae  strd r2, r3, [sp, #0x1c]
 *   0x0824c6b2  bl #0x8256ac0
 *   0x0824c6b6  movs r0, #0
 *   0x0824c6b8  movw r3, #0x1194
 *   0x0824c6bc  strd r0, r3, [sp, #8]
 *   0x0824c6c0  strd r0, r0, [sp]
 *   0x0824c6c4  mov r3, sl
 *   0x0824c6c6  b #0x824c52a
 *   0x0824c6c8  ldr r1, [pc, #0xc4]
 *   0x0824c6ca  ldr r0, [pc, #0xa4]
 *   0x0824c6cc  movs r2, #0
 *   0x0824c6ce  bl #0x8309260
 *   0x0824c6d2  cmp.w sb, #0x40
 *   0x0824c6d6  bne #0x824c6f0
 *   0x0824c6d8  movs r3, #0
 *   0x0824c6da  mov r2, r3
 *   0x0824c6dc  mov r1, r5
 *   0x0824c6de  movs r0, #1
 *   0x0824c6e0  bl #0x8255668
 *   0x0824c6e4  cbnz r0, #0x824c6fa
 *   0x0824c6e6  movs r1, #0x64
 *   0x0824c6e8  ldr r0, [r7]
 *   0x0824c6ea  bl #0x824b970
 *   0x0824c6ee  b #0x824c55a
 *   0x0824c6f0  tst.w sb, #0x30
 *   0x0824c6f4  bne.w #0x824c3c8
 *   0x0824c6f8  b #0x824c6e6
 *   0x0824c6fa  movs r1, #0
 *   0x0824c6fc  b #0x824c6e8
 *   0x0824c6fe  ldrd r3, r1, [r0, #8]
 *   0x0824c702  adds r3, r1, r3
 *   0x0824c704  beq.w #0x824c4b4
 *   0x0824c708  movs r2, #0x64
 *   0x0824c70a  muls r2, r1, r2
 *   0x0824c70c  udiv r3, r2, r3
 *   0x0824c710  b #0x824c4b2
 *   0x0824c712  mov r4, r1
 *   0x0824c714  b #0x824c3c8
 *   0x0824c716  movs r4, #1
 *   0x0824c718  b #0x824c3ec
 *   0x0824c71a  movs r2, #1
 *   0x0824c71c  b #0x824c40c
 *   0x0824c71e  cmp r5, #6
 *   0x0824c720  bne #0x824c728
 *   0x0824c722  movs r2, #1
 *   0x0824c724  mov r1, r4
 *   0x0824c726  b #0x824c40e
 *   0x0824c728  cmp r5, #7
 *   0x0824c72a  bne #0x824c74a
 *   0x0824c72c  add r0, sp, #0x2c
 *   0x0824c72e  strb.w r4, [sp, #0x2c]
 *   0x0824c732  bl #0x8239f1a
 *   0x0824c736  ldrb.w r3, [sp, #0x2c]
 *   0x0824c73a  cbz r3, #0x824c740
 *   0x0824c73c  bl #0x82623fc
 *   0x0824c740  ldr r0, [r7]
 *   0x0824c742  mov r1, r6
 *   0x0824c744  bl #0x824b970
 *   0x0824c748  b #0x824c18e
 *   0x0824c74a  cmp r5, #8
 *   0x0824c74c  bne #0x824c798
 *   0x0824c74e  cmp r6, #0
 *   0x0824c750  itt eq
 *   0x0824c752  movs r3, #1
 *   0x0824c754  strb.w r3, [r8, #8]
 *   0x0824c758  mov.w r3, #0
 *   0x0824c75c  ite ne
 *   0x0824c75e  movs r0, #1
 *   0x0824c760  movs r0, #0
 *   0x0824c762  movs r2, #1
 *   0x0824c764  mov r1, r3
 *   0x0824c766  bl #0x82480d8
 *   0x0824c76a  b #0x824c18e
 *   0x0824c798  cmp r5, #9
 *   0x0824c79a  mov.w r7, #1
 *   0x0824c79e  bne #0x824c7b6
 *   0x0824c7a0  subs r2, r6, #0
 *   0x0824c7a2  strb.w r7, [r8, #8]
 *   0x0824c7a6  mov r3, r4
 *   0x0824c7a8  it ne
 *   0x0824c7aa  movs r2, #1
 *   0x0824c7ac  mov r1, r7
 *   0x0824c7ae  mov r0, r4
 *   0x0824c7b0  bl #0x82480d8
 *   0x0824c7b4  b #0x824c2ae
 *   0x0824c7b6  cmp r5, #0xa
 *   0x0824c7b8  bne #0x824c7c8
 *   0x0824c7ba  strb.w r7, [r8, #8]
 *   0x0824c7be  mov r3, r4
 *   0x0824c7c0  mov r2, r7
 *   0x0824c7c2  mov r1, r3
 *   0x0824c7c4  mov r0, r3
 *   0x0824c7c6  b #0x824c766
 *   0x0824c7c8  cmp r5, #0xb
 *   0x0824c7ca  bne.w #0x824c18e
 *   0x0824c7ce  mov r2, r4
 *   0x0824c7d0  ldr r1, [pc, #0xcc]
 *   0x0824c7d2  ldr r0, [pc, #0xd0]
 *   0x0824c7d4  bl #0x8309260
 *   0x0824c7d8  strb.w r7, [r8, #8]
 *   0x0824c7dc  mov r3, r4
 *   0x0824c7de  mov r2, r4
 *   0x0824c7e0  b #0x824c7c2
 *   0x0824c7e2  mov r3, r4
 *   0x0824c7e4  mov r2, r6
 *   0x0824c7e6  mov r1, r5
 *   0x0824c7e8  bl #0x824cf70
 *   0x0824c7ec  mov r4, r0
 *   0x0824c7ee  cmp r0, #0
 *   0x0824c7f0  bne.w #0x824c2ae
 *   0x0824c7f4  ldrb r3, [r6]
 *   0x0824c7f6  cmp r3, #0x53
 *   0x0824c7f8  bne.w #0x824c2ae
 *   0x0824c7fc  add r2, sp, #0x2c
 *   0x0824c7fe  add r1, sp, #0x1c
 *   0x0824c800  mov r0, r6
 *   0x0824c802  bl #0x8255758
 *   0x0824c806  ldr r5, [sp, #0x1c]
 *   0x0824c808  cmp r5, #1
 *   0x0824c80a  beq #0x824c870
 *   0x0824c80c  cmp r5, #2
 *   0x0824c80e  bne.w #0x824c2ae
 *   0x0824c812  bl #0x8221b84
 *   0x0824c816  cmp r0, #0x20
 *   0x0824c818  ldr r3, [sp, #0x2c]
 *   0x0824c81a  beq #0x824c850
 *   0x0824c81c  subs r2, r3, #2
 *   0x0824c81e  cmp r2, #1
 *   0x0824c820  bls #0x824c844
 *   0x0824c822  sub.w r2, r3, #0x10a
 *   0x0824c826  cmp r2, #1
 *   0x0824c828  bls #0x824c844
 *   0x0824c82a  bic r2, r3, #4
 *   0x0824c82e  cmp r2, #0x1a
 *   0x0824c830  beq #0x824c844
 *   0x0824c832  sub.w r2, r3, #0x90
 *   0x0824c836  cmp r2, #3
 *   0x0824c838  bls #0x824c844
 *   0x0824c83a  sub.w r2, r3, #0x95
 *   0x0824c83e  cmp r2, #1
 *   0x0824c840  bhi.w #0x824c2ae
 *   0x0824c844  strh.w r3, [sp, #0x1a]
 *   0x0824c848  add.w r2, sp, #0x1a
 *   0x0824c84c  movs r1, #0
 *   0x0824c84e  b #0x824c196
 *   0x0824c850  sub.w r2, r3, #0x95
 *   0x0824c854  cmp r2, #1
 *   0x0824c856  bhi.w #0x824c2ae
 *   0x0824c85a  ldr r2, [pc, #0x4c]
 *   0x0824c85c  movs r1, #4
 *   0x0824c85e  strh r3, [r2]
 *   0x0824c860  mov r0, r4
 *   0x0824c862  strd r4, r4, [sp, #8]
 *   0x0824c866  strd r4, r4, [sp]
 *   0x0824c86a  movs r3, #0x2b
 *   0x0824c86c  movs r2, #1
 *   0x0824c86e  b #0x824c2f2
 *   0x0824c870  ldr r3, [sp, #0x2c]
 *   0x0824c872  cmp r3, #0x49
 *   0x0824c874  bne.w #0x824c2ae
 *   0x0824c878  bl #0x8221b84
 *   0x0824c87c  cmp r0, #0x40
 *   0x0824c87e  ldr r6, [pc, #0x2c]
 *   0x0824c880  beq #0x824c88a
 *   0x0824c882  bl #0x81fe100
 *   0x0824c886  cbz r0, #0x824c88a
 *   0x0824c888  strb r5, [r6]
 *   0x0824c88a  ldrb r3, [r6]
 *   0x0824c88c  ldr r1, [pc, #0x20]
 *   0x0824c88e  ldr r0, [pc, #0x14]
 *   0x0824c890  movs r2, #1
 *   0x0824c892  bl #0x8309260
 *   0x0824c896  ldr r0, [r7]
 *   0x0824c898  movs r1, #0
 *   0x0824c89a  bl #0x824b970
 *   0x0824c89e  b #0x824c2ae
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fe100(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081ff2b0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081ff3cc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081ff740(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0821e998(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0821f5e4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08220fc4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08221220(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08221b84(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08239f1a(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0824079c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08240854(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082480d8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08248154(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082482a4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08248914(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08249ea0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0824b828(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0824b884(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0824b8a4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0824b90c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0824b970(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0824b9d8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0824c924(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0824c928(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0824ca10(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0824cec0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0824cf70(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0824d278(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0824e350(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082522b4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08252500(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08253080(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082536bc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08253972(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08253976(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08253b3c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08255548(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08255668(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082556fc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08255758(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08256ac0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08256c74(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082623fc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082665c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082e65f4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083056a8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309de0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0830a300(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t func_0824c12c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0824c12c;
L0824c12c:
    *(uint32_t *)(_frame + 988) = r4;
    *(uint32_t *)(_frame + 992) = r5;
    *(uint32_t *)(_frame + 996) = r6;
    *(uint32_t *)(_frame + 1000) = r7;
    *(uint32_t *)(_frame + 1004) = r8;
    *(uint32_t *)(_frame + 1008) = r9;
    *(uint32_t *)(_frame + 1012) = r10;
    *(uint32_t *)(_frame + 1016) = r11;
    *(uint32_t *)(_frame + 1020) = lr_;
    r7 = r0;
    r4 = *(volatile uint32_t *)((_frame + 1024));
    r5 = r2;
    r6 = r3;
    { int64_t _d = (int64_t)(r1) - (0x00000010u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000010u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L0824c382;
L0824c140:
    switch (r1) {
    case 0: goto L0824c166;
    case 1: goto L0824c394;
    case 2: goto L0824c192;
    case 3: goto L0824c382;
    case 4: goto L0824c382;
    case 5: goto L0824c382;
    case 6: goto L0824c19e;
    case 7: goto L0824c1ba;
    case 8: goto L0824c2f8;
    case 9: goto L0824c382;
    case 10: goto L0824c382;
    case 11: goto L0824c382;
    case 12: goto L0824c382;
    case 13: goto L0824c330;
    case 14: goto L0824c382;
    case 15: goto L0824c382;
    case 16: goto L0824c7e2;
    default: return r0; }
L0824c166:
    if (r2 != 0) goto L0824c18e;
L0824c168:
    r1 = 0x060A6DFCu;
    r0 = 0x08339008u;
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = 0x1423AF10u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7)) = (uint32_t)r0;
    r2 = 0x00000040u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r5;
    r0 = ext_082665c0(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7));
    r2 = 0x000000FEu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3)) = (uint32_t)r5;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 9)) = (uint8_t)r2;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 7)) = (uint8_t)r5;
    r0 = ext_08255548(r0, r1, r2, r3);
    r0 = ext_0824d278(r0, r1, r2, r3);
L0824c18e:
    r4 = 0x00000001u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0824c2ae;
L0824c192:
    r2 = r6;
    r1 = r5;
L0824c196:
    r0 = r7;
    r0 = ext_0824b9d8(r0, r1, r2, r3);
    goto L0824c1b6;
L0824c19e:
    r3 = r2;
    r1 = 0x060A6E4Fu;
    r0 = 0x08339008u;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r3 = r4;
    r2 = r6;
    r1 = r5;
    r0 = r7;
    r0 = ext_0824c924(r0, r1, r2, r3);
L0824c1b6:
    r4 = r0;
    goto L0824c2ae;
L0824c1ba:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0));
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0824c1b6;
L0824c1c0:
    r0 = ext_0824b884(r0, r1, r2, r3);
    r3 = r4;
    r2 = r6;
    r1 = r5;
    r8 = r0;
    r0 = r7;
    r0 = ext_0824ca10(r0, r1, r2, r3);
    r4 = r0;
    r0 = ext_08221b84(r0, r1, r2, r3);
    r1 = 0x00000014u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r6;
    r0 = ext_082522b4(r0, r1, r2, r3);
    r3 = 0xF8210000u;
    { int64_t _d = (int64_t)(r5) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (r3)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0824c282;
L0824c1e6:
    { uint64_t _s = (uint64_t)(r3) + (0x00000002u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000002u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    { int64_t _d = (int64_t)(r5) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (r3)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0824c2ae;
L0824c1ec:
    { int64_t _d = (int64_t)(r6) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000000u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0824c2ae;
L0824c1f0:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0));
    r3 = sh_lsl(r3, 0x00000019u);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L0824c22c;
L0824c1f6:
    r0 = ext_0821e998(r0, r1, r2, r3);
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r0;
    r0 = r6;
    r0 = ext_083056a8(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0824c2ae;
L0824c208:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 6));
    if (r3 == 0) goto L0824c21a;
L0824c20c:
    { int64_t _d = (int64_t)(r3) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000002u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    { int64_t _d = (int64_t)(r2) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000001u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L0824c216;
L0824c212:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 7));
    if (r2 == 0) goto L0824c266;
L0824c216:
    { int64_t _d = (int64_t)(r3) - (0x00000005u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000005u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0824c2ae;
L0824c21a:
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 7));
    { int64_t _d = (int64_t)(r0) - (0x00000005u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000005u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0824c21e:
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r0 = 0x00000000u;
    }
    if (fZ) {
        r0 = 0x00000001u;
    }
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0824c2ae;
L0824c228:
    r1 = 0x00000018u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0824c296;
L0824c22c:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 8));
    r3 = *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r6 + 8)) + 4);
    r7 = sh_lsl(r2, 0x00000017u);
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (fN) goto L0824c240;
L0824c234:
    r6 = sh_lsl(r3, 0x00000017u);
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L0824c240;
L0824c238:
    r0 = ext_081fe100(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000002u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0824c21e;
L0824c240:
    r3 = (r3 & ~r2);
    r0 = sh_lsl(r3, 0x00000017u);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L0824c2ae;
L0824c248:
    r1 = r8 - 0x00000003u;
    r3 = 0x1423AF57u;
    { int64_t _d = (int64_t)(0x00000000u) - (r1);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((0x00000000u) ^ (r1)) & ((0x00000000u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    { uint64_t _s = (uint64_t)(r5) + (r1) + fC;
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3));
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (r1 == 0) goto L0824c264;
L0824c258:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3)) = (uint8_t)r2;
    r1 = r2;
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r2;
    r0 = ext_082480d8(r0, r1, r2, r3);
L0824c264:
    if (r5 == 0) goto L0824c2ae;
L0824c266:
    r1 = 0x0000001Bu;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08240854(r0, r1, r2, r3);
    r3 = 0x0001D4C0u;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 928)) = r0;
    *(volatile uint32_t *)((uint8_t *)((_frame + 928)) + 4) = r3;
    *(volatile uint32_t *)((_frame + 920)) = r0;
    *(volatile uint32_t *)((uint8_t *)((_frame + 920)) + 4) = r0;
    r3 = 0x0000001Bu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000004u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0824c2f2;
L0824c282:
    if (r6 == 0) goto L0824c2ae;
L0824c284:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6));
    { int64_t _d = (int64_t)(r3) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000002u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0824c29e;
L0824c28a:
    if (r3 != 0) goto L0824c2ae;
L0824c28c:
    r1 = 0x00000018u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08240854(r0, r1, r2, r3);
    r1 = 0x0000001Bu;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0824c296:
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08240854(r0, r1, r2, r3);
    goto L0824c2ae;
L0824c29e:
    r0 = ext_0821f5e4(r0, r1, r2, r3);
    if (r0 != 0) goto L0824c2b6;
L0824c2a4:
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x0001D4C0u;
    r0 = r1;
    r0 = ext_08248154(r0, r1, r2, r3);
L0824c2ae:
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
L0824c2b6:
    r1 = 0x00000018u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08240854(r0, r1, r2, r3);
    r1 = 0x0000001Bu;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08240854(r0, r1, r2, r3);
    r5 = 0x00000000u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = 0x2710u;
    *(volatile uint32_t *)((_frame + 928)) = r5;
    *(volatile uint32_t *)((uint8_t *)((_frame + 928)) + 4) = r3;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = 0x00000018u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000004u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 920)) = r5;
    *(volatile uint32_t *)((uint8_t *)((_frame + 920)) + 4) = r5;
    r0 = r5;
    r0 = ext_0824079c(r0, r1, r2, r3);
    r3 = 0x0001FBD0u;
    *(volatile uint32_t *)((_frame + 920)) = r5;
    *(volatile uint32_t *)((uint8_t *)((_frame + 920)) + 4) = r5;
    *(volatile uint32_t *)((_frame + 928)) = r5;
    *(volatile uint32_t *)((uint8_t *)((_frame + 928)) + 4) = r3;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = 0x0000001Bu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000004u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r5;
L0824c2f2:
    r0 = ext_0824079c(r0, r1, r2, r3);
    goto L0824c2ae;
L0824c2f8:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0));
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0824c1b6;
L0824c300:
    r2 = (uint32_t)(uintptr_t)(_frame + 920) + 0x0000002Cu;
    r1 = (uint32_t)(uintptr_t)(_frame + 920) + 0x0000001Cu;
    r0 = r5;
    r0 = ext_08252500(r0, r1, r2, r3);
    r3 = r4;
    r2 = r6;
    r1 = r5;
    r0 = r7;
    r0 = ext_0824cec0(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)((_frame + 948));
    { int64_t _d = (int64_t)(r3) - (0x00000004u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000004u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = r0;
    if (!fZ) goto L0824c2ae;
L0824c320:
    r3 = *(volatile uint8_t *)((_frame + 964));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0824c2ae;
L0824c328:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7));
    r0 = ext_0824b8a4(r0, r1, r2, r3);
    goto L0824c2ae;
L0824c330:
    r3 = 0xF8410002u;
    { int64_t _d = (int64_t)(r2) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r3)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0824c382;
L0824c336:
    if (r6 == 0) goto L0824c382;
L0824c338:
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6));
    r1 = 0x060A6E9Du;
    r0 = 0x08339008u;
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082482a4(r0, r1, r2, r3);
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6));
    if (r2 == 0) goto L0824c386;
L0824c34e:
    r1 = 0x060A6F1Bu;
    r0 = 0x08339008u;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x0001D4C0u;
    r0 = r1;
    r0 = ext_08248154(r0, r1, r2, r3);
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x0000001Eu;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000011u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08253976(r0, r1, r2, r3);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x00000010u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 920) + 0x0000002Cu;
    r0 = ext_082665c0(r0, r1, r2, r3);
    r3 = 0x0000000Au;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 920) + 0x0000002Cu;
    *(volatile uint32_t *)((_frame + 964)) = (uint32_t)r3;
    r0 = ext_08256ac0(r0, r1, r2, r3);
L0824c382:
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0824c2ae;
L0824c386:
    r1 = 0x0000001Eu;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000012u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08253976(r0, r1, r2, r3);
    r0 = ext_08256c74(r0, r1, r2, r3);
    goto L0824c382;
L0824c394:
    r8 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0));
    r0 = ext_08221b84(r0, r1, r2, r3);
    r3 = r4;
    r9 = r0;
    r2 = r6;
    r1 = r5;
    r0 = r7;
    r0 = ext_0824c928(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r5) - (0x0000001Bu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x0000001Bu)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = r0;
    if (fZ) goto L0824c5d0;
L0824c3b2:
    if ((fC && !fZ)) goto L0824c45c;
L0824c3b4:
    { int64_t _d = (int64_t)(r5) - (0x0000000Fu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x0000000Fu)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0824c5ac;
L0824c3ba:
    if ((fC && !fZ)) goto L0824c416;
L0824c3bc:
    { int64_t _d = (int64_t)(r5) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000003u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0824c4ca;
L0824c3c2:
    { int64_t _d = (int64_t)(r5) - (0x00000004u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000004u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0824c53a;
L0824c3c8:
    { int64_t _d = (int64_t)(r5) - (0x00000005u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000005u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    { int64_t _d = (int64_t)(r3) - (0x00000006u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000006u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L0824c2ae;
L0824c3d0:
    r0 = ext_08221220(r0, r1, r2, r3);
    r4 = r0;
    if (r0 == 0) goto L0824c3ec;
L0824c3d8:
    r0 = ext_08221220(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000001u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0824c716;
L0824c3e2:
    r0 = ext_08220fc4(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000001u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r4 = 0x00000001u;
    }
L0824c3ec:
    r1 = 0x060A7132u;
    r0 = 0x08339008u;
    r3 = r5;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r4) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000000u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0824c18e;
L0824c3fe:
    { int64_t _d = (int64_t)(r5) - (0x00000005u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000005u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0824c71e;
L0824c404:
    { int64_t _d = (int64_t)(r6) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000000u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0824c71a;
L0824c40a:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6));
L0824c40c:
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0824c40e:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7));
    r0 = ext_0824b90c(r0, r1, r2, r3);
    goto L0824c18e;
L0824c416:
    { int64_t _d = (int64_t)(r5) - (0x00000010u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000010u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0824c55e;
L0824c41c:
    { int64_t _d = (int64_t)(r5) - (0x00000018u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000018u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0824c3c8;
L0824c420:
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x0001D4C0u;
    r0 = r1;
    r0 = ext_08248154(r0, r1, r2, r3);
    goto L0824c55a;
L0824c45c:
    { int64_t _d = (int64_t)(r5) - (0x00000049u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000049u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0824c6c8;
L0824c462:
    if ((fC && !fZ)) goto L0824c494;
L0824c464:
    { int64_t _d = (int64_t)(r5) - (0x0000002Au);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x0000002Au)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0824c5b8;
L0824c46a:
    { int64_t _d = (int64_t)(r5) - (0x0000002Bu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x0000002Bu)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0824c3c8;
L0824c46e:
    r9 = 0x1423AF50u;
    r1 = 0x060A706Eu;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r9));
    r0 = 0x08339008u;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = ext_08249ea0(r0, r1, r2, r3);
    r3 = 0x1423AF54u;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0824c636;
L0824c48c:
    r2 = 0x1423AF52u;
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3)) = (uint16_t)r2;
    goto L0824c3c8;
L0824c494:
    { int64_t _d = (int64_t)(r5) - (0x0000005Eu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x0000005Eu)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0824c552;
L0824c498:
    { int64_t _d = (int64_t)(r5) - (0x00000071u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000071u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0824c3c8;
L0824c49c:
    r0 = ext_082e65f4(r0, r1, r2, r3);
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0));
    r1 = *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r0)) + 4);
    { uint64_t _s = (uint64_t)(r1) + (r2);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r1) ^ _res) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    if (fZ) goto L0824c6fe;
L0824c4aa:
    r3 = 0x00000064u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r1 * r3;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r2 ? (r3 / r2) : 0;
L0824c4b2:
    r3 = r3 & 0xFFu;
L0824c4b4:
    r3 = sh_lsl(r3, 0x00000008u);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r3 = (r3 | 0x00000002u);
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (uint32_t)(uintptr_t)(_frame + 920) + 0x0000002Cu;
    r0 = 0x00000018u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)((_frame + 964)) = (uint16_t)r3;
    r0 = ext_08253080(r0, r1, r2, r3);
    goto L0824c3c8;
L0824c4ca:
    r0 = ext_08253b3c(r0, r1, r2, r3);
    if (r0 != 0) goto L0824c4f2;
L0824c4d0:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + 5));
    if (r3 == 0) goto L0824c4f2;
L0824c4d6:
    r1 = (r6 & 0x000000FFu);
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0824c534;
L0824c4dc:
    r2 = 0x00000010u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 920) + 0x0000001Cu;
    *(volatile uint32_t *)((_frame + 936)) = (uint32_t)r1;
    r0 = ext_082665c0(r0, r1, r2, r3);
    r3 = 0x0000000Au;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = *(volatile uint32_t *)((_frame + 936));
    *(volatile uint32_t *)((_frame + 948)) = (uint32_t)r3;
    r0 = (uint32_t)(uintptr_t)(_frame + 920) + 0x0000001Cu;
    r0 = ext_08256ac0(r0, r1, r2, r3);
L0824c4f2:
    r0 = ext_0824e350(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0824c3c8;
L0824c4fc:
    r2 = 0x00000012u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 920) + 0x0000002Cu;
    r0 = ext_082665c0(r0, r1, r2, r3);
    r1 = 0x00000003u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 920) + 0x0000002Cu;
    r0 = ext_08248914(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000002u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0824c3c8;
L0824c514:
    r1 = 0x0000001Bu;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08240854(r0, r1, r2, r3);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = 0x0001D4C0u;
    *(volatile uint32_t *)((_frame + 920)) = r0;
    *(volatile uint32_t *)((uint8_t *)((_frame + 920)) + 4) = r0;
    *(volatile uint32_t *)((_frame + 928)) = r0;
    *(volatile uint32_t *)((uint8_t *)((_frame + 928)) + 4) = r3;
    r3 = 0x0000001Bu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0824c52a:
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000004u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0824079c(r0, r1, r2, r3);
    goto L0824c3c8;
L0824c534:
    r0 = ext_08256c74(r0, r1, r2, r3);
    goto L0824c4f2;
L0824c53a:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0824c3c8;
L0824c544:
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + 4)) = (uint8_t)r3;
L0824c54a:
    r0 = r8;
    r0 = ext_0824b8a4(r0, r1, r2, r3);
    goto L0824c55a;
L0824c552:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0824c54a;
L0824c55a:
    r4 = 0x00000001u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0824c3c8;
L0824c55e:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + 7));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + 3));
    r1 = 0x060A6F96u;
    *(volatile uint32_t *)((_frame + 920)) = (uint32_t)r2;
    r0 = 0x08339008u;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + 7));
    if (r1 == 0) goto L0824c584;
L0824c578:
    r2 = 0x00000003u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0824c57c:
    r0 = r1;
    r0 = ext_08253972(r0, r1, r2, r3);
    goto L0824c55a;
L0824c584:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7));
    r0 = ext_0824b884(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000001u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = r0;
    if (fZ) goto L0824c5a0;
L0824c590:
    { int64_t _d = (int64_t)(r0) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000003u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0824c59a;
L0824c594:
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0824c712;
L0824c59a:
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0824c57c;
L0824c5a0:
    r1 = r0;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x0000000Bu;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08253972(r0, r1, r2, r3);
    goto L0824c3c8;
L0824c5ac:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7));
    r0 = ext_0824b884(r0, r1, r2, r3);
    r0 = ext_082536bc(r0, r1, r2, r3);
    goto L0824c55a;
L0824c5b8:
    r3 = 0x1423AF54u;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0824c3c8;
L0824c5c2:
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 928)) = r0;
    *(volatile uint32_t *)((uint8_t *)((_frame + 928)) + 4) = r0;
    *(volatile uint32_t *)((_frame + 920)) = r0;
    *(volatile uint32_t *)((uint8_t *)((_frame + 920)) + 4) = r0;
    r3 = 0x0000002Bu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0824c52a;
L0824c5d0:
    r1 = 0x060A7001u;
    r0 = 0x08339008u;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0830a300(r0, r1, r2, r3);
    r2 = 0x00000012u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 920) + 0x0000002Cu;
    r0 = ext_082665c0(r0, r1, r2, r3);
    r2 = 0x00000003u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (uint32_t)(uintptr_t)(_frame + 920) + 0x0000002Cu;
    r0 = ~0x00000100u;
    r0 = ext_081ff740(r0, r1, r2, r3);
    r3 = 0x0830AC38u;
    *(volatile uint32_t *)((_frame + 936)) = (uint32_t)r0;
    r0 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)r3 + 0);
    r1 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)r3 + 4);
    r2 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)r3 + 8);
    r9 = (uint32_t)(uintptr_t)(_frame + 920) + 0x0000001Cu;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)r9 + 0) = r0;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)r9 + 4) = r1;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)r9 + 8) = r2;
    r10 = 0x00000000u;
    r11 = 0x00000006u;
L0824c608:
    r3 = *(volatile uint32_t *)((_frame + 936));
    { int64_t _d = (int64_t)(r3) - (r10);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r10)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0824c3c8;
L0824c610:
    r3 = (uint32_t)(uintptr_t)(_frame + 920) + 0x0000002Cu;
    r1 = r11 * r10 + r3;
    r0 = r1;
    *(volatile uint32_t *)((_frame + 940)) = (uint32_t)r1;
    r0 = ext_081ff2b0(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)((_frame + 940));
    if (r0 != 0) goto L0824c630;
L0824c622:
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r9;
    r0 = ext_08309de0(r0, r1, r2, r3);
    r0 = r9;
    r0 = ext_081ff3cc(r0, r1, r2, r3);
L0824c630:
    r10 = r10 + 0x00000001u;
    goto L0824c608;
L0824c636:
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3)) = (uint16_t)r2;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r9));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0824c3c8;
L0824c644:
    r2 = 0x1423AF52u;
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r9)) = (uint16_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + 6));
    *(volatile uint32_t *)((_frame + 936)) = (uint32_t)r3;
    { int64_t _d = (int64_t)(r1) - (0x00000095u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000095u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r10 = 0x00000007u;
    }
    if (!fZ) {
        r10 = 0x00000005u;
    }
    if (r3 != 0) goto L0824c66e;
L0824c662:
    r0 = ext_08256c74(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)((_frame + 936));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r9)) = (uint16_t)r3;
    goto L0824c3c8;
L0824c66e:
    r0 = ext_08221b84(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000040u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000040u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x1423AF52u;
    if (!fZ) goto L0824c68e;
L0824c678:
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2));
    r0 = 0x00000002u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082556fc(r0, r1, r2, r3);
    if (r0 == 0) goto L0824c68e;
L0824c682:
    r0 = ext_08256c74(r0, r1, r2, r3);
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r9)) = (uint16_t)r3;
    goto L0824c3c8;
L0824c68e:
    r0 = 0x00000055u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0824b828(r0, r1, r2, r3);
    r0 = ext_08221b84(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000040u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000040u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0824c6b6;
L0824c69c:
    r2 = 0x00000010u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 920) + 0x0000001Cu;
    r0 = ext_082665c0(r0, r1, r2, r3);
    r3 = 0x03E80007u;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 920) + 0x0000001Cu;
    *(volatile uint32_t *)((_frame + 948)) = r2;
    *(volatile uint32_t *)((uint8_t *)((_frame + 948)) + 4) = r3;
    r0 = ext_08256ac0(r0, r1, r2, r3);
L0824c6b6:
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = 0x1194u;
    *(volatile uint32_t *)((_frame + 928)) = r0;
    *(volatile uint32_t *)((uint8_t *)((_frame + 928)) + 4) = r3;
    *(volatile uint32_t *)((_frame + 920)) = r0;
    *(volatile uint32_t *)((uint8_t *)((_frame + 920)) + 4) = r0;
    r3 = r10;
    goto L0824c52a;
L0824c6c8:
    r1 = 0x060A70D9u;
    r0 = 0x08339008u;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r9) - (0x00000040u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r9) ^ (0x00000040u)) & ((r9) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0824c6f0;
L0824c6d8:
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = r3;
    r1 = r5;
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08255668(r0, r1, r2, r3);
    if (r0 != 0) goto L0824c6fa;
L0824c6e6:
    r1 = 0x00000064u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0824c6e8:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7));
    r0 = ext_0824b970(r0, r1, r2, r3);
    goto L0824c55a;
L0824c6f0:
    _res = (r9 & 0x00000030u);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0824c3c8;
L0824c6f8:
    goto L0824c6e6;
L0824c6fa:
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0824c6e8;
L0824c6fe:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 8));
    r1 = *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r0 + 8)) + 4);
    { uint64_t _s = (uint64_t)(r1) + (r3);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r1) ^ _res) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    if (fZ) goto L0824c4b4;
L0824c708:
    r2 = 0x00000064u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = r1 * r2;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r3 ? (r2 / r3) : 0;
    goto L0824c4b2;
L0824c712:
    r4 = r1;
    goto L0824c3c8;
L0824c716:
    r4 = 0x00000001u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0824c3ec;
L0824c71a:
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0824c40c;
L0824c71e:
    { int64_t _d = (int64_t)(r5) - (0x00000006u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000006u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0824c728;
L0824c722:
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r4;
    goto L0824c40e;
L0824c728:
    { int64_t _d = (int64_t)(r5) - (0x00000007u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000007u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0824c74a;
L0824c72c:
    r0 = (uint32_t)(uintptr_t)(_frame + 920) + 0x0000002Cu;
    *(volatile uint8_t *)((_frame + 964)) = (uint8_t)r4;
    r0 = ext_08239f1a(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)((_frame + 964));
    if (r3 == 0) goto L0824c740;
L0824c73c:
    r0 = ext_082623fc(r0, r1, r2, r3);
L0824c740:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7));
    r1 = r6;
    r0 = ext_0824b970(r0, r1, r2, r3);
    goto L0824c18e;
L0824c74a:
    { int64_t _d = (int64_t)(r5) - (0x00000008u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000008u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0824c798;
L0824c74e:
    { int64_t _d = (int64_t)(r6) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000000u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* itt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r3 = 0x00000001u;
    }
    if (fZ) {
        *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + 8)) = (uint8_t)r3;
    }
    r3 = 0x00000000u;
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r0 = 0x00000001u;
    }
    if (fZ) {
        r0 = 0x00000000u;
    }
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r3;
L0824c766:
    r0 = ext_082480d8(r0, r1, r2, r3);
    goto L0824c18e;
L0824c798:
    { int64_t _d = (int64_t)(r5) - (0x00000009u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000009u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = 0x00000001u;
    if (!fZ) goto L0824c7b6;
L0824c7a0:
    { int64_t _d = (int64_t)(r6) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000000u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + 8)) = (uint8_t)r7;
    r3 = r4;
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r2 = 0x00000001u;
    }
    r1 = r7;
    r0 = r4;
    r0 = ext_082480d8(r0, r1, r2, r3);
    goto L0824c2ae;
L0824c7b6:
    { int64_t _d = (int64_t)(r5) - (0x0000000Au);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x0000000Au)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0824c7c8;
L0824c7ba:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + 8)) = (uint8_t)r7;
    r3 = r4;
    r2 = r7;
L0824c7c2:
    r1 = r3;
    r0 = r3;
    goto L0824c766;
L0824c7c8:
    { int64_t _d = (int64_t)(r5) - (0x0000000Bu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x0000000Bu)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0824c18e;
L0824c7ce:
    r2 = r4;
    r1 = 0x060A718Du;
    r0 = 0x08339008u;
    r0 = ext_08309260(r0, r1, r2, r3);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + 8)) = (uint8_t)r7;
    r3 = r4;
    r2 = r4;
    goto L0824c7c2;
L0824c7e2:
    r3 = r4;
    r2 = r6;
    r1 = r5;
    r0 = ext_0824cf70(r0, r1, r2, r3);
    r4 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0824c2ae;
L0824c7f4:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6));
    { int64_t _d = (int64_t)(r3) - (0x00000053u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000053u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0824c2ae;
L0824c7fc:
    r2 = (uint32_t)(uintptr_t)(_frame + 920) + 0x0000002Cu;
    r1 = (uint32_t)(uintptr_t)(_frame + 920) + 0x0000001Cu;
    r0 = r6;
    r0 = ext_08255758(r0, r1, r2, r3);
    r5 = *(volatile uint32_t *)((_frame + 948));
    { int64_t _d = (int64_t)(r5) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000001u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0824c870;
L0824c80c:
    { int64_t _d = (int64_t)(r5) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000002u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0824c2ae;
L0824c812:
    r0 = ext_08221b84(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000020u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000020u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = *(volatile uint32_t *)((_frame + 964));
    if (fZ) goto L0824c850;
L0824c81c:
    { int64_t _d = (int64_t)(r3) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000002u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    { int64_t _d = (int64_t)(r2) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000001u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L0824c844;
L0824c822:
    r2 = r3 - 0x0000010Au;
    { int64_t _d = (int64_t)(r2) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000001u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L0824c844;
L0824c82a:
    r2 = (r3 & ~0x00000004u);
    { int64_t _d = (int64_t)(r2) - (0x0000001Au);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x0000001Au)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0824c844;
L0824c832:
    r2 = r3 - 0x00000090u;
    { int64_t _d = (int64_t)(r2) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000003u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L0824c844;
L0824c83a:
    r2 = r3 - 0x00000095u;
    { int64_t _d = (int64_t)(r2) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000001u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L0824c2ae;
L0824c844:
    *(volatile uint16_t *)((_frame + 946)) = (uint16_t)r3;
    r2 = (uint32_t)(uintptr_t)(_frame + 920) + 0x0000001Au;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0824c196;
L0824c850:
    r2 = r3 - 0x00000095u;
    { int64_t _d = (int64_t)(r2) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000001u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L0824c2ae;
L0824c85a:
    r2 = 0x1423AF52u;
    r1 = 0x00000004u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2)) = (uint16_t)r3;
    r0 = r4;
    *(volatile uint32_t *)((_frame + 928)) = r4;
    *(volatile uint32_t *)((uint8_t *)((_frame + 928)) + 4) = r4;
    *(volatile uint32_t *)((_frame + 920)) = r4;
    *(volatile uint32_t *)((uint8_t *)((_frame + 920)) + 4) = r4;
    r3 = 0x0000002Bu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0824c2f2;
L0824c870:
    r3 = *(volatile uint32_t *)((_frame + 964));
    { int64_t _d = (int64_t)(r3) - (0x00000049u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000049u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0824c2ae;
L0824c878:
    r0 = ext_08221b84(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000040u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000040u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = 0x1423AF57u;
    if (fZ) goto L0824c88a;
L0824c882:
    r0 = ext_081fe100(r0, r1, r2, r3);
    if (r0 == 0) goto L0824c88a;
L0824c888:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6)) = (uint8_t)r5;
L0824c88a:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6));
    r1 = 0x060A71EBu;
    r0 = 0x08339008u;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7));
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0824b970(r0, r1, r2, r3);
    goto L0824c2ae;
    return r0;
}

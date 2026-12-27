/*
 * fn_08357338 — S865 CM4 image, flash 0x08357338, 1428 bytes.
 * GENERATED candidate (tools/gen_band.py, sim backend) from
 * the original:
 *   0x08357338  push.w {r4, r5, r6, r7, r8, sb, lr}
 *   0x0835733c  ldr r5, [pc, #0x228]
 *   0x0835733e  ldr r4, [r5, #0x24]
 *   0x08357340  ldrb.w r3, [r5, #0x20]
 *   0x08357344  ldrb r6, [r4, #2]
 *   0x08357346  sub sp, #0x1c
 *   0x08357348  cmp r3, #5
 *   0x0835734a  bhi.w #0x835746c
 *   0x0835734e  tbh [pc, r3, lsl #1]
 *   0x0835735e  movs r0, #0xc8
 *   0x08357360  bl #0x8357310
 *   0x08357364  ldr.w r8, [pc, #0x20c]
 *   0x08357368  cmp r0, #0
 *   0x0835736a  beq #0x835744e
 *   0x0835736c  ldrb.w r3, [r4, #0xe2]
 *   0x08357370  ldrh.w r7, [r4, #0x11c]
 *   0x08357374  and r1, r3, #0xc
 *   0x08357378  cmp r1, #0xc
 *   0x0835737a  add.w r2, r4, #0x38
 *   0x0835737e  bne #0x835742c
 *   0x08357380  bfc r3, #3, #1
 *   0x08357384  strb.w r3, [r4, #0xe2]
 *   0x08357388  ldrb r3, [r4]
 *   0x0835738a  ldr.w sb, [pc, #0x1e4]
 *   0x0835738e  sub.w ip, r3, #2
 *   0x08357392  ldrb.w r3, [r4, #0xbd]
 *   0x08357396  rsbs.w r1, ip, #0
 *   0x0835739a  adc.w r1, r1, ip
 *   0x0835739e  tst.w r3, #0x20
 *   0x083573a2  ite ne
 *   0x083573a4  mov.w r3, #0x12c
 *   0x083573a8  movs r3, #0x1e
 *   0x083573aa  add.w r0, r7, #0x1c
 *   0x083573ae  muls r3, r1, r3
 *   0x083573b0  add.w r3, r3, r0, lsl #1
 *   0x083573b4  movw ip, #0x9c4
 *   0x083573b8  lsls r3, r3, #1
 *   0x083573ba  movw r0, #0x271
 *   0x083573be  udiv r1, r3, ip
 *   0x083573c2  udiv r0, r3, r0
 *   0x083573c6  mls r3, ip, r1, r3
 *   0x083573ca  strh.w r0, [r4, #0x76]
 *   0x083573ce  strh.w r3, [r4, #0x74]
 *   0x083573d2  uxth r0, r0
 *   0x083573d4  uxth r3, r3
 *   0x083573d6  str.w r0, [sb, #0x1ec]
 *   0x083573da  add r1, sp, #0x10
 *   0x083573dc  str.w r3, [sb, #0x1f0]
 *   0x083573e0  mov r0, r7
 *   0x083573e2  bl #0x835e6f4
 *   0x083573e6  ldr r3, [r4, #0x38]
 *   0x083573e8  bic r3, r3, #0xf0000000
 *   0x083573ec  bic r3, r3, #3
 *   0x083573f0  str.w r3, [sb, #0x1f4]
 *   0x083573f4  movs r3, #0
 *   0x083573f6  str.w r3, [sb, #0x1f8]
 *   0x083573fa  ldr r0, [sp, #0x10]
 *   0x083573fc  ldrh.w r1, [sp, #0x14]
 *   0x08357400  bl #0x835e968
 *   0x08357404  movs r0, #0xc0
 *   0x08357406  mla r6, r0, r6, r8
 *   0x0835740a  ldr r3, [sp, #0x10]
 *   0x0835740c  str r3, [r6, #0x18]
 *   0x0835740e  ldrh.w r3, [sp, #0x14]
 *   0x08357412  strh r3, [r6, #0x1c]
 *   0x08357414  movs r3, #0xcb
 *   0x08357416  str.w r3, [sb, #0x310]
 *   0x0835741a  movs r3, #2
 *   0x0835741c  strb.w r3, [sb, #0x1a4]
 *   0x08357420  movs r3, #1
 *   0x08357422  strb.w r3, [r5, #0x20]
 *   0x08357426  movs r3, #6
 *   0x08357428  str r3, [r5, #0x1c]
 *   0x0835742a  b #0x835746c
 *   0x0835742c  mov r1, r2
 *   0x0835742e  add.w r0, r4, #0x44
 *   0x08357432  str r2, [sp, #0xc]
 *   0x08357434  bl #0x835e764
 *   0x08357438  ldrh.w r3, [r4, #0xe0]
 *   0x0835743c  ldr r2, [sp, #0xc]
 *   0x0835743e  adds r3, #0xfa
 *   0x08357440  adds r7, #0x10
 *   0x08357442  muls r0, r3, r0
 *   0x08357444  ldr r3, [pc, #0x124]
 *   0x08357446  udiv r0, r0, r3
 *   0x0835744a  add r7, r0
 *   0x0835744c  b #0x8357388
 *   0x0835744e  movs r0, #0xc0
 *   0x08357450  muls r6, r0, r6
 *   0x08357452  add.w r2, r8, r6
 *   0x08357456  movs r3, #1
 *   0x08357458  strb.w r3, [r8, r6]
 *   0x0835745c  ldr r3, [r2, #0x10]
 *   0x0835745e  adds r3, #1
 *   0x08357460  str r3, [r2, #0x10]
 *   0x08357462  movs r3, #4
 *   0x08357464  strb.w r3, [r5, #0x20]
 *   0x08357468  bl #0x8357338
 *   0x0835746c  add sp, #0x1c
 *   0x0835746e  pop.w {r4, r5, r6, r7, r8, sb, pc}
 *   0x08357472  ldr r3, [pc, #0xfc]
 *   0x08357474  ldrb.w r0, [r5, #0x57]
 *   0x08357478  ldrh.w sb, [r3, #0x604]
 *   0x0835747c  movs r3, #0
 *   0x0835747e  uxth.w r8, sb
 *   0x08357482  ands sb, sb, #0x34
 *   0x08357486  strb.w r3, [r4, #0x5a]
 *   0x0835748a  bne #0x8357490
 *   0x0835748c  cmp r0, #1
 *   0x0835748e  bne #0x835757c
 *   0x08357490  ldr r7, [pc, #0xe0]
 *   0x08357492  movs r2, #0xc0
 *   0x08357494  muls r2, r6, r2
 *   0x08357496  add.w ip, r7, r2
 *   0x0835749a  movs r3, #1
 *   0x0835749c  ldrb.w r1, [ip, #0x14]
 *   0x083574a0  strb r3, [r7, r2]
 *   0x083574a2  cbz r0, #0x8357504
 *   0x083574a4  ldr.w r3, [ip, #8]
 *   0x083574a8  adds r3, #1
 *   0x083574aa  str.w r3, [ip, #8]
 *   0x083574ae  movs r1, #2
 *   0x083574b0  movs r0, #0x20
 *   0x083574b2  bl #0x8346e74
 *   0x083574b6  mov r1, r0
 *   0x083574b8  cbnz r0, #0x83574c6
 *   0x083574ba  ldr r3, [pc, #0xbc]
 *   0x083574bc  ldr r2, [pc, #0xb0]
 *   0x083574be  ldr r1, [r3]
 *   0x083574c0  str.w r0, [r2, #0x1c0]
 *   0x083574c4  str r0, [r3]
 *   0x083574c6  ldrh r3, [r1, #0xe]
 *   0x083574c8  bfc r3, #0, #0xd
 *   0x083574cc  strh r3, [r1, #0xe]
 *   0x083574ce  ldrh r3, [r1, #0xa]
 *   0x083574d0  bic r3, r3, #0x1fe
 *   0x083574d4  bic r3, r3, #1
 *   0x083574d8  orr r3, r3, #0x17e
 *   0x083574dc  orr r3, r3, #1
 *   0x083574e0  strh r3, [r1, #0xa]
 *   0x083574e2  movs r3, #0xc
 *   0x083574e4  strh r3, [r1]
 *   0x083574e6  ldrb r0, [r4, #2]
 *   0x083574e8  bl #0x83624f8
 *   0x083574ec  tst.w r8, #0x10
 *   0x083574f0  beq #0x8357462
 *   0x083574f2  movs r0, #0xc0
 *   0x083574f4  mla r6, r0, r6, r7
 *   0x083574f8  ldr r3, [r6, #4]
 *   0x083574fa  adds r3, #1
 *   0x083574fc  str r3, [r6, #4]
 *   0x083574fe  bl #0x835ec28
 *   0x08357502  b #0x8357462
 *   0x08357504  tst.w r8, #4
 *   0x08357508  beq #0x83574ae
 *   0x0835750a  ldr.w r3, [ip, #0xc]
 *   0x0835750e  adds r3, #1
 *   0x08357510  str.w r3, [ip, #0xc]
 *   0x08357514  ldr r3, [r4, #0x10]
 *   0x08357516  ldrh r0, [r3, #0xa]
 *   0x08357518  movs r3, #0x18
 *   0x0835751a  mla r2, r3, r1, r2
 *   0x0835751e  adds r3, r7, r2
 *   0x08357520  ldr.w r2, [ip, #0x18]
 *   0x08357524  str r2, [r3, #0x30]
 *   0x08357526  ldrh.w r2, [ip, #0x1c]
 *   0x0835752a  strh r0, [r3, #0x24]
 *   0x0835752c  strh r2, [r3, #0x34]
 *   0x0835752e  ldrb r2, [r4, #4]
 *   0x08357530  strb.w r2, [r3, #0x20]
 *   0x08357534  ldr r2, [r4, #0x10]
 *   0x08357536  ldr r2, [r2]
 *   0x08357538  str r2, [r3, #0x2c]
 *   0x0835753a  ldr r2, [pc, #0x34]
 *   0x0835753c  ldrb.w r2, [r2, #0x19e]
 *   0x08357540  addw r2, r2, #0x962
 *   0x08357544  strh r2, [r3, #0x22]
 *   0x08357546  ldrb r2, [r4]
 *   0x08357548  cmp r2, #2
 *   0x0835754a  itt eq
 *   0x0835754c  ldr r2, [r4, #0x34]
 *   0x0835754e  str r2, [r3, #0x28]
 *   0x08357550  movs r2, #0xc0
 *   0x08357552  adds r3, r1, #1
 *   0x08357554  movs r0, #6
 *   0x08357556  mla r2, r2, r6, r7
 *   0x0835755a  sdiv r1, r3, r0
 *   0x0835755e  mls r3, r0, r1, r3
 *   0x08357562  strb r3, [r2, #0x14]
 *   0x08357564  b #0x83574ae
 *   0x0835757c  tst.w r8, #1
 *   0x08357580  beq.w #0x835746c
 *   0x08357584  bl #0x835eb1c
 *   0x08357588  str r0, [r4, #0x1c]
 *   0x0835758a  ldrb r3, [r0, #0xb]
 *   0x0835758c  bfi r3, sb, #0, #1
 *   0x08357590  strb r3, [r0, #0xb]
 *   0x08357592  strh.w sb, [r4, #0x11c]
 *   0x08357596  ldrh r1, [r0]
 *   0x08357598  mov r7, r0
 *   0x0835759a  add r1, r0
 *   0x0835759c  add r3, sp, #0x10
 *   0x0835759e  ldrb r0, [r0, #0xe]
 *   0x083575a0  add.w r2, r4, #0xa4
 *   0x083575a4  bl #0x8360b04
 *   0x083575a8  mov r8, r0
 *   0x083575aa  cmp r0, #0
 *   0x083575ac  beq.w #0x83576f4
 *   0x083575b0  ldr r0, [r4, #0x10]
 *   0x083575b2  ldrb r1, [r4, #1]
 *   0x083575b4  adds r0, #0x14
 *   0x083575b6  bl #0x835e5b8
 *   0x083575ba  ldrb r3, [r4]
 *   0x083575bc  cmp r3, #2
 *   0x083575be  bne #0x835762c
 *   0x083575c0  movs r3, #1
 *   0x083575c2  strb r3, [r4]
 *   0x083575c4  ldr r3, [r4, #0x38]
 *   0x083575c6  strh.w sb, [r4, #0x3c]
 *   0x083575ca  bic r3, r3, #0xf0000000
 *   0x083575ce  bic r3, r3, #3
 *   0x083575d2  str r3, [r4, #0x38]
 *   0x083575d4  ldr r3, [pc, #0x2f4]
 *   0x083575d6  ldrb.w r3, [r3, #0x42]
 *   0x083575da  cmp r3, #0xff
 *   0x083575dc  bne #0x83575fa
 *   0x083575de  ldrb r0, [r4, #1]
 *   0x083575e0  ldr r2, [r4, #0x10]
 *   0x083575e2  ldrh.w r3, [r4, #0x40]
 *   0x083575e6  str r3, [sp]
 *   0x083575e8  adds r0, #0x31
 *   0x083575ea  add.w r3, r4, #0x38
 *   0x083575ee  adds r2, #0x14
 *   0x083575f0  movw r1, #0x9c4
 *   0x083575f4  uxtb r0, r0
 *   0x083575f6  bl #0x834eee0
 *   0x083575fa  ldrb.w r1, [r4, #0xe2]
 *   0x083575fe  ands r1, r1, #4
 *   0x08357602  bne #0x83576d4
 *   0x08357604  ldr.w r3, [r4, #0x12c]
 *   0x08357608  movs r2, #1
 *   0x0835760a  mov r0, r4
 *   0x0835760c  bl #0x8362084
 *   0x08357610  ldr r3, [r4, #0x10]
 *   0x08357612  ldrh r1, [r3, #0xa]
 *   0x08357614  ldr r3, [pc, #0x2b8]
 *   0x08357616  movs r0, #0xc0
 *   0x08357618  mla r2, r0, r6, r3
 *   0x0835761c  mov r0, r2
 *   0x0835761e  strh r1, [r2, #2]
 *   0x08357620  ldr r1, [r4, #0x10]
 *   0x08357622  movs r2, #5
 *   0x08357624  adds r1, #0xc
 *   0x08357626  adds r0, #0xb8
 *   0x08357628  bl #0x8342ba0
 *   0x0835762c  ldr r3, [r4, #0x38]
 *   0x0835762e  str r3, [r4, #0x44]
 *   0x08357630  ldrh r3, [r4, #0x3c]
 *   0x08357632  strh.w r3, [r4, #0x48]
 *   0x08357636  ldr r3, [r4, #0x10]
 *   0x08357638  ldrh r2, [r3, #0xa]
 *   0x0835763a  strh.w r2, [r4, #0x58]
 *   0x0835763e  ldrb.w r2, [r4, #0xa6]
 *   0x08357642  lsls r2, r2, #0x1b
 *   0x08357644  bpl #0x83576f0
 *   0x08357646  movs r2, #1
 *   0x08357648  strb.w r2, [r4, #0x5a]
 *   0x0835764c  movs r2, #0
 *   0x0835764e  strb r2, [r3, #0x11]
 *   0x08357650  ldrsb.w r2, [r4, #0xb8]
 *   0x08357654  ldr.w r3, [r4, #0xb8]
 *   0x08357658  cmp r2, #0
 *   0x0835765a  ite lt
 *   0x0835765c  mov.w r0, #0x12c
 *   0x08357660  movs r0, #0x1e
 *   0x08357662  ubfx r3, r3, #8, #0xd
 *   0x08357666  smulbb r3, r3, r0
 *   0x0835766a  uxth r0, r3
 *   0x0835766c  strh r0, [r4, #0x30]
 *   0x0835766e  add.w r2, r4, #0x5c
 *   0x08357672  add.w r1, r4, #0x44
 *   0x08357676  bl #0x835e6c4
 *   0x0835767a  movs r3, #2
 *   0x0835767c  ldrb.w r1, [sp, #0x10]
 *   0x08357680  strb.w r3, [r5, #0x20]
 *   0x08357684  movs r2, #0x28
 *   0x08357686  mov r0, r8
 *   0x08357688  bl #0x8360aae
 *   0x0835768c  mov r1, r0
 *   0x0835768e  cbz r0, #0x83576c2
 *   0x08357690  movs r2, #7
 *   0x08357692  str r0, [sp, #0xc]
 *   0x08357694  add.w r0, r4, #0xd9
 *   0x08357698  bl #0x8342ba0
 *   0x0835769c  movs r3, #2
 *   0x0835769e  ldr r2, [pc, #0x230]
 *   0x083576a0  strb.w r3, [r4, #0xd8]
 *   0x083576a4  movs r3, #0xc0
 *   0x083576a6  mul r5, r3, r6
 *   0x083576aa  add.w ip, r2, r5
 *   0x083576ae  movs r0, #1
 *   0x083576b0  strb r0, [r2, r5]
 *   0x083576b2  strb.w r0, [ip, #0xb0]
 *   0x083576b6  ldr r1, [sp, #0xc]
 *   0x083576b8  movs r2, #7
 *   0x083576ba  add.w r0, ip, #0xb1
 *   0x083576be  bl #0x8342ba0
 *   0x083576c2  ldrh r3, [r4, #0x3c]
 *   0x083576c4  strh r3, [r7, #2]
 *   0x083576c6  ldr r3, [r4, #0x38]
 *   0x083576c8  str r3, [r7, #4]
 *   0x083576ca  mov r1, r7
 *   0x083576cc  ldrb r0, [r4, #2]
 *   0x083576ce  bl #0x83624f8
 *   0x083576d2  b #0x83576fa
 *   0x083576d4  ldr.w r3, [r4, #0x128]
 *   0x083576d8  movs r2, #3
 *   0x083576da  movs r1, #0
 *   0x083576dc  mov r0, r4
 *   0x083576de  bl #0x8362084
 *   0x083576e2  ldrb.w r3, [r4, #0xe2]
 *   0x083576e6  bfc r3, #2, #1
 *   0x083576ea  strb.w r3, [r4, #0xe2]
 *   0x083576ee  b #0x835762c
 *   0x083576f0  movs r3, #4
 *   0x083576f2  b #0x835767c
 *   0x083576f4  movs r3, #4
 *   0x083576f6  strb.w r3, [r5, #0x20]
 *   0x083576fa  movs r3, #0
 *   0x083576fc  str r3, [r4, #0x1c]
 *   0x083576fe  bl #0x8357338
 *   0x08357702  bl #0x835ebb8
 *   0x08357706  b #0x835746c
 *   0x08357708  ldrb.w r3, [r4, #0xb8]
 *   0x0835770c  ldr r2, [r4, #0x10]
 *   0x0835770e  ubfx r3, r3, #0, #6
 *   0x08357712  strb r3, [r2, #8]
 *   0x08357714  ldrb.w r2, [r4, #0xb8]
 *   0x08357718  ldrh r3, [r4, #0x30]
 *   0x0835771a  tst.w r2, #0x40
 *   0x0835771e  movw r0, #0x2ee
 *   0x08357722  it ne
 *   0x08357724  mov.w r0, #0x12c
 *   0x08357728  muls r0, r3, r0
 *   0x0835772a  tst.w r2, #0x80
 *   0x0835772e  ldr r3, [pc, #0x1a4]
 *   0x08357730  sdiv r0, r0, r3
 *   0x08357734  it ne
 *   0x08357736  mov.w r3, #0x12c
 *   0x0835773a  uxth r1, r0
 *   0x0835773c  it eq
 *   0x0835773e  movs r3, #0x1e
 *   0x08357740  add.w r3, r3, r1, lsl #1
 *   0x08357744  adds r3, #0x38
 *   0x08357746  uxth r3, r3
 *   0x08357748  lsls r3, r3, #1
 *   0x0835774a  movw r6, #0x9c4
 *   0x0835774e  movw r1, #0x271
 *   0x08357752  sdiv r2, r3, r6
 *   0x08357756  sdiv r1, r3, r1
 *   0x0835775a  mls r3, r6, r2, r3
 *   0x0835775e  ldr r6, [pc, #0x178]
 *   0x08357760  strh.w r1, [r4, #0x76]
 *   0x08357764  strh.w r3, [r4, #0x74]
 *   0x08357768  uxth r1, r1
 *   0x0835776a  uxth r3, r3
 *   0x0835776c  str.w r1, [r6, #0x1ec]
 *   0x08357770  add.w r2, r4, #0x5c
 *   0x08357774  str.w r3, [r6, #0x1f0]
 *   0x08357778  add r1, sp, #0x10
 *   0x0835777a  uxth r0, r0
 *   0x0835777c  bl #0x835e6f4
 *   0x08357780  ldrh.w r1, [sp, #0x14]
 *   0x08357784  ldr r0, [sp, #0x10]
 *   0x08357786  bl #0x835e968
 *   0x0835778a  movs r3, #0xcb
 *   0x0835778c  str.w r3, [r6, #0x310]
 *   0x08357790  movs r3, #2
 *   0x08357792  strb.w r3, [r6, #0x1a4]
 *   0x08357796  movs r3, #3
 *   0x08357798  b #0x8357422
 *   0x0835779a  ldr r3, [pc, #0x13c]
 *   0x0835779c  ldrb.w r1, [r5, #0x57]
 *   0x083577a0  ldrh.w r3, [r3, #0x604]
 *   0x083577a4  movs r2, #0
 *   0x083577a6  ands r7, r3, #0x34
 *   0x083577aa  uxth.w r8, r3
 *   0x083577ae  strb.w r2, [r4, #0x5a]
 *   0x083577b2  bne #0x83577b8
 *   0x083577b4  cmp r1, #1
 *   0x083577b6  bne #0x8357814
 *   0x083577b8  movs r2, #0xc0
 *   0x083577ba  ldr r7, [pc, #0x114]
 *   0x083577bc  muls r2, r6, r2
 *   0x083577be  movs r0, #1
 *   0x083577c0  strb r0, [r7, r2]
 *   0x083577c2  adds r3, r7, r2
 *   0x083577c4  cbz r1, #0x8357806
 *   0x083577c6  ldr r2, [r3, #8]
 *   0x083577c8  add r2, r0
 *   0x083577ca  str r2, [r3, #8]
 *   0x083577cc  movs r1, #2
 *   0x083577ce  movs r0, #0x20
 *   0x083577d0  bl #0x8346e74
 *   0x083577d4  mov sb, r0
 *   0x083577d6  cbnz r0, #0x83577e4
 *   0x083577d8  ldr r1, [pc, #0x100]
 *   0x083577da  ldr r0, [pc, #0x104]
 *   0x083577dc  mov.w r2, #0x1ac
 *   0x083577e0  bl #0x8366848
 *   0x083577e4  ldrb.w r3, [sb, #0xb]
 *   0x083577e8  orr r3, r3, #1
 *   0x083577ec  strb.w r3, [sb, #0xb]
 *   0x083577f0  ldrh.w r3, [sb, #0xe]
 *   0x083577f4  bfc r3, #0, #0xd
 *   0x083577f8  strh.w r3, [sb, #0xe]
 *   0x083577fc  movs r3, #0xc
 *   0x083577fe  strh.w r3, [sb]
 *   0x08357802  mov r1, sb
 *   0x08357804  b #0x83574e6
 *   0x08357806  tst.w r8, #4
 *   0x0835780a  ittt ne
 *   0x0835780c  ldr r2, [r3, #0xc]
 *   0x0835780e  adds r2, #1
 *   0x08357810  str r2, [r3, #0xc]
 *   0x08357812  b #0x83577cc
 *   0x08357814  tst.w r8, #1
 *   0x08357818  beq.w #0x835746c
 *   0x0835781c  bl #0x835eb1c
 *   0x08357820  ldrb r3, [r0, #0xb]
 *   0x08357822  bfi r3, r7, #0, #1
 *   0x08357826  strb r3, [r0, #0xb]
 *   0x08357828  str r0, [r4, #0x1c]
 *   0x0835782a  ldrh r1, [r0]
 *   0x0835782c  mov r6, r0
 *   0x0835782e  add r1, r0
 *   0x08357830  mov r3, r7
 *   0x08357832  ldrb r0, [r0, #0xe]
 *   0x08357834  add.w r2, r4, #0xa4
 *   0x08357838  bl #0x8360b04
 *   0x0835783c  cbz r0, #0x8357888
 *   0x0835783e  ldr r3, [r4, #0x5c]
 *   0x08357840  str r3, [r4, #0x4c]
 *   0x08357842  ldrh.w r3, [r4, #0x60]
 *   0x08357846  strh.w r3, [r4, #0x50]
 *   0x0835784a  ldrb.w r3, [r4, #0xa6]
 *   0x0835784e  lsls r3, r3, #0x1b
 *   0x08357850  bpl #0x835788c
 *   0x08357852  ldrsb.w r2, [r4, #0xb8]
 *   0x08357856  movs r3, #1
 *   0x08357858  strb.w r3, [r4, #0x5a]
 *   0x0835785c  ldr.w r3, [r4, #0xb8]
 *   0x08357860  cmp r2, #0
 *   0x08357862  ite lt
 *   0x08357864  mov.w r0, #0x12c
 *   0x08357868  movs r0, #0x1e
 *   0x0835786a  ubfx r3, r3, #8, #0xd
 *   0x0835786e  smulbb r3, r3, r0
 *   0x08357872  uxth r0, r3
 *   0x08357874  strh r0, [r4, #0x30]
 *   0x08357876  add.w r2, r4, #0x5c
 *   0x0835787a  add.w r1, r4, #0x4c
 *   0x0835787e  bl #0x835e6c4
 *   0x08357882  movs r3, #2
 *   0x08357884  strb.w r3, [r5, #0x20]
 *   0x08357888  mov r1, r6
 *   0x0835788a  b #0x83576cc
 *   0x0835788c  movs r3, #4
 *   0x0835788e  b #0x8357884
 *   0x08357890  mov r0, r4
 *   0x08357892  bl #0x8357278
 *   0x08357896  ldrb r0, [r5]
 *   0x08357898  bl #0x834ad64
 *   0x0835789c  ldrb.w r3, [r4, #0xf0]
 *   0x083578a0  cbz r3, #0x83578b4
 *   0x083578a2  ldrb r0, [r4, #2]
 *   0x083578a4  ldr r3, [pc, #0x3c]
 *   0x083578a6  mov.w r2, #0x134
 *   0x083578aa  movs r1, #0
 *   0x083578ac  mla r0, r2, r0, r3
 *   0x083578b0  bl #0x8366578
 *   0x083578b4  movs r6, #0
 *   0x083578b6  strb.w r6, [r4, #0xa0]
 *   0x083578ba  strb r6, [r4, #3]
 *   0x083578bc  mov r2, r6
 *   0x083578be  mov r1, r6
 *   0x083578c0  mov r0, r6
 *   0x083578c2  bl #0x8347af4
 *   0x083578c6  str r6, [r5, #0x14]
 *   0x083578c8  movs r3, #0xff
 *   0x083578ca  b #0x8357428
 * Proof decides: this file converts nothing until the ae2_probe
 * ladder records C-byte or C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08342ba0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08346e74(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08347af4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0834ad64(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0834eee0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08357278(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08357310(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08357338(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0835e5b8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0835e6c4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0835e6f4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0835e764(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0835e968(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0835eb1c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0835ebb8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0835ec28(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08360aae(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08360b04(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08362084(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083624f8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08366578(uint32_t, uint32_t, uint32_t, uint32_t);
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
uint32_t fn_08357338(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08357338;
L08357338:
    *(uint32_t *)(_frame + 996) = r4;
    *(uint32_t *)(_frame + 1000) = r5;
    *(uint32_t *)(_frame + 1004) = r6;
    *(uint32_t *)(_frame + 1008) = r7;
    *(uint32_t *)(_frame + 1012) = r8;
    *(uint32_t *)(_frame + 1016) = r9;
    *(uint32_t *)(_frame + 1020) = lr_;
    r5 = 0x0402445Cu;
    r4 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 36));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 32));
    r6 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 2));
    { int64_t _d = (int64_t)(r3) - (0x00000005u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000005u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L0835746c;
L0835734e:
    switch (r3) {
    case 0: goto L0835735e;
    case 1: goto L08357472;
    case 2: goto L08357708;
    case 3: goto L0835779a;
    case 4: goto L08357890;
    case 5: goto L08357896;
    default: return r0; }
L0835735e:
    r0 = 0x000000C8u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08357310(r0, r1, r2, r3);
    r8 = 0x142454A4u;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0835744e;
L0835736c:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 226));
    r7 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 284));
    r1 = (r3 & 0x0000000Cu);
    { int64_t _d = (int64_t)(r1) - (0x0000000Cu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x0000000Cu)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = r4 + 0x00000038u;
    if (!fZ) goto L0835742c;
L08357380:
    r3 &= ~0x00000008u;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 226)) = (uint8_t)r3;
L08357388:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4));
    r9 = 0xB0010000u;
    r12 = r3 - 0x00000002u;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 189));
    { int64_t _d = (int64_t)(0x00000000u) - (r12);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((0x00000000u) ^ (r12)) & ((0x00000000u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    { uint64_t _s = (uint64_t)(r1) + (r12) + fC;
      _res = (uint32_t)_s; }
    r1 = _res;
    _res = (r3 & 0x00000020u);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r3 = 0x0000012Cu;
    }
    if (fZ) {
        r3 = 0x0000001Eu;
    }
    r0 = r7 + 0x0000001Cu;
    r3 = r1 * r3;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r3 + sh_lsl(r0, 1u);
    r12 = 0x09C4u;
    r3 = sh_lsl(r3, 0x00000001u);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r0 = 0x0271u;
    r1 = r12 ? (r3 / r12) : 0;
    r0 = r0 ? (r3 / r0) : 0;
    r3 = r3 - r12 * r1;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 118)) = (uint16_t)r0;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 116)) = (uint16_t)r3;
    r0 = r0 & 0xFFFFu;
    r3 = r3 & 0xFFFFu;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r9 + 492)) = (uint32_t)r0;
    r1 = (uint32_t)(uintptr_t)(_frame + 968) + 0x00000010u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r9 + 496)) = (uint32_t)r3;
    r0 = r7;
    r0 = ext_0835e6f4(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 56));
    r3 = (r3 & ~0xF0000000u);
    r3 = (r3 & ~0x00000003u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r9 + 500)) = (uint32_t)r3;
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r9 + 504)) = (uint32_t)r3;
    r0 = *(volatile uint32_t *)((_frame + 984));
    r1 = *(volatile uint16_t *)((_frame + 988));
    r0 = ext_0835e968(r0, r1, r2, r3);
    r0 = 0x000000C0u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = r0 * r6 + r8;
    r3 = *(volatile uint32_t *)((_frame + 984));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 24)) = (uint32_t)r3;
    r3 = *(volatile uint16_t *)((_frame + 988));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6 + 28)) = (uint16_t)r3;
    r3 = 0x000000CBu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r9 + 784)) = (uint32_t)r3;
    r3 = 0x00000002u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r9 + 420)) = (uint8_t)r3;
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L08357422:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 32)) = (uint8_t)r3;
    r3 = 0x00000006u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L08357428:
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 28)) = (uint32_t)r3;
    goto L0835746c;
L0835742c:
    r1 = r2;
    r0 = r4 + 0x00000044u;
    *(volatile uint32_t *)((_frame + 980)) = (uint32_t)r2;
    r0 = ext_0835e764(r0, r1, r2, r3);
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 224));
    r2 = *(volatile uint32_t *)((_frame + 980));
    { uint64_t _s = (uint64_t)(r3) + (0x000000FAu);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x000000FAu) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    { uint64_t _s = (uint64_t)(r7) + (0x00000010u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r7) ^ _res) & ((0x00000010u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = _res;
    r0 = r3 * r0;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = 0x000F4240u;
    r0 = r3 ? (r0 / r3) : 0;
    r7 = r7 + r0;
    goto L08357388;
L0835744e:
    r0 = 0x000000C0u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = r0 * r6;
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = r8 + r6;
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + r6)) = (uint8_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 16));
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 16)) = (uint32_t)r3;
L08357462:
    r3 = 0x00000004u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 32)) = (uint8_t)r3;
    r0 = func_08357338(r0, r1, r2, r3);
L0835746c:
    r4 = *(uint32_t *)(_frame + 996);
    r5 = *(uint32_t *)(_frame + 1000);
    r6 = *(uint32_t *)(_frame + 1004);
    r7 = *(uint32_t *)(_frame + 1008);
    r8 = *(uint32_t *)(_frame + 1012);
    r9 = *(uint32_t *)(_frame + 1016);
    return r0;
L08357472:
    r3 = 0xB0010000u;
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 87));
    r9 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 1540));
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r8 = r9 & 0xFFFFu;
    r9 = (r9 & 0x00000034u);
    _res = r9;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 90)) = (uint8_t)r3;
    if (!fZ) goto L08357490;
L0835748c:
    { int64_t _d = (int64_t)(r0) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000001u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0835757c;
L08357490:
    r7 = 0x142454A4u;
    r2 = 0x000000C0u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = r6 * r2;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r12 = r7 + r2;
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r12 + 20));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + r2)) = (uint8_t)r3;
    if (r0 == 0) goto L08357504;
L083574a4:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r12 + 8));
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r12 + 8)) = (uint32_t)r3;
L083574ae:
    r1 = 0x00000002u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000020u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08346e74(r0, r1, r2, r3);
    r1 = r0;
    if (r0 != 0) goto L083574c6;
L083574ba:
    r3 = 0x14245FFCu;
    r2 = 0xB0010000u;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 448)) = (uint32_t)r0;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3)) = (uint32_t)r0;
L083574c6:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r1 + 14));
    r3 &= ~0x00001FFFu;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r1 + 14)) = (uint16_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r1 + 10));
    r3 = (r3 & ~0x000001FEu);
    r3 = (r3 & ~0x00000001u);
    r3 = (r3 | 0x0000017Eu);
    r3 = (r3 | 0x00000001u);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r1 + 10)) = (uint16_t)r3;
    r3 = 0x0000000Cu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r1)) = (uint16_t)r3;
L083574e6:
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 2));
    r0 = ext_083624f8(r0, r1, r2, r3);
    _res = (r8 & 0x00000010u);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08357462;
L083574f2:
    r0 = 0x000000C0u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = r0 * r6 + r7;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 4));
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 4)) = (uint32_t)r3;
    r0 = ext_0835ec28(r0, r1, r2, r3);
    goto L08357462;
L08357504:
    _res = (r8 & 0x00000004u);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L083574ae;
L0835750a:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r12 + 12));
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r12 + 12)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 16));
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 10));
    r3 = 0x00000018u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = r3 * r1 + r2;
    { uint64_t _s = (uint64_t)(r7) + (r2);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r7) ^ _res) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r12 + 24));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 48)) = (uint32_t)r2;
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r12 + 28));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 36)) = (uint16_t)r0;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 52)) = (uint16_t)r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 32)) = (uint8_t)r2;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 16));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 44)) = (uint32_t)r2;
    r2 = 0xB0010000u;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 414));
    r2 = r2 + 0x00000962u;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 34)) = (uint16_t)r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4));
    { int64_t _d = (int64_t)(r2) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000002u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* itt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 52));
    }
    if (fZ) {
        *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 40)) = (uint32_t)r2;
    }
    r2 = 0x000000C0u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { uint64_t _s = (uint64_t)(r1) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r1) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r0 = 0x00000006u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = r2 * r6 + r7;
    r1 = (uint32_t)(r0 == 0 ? 0 : ((int32_t)r3 == (-2147483647 - 1) && (int32_t)r0 == -1) ? (-2147483647 - 1) : (int32_t)r3 / (int32_t)r0);
    r3 = r3 - r0 * r1;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 20)) = (uint8_t)r3;
    goto L083574ae;
L0835757c:
    _res = (r8 & 0x00000001u);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0835746c;
L08357584:
    r0 = ext_0835eb1c(r0, r1, r2, r3);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 28)) = (uint32_t)r0;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 11));
    r3 = (r3 & ~0x00000001u) | ((r9 << 0) & 0x00000001u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 11)) = (uint8_t)r3;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 284)) = (uint16_t)r9;
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0));
    r7 = r0;
    r1 = r1 + r0;
    r3 = (uint32_t)(uintptr_t)(_frame + 968) + 0x00000010u;
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 14));
    r2 = r4 + 0x000000A4u;
    r0 = ext_08360b04(r0, r1, r2, r3);
    r8 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L083576f4;
L083575b0:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 16));
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1));
    { uint64_t _s = (uint64_t)(r0) + (0x00000014u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000014u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r0 = ext_0835e5b8(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4));
    { int64_t _d = (int64_t)(r3) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000002u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0835762c;
L083575c0:
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4)) = (uint8_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 56));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 60)) = (uint16_t)r9;
    r3 = (r3 & ~0xF0000000u);
    r3 = (r3 & ~0x00000003u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 56)) = (uint32_t)r3;
    r3 = 0x142451B4u;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 66));
    { int64_t _d = (int64_t)(r3) - (0x000000FFu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x000000FFu)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L083575fa;
L083575de:
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 16));
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 64));
    *(volatile uint32_t *)((_frame + 968)) = (uint32_t)r3;
    { uint64_t _s = (uint64_t)(r0) + (0x00000031u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000031u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r3 = r4 + 0x00000038u;
    { uint64_t _s = (uint64_t)(r2) + (0x00000014u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r2) ^ _res) & ((0x00000014u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    r1 = 0x09C4u;
    r0 = r0 & 0xFFu;
    r0 = ext_0834eee0(r0, r1, r2, r3);
L083575fa:
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 226));
    r1 = (r1 & 0x00000004u);
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L083576d4;
L08357604:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 300));
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r4;
    r0 = ext_08362084(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 16));
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 10));
    r3 = 0x142454A4u;
    r0 = 0x000000C0u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = r0 * r6 + r3;
    r0 = r2;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2 + 2)) = (uint16_t)r1;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 16));
    r2 = 0x00000005u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { uint64_t _s = (uint64_t)(r1) + (0x0000000Cu);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r1) ^ _res) & ((0x0000000Cu) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    { uint64_t _s = (uint64_t)(r0) + (0x000000B8u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x000000B8u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r0 = ext_08342ba0(r0, r1, r2, r3);
L0835762c:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 56));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 68)) = (uint32_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 60));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 72)) = (uint16_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 16));
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 10));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 88)) = (uint16_t)r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 166));
    r2 = sh_lsl(r2, 0x0000001Bu);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L083576f0;
L08357646:
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 90)) = (uint8_t)r2;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 17)) = (uint8_t)r2;
    r2 = (uint32_t)(int32_t)(*(volatile int8_t *)(((uint8_t *)(uintptr_t)r4 + 184)));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 184));
    { int64_t _d = (int64_t)(r2) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000000u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((fN != fV)) {
        r0 = 0x0000012Cu;
    }
    if ((fN == fV)) {
        r0 = 0x0000001Eu;
    }
    r3 = (r3 >> 8) & 0x00001FFFu;
    r3 = (uint32_t)((int32_t)(int16_t)(r3 & 0xFFFFu) * (int32_t)(int16_t)(r0 & 0xFFFFu));
    r0 = r3 & 0xFFFFu;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 48)) = (uint16_t)r0;
    r2 = r4 + 0x0000005Cu;
    r1 = r4 + 0x00000044u;
    r0 = ext_0835e6c4(r0, r1, r2, r3);
    r3 = 0x00000002u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0835767c:
    r1 = *(volatile uint8_t *)((_frame + 984));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 32)) = (uint8_t)r3;
    r2 = 0x00000028u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r8;
    r0 = ext_08360aae(r0, r1, r2, r3);
    r1 = r0;
    if (r0 == 0) goto L083576c2;
L08357690:
    r2 = 0x00000007u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 980)) = (uint32_t)r0;
    r0 = r4 + 0x000000D9u;
    r0 = ext_08342ba0(r0, r1, r2, r3);
    r3 = 0x00000002u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x142454A4u;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 216)) = (uint8_t)r3;
    r3 = 0x000000C0u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = r3 * r6;
    r12 = r2 + r5;
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + r5)) = (uint8_t)r0;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r12 + 176)) = (uint8_t)r0;
    r1 = *(volatile uint32_t *)((_frame + 980));
    r2 = 0x00000007u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r12 + 0x000000B1u;
    r0 = ext_08342ba0(r0, r1, r2, r3);
L083576c2:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 60));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r7 + 2)) = (uint16_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 56));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 4)) = (uint32_t)r3;
    r1 = r7;
L083576cc:
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 2));
    r0 = ext_083624f8(r0, r1, r2, r3);
    goto L083576fa;
L083576d4:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 296));
    r2 = 0x00000003u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r4;
    r0 = ext_08362084(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 226));
    r3 &= ~0x00000004u;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 226)) = (uint8_t)r3;
    goto L0835762c;
L083576f0:
    r3 = 0x00000004u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0835767c;
L083576f4:
    r3 = 0x00000004u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 32)) = (uint8_t)r3;
L083576fa:
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 28)) = (uint32_t)r3;
    r0 = func_08357338(r0, r1, r2, r3);
    r0 = ext_0835ebb8(r0, r1, r2, r3);
    goto L0835746c;
L08357708:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 184));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 16));
    r3 = (r3 >> 0) & 0x0000003Fu;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 8)) = (uint8_t)r3;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 184));
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 48));
    _res = (r2 & 0x00000040u);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x02EEu;
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r0 = 0x0000012Cu;
    }
    r0 = r3 * r0;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    _res = (r2 & 0x00000080u);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = 0x000F4240u;
    r0 = (uint32_t)(r3 == 0 ? 0 : ((int32_t)r0 == (-2147483647 - 1) && (int32_t)r3 == -1) ? (-2147483647 - 1) : (int32_t)r0 / (int32_t)r3);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r3 = 0x0000012Cu;
    }
    r1 = r0 & 0xFFFFu;
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r3 = 0x0000001Eu;
    }
    r3 = r3 + sh_lsl(r1, 1u);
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
    r6 = 0x09C4u;
    r1 = 0x0271u;
    r2 = (uint32_t)(r6 == 0 ? 0 : ((int32_t)r3 == (-2147483647 - 1) && (int32_t)r6 == -1) ? (-2147483647 - 1) : (int32_t)r3 / (int32_t)r6);
    r1 = (uint32_t)(r1 == 0 ? 0 : ((int32_t)r3 == (-2147483647 - 1) && (int32_t)r1 == -1) ? (-2147483647 - 1) : (int32_t)r3 / (int32_t)r1);
    r3 = r3 - r6 * r2;
    r6 = 0xB0010000u;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 118)) = (uint16_t)r1;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 116)) = (uint16_t)r3;
    r1 = r1 & 0xFFFFu;
    r3 = r3 & 0xFFFFu;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 492)) = (uint32_t)r1;
    r2 = r4 + 0x0000005Cu;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 496)) = (uint32_t)r3;
    r1 = (uint32_t)(uintptr_t)(_frame + 968) + 0x00000010u;
    r0 = r0 & 0xFFFFu;
    r0 = ext_0835e6f4(r0, r1, r2, r3);
    r1 = *(volatile uint16_t *)((_frame + 988));
    r0 = *(volatile uint32_t *)((_frame + 984));
    r0 = ext_0835e968(r0, r1, r2, r3);
    r3 = 0x000000CBu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 784)) = (uint32_t)r3;
    r3 = 0x00000002u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 420)) = (uint8_t)r3;
    r3 = 0x00000003u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08357422;
L0835779a:
    r3 = 0xB0010000u;
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 87));
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 1540));
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = (r3 & 0x00000034u);
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r8 = r3 & 0xFFFFu;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 90)) = (uint8_t)r2;
    if (!fZ) goto L083577b8;
L083577b4:
    { int64_t _d = (int64_t)(r1) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000001u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08357814;
L083577b8:
    r2 = 0x000000C0u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = 0x142454A4u;
    r2 = r6 * r2;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + r2)) = (uint8_t)r0;
    { uint64_t _s = (uint64_t)(r7) + (r2);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r7) ^ _res) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    if (r1 == 0) goto L08357806;
L083577c6:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 8));
    r2 = r2 + r0;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 8)) = (uint32_t)r2;
L083577cc:
    r1 = 0x00000002u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000020u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08346e74(r0, r1, r2, r3);
    r9 = r0;
    if (r0 != 0) goto L083577e4;
L083577d8:
    r1 = 0x0833105Fu;
    r0 = 0x0832E881u;
    r2 = 0x000001ACu;
    r0 = ext_08366848(r0, r1, r2, r3);
L083577e4:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r9 + 11));
    r3 = (r3 | 0x00000001u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r9 + 11)) = (uint8_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r9 + 14));
    r3 &= ~0x00001FFFu;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r9 + 14)) = (uint16_t)r3;
    r3 = 0x0000000Cu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r9)) = (uint16_t)r3;
    r1 = r9;
    goto L083574e6;
L08357806:
    _res = (r8 & 0x00000004u);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ittt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 12));
    }
    if (!fZ) {
        r2 = r2 + 0x00000001u;
    }
    if (!fZ) {
        *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 12)) = (uint32_t)r2;
    }
    goto L083577cc;
L08357814:
    _res = (r8 & 0x00000001u);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0835746c;
L0835781c:
    r0 = ext_0835eb1c(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 11));
    r3 = (r3 & ~0x00000001u) | ((r7 << 0) & 0x00000001u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 11)) = (uint8_t)r3;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 28)) = (uint32_t)r0;
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0));
    r6 = r0;
    r1 = r1 + r0;
    r3 = r7;
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 14));
    r2 = r4 + 0x000000A4u;
    r0 = ext_08360b04(r0, r1, r2, r3);
    if (r0 == 0) goto L08357888;
L0835783e:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 92));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 76)) = (uint32_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 96));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 80)) = (uint16_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 166));
    r3 = sh_lsl(r3, 0x0000001Bu);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L0835788c;
L08357852:
    r2 = (uint32_t)(int32_t)(*(volatile int8_t *)(((uint8_t *)(uintptr_t)r4 + 184)));
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 90)) = (uint8_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 184));
    { int64_t _d = (int64_t)(r2) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000000u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((fN != fV)) {
        r0 = 0x0000012Cu;
    }
    if ((fN == fV)) {
        r0 = 0x0000001Eu;
    }
    r3 = (r3 >> 8) & 0x00001FFFu;
    r3 = (uint32_t)((int32_t)(int16_t)(r3 & 0xFFFFu) * (int32_t)(int16_t)(r0 & 0xFFFFu));
    r0 = r3 & 0xFFFFu;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 48)) = (uint16_t)r0;
    r2 = r4 + 0x0000005Cu;
    r1 = r4 + 0x0000004Cu;
    r0 = ext_0835e6c4(r0, r1, r2, r3);
    r3 = 0x00000002u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L08357884:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 32)) = (uint8_t)r3;
L08357888:
    r1 = r6;
    goto L083576cc;
L0835788c:
    r3 = 0x00000004u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08357884;
L08357890:
    r0 = r4;
    r0 = ext_08357278(r0, r1, r2, r3);
L08357896:
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5));
    r0 = ext_0834ad64(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 240));
    if (r3 == 0) goto L083578b4;
L083578a2:
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 2));
    r3 = 0x04026EF8u;
    r2 = 0x00000134u;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r2 * r0 + r3;
    r0 = ext_08366578(r0, r1, r2, r3);
L083578b4:
    r6 = 0x00000000u;
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 160)) = (uint8_t)r6;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 3)) = (uint8_t)r6;
    r2 = r6;
    r1 = r6;
    r0 = r6;
    r0 = ext_08347af4(r0, r1, r2, r3);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 20)) = (uint32_t)r6;
    r3 = 0x000000FFu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08357428;
    return r0;
}

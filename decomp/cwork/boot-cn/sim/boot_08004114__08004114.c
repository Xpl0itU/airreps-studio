/*
 * boot_08004114 — boot region, flash 0x08004114, 1228 bytes.
 * GENERATED candidate (Task CN, gen_bootregion_ce.py / gen_band.py sim backend:
 * register-file simulation) from the original:
 *   0x08004114  push.w {r4, r5, r6, r7, r8, sb, sl, fp, lr}
 *   0x08004118  ldr r6, [pc, #0x320]
 *   0x0800411a  ldrsb.w r3, [r6, #8]
 *   0x0800411e  adds r3, #5
 *   0x08004120  sub sp, #0x1c
 *   0x08004122  bne.w #0x800451c
 *   0x08004126  ldrsh.w r1, [r6, #0xa]
 *   0x0800412a  ldr r4, [pc, #0x314]
 *   0x0800412c  cmp r1, #0
 *   0x0800412e  bge #0x80041ee
 *   0x08004130  movs r3, #0xaf
 *   0x08004132  strb.w r3, [sp, #0xb]
 *   0x08004136  bl #0x800a348
 *   0x0800413a  movs r3, #3
 *   0x0800413c  mov r5, r0
 *   0x0800413e  str r3, [sp]
 *   0x08004140  add r2, sp, #0xc
 *   0x08004142  movs r3, #1
 *   0x08004144  add.w r1, sp, #0xb
 *   0x08004148  movs r0, #0
 *   0x0800414a  bl #0x800a40c
 *   0x0800414e  mov r0, r5
 *   0x08004150  bl #0x800b7b8
 *   0x08004154  ldrb.w r3, [sp, #0xc]
 *   0x08004158  subs r3, #1
 *   0x0800415a  uxtb r3, r3
 *   0x0800415c  cmp r3, #0xfd
 *   0x0800415e  bhi #0x8004168
 *   0x08004160  add r0, sp, #0xc
 *   0x08004162  bl #0x8003ff4
 *   0x08004166  cbnz r0, #0x800418c
 *   0x08004168  movs r3, #0x9f
 *   0x0800416a  strb.w r3, [sp, #0xb]
 *   0x0800416e  bl #0x800a348
 *   0x08004172  movs r3, #3
 *   0x08004174  mov r5, r0
 *   0x08004176  str r3, [sp]
 *   0x08004178  movs r0, #0
 *   0x0800417a  movs r3, #1
 *   0x0800417c  add r2, sp, #0xc
 *   0x0800417e  add.w r1, sp, #0xb
 *   0x08004182  bl #0x800a40c
 *   0x08004186  mov r0, r5
 *   0x08004188  bl #0x800b7b8
 *   0x0800418c  ldrb.w r2, [sp, #0xd]
 *   0x08004190  ldrb.w r3, [sp, #0xe]
 *   0x08004194  ldrb.w r1, [sp, #0xc]
 *   0x08004198  strh.w r2, [sp, #0x12]
 *   0x0800419c  strh.w r3, [sp, #0x14]
 *   0x080041a0  strb.w r2, [r4, #0x1a0]
 *   0x080041a4  strb.w r3, [r4, #0x1a1]
 *   0x080041a8  ldr r2, [pc, #0x298]
 *   0x080041aa  ldrh.w r3, [sp, #0x16]
 *   0x080041ae  strh.w r1, [sp, #0x10]
 *   0x080041b2  strb.w r1, [r4, #0x19f]
 *   0x080041b6  strb.w r3, [r4, #0x1a2]
 *   0x080041ba  movs r1, #0
 *   0x080041bc  cmp r1, #7
 *   0x080041be  beq #0x80041ea
 *   0x080041c0  ldrb r7, [r2, #0x11]
 *   0x080041c2  add.w r5, r2, #0x12
 *   0x080041c6  add r0, sp, #0x10
 *   0x080041c8  movs r3, #0
 *   0x080041ca  b #0x80041da
 *   0x080041cc  ldrh ip, [r0], #2
 *   0x080041d0  ldrb lr, [r5], #1
 *   0x080041d4  cmp lr, ip
 *   0x080041d6  bne #0x80041de
 *   0x080041d8  adds r3, #1
 *   0x080041da  cmp r3, r7
 *   0x080041dc  blt #0x80041cc
 *   0x080041de  cmp r3, r7
 *   0x080041e0  add.w r2, r2, #0xa
 *   0x080041e4  bne.w #0x800433e
 *   0x080041e8  strh r1, [r6, #0xa]
 *   0x080041ea  ldrsh.w r1, [r6, #0xa]
 *   0x080041ee  str.w r1, [r4, #0x1a4]
 *   0x080041f2  cmp r1, #0
 *   0x080041f4  blt.w #0x80045c2
 *   0x080041f8  ldr r3, [pc, #0x24c]
 *   0x080041fa  str.w r3, [r4, #0x1a8]
 *   0x080041fe  movs r2, #0x28
 *   0x08004200  mla r1, r2, r1, r3
 *   0x08004204  ldr r0, [pc, #0x244]
 *   0x08004206  ldrh r3, [r1, #2]
 *   0x08004208  str.w r3, [r4, #0x1ac]
 *   0x0800420c  movs r2, #0x10
 *   0x0800420e  add.w r3, r1, #8
 *   0x08004212  adds r1, #0x18
 *   0x08004214  str.w r3, [r4, #0x1b0]
 *   0x08004218  bl #0x8008b1c
 *   0x0800421c  ldr r3, [pc, #0x230]
 *   0x0800421e  str.w r3, [r4, #0xac]
 *   0x08004222  add.w r2, r3, #8
 *   0x08004226  add.w r5, r3, #0x24
 *   0x0800422a  str.w r2, [r4, #0xb0]
 *   0x0800422e  mvns r2, r5
 *   0x08004230  movs r1, #0
 *   0x08004232  str r2, [r4]
 *   0x08004234  mov.w r2, #0x8000000
 *   0x08004238  str r2, [r4, #4]
 *   0x0800423a  strh.w r1, [r4, #0xc6]
 *   0x0800423e  sub.w r2, r3, #0x10
 *   0x08004242  ldr r3, [r2], #8
 *   0x08004246  cmp r3, #0
 *   0x08004248  bne #0x8004342
 *   0x0800424a  ldrd r2, r0, [r4, #0x1a4]
 *   0x0800424e  movs r7, #0x28
 *   0x08004250  mla r2, r7, r2, r0
 *   0x08004254  cmp.w r1, #0x1000000
 *   0x08004258  ldr r2, [r2, #4]
 *   0x0800425a  strh.w r2, [r4, #0xba]
 *   0x0800425e  ldr r2, [pc, #0x1f4]
 *   0x08004260  str.w r1, [r4, #0xe4]
 *   0x08004264  strd r2, r3, [r4, #0x1f8]
 *   0x08004268  ldr r2, [pc, #0x1ec]
 *   0x0800426a  str.w r2, [r4, #0x200]
 *   0x0800426e  ldr r2, [pc, #0x1ec]
 *   0x08004270  str.w r2, [r4, #0x204]
 *   0x08004274  ldr r2, [pc, #0x1e8]
 *   0x08004276  strh.w r3, [r4, #0xbc]
 *   0x0800427a  strd r2, r3, [r4, #0x208]
 *   0x0800427e  ldr r2, [pc, #0x1e4]
 *   0x08004280  strb.w r3, [r4, #0x1dd]
 *   0x08004284  strd r2, r3, [r4, #0x210]
 *   0x08004288  ldr r2, [pc, #0x1dc]
 *   0x0800428a  str.w r2, [r4, #0x220]
 *   0x0800428e  ldr r2, [pc, #0x1dc]
 *   0x08004290  str.w r2, [r4, #0x224]
 *   0x08004294  ite hi
 *   0x08004296  movs r2, #4
 *   0x08004298  movs r2, #3
 *   0x0800429a  strb.w r2, [r4, #0xc5]
 *   0x0800429e  movs r2, #0xaf
 *   0x080042a0  strb.w r2, [r4, #0x1d6]
 *   0x080042a4  movs r2, #0x9f
 *   0x080042a6  strb.w r2, [r4, #0x1d5]
 *   0x080042aa  movs r2, #2
 *   0x080042ac  strb.w r2, [r4, #0x1cc]
 *   0x080042b0  movs r2, #0x20
 *   0x080042b2  strb.w r2, [r4, #0x1d2]
 *   0x080042b6  movs r2, #0x52
 *   0x080042b8  strb.w r2, [r4, #0x1d3]
 *   0x080042bc  movs r2, #0xd8
 *   0x080042be  strb.w r2, [r4, #0x1d4]
 *   0x080042c2  movs r2, #0xb0
 *   0x080042c4  strb.w r2, [r4, #0x1ce]
 *   0x080042c8  movs r2, #0x30
 *   0x080042ca  strb.w r2, [r4, #0x1cf]
 *   0x080042ce  movs r2, #6
 *   0x080042d0  strb.w r2, [r4, #0x1cd]
 *   0x080042d4  movs r2, #0xb9
 *   0x080042d6  strb.w r2, [r4, #0x1de]
 *   0x080042da  movs r2, #0xab
 *   0x080042dc  strd r3, r3, [r4, #0x218]
 *   0x080042e0  strd r3, r3, [r4, #0x228]
 *   0x080042e4  ldr r0, [pc, #0x188]
 *   0x080042e6  strb.w r2, [r4, #0x1df]
 *   0x080042ea  strd r3, r3, [r4, #8]
 *   0x080042ee  movs r2, #5
 *   0x080042f0  strh.w r3, [r4, #0xb8]
 *   0x080042f4  strb r3, [r4, #0x10]
 *   0x080042f6  movs r3, #0x1e
 *   0x080042f8  strb.w r3, [r4, #0xc0]
 *   0x080042fc  strb.w r2, [r4, #0x1dc]
 *   0x08004300  bl #0x800a874
 *   0x08004304  ldrb.w r3, [r4, #0xc1]
 *   0x08004308  subs r3, #1
 *   0x0800430a  uxtb r3, r3
 *   0x0800430c  cmp r3, #0xfd
 *   0x0800430e  bhi #0x8004318
 *   0x08004310  ldr r0, [pc, #0x15c]
 *   0x08004312  bl #0x8003ff4
 *   0x08004316  cbnz r0, #0x8004326
 *   0x08004318  ldr.w r3, [r4, #0xb0]
 *   0x0800431c  ldr r0, [pc, #0x150]
 *   0x0800431e  movs r2, #0x9f
 *   0x08004320  strb r2, [r3, #0xa]
 *   0x08004322  bl #0x800a874
 *   0x08004326  ldrb.w r3, [r4, #0xc1]
 *   0x0800432a  cmp r3, #0xc2
 *   0x0800432c  beq #0x8004358
 *   0x0800432e  bhi #0x800434c
 *   0x08004330  cmp r3, #0x20
 *   0x08004332  beq.w #0x8004524
 *   0x08004336  cmp r3, #0x51
 *   0x08004338  beq.w #0x8004494
 *   0x0800433c  b #0x800433c
 *   0x0800433e  adds r1, #1
 *   0x08004340  b #0x80041bc
 *   0x08004342  ldr r0, [r2, #-0x4]
 *   0x08004346  mla r1, r0, r3, r1
 *   0x0800434a  b #0x8004242
 *   0x0800434c  cmp r3, #0xc8
 *   0x0800434e  beq.w #0x8004494
 *   0x08004352  cmp r3, #0xef
 *   0x08004354  beq #0x80043f2
 *   0x08004356  b #0x800433c
 *   0x08004358  ldr.w r3, [r4, #0xac]
 *   0x0800435c  movs r1, #8
 *   0x0800435e  strb r1, [r3, #2]
 *   0x08004360  movs r1, #4
 *   0x08004362  strb r1, [r3, #3]
 *   0x08004364  movs r1, #0x3c
 *   0x08004366  strb r1, [r3, #4]
 *   0x08004368  movs r1, #0x80
 *   0x0800436a  strb r1, [r3, #5]
 *   0x0800436c  mov.w ip, #1
 *   0x08004370  movs r2, #2
 *   0x08004372  movs r1, #0x60
 *   0x08004374  strb r1, [r3, #7]
 *   0x08004376  strb.w ip, [r3]
 *   0x0800437a  strb r2, [r3, #1]
 *   0x0800437c  ldr.w r0, [r4, #0xb0]
 *   0x08004380  movs r1, #0x2b
 *   0x08004382  strb r1, [r0, #0xf]
 *   0x08004384  ldr.w r0, [r4, #0xb0]
 *   0x08004388  strb r1, [r0, #0xd]
 *   0x0800438a  ldr.w r7, [r4, #0xb0]
 *   0x0800438e  movs r0, #0x2f
 *   0x08004390  strb r0, [r7, #0xe]
 *   0x08004392  ldr.w r7, [r4, #0xb0]
 *   0x08004396  mov.w lr, #5
 *   0x0800439a  strb.w lr, [r7, #0xb]
 *   0x0800439e  ldr.w r7, [r4, #0xb0]
 *   0x080043a2  strb.w ip, [r7, #0xc]
 *   0x080043a6  ldr.w r7, [r4, #0xb0]
 *   0x080043aa  strb r1, [r7, #0x11]
 *   0x080043ac  ldr r1, [pc, #0xc4]
 *   0x080043ae  str.w r1, [r4, #0xd4]
 *   0x080043b2  mov.w r1, #0x300
 *   0x080043b6  str.w r1, [r4, #0xbc]
 *   0x080043ba  movs r1, #0x1e
 *   0x080043bc  strb.w r1, [r4, #0xc0]
 *   0x080043c0  ldr r1, [pc, #0xb4]
 *   0x080043c2  str.w r1, [r4, #0xdc]
 *   0x080043c6  ldr r1, [pc, #0xb4]
 *   0x080043c8  str.w r1, [r4, #0xe0]
 *   0x080043cc  ldr r1, [pc, #0xb0]
 *   0x080043ce  str.w r1, [r4, #0xd8]
 *   0x080043d2  ldr.w r1, [r4, #0xb0]
 *   0x080043d6  strb r2, [r1, #0x14]
 *   0x080043d8  ldr.w r1, [r4, #0xb0]
 *   0x080043dc  movs r7, #0xb1
 *   0x080043de  strb r7, [r1, #0x16]
 *   0x080043e0  ldr.w r1, [r4, #0xb0]
 *   0x080043e4  movs r7, #0xc1
 *   0x080043e6  strb r7, [r1, #0x17]
 *   0x080043e8  ldr.w r1, [r4, #0xb0]
 *   0x080043ec  strb r0, [r1, #0x18]
 *   0x080043ee  strb r2, [r3, #6]
 *   0x080043f0  b #0x80044e6
 *   0x080043f2  bl #0x8003110
 *   0x080043f6  ldr r2, [pc, #0x8c]
 *   0x080043f8  str.w r2, [r4, #0xbc]
 *   0x080043fc  ldr r2, [pc, #0x88]
 *   0x080043fe  str.w r2, [r4, #0xdc]
 *   0x08004402  ldr r2, [pc, #0x88]
 *   0x08004404  str.w r2, [r4, #0xe0]
 *   0x08004408  ldr r2, [pc, #0x84]
 *   0x0800440a  str.w r2, [r4, #0xd8]
 *   0x0800440e  ldr.w r2, [r4, #0xb0]
 *   0x08004412  ldr.w r3, [r4, #0xac]
 *   0x08004416  movs r1, #0xff
 *   0x08004418  strb r1, [r2, #0x16]
 *   0x0800441a  ldr.w r2, [r4, #0xb0]
 *   0x0800441e  movs r1, #0x38
 *   0x08004420  strb r1, [r2, #0x17]
 *   0x08004422  ldr.w r2, [r4, #0xb0]
 *   0x08004426  movs r1, #0x42
 *   0x08004428  strb r1, [r2, #0x14]
 *   0x0800442a  ldr.w r2, [r4, #0xb0]
 *   0x0800442e  movs r1, #0x48
 *   0x08004430  adds r0, #0x78
 *   0x08004432  strb r1, [r2, #0x15]
 *   0x08004434  bne.w #0x8004574
 *   0x08004438  b #0x800433c
 *   0x08004494  ldr.w r7, [r4, #0xac]
 *   0x08004498  bl #0x8003110
 *   0x0800449c  movs r3, #0
 *   0x0800449e  strb r3, [r7, #2]
 *   0x080044a0  strb r3, [r7, #3]
 *   0x080044a2  ldr r3, [pc, #0x124]
 *   0x080044a4  str.w r3, [r4, #0xbc]
 *   0x080044a8  movs r3, #0x1e
 *   0x080044aa  strb.w r3, [r4, #0xc0]
 *   0x080044ae  ldr r3, [pc, #0x11c]
 *   0x080044b0  str.w r3, [r4, #0xdc]
 *   0x080044b4  ldr r3, [pc, #0x118]
 *   0x080044b6  str.w r3, [r4, #0xe0]
 *   0x080044ba  ldr r3, [pc, #0x118]
 *   0x080044bc  str.w r3, [r4, #0xd8]
 *   0x080044c0  ldr.w r3, [r4, #0xb0]
 *   0x080044c4  ldr.w r2, [r4, #0xac]
 *   0x080044c8  movs r1, #0xff
 *   0x080044ca  strb r1, [r3, #0x16]
 *   0x080044cc  ldr.w r1, [r4, #0xb0]
 *   0x080044d0  movs r3, #0x38
 *   0x080044d2  strb r3, [r1, #0x17]
 *   0x080044d4  ldr.w r1, [r4, #0xb0]
 *   0x080044d8  movs r0, #0x42
 *   0x080044da  strb r0, [r1, #0x14]
 *   0x080044dc  ldr.w r1, [r4, #0xb0]
 *   0x080044e0  movs r0, #0x48
 *   0x080044e2  strb r0, [r1, #0x15]
 *   0x080044e4  strb r3, [r2, #6]
 *   0x080044e6  movs r1, #0
 *   0x080044e8  ldr r0, [pc, #0xec]
 *   0x080044ea  ldr.w sl, [r4, #0xe4]
 *   0x080044ee  movs r2, #0x10
 *   0x080044f0  mov.w r8, #0
 *   0x080044f4  bl #0x8008b38
 *   0x080044f8  ldr.w r1, [r4, #0x1b0]
 *   0x080044fc  mov r7, r8
 *   0x080044fe  mov sb, r8
 *   0x08004500  mov.w fp, #1
 *   0x08004504  cmp sl, sb
 *   0x08004506  bhi #0x8004578
 *   0x08004508  ldr r3, [pc, #0xd0]
 *   0x0800450a  str r5, [r4, #0x14]
 *   0x0800450c  movs r5, #0
 *   0x0800450e  strd r3, r4, [r4, #0xe8]
 *   0x08004512  strb.w r5, [r4, #0x164]
 *   0x08004516  bl #0x8003174
 *   0x0800451a  strb r5, [r6, #8]
 *   0x0800451c  movs r0, #0
 *   0x0800451e  add sp, #0x1c
 *   0x08004520  pop.w {r4, r5, r6, r7, r8, sb, sl, fp, pc}
 *   0x08004524  ldr.w r7, [r4, #0xac]
 *   0x08004528  bl #0x8003110
 *   0x0800452c  movs r3, #0
 *   0x0800452e  ldr r2, [pc, #0x98]
 *   0x08004530  strb r3, [r7, #2]
 *   0x08004532  strb r3, [r7, #3]
 *   0x08004534  str.w r2, [r4, #0xbc]
 *   0x08004538  movs r2, #0x16
 *   0x0800453a  strb.w r2, [r4, #0xc0]
 *   0x0800453e  ldr r2, [pc, #0x8c]
 *   0x08004540  str.w r2, [r4, #0xdc]
 *   0x08004544  ldr r2, [pc, #0x88]
 *   0x08004546  str.w r2, [r4, #0xe0]
 *   0x0800454a  ldr r2, [pc, #0x88]
 *   0x0800454c  str.w r2, [r4, #0xd8]
 *   0x08004550  ldr.w r2, [r4, #0xb0]
 *   0x08004554  ldr.w r3, [r4, #0xac]
 *   0x08004558  movs r1, #0xff
 *   0x0800455a  strb r1, [r2, #0x16]
 *   0x0800455c  ldr.w r2, [r4, #0xb0]
 *   0x08004560  movs r1, #0x38
 *   0x08004562  strb r1, [r2, #0x17]
 *   0x08004564  ldr.w r2, [r4, #0xb0]
 *   0x08004568  movs r1, #0x42
 *   0x0800456a  strb r1, [r2, #0x14]
 *   0x0800456c  ldr.w r2, [r4, #0xb0]
 *   0x08004570  movs r1, #0x48
 *   0x08004572  strb r1, [r2, #0x15]
 *   0x08004574  movs r2, #0x3c
 *   0x08004576  b #0x80043ee
 *   0x08004578  mov r0, sb
 *   0x0800457a  bl #0x8003fc4
 *   0x0800457e  lsls r2, r7, #3
 *   0x08004580  add.w ip, r5, r7, lsl #3
 *   0x08004584  cmp.w r8, #0
 *   0x08004588  bne #0x800459a
 *   0x0800458a  str.w r0, [r5, r7, lsl #3]
 *   0x0800458e  str.w fp, [ip, #4]
 *   0x08004592  add sb, r0
 *   0x08004594  add.w r8, r8, #1
 *   0x08004598  b #0x8004504
 *   0x0800459a  ldr.w r3, [r5, r7, lsl #3]
 *   0x0800459e  cmp r0, r3
 *   0x080045a0  bne #0x80045ae
 *   0x080045a2  ldr.w r3, [ip, #4]
 *   0x080045a6  adds r3, #1
 *   0x080045a8  str.w r3, [ip, #4]
 *   0x080045ac  b #0x8004592
 *   0x080045ae  adds r7, #1
 *   0x080045b0  cmp r7, #3
 *   0x080045b2  beq #0x8004508
 *   0x080045b4  add.w r3, r2, #8
 *   0x080045b8  adds r2, r5, r3
 *   0x080045ba  str r0, [r5, r3]
 *   0x080045bc  str.w fp, [r2, #4]
 *   0x080045c0  b #0x8004592
 *   0x080045c2  movs r0, #1
 *   0x080045c4  b #0x800451e
 * Proof decides: this file converts nothing until bootregion_probe.py records C-byte or C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08003110(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08003174(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08003fc4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08003ff4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08008b1c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08008b38(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0800a348(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0800a40c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0800a874(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0800b7b8(uint32_t, uint32_t, uint32_t, uint32_t);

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
__attribute__((section(".text.func_08004114"), used))
uint32_t boot_08004114(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08004114;
L08004114:
    *(uint32_t *)(_frame + 988) = r4;
    *(uint32_t *)(_frame + 992) = r5;
    *(uint32_t *)(_frame + 996) = r6;
    *(uint32_t *)(_frame + 1000) = r7;
    *(uint32_t *)(_frame + 1004) = r8;
    *(uint32_t *)(_frame + 1008) = r9;
    *(uint32_t *)(_frame + 1012) = r10;
    *(uint32_t *)(_frame + 1016) = r11;
    *(uint32_t *)(_frame + 1020) = lr_;
    r6 = 0x040093B0u;
    r3 = (uint32_t)(int32_t)(*(int8_t *)(((uint8_t *)(uintptr_t)r6 + 8)));
    { uint64_t _s = (uint64_t)(r3) + (0x00000005u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000005u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    if (!fZ) goto L0800451c;
L08004126:
    r1 = (uint32_t)(int32_t)(*(int16_t *)(((uint8_t *)(uintptr_t)r6 + 10)));
    r4 = 0x04015000u;
    { int64_t _d = (int64_t)(r1) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000000u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fN == fV)) goto L080041ee;
L08004130:
    r3 = 0x000000AFu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(uint8_t *)((_frame + 971)) = (uint8_t)r3;
    r0 = ext_0800a348(r0, r1, r2, r3);
    r3 = 0x00000003u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = r0;
    *(uint32_t *)((_frame + 960)) = (uint32_t)r3;
    r2 = (uint32_t)(uintptr_t)(_frame + 960) + 0x0000000Cu;
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (uint32_t)(uintptr_t)(_frame + 960) + 0x0000000Bu;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0800a40c(r0, r1, r2, r3);
    r0 = r5;
    r0 = ext_0800b7b8(r0, r1, r2, r3);
    r3 = *(uint8_t *)((_frame + 972));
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
    if ((fC && !fZ)) goto L08004168;
L08004160:
    r0 = (uint32_t)(uintptr_t)(_frame + 960) + 0x0000000Cu;
    r0 = ext_08003ff4(r0, r1, r2, r3);
    if (r0 != 0) goto L0800418c;
L08004168:
    r3 = 0x0000009Fu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(uint8_t *)((_frame + 971)) = (uint8_t)r3;
    r0 = ext_0800a348(r0, r1, r2, r3);
    r3 = 0x00000003u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = r0;
    *(uint32_t *)((_frame + 960)) = (uint32_t)r3;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = (uint32_t)(uintptr_t)(_frame + 960) + 0x0000000Cu;
    r1 = (uint32_t)(uintptr_t)(_frame + 960) + 0x0000000Bu;
    r0 = ext_0800a40c(r0, r1, r2, r3);
    r0 = r5;
    r0 = ext_0800b7b8(r0, r1, r2, r3);
L0800418c:
    r2 = *(uint8_t *)((_frame + 973));
    r3 = *(uint8_t *)((_frame + 974));
    r1 = *(uint8_t *)((_frame + 972));
    *(uint16_t *)((_frame + 978)) = (uint16_t)r2;
    *(uint16_t *)((_frame + 980)) = (uint16_t)r3;
    *(uint8_t *)(((uint8_t *)(uintptr_t)r4 + 416)) = (uint8_t)r2;
    *(uint8_t *)(((uint8_t *)(uintptr_t)r4 + 417)) = (uint8_t)r3;
    r2 = 0x04005F78u;
    r3 = *(uint16_t *)((_frame + 982));
    *(uint16_t *)((_frame + 976)) = (uint16_t)r1;
    *(uint8_t *)(((uint8_t *)(uintptr_t)r4 + 415)) = (uint8_t)r1;
    *(uint8_t *)(((uint8_t *)(uintptr_t)r4 + 418)) = (uint8_t)r3;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L080041bc:
    { int64_t _d = (int64_t)(r1) - (0x00000007u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000007u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L080041ea;
L080041c0:
    r7 = *(uint8_t *)(((uint8_t *)(uintptr_t)r2 + 17));
    r5 = r2 + 0x00000012u;
    r0 = (uint32_t)(uintptr_t)(_frame + 960) + 0x00000010u;
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L080041da;
L080041cc:
    r12 = *(uint16_t *)(((uint8_t *)(uintptr_t)r0));
    r0 += 2;
    lr_ = *(uint8_t *)(((uint8_t *)(uintptr_t)r5));
    r5 += 1;
    { int64_t _d = (int64_t)(lr_) - (r12);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((lr_) ^ (r12)) & ((lr_) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L080041de;
L080041d8:
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
L080041da:
    { int64_t _d = (int64_t)(r3) - (r7);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r7)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fN != fV)) goto L080041cc;
L080041de:
    { int64_t _d = (int64_t)(r3) - (r7);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r7)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = r2 + 0x0000000Au;
    if (!fZ) goto L0800433e;
L080041e8:
    *(uint16_t *)(((uint8_t *)(uintptr_t)r6 + 10)) = (uint16_t)r1;
L080041ea:
    r1 = (uint32_t)(int32_t)(*(int16_t *)(((uint8_t *)(uintptr_t)r6 + 10)));
L080041ee:
    *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 420)) = (uint32_t)r1;
    { int64_t _d = (int64_t)(r1) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000000u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fN != fV)) goto L080045c2;
L080041f8:
    r3 = 0x04005FF0u;
    *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 424)) = (uint32_t)r3;
    r2 = 0x00000028u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r2 * r1 + r3;
    r0 = 0x040151B4u;
    r3 = *(uint16_t *)(((uint8_t *)(uintptr_t)r1 + 2));
    *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 428)) = (uint32_t)r3;
    r2 = 0x00000010u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r1 + 0x00000008u;
    { uint64_t _s = (uint64_t)(r1) + (0x00000018u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r1) ^ _res) & ((0x00000018u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 432)) = (uint32_t)r3;
    r0 = ext_08008b1c(r0, r1, r2, r3);
    r3 = 0x040151C4u;
    *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 172)) = (uint32_t)r3;
    r2 = r3 + 0x00000008u;
    r5 = r3 + 0x00000024u;
    *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 176)) = (uint32_t)r2;
    r2 = ~r5;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(uint32_t *)(((uint8_t *)(uintptr_t)r4)) = (uint32_t)r2;
    r2 = 0x08000000u;
    *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 4)) = (uint32_t)r2;
    *(uint16_t *)(((uint8_t *)(uintptr_t)r4 + 198)) = (uint16_t)r1;
    r2 = r3 - 0x00000010u;
L08004242:
    r3 = *(uint32_t *)(((uint8_t *)(uintptr_t)r2));
    r2 += 8;
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08004342;
L0800424a:
    r2 = *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 420));
    r0 = *(uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r4 + 420)) + 4);
    r7 = 0x00000028u;
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = r7 * r2 + r0;
    { int64_t _d = (int64_t)(r1) - (0x01000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x01000000u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = *(uint32_t *)(((uint8_t *)(uintptr_t)r2 + 4));
    *(uint16_t *)(((uint8_t *)(uintptr_t)r4 + 186)) = (uint16_t)r2;
    r2 = 0x0400730Bu;
    *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 228)) = (uint32_t)r1;
    *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 504)) = r2;
    *(uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r4 + 504)) + 4) = r3;
    r2 = 0x04007525u;
    *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 512)) = (uint32_t)r2;
    r2 = 0x040081ADu;
    *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 516)) = (uint32_t)r2;
    r2 = 0x04008359u;
    *(uint16_t *)(((uint8_t *)(uintptr_t)r4 + 188)) = (uint16_t)r3;
    *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 520)) = r2;
    *(uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r4 + 520)) + 4) = r3;
    r2 = 0x04007FF9u;
    *(uint8_t *)(((uint8_t *)(uintptr_t)r4 + 477)) = (uint8_t)r3;
    *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 528)) = r2;
    *(uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r4 + 528)) + 4) = r3;
    r2 = 0x040072C5u;
    *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 544)) = (uint32_t)r2;
    r2 = 0x04007301u;
    *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 548)) = (uint32_t)r2;
    _itfN = fN; _itfZ = fZ; _itfC = fC; _itfV = fV;
    if ((fC && !fZ)) {
        r2 = 0x00000004u;
    }
    if ((!fC || fZ)) {
        r2 = 0x00000003u;
    }
    *(uint8_t *)(((uint8_t *)(uintptr_t)r4 + 197)) = (uint8_t)r2;
    r2 = 0x000000AFu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(uint8_t *)(((uint8_t *)(uintptr_t)r4 + 470)) = (uint8_t)r2;
    r2 = 0x0000009Fu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(uint8_t *)(((uint8_t *)(uintptr_t)r4 + 469)) = (uint8_t)r2;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(uint8_t *)(((uint8_t *)(uintptr_t)r4 + 460)) = (uint8_t)r2;
    r2 = 0x00000020u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(uint8_t *)(((uint8_t *)(uintptr_t)r4 + 466)) = (uint8_t)r2;
    r2 = 0x00000052u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(uint8_t *)(((uint8_t *)(uintptr_t)r4 + 467)) = (uint8_t)r2;
    r2 = 0x000000D8u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(uint8_t *)(((uint8_t *)(uintptr_t)r4 + 468)) = (uint8_t)r2;
    r2 = 0x000000B0u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(uint8_t *)(((uint8_t *)(uintptr_t)r4 + 462)) = (uint8_t)r2;
    r2 = 0x00000030u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(uint8_t *)(((uint8_t *)(uintptr_t)r4 + 463)) = (uint8_t)r2;
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(uint8_t *)(((uint8_t *)(uintptr_t)r4 + 461)) = (uint8_t)r2;
    r2 = 0x000000B9u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(uint8_t *)(((uint8_t *)(uintptr_t)r4 + 478)) = (uint8_t)r2;
    r2 = 0x000000ABu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 536)) = r3;
    *(uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r4 + 536)) + 4) = r3;
    *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 552)) = r3;
    *(uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r4 + 552)) + 4) = r3;
    r0 = 0x040150C1u;
    *(uint8_t *)(((uint8_t *)(uintptr_t)r4 + 479)) = (uint8_t)r2;
    *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 8)) = r3;
    *(uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r4 + 8)) + 4) = r3;
    r2 = 0x00000005u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(uint16_t *)(((uint8_t *)(uintptr_t)r4 + 184)) = (uint16_t)r3;
    *(uint8_t *)(((uint8_t *)(uintptr_t)r4 + 16)) = (uint8_t)r3;
    r3 = 0x0000001Eu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(uint8_t *)(((uint8_t *)(uintptr_t)r4 + 192)) = (uint8_t)r3;
    *(uint8_t *)(((uint8_t *)(uintptr_t)r4 + 476)) = (uint8_t)r2;
    r0 = ext_0800a874(r0, r1, r2, r3);
    r3 = *(uint8_t *)(((uint8_t *)(uintptr_t)r4 + 193));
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
    if ((fC && !fZ)) goto L08004318;
L08004310:
    r0 = 0x040150C1u;
    r0 = ext_08003ff4(r0, r1, r2, r3);
    if (r0 != 0) goto L08004326;
L08004318:
    r3 = *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 176));
    r0 = 0x040150C1u;
    r2 = 0x0000009Fu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(uint8_t *)(((uint8_t *)(uintptr_t)r3 + 10)) = (uint8_t)r2;
    r0 = ext_0800a874(r0, r1, r2, r3);
L08004326:
    r3 = *(uint8_t *)(((uint8_t *)(uintptr_t)r4 + 193));
    { int64_t _d = (int64_t)(r3) - (0x000000C2u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x000000C2u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08004358;
L0800432e:
    if ((fC && !fZ)) goto L0800434c;
L08004330:
    { int64_t _d = (int64_t)(r3) - (0x00000020u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000020u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08004524;
L08004336:
    { int64_t _d = (int64_t)(r3) - (0x00000051u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000051u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08004494;
L0800433c:
    goto L0800433c;
L0800433e:
    { uint64_t _s = (uint64_t)(r1) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r1) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    goto L080041bc;
L08004342:
    r0 = *(uint32_t *)(((uint8_t *)(uintptr_t)r2 + -4));
    r1 = r0 * r3 + r1;
    goto L08004242;
L0800434c:
    { int64_t _d = (int64_t)(r3) - (0x000000C8u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x000000C8u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08004494;
L08004352:
    { int64_t _d = (int64_t)(r3) - (0x000000EFu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x000000EFu)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L080043f2;
L08004356:
    goto L0800433c;
L08004358:
    r3 = *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 172));
    r1 = 0x00000008u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(uint8_t *)(((uint8_t *)(uintptr_t)r3 + 2)) = (uint8_t)r1;
    r1 = 0x00000004u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(uint8_t *)(((uint8_t *)(uintptr_t)r3 + 3)) = (uint8_t)r1;
    r1 = 0x0000003Cu;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(uint8_t *)(((uint8_t *)(uintptr_t)r3 + 4)) = (uint8_t)r1;
    r1 = 0x00000080u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(uint8_t *)(((uint8_t *)(uintptr_t)r3 + 5)) = (uint8_t)r1;
    r12 = 0x00000001u;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000060u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(uint8_t *)(((uint8_t *)(uintptr_t)r3 + 7)) = (uint8_t)r1;
    *(uint8_t *)(((uint8_t *)(uintptr_t)r3)) = (uint8_t)r12;
    *(uint8_t *)(((uint8_t *)(uintptr_t)r3 + 1)) = (uint8_t)r2;
    r0 = *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 176));
    r1 = 0x0000002Bu;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(uint8_t *)(((uint8_t *)(uintptr_t)r0 + 15)) = (uint8_t)r1;
    r0 = *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 176));
    *(uint8_t *)(((uint8_t *)(uintptr_t)r0 + 13)) = (uint8_t)r1;
    r7 = *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 176));
    r0 = 0x0000002Fu;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(uint8_t *)(((uint8_t *)(uintptr_t)r7 + 14)) = (uint8_t)r0;
    r7 = *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 176));
    lr_ = 0x00000005u;
    *(uint8_t *)(((uint8_t *)(uintptr_t)r7 + 11)) = (uint8_t)lr_;
    r7 = *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 176));
    *(uint8_t *)(((uint8_t *)(uintptr_t)r7 + 12)) = (uint8_t)r12;
    r7 = *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 176));
    *(uint8_t *)(((uint8_t *)(uintptr_t)r7 + 17)) = (uint8_t)r1;
    r1 = 0x040078BDu;
    *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 212)) = (uint32_t)r1;
    r1 = 0x00000300u;
    *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 188)) = (uint32_t)r1;
    r1 = 0x0000001Eu;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(uint8_t *)(((uint8_t *)(uintptr_t)r4 + 192)) = (uint8_t)r1;
    r1 = 0x040079F1u;
    *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 220)) = (uint32_t)r1;
    r1 = 0x04007B5Du;
    *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 224)) = (uint32_t)r1;
    r1 = 0x0400816Du;
    *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 216)) = (uint32_t)r1;
    r1 = *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 176));
    *(uint8_t *)(((uint8_t *)(uintptr_t)r1 + 20)) = (uint8_t)r2;
    r1 = *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 176));
    r7 = 0x000000B1u;
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(uint8_t *)(((uint8_t *)(uintptr_t)r1 + 22)) = (uint8_t)r7;
    r1 = *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 176));
    r7 = 0x000000C1u;
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(uint8_t *)(((uint8_t *)(uintptr_t)r1 + 23)) = (uint8_t)r7;
    r1 = *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 176));
    *(uint8_t *)(((uint8_t *)(uintptr_t)r1 + 24)) = (uint8_t)r0;
L080043ee:
    *(uint8_t *)(((uint8_t *)(uintptr_t)r3 + 6)) = (uint8_t)r2;
    goto L080044e6;
L080043f2:
    r0 = ext_08003110(r0, r1, r2, r3);
    r2 = 0x01000300u;
    *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 188)) = (uint32_t)r2;
    r2 = 0x04007949u;
    *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 220)) = (uint32_t)r2;
    r2 = 0x04007A79u;
    *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 224)) = (uint32_t)r2;
    r2 = 0x040080F9u;
    *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 216)) = (uint32_t)r2;
    r2 = *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 176));
    r3 = *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 172));
    r1 = 0x000000FFu;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(uint8_t *)(((uint8_t *)(uintptr_t)r2 + 22)) = (uint8_t)r1;
    r2 = *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 176));
    r1 = 0x00000038u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(uint8_t *)(((uint8_t *)(uintptr_t)r2 + 23)) = (uint8_t)r1;
    r2 = *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 176));
    r1 = 0x00000042u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(uint8_t *)(((uint8_t *)(uintptr_t)r2 + 20)) = (uint8_t)r1;
    r2 = *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 176));
    r1 = 0x00000048u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { uint64_t _s = (uint64_t)(r0) + (0x00000078u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000078u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    *(uint8_t *)(((uint8_t *)(uintptr_t)r2 + 21)) = (uint8_t)r1;
    if (!fZ) goto L08004574;
L08004438:
    goto L0800433c;
L08004494:
    r7 = *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 172));
    r0 = ext_08003110(r0, r1, r2, r3);
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(uint8_t *)(((uint8_t *)(uintptr_t)r7 + 2)) = (uint8_t)r3;
    *(uint8_t *)(((uint8_t *)(uintptr_t)r7 + 3)) = (uint8_t)r3;
    r3 = 0x01000300u;
    *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 188)) = (uint32_t)r3;
    r3 = 0x0000001Eu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(uint8_t *)(((uint8_t *)(uintptr_t)r4 + 192)) = (uint8_t)r3;
    r3 = 0x04007949u;
    *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 220)) = (uint32_t)r3;
    r3 = 0x04007A79u;
    *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 224)) = (uint32_t)r3;
    r3 = 0x040080F9u;
    *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 216)) = (uint32_t)r3;
    r3 = *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 176));
    r2 = *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 172));
    r1 = 0x000000FFu;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(uint8_t *)(((uint8_t *)(uintptr_t)r3 + 22)) = (uint8_t)r1;
    r1 = *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 176));
    r3 = 0x00000038u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(uint8_t *)(((uint8_t *)(uintptr_t)r1 + 23)) = (uint8_t)r3;
    r1 = *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 176));
    r0 = 0x00000042u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(uint8_t *)(((uint8_t *)(uintptr_t)r1 + 20)) = (uint8_t)r0;
    r1 = *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 176));
    r0 = 0x00000048u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(uint8_t *)(((uint8_t *)(uintptr_t)r1 + 21)) = (uint8_t)r0;
    *(uint8_t *)(((uint8_t *)(uintptr_t)r2 + 6)) = (uint8_t)r3;
L080044e6:
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x040151E8u;
    r10 = *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 228));
    r2 = 0x00000010u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r8 = 0x00000000u;
    r0 = ext_08008b38(r0, r1, r2, r3);
    r1 = *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 432));
    r7 = r8;
    r9 = r8;
    r11 = 0x00000001u;
L08004504:
    { int64_t _d = (int64_t)(r10) - (r9);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r10) ^ (r9)) & ((r10) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L08004578;
L08004508:
    r3 = 0x040151F8u;
    *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 20)) = (uint32_t)r5;
    r5 = 0x00000000u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 232)) = r3;
    *(uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r4 + 232)) + 4) = r4;
    *(uint8_t *)(((uint8_t *)(uintptr_t)r4 + 356)) = (uint8_t)r5;
    r0 = ext_08003174(r0, r1, r2, r3);
    *(uint8_t *)(((uint8_t *)(uintptr_t)r6 + 8)) = (uint8_t)r5;
L0800451c:
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0800451e:
    r4 = *(uint32_t *)(_frame + 988);
    r5 = *(uint32_t *)(_frame + 992);
    r6 = *(uint32_t *)(_frame + 996);
    r7 = *(uint32_t *)(_frame + 1000);
    r8 = *(uint32_t *)(_frame + 1004);
    r9 = *(uint32_t *)(_frame + 1008);
    r10 = *(uint32_t *)(_frame + 1012);
    r11 = *(uint32_t *)(_frame + 1016);
    return r0;
L08004524:
    r7 = *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 172));
    r0 = ext_08003110(r0, r1, r2, r3);
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x01000300u;
    *(uint8_t *)(((uint8_t *)(uintptr_t)r7 + 2)) = (uint8_t)r3;
    *(uint8_t *)(((uint8_t *)(uintptr_t)r7 + 3)) = (uint8_t)r3;
    *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 188)) = (uint32_t)r2;
    r2 = 0x00000016u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(uint8_t *)(((uint8_t *)(uintptr_t)r4 + 192)) = (uint8_t)r2;
    r2 = 0x04007949u;
    *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 220)) = (uint32_t)r2;
    r2 = 0x04007A79u;
    *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 224)) = (uint32_t)r2;
    r2 = 0x040080F9u;
    *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 216)) = (uint32_t)r2;
    r2 = *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 176));
    r3 = *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 172));
    r1 = 0x000000FFu;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(uint8_t *)(((uint8_t *)(uintptr_t)r2 + 22)) = (uint8_t)r1;
    r2 = *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 176));
    r1 = 0x00000038u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(uint8_t *)(((uint8_t *)(uintptr_t)r2 + 23)) = (uint8_t)r1;
    r2 = *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 176));
    r1 = 0x00000042u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(uint8_t *)(((uint8_t *)(uintptr_t)r2 + 20)) = (uint8_t)r1;
    r2 = *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 176));
    r1 = 0x00000048u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(uint8_t *)(((uint8_t *)(uintptr_t)r2 + 21)) = (uint8_t)r1;
L08004574:
    r2 = 0x0000003Cu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L080043ee;
L08004578:
    r0 = r9;
    r0 = ext_08003fc4(r0, r1, r2, r3);
    r2 = sh_lsl(r7, 0x00000003u);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r12 = r5 + sh_lsl(r7, 3u);
    { int64_t _d = (int64_t)(r8) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (0x00000000u)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0800459a;
L0800458a:
    *(uint32_t *)(((uint8_t *)(uintptr_t)r5 + (r7 << 3))) = (uint32_t)r0;
    *(uint32_t *)(((uint8_t *)(uintptr_t)r12 + 4)) = (uint32_t)r11;
L08004592:
    r9 = r9 + r0;
    r8 = r8 + 0x00000001u;
    goto L08004504;
L0800459a:
    r3 = *(uint32_t *)(((uint8_t *)(uintptr_t)r5 + (r7 << 3)));
    { int64_t _d = (int64_t)(r0) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (r3)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L080045ae;
L080045a2:
    r3 = *(uint32_t *)(((uint8_t *)(uintptr_t)r12 + 4));
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    *(uint32_t *)(((uint8_t *)(uintptr_t)r12 + 4)) = (uint32_t)r3;
    goto L08004592;
L080045ae:
    { uint64_t _s = (uint64_t)(r7) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r7) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = _res;
    { int64_t _d = (int64_t)(r7) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000003u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08004508;
L080045b4:
    r3 = r2 + 0x00000008u;
    { uint64_t _s = (uint64_t)(r5) + (r3);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    *(uint32_t *)(((uint8_t *)(uintptr_t)r5 + r3)) = (uint32_t)r0;
    *(uint32_t *)(((uint8_t *)(uintptr_t)r2 + 4)) = (uint32_t)r11;
    goto L08004592;
L080045c2:
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0800451e;
    return r0;
}

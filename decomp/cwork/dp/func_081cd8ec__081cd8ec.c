/*
 * func_081cd8ec — S865 CM4 image, flash 0x081CD8EC, 2030 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x081cd8ec  push.w {r4, r5, r6, r7, r8, sb, sl, fp, lr}
 *   0x081cd8f0  movw r1, #0x270f
 *   0x081cd8f4  sub sp, #0x34
 *   0x081cd8f6  movs r0, #6
 *   0x081cd8f8  bl #0x8309b20
 *   0x081cd8fc  ldr r4, [pc, #0x368]
 *   0x081cd8fe  ldr r5, [pc, #0x36c]
 *   0x081cd900  mov r3, r0
 *   0x081cd902  movs r2, #1
 *   0x081cd904  addw r1, r5, #0x777
 *   0x081cd908  mov r0, r4
 *   0x081cd90a  bl #0x830a300
 *   0x081cd90e  ldr r0, [pc, #0x360]
 *   0x081cd910  bl #0x81cd740
 *   0x081cd914  mov r1, r0
 *   0x081cd916  movs r0, #0xf
 *   0x081cd918  bl #0x8309b20
 *   0x081cd91c  ldr r3, [pc, #0x354]
 *   0x081cd91e  str r0, [sp]
 *   0x081cd920  movs r2, #2
 *   0x081cd922  addw r1, r5, #0x7b3
 *   0x081cd926  mov r0, r4
 *   0x081cd928  bl #0x8309260
 *   0x081cd92c  movw r1, #0x167c
 *   0x081cd930  movs r0, #0x12
 *   0x081cd932  bl #0x8309b20
 *   0x081cd936  movs r2, #1
 *   0x081cd938  mov r3, r0
 *   0x081cd93a  addw r1, r5, #0x7ee
 *   0x081cd93e  mov r0, r4
 *   0x081cd940  bl #0x8309260
 *   0x081cd944  mov.w r1, #0x340
 *   0x081cd948  movs r0, #0x1e
 *   0x081cd94a  bl #0x8309b20
 *   0x081cd94e  movw r1, #0x2a50
 *   0x081cd952  str r0, [sp, #0x24]
 *   0x081cd954  movs r0, #0x1f
 *   0x081cd956  bl #0x8309b20
 *   0x081cd95a  movw r1, #0x2a50
 *   0x081cd95e  mov r6, r0
 *   0x081cd960  movs r0, #0xa
 *   0x081cd962  bl #0x8309b20
 *   0x081cd966  strd r6, r0, [sp]
 *   0x081cd96a  ldr r6, [pc, #0x30c]
 *   0x081cd96c  ldr r3, [sp, #0x24]
 *   0x081cd96e  movs r2, #3
 *   0x081cd970  addw r1, r5, #0x824
 *   0x081cd974  mov r0, r4
 *   0x081cd976  bl #0x8309260
 *   0x081cd97a  ldr.w r3, [r6, #0x230]
 *   0x081cd97e  mov.w r1, #0x3e8
 *   0x081cd982  and r3, r3, #7
 *   0x081cd986  movs r0, #0x21
 *   0x081cd988  str r3, [sp, #0x24]
 *   0x081cd98a  bl #0x8309b20
 *   0x081cd98e  addw r1, r5, #0x86d
 *   0x081cd992  ldr r3, [sp, #0x24]
 *   0x081cd994  str r0, [sp]
 *   0x081cd996  movs r2, #2
 *   0x081cd998  mov r0, r4
 *   0x081cd99a  bl #0x830a300
 *   0x081cd99e  ldr.w r3, [r6, #0x230]
 *   0x081cd9a2  ubfx r3, r3, #8, #3
 *   0x081cd9a6  str r3, [sp, #0x24]
 *   0x081cd9a8  bl #0x81cd8ac
 *   0x081cd9ac  ldr r3, [sp, #0x24]
 *   0x081cd9ae  str r0, [sp]
 *   0x081cd9b0  movs r2, #2
 *   0x081cd9b2  addw r1, r5, #0x8a5
 *   0x081cd9b6  mov r0, r4
 *   0x081cd9b8  bl #0x8309260
 *   0x081cd9bc  ldr.w r3, [r6, #0x230]
 *   0x081cd9c0  mov.w r1, #0x3e8
 *   0x081cd9c4  ubfx r3, r3, #0x10, #3
 *   0x081cd9c8  movs r0, #0x24
 *   0x081cd9ca  str r3, [sp, #0x24]
 *   0x081cd9cc  bl #0x8309b20
 *   0x081cd9d0  ldr r3, [sp, #0x24]
 *   0x081cd9d2  str r0, [sp]
 *   0x081cd9d4  movs r2, #2
 *   0x081cd9d6  addw r1, r5, #0x8da
 *   0x081cd9da  mov r0, r4
 *   0x081cd9dc  bl #0x8309260
 *   0x081cd9e0  ldr.w r3, [r6, #0x230]
 *   0x081cd9e4  mov.w r1, #0x3e8
 *   0x081cd9e8  ubfx r3, r3, #0x18, #3
 *   0x081cd9ec  movs r0, #0x25
 *   0x081cd9ee  str r3, [sp, #0x24]
 *   0x081cd9f0  bl #0x8309b20
 *   0x081cd9f4  ldr r3, [sp, #0x24]
 *   0x081cd9f6  str r0, [sp]
 *   0x081cd9f8  movs r2, #2
 *   0x081cd9fa  addw r1, r5, #0x90f
 *   0x081cd9fe  mov r0, r4
 *   0x081cda00  bl #0x8309260
 *   0x081cda04  ldr.w r3, [r6, #0x234]
 *   0x081cda08  mov.w r1, #0x3e8
 *   0x081cda0c  and r3, r3, #7
 *   0x081cda10  movs r0, #0x28
 *   0x081cda12  str r3, [sp, #0x24]
 *   0x081cda14  bl #0x8309b20
 *   0x081cda18  ldr r3, [sp, #0x24]
 *   0x081cda1a  str r0, [sp]
 *   0x081cda1c  addw r1, r5, #0x946
 *   0x081cda20  mov r0, r4
 *   0x081cda22  movs r2, #2
 *   0x081cda24  bl #0x8309260
 *   0x081cda28  ldr.w r3, [r6, #0x234]
 *   0x081cda2c  movs r2, #1
 *   0x081cda2e  addw r1, r5, #0x97e
 *   0x081cda32  mov r0, r4
 *   0x081cda34  ubfx r3, r3, #8, #2
 *   0x081cda38  bl #0x8309260
 *   0x081cda3c  ldr.w r3, [r6, #0x240]
 *   0x081cda40  mov.w r1, #0x3e8
 *   0x081cda44  and r3, r3, #1
 *   0x081cda48  movs r0, #0x2f
 *   0x081cda4a  str r3, [sp, #0x24]
 *   0x081cda4c  bl #0x8309b20
 *   0x081cda50  ldr r3, [sp, #0x24]
 *   0x081cda52  str r0, [sp]
 *   0x081cda54  movs r2, #2
 *   0x081cda56  addw r1, r5, #0x9ab
 *   0x081cda5a  mov r0, r4
 *   0x081cda5c  bl #0x8309260
 *   0x081cda60  ldr.w r3, [r6, #0x238]
 *   0x081cda64  mov.w r1, #0x3e8
 *   0x081cda68  and r3, r3, #7
 *   0x081cda6c  movs r0, #0x29
 *   0x081cda6e  str r3, [sp, #0x24]
 *   0x081cda70  bl #0x8309b20
 *   0x081cda74  ldr r3, [sp, #0x24]
 *   0x081cda76  str r0, [sp]
 *   0x081cda78  movs r2, #2
 *   0x081cda7a  add.w r1, r5, #0x9e0
 *   0x081cda7e  mov r0, r4
 *   0x081cda80  bl #0x8309260
 *   0x081cda84  ldr.w r3, [r6, #0x238]
 *   0x081cda88  mov.w r1, #0x3e8
 *   0x081cda8c  ubfx r3, r3, #8, #3
 *   0x081cda90  movs r0, #0x2a
 *   0x081cda92  str r3, [sp, #0x24]
 *   0x081cda94  bl #0x8309b20
 *   0x081cda98  ldr r3, [sp, #0x24]
 *   0x081cda9a  str r0, [sp]
 *   0x081cda9c  movs r2, #2
 *   0x081cda9e  addw r1, r5, #0xa1c
 *   0x081cdaa2  mov r0, r4
 *   0x081cdaa4  bl #0x8309260
 *   0x081cdaa8  ldr.w r3, [r6, #0x238]
 *   0x081cdaac  mov.w r1, #0x3e8
 *   0x081cdab0  ubfx r3, r3, #0x10, #3
 *   0x081cdab4  movs r0, #0x2b
 *   0x081cdab6  str r3, [sp, #0x24]
 *   0x081cdab8  bl #0x8309b20
 *   0x081cdabc  ldr r3, [sp, #0x24]
 *   0x081cdabe  str r0, [sp]
 *   0x081cdac0  movs r2, #2
 *   0x081cdac2  addw r1, r5, #0xa57
 *   0x081cdac6  mov r0, r4
 *   0x081cdac8  bl #0x8309260
 *   0x081cdacc  ldr.w r3, [r6, #0x238]
 *   0x081cdad0  mov.w r1, #0x3e8
 *   0x081cdad4  ubfx r3, r3, #0x18, #3
 *   0x081cdad8  movs r0, #0x2c
 *   0x081cdada  str r3, [sp, #0x24]
 *   0x081cdadc  bl #0x8309b20
 *   0x081cdae0  movs r2, #2
 *   0x081cdae2  ldr r3, [sp, #0x24]
 *   0x081cdae4  str r0, [sp]
 *   0x081cdae6  addw r1, r5, #0xa93
 *   0x081cdaea  mov r0, r4
 *   0x081cdaec  bl #0x8309260
 *   0x081cdaf0  ldr.w r3, [r6, #0x23c]
 *   0x081cdaf4  ubfx r3, r3, #8, #2
 *   0x081cdaf8  str r3, [sp, #0x24]
 *   0x081cdafa  mov.w r1, #0x3e8
 *   0x081cdafe  movs r0, #0x2d
 *   0x081cdb00  ldr.w r7, [r6, #0x23c]
 *   0x081cdb04  bl #0x8309b20
 *   0x081cdb08  mov.w r1, #0x3e8
 *   0x081cdb0c  mov r8, r0
 *   0x081cdb0e  movs r0, #0x2e
 *   0x081cdb10  bl #0x8309b20
 *   0x081cdb14  ubfx r7, r7, #0x10, #2
 *   0x081cdb18  strd r8, r0, [sp, #4]
 *   0x081cdb1c  ldr r3, [sp, #0x24]
 *   0x081cdb1e  str r7, [sp]
 *   0x081cdb20  movs r2, #4
 *   0x081cdb22  addw r1, r5, #0xacf
 *   0x081cdb26  mov r0, r4
 *   0x081cdb28  bl #0x8309260
 *   0x081cdb2c  ldr.w r3, [r6, #0x240]
 *   0x081cdb30  ldr r7, [pc, #0x148]
 *   0x081cdb32  ubfx r3, r3, #8, #1
 *   0x081cdb36  mov.w r1, #0x3e8
 *   0x081cdb3a  movs r0, #0x30
 *   0x081cdb3c  str r3, [sp, #0x24]
 *   0x081cdb3e  bl #0x8309b20
 *   0x081cdb42  ldr r3, [sp, #0x24]
 *   0x081cdb44  str r0, [sp]
 *   0x081cdb46  addw r1, r5, #0xb0f
 *   0x081cdb4a  mov r0, r4
 *   0x081cdb4c  movs r2, #2
 *   0x081cdb4e  bl #0x8309260
 *   0x081cdb52  ldr.w r3, [r7, #0x204]
 *   0x081cdb56  addw r1, r5, #0xb4b
 *   0x081cdb5a  mov r0, r4
 *   0x081cdb5c  and r3, r3, #1
 *   0x081cdb60  movs r2, #1
 *   0x081cdb62  bl #0x8309260
 *   0x081cdb66  ldr.w r3, [r7, #0x200]
 *   0x081cdb6a  and r3, r3, #3
 *   0x081cdb6e  str r3, [sp, #0x24]
 *   0x081cdb70  ldr.w r2, [r7, #0x200]
 *   0x081cdb74  ldr.w r7, [r7, #0x200]
 *   0x081cdb78  mov.w r1, #0x3e8
 *   0x081cdb7c  movs r0, #0x35
 *   0x081cdb7e  ubfx r8, r2, #8, #2
 *   0x081cdb82  bl #0x8309b20
 *   0x081cdb86  mov.w r1, #0x3e8
 *   0x081cdb8a  mov sb, r0
 *   0x081cdb8c  movs r0, #0x36
 *   0x081cdb8e  bl #0x8309b20
 *   0x081cdb92  mov.w r1, #0x3e8
 *   0x081cdb96  mov sl, r0
 *   0x081cdb98  movs r0, #0x37
 *   0x081cdb9a  bl #0x8309b20
 *   0x081cdb9e  ubfx r7, r7, #0x10, #2
 *   0x081cdba2  strd sl, r0, [sp, #0xc]
 *   0x081cdba6  strd r7, sb, [sp, #4]
 *   0x081cdbaa  ldr r3, [sp, #0x24]
 *   0x081cdbac  str.w r8, [sp]
 *   0x081cdbb0  addw r1, r5, #0xb7c
 *   0x081cdbb4  mov r0, r4
 *   0x081cdbb6  movs r2, #6
 *   0x081cdbb8  bl #0x8309260
 *   0x081cdbbc  ldr.w r3, [r6, #0x304]
 *   0x081cdbc0  and r3, r3, #3
 *   0x081cdbc4  str r3, [sp, #0x28]
 *   0x081cdbc6  ldr.w r7, [r6, #0x304]
 *   0x081cdbca  ldr.w r2, [r6, #0x304]
 *   0x081cdbce  ubfx r8, r2, #0x10, #2
 *   0x081cdbd2  ldr.w r2, [r6, #0x304]
 *   0x081cdbd6  mov.w r1, #0x3e8
 *   0x081cdbda  movs r0, #0x31
 *   0x081cdbdc  ubfx sb, r2, #0x18, #2
 *   0x081cdbe0  bl #0x8309b20
 *   0x081cdbe4  mov.w r1, #0x3e8
 *   0x081cdbe8  mov sl, r0
 *   0x081cdbea  movs r0, #0x32
 *   0x081cdbec  bl #0x8309b20
 *   0x081cdbf0  mov.w r1, #0x3e8
 *   0x081cdbf4  mov fp, r0
 *   0x081cdbf6  movs r0, #0x33
 *   0x081cdbf8  bl #0x8309b20
 *   0x081cdbfc  mov.w r1, #0x3e8
 *   0x081cdc00  str r0, [sp, #0x24]
 *   0x081cdc02  movs r0, #0x34
 *   0x081cdc04  bl #0x8309b20
 *   0x081cdc08  ldr r2, [sp, #0x24]
 *   0x081cdc0a  ldr r3, [sp, #0x28]
 *   0x081cdc0c  str r0, [sp, #0x18]
 *   0x081cdc0e  ubfx r7, r7, #8, #2
 *   0x081cdc12  strd fp, r2, [sp, #0x10]
 *   0x081cdc16  strd sb, sl, [sp, #8]
 *   0x081cdc1a  strd r7, r8, [sp]
 *   0x081cdc1e  addw r1, r5, #0xbbe
 *   0x081cdc22  mov r0, r4
 *   0x081cdc24  movs r2, #8
 *   0x081cdc26  bl #0x8309260
 *   0x081cdc2a  ldr r3, [pc, #0x54]
 *   0x081cdc2c  ldrb r2, [r3, #8]
 *   0x081cdc2e  str r2, [sp, #0x1c]
 *   0x081cdc30  ldrb r2, [r3, #7]
 *   0x081cdc32  str r2, [sp, #0x18]
 *   0x081cdc34  ldrb r2, [r3, #6]
 *   0x081cdc36  str r2, [sp, #0x14]
 *   0x081cdc38  ldrb r2, [r3, #5]
 *   0x081cdc3a  str r2, [sp, #0x10]
 *   0x081cdc3c  ldrb r2, [r3, #4]
 *   0x081cdc3e  str r2, [sp, #0xc]
 *   0x081cdc40  ldrb r2, [r3, #3]
 *   0x081cdc42  str r2, [sp, #8]
 *   0x081cdc44  ldrb r2, [r3, #2]
 *   0x081cdc46  str r2, [sp, #4]
 *   0x081cdc48  ldrb r2, [r3, #1]
 *   0x081cdc4a  str r2, [sp]
 *   0x081cdc4c  addw r1, r5, #0xc06
 *   0x081cdc50  ldrb r3, [r3]
 *   0x081cdc52  movs r2, #9
 *   0x081cdc54  mov r0, r4
 *   0x081cdc56  bl #0x8309260
 *   0x081cdc5a  movs r0, #0
 *   0x081cdc5c  bl #0x8308d90
 *   0x081cdc60  str r0, [sp, #0x24]
 *   0x081cdc62  movs r0, #1
 *   0x081cdc64  b #0x81cdc84
 *   0x081cdc84  bl #0x8308d90
 *   0x081cdc88  ldr r3, [sp, #0x24]
 *   0x081cdc8a  str r0, [sp]
 *   0x081cdc8c  addw r1, r5, #0xc52
 *   0x081cdc90  movs r2, #2
 *   0x081cdc92  mov r0, r4
 *   0x081cdc94  bl #0x830a300
 *   0x081cdc98  movs r0, #2
 *   0x081cdc9a  bl #0x8308d90
 *   0x081cdc9e  addw r1, r5, #0xc85
 *   0x081cdca2  mov r3, r0
 *   0x081cdca4  movs r2, #1
 *   0x081cdca6  mov r0, r4
 *   0x081cdca8  bl #0x8309260
 *   0x081cdcac  movs r0, #0x10
 *   0x081cdcae  bl #0x8308d90
 *   0x081cdcb2  addw r1, r5, #0xcb5
 *   0x081cdcb6  mov r3, r0
 *   0x081cdcb8  movs r2, #1
 *   0x081cdcba  mov r0, r4
 *   0x081cdcbc  bl #0x8309260
 *   0x081cdcc0  movs r0, #0x20
 *   0x081cdcc2  bl #0x8308d90
 *   0x081cdcc6  str r0, [sp, #0x2c]
 *   0x081cdcc8  movs r0, #0x21
 *   0x081cdcca  bl #0x8308d90
 *   0x081cdcce  mov r7, r0
 *   0x081cdcd0  movs r0, #0x22
 *   0x081cdcd2  bl #0x8308d90
 *   0x081cdcd6  mov r8, r0
 *   0x081cdcd8  movs r0, #0x23
 *   0x081cdcda  bl #0x8308d90
 *   0x081cdcde  mov sb, r0
 *   0x081cdce0  movs r0, #0x24
 *   0x081cdce2  bl #0x8308d90
 *   0x081cdce6  mov sl, r0
 *   0x081cdce8  movs r0, #0x25
 *   0x081cdcea  bl #0x8308d90
 *   0x081cdcee  mov fp, r0
 *   0x081cdcf0  movs r0, #0x26
 *   0x081cdcf2  bl #0x8308d90
 *   0x081cdcf6  str r0, [sp, #0x28]
 *   0x081cdcf8  movs r0, #0x27
 *   0x081cdcfa  bl #0x8308d90
 *   0x081cdcfe  str r0, [sp, #0x24]
 *   0x081cdd00  movs r0, #0x28
 *   0x081cdd02  bl #0x8308d90
 *   0x081cdd06  ldr r2, [sp, #0x28]
 *   0x081cdd08  ldr r1, [sp, #0x24]
 *   0x081cdd0a  ldr r3, [sp, #0x2c]
 *   0x081cdd0c  str r0, [sp, #0x1c]
 *   0x081cdd0e  strd r7, r8, [sp]
 *   0x081cdd12  strd fp, r2, [sp, #0x10]
 *   0x081cdd16  str r1, [sp, #0x18]
 *   0x081cdd18  movs r2, #9
 *   0x081cdd1a  addw r1, r5, #0xce4
 *   0x081cdd1e  mov r0, r4
 *   0x081cdd20  strd sb, sl, [sp, #8]
 *   0x081cdd24  bl #0x8309260
 *   0x081cdd28  movs r0, #0x30
 *   0x081cdd2a  bl #0x8308d90
 *   0x081cdd2e  addw r1, r5, #0xd29
 *   0x081cdd32  mov r3, r0
 *   0x081cdd34  movs r2, #1
 *   0x081cdd36  mov r0, r4
 *   0x081cdd38  bl #0x8309260
 *   0x081cdd3c  movs r0, #0x31
 *   0x081cdd3e  bl #0x8308d90
 *   0x081cdd42  addw r1, r5, #0xd5a
 *   0x081cdd46  mov r3, r0
 *   0x081cdd48  movs r2, #1
 *   0x081cdd4a  mov r0, r4
 *   0x081cdd4c  bl #0x8309260
 *   0x081cdd50  movs r0, #0x32
 *   0x081cdd52  bl #0x8308d90
 *   0x081cdd56  addw r1, r5, #0xd8f
 *   0x081cdd5a  mov r3, r0
 *   0x081cdd5c  movs r2, #1
 *   0x081cdd5e  mov r0, r4
 *   0x081cdd60  bl #0x8309260
 *   0x081cdd64  movs r0, #0x33
 *   0x081cdd66  bl #0x8308d90
 *   0x081cdd6a  addw r1, r5, #0xdc4
 *   0x081cdd6e  mov r3, r0
 *   0x081cdd70  movs r2, #1
 *   0x081cdd72  mov r0, r4
 *   0x081cdd74  bl #0x8309260
 *   0x081cdd78  movs r0, #0x34
 *   0x081cdd7a  bl #0x8308d90
 *   0x081cdd7e  addw r1, r5, #0xdf4
 *   0x081cdd82  mov r3, r0
 *   0x081cdd84  movs r2, #1
 *   0x081cdd86  mov r0, r4
 *   0x081cdd88  bl #0x8309260
 *   0x081cdd8c  movs r0, #0x35
 *   0x081cdd8e  bl #0x8308d90
 *   0x081cdd92  addw r1, r5, #0xe23
 *   0x081cdd96  mov r3, r0
 *   0x081cdd98  movs r2, #1
 *   0x081cdd9a  mov r0, r4
 *   0x081cdd9c  bl #0x8309260
 *   0x081cdda0  movs r0, #0x36
 *   0x081cdda2  bl #0x8308d90
 *   0x081cdda6  addw r1, r5, #0xe53
 *   0x081cddaa  mov r3, r0
 *   0x081cddac  movs r2, #1
 *   0x081cddae  mov r0, r4
 *   0x081cddb0  bl #0x8309260
 *   0x081cddb4  movs r0, #0x40
 *   0x081cddb6  bl #0x8308d90
 *   0x081cddba  addw r1, r5, #0xe83
 *   0x081cddbe  mov r3, r0
 *   0x081cddc0  movs r2, #1
 *   0x081cddc2  mov r0, r4
 *   0x081cddc4  bl #0x8309260
 *   0x081cddc8  movs r0, #0x45
 *   0x081cddca  bl #0x8308d90
 *   0x081cddce  addw r1, r5, #0xeb3
 *   0x081cddd2  mov r3, r0
 *   0x081cddd4  movs r2, #1
 *   0x081cddd6  mov r0, r4
 *   0x081cddd8  bl #0x8309260
 *   0x081cdddc  movs r0, #0x46
 *   0x081cddde  bl #0x8308d90
 *   0x081cdde2  addw r1, r5, #0xee2
 *   0x081cdde6  mov r3, r0
 *   0x081cdde8  movs r2, #1
 *   0x081cddea  mov r0, r4
 *   0x081cddec  bl #0x8309260
 *   0x081cddf0  movs r0, #0x47
 *   0x081cddf2  bl #0x8308d90
 *   0x081cddf6  addw r1, r5, #0xf14
 *   0x081cddfa  mov r3, r0
 *   0x081cddfc  movs r2, #1
 *   0x081cddfe  mov r0, r4
 *   0x081cde00  bl #0x8309260
 *   0x081cde04  movs r0, #0x48
 *   0x081cde06  bl #0x8308d90
 *   0x081cde0a  addw r1, r5, #0xf47
 *   0x081cde0e  mov r3, r0
 *   0x081cde10  movs r2, #1
 *   0x081cde12  mov r0, r4
 *   0x081cde14  bl #0x8309260
 *   0x081cde18  movs r0, #0x4a
 *   0x081cde1a  bl #0x8308d90
 *   0x081cde1e  str r0, [sp, #0x24]
 *   0x081cde20  movs r0, #0x4b
 *   0x081cde22  bl #0x8308d90
 *   0x081cde26  ldr r3, [sp, #0x24]
 *   0x081cde28  str r0, [sp]
 *   0x081cde2a  addw r1, r5, #0xf7a
 *   0x081cde2e  movs r2, #2
 *   0x081cde30  mov r0, r4
 *   0x081cde32  bl #0x8309260
 *   0x081cde36  movs r0, #0x4c
 *   0x081cde38  bl #0x8308d90
 *   0x081cde3c  addw r1, r5, #0xfaf
 *   0x081cde40  mov r3, r0
 *   0x081cde42  movs r2, #1
 *   0x081cde44  mov r0, r4
 *   0x081cde46  bl #0x8309260
 *   0x081cde4a  movs r0, #0x4d
 *   0x081cde4c  bl #0x8308d90
 *   0x081cde50  add.w r1, r5, #0xfe0
 *   0x081cde54  mov r3, r0
 *   0x081cde56  movs r2, #1
 *   0x081cde58  mov r0, r4
 *   0x081cde5a  bl #0x8309260
 *   0x081cde5e  movs r0, #0x50
 *   0x081cde60  bl #0x8308d90
 *   0x081cde64  ldr r5, [pc, #0x274]
 *   0x081cde66  mov r3, r0
 *   0x081cde68  sub.w r1, r5, #0xe8
 *   0x081cde6c  movs r2, #1
 *   0x081cde6e  mov r0, r4
 *   0x081cde70  bl #0x8309260
 *   0x081cde74  movs r0, #0x51
 *   0x081cde76  bl #0x8308d90
 *   0x081cde7a  sub.w r1, r5, #0xb8
 *   0x081cde7e  mov r3, r0
 *   0x081cde80  movs r2, #1
 *   0x081cde82  mov r0, r4
 *   0x081cde84  bl #0x8309260
 *   0x081cde88  movs r0, #0x52
 *   0x081cde8a  bl #0x8308d90
 *   0x081cde8e  sub.w r1, r5, #0x8c
 *   0x081cde92  mov r3, r0
 *   0x081cde94  movs r2, #1
 *   0x081cde96  mov r0, r4
 *   0x081cde98  bl #0x8309260
 *   0x081cde9c  movs r0, #0x54
 *   0x081cde9e  bl #0x8308d90
 *   0x081cdea2  sub.w r1, r5, #0x5c
 *   0x081cdea6  mov r3, r0
 *   0x081cdea8  movs r2, #1
 *   0x081cdeaa  mov r0, r4
 *   0x081cdeac  bl #0x8309260
 *   0x081cdeb0  movs r0, #0x55
 *   0x081cdeb2  bl #0x8308d90
 *   0x081cdeb6  sub.w r1, r5, #0x2c
 *   0x081cdeba  mov r3, r0
 *   0x081cdebc  movs r2, #1
 *   0x081cdebe  mov r0, r4
 *   0x081cdec0  bl #0x8309260
 *   0x081cdec4  movs r0, #0x56
 *   0x081cdec6  bl #0x8308d90
 *   0x081cdeca  movs r2, #1
 *   0x081cdecc  adds r1, r5, r2
 *   0x081cdece  mov r3, r0
 *   0x081cded0  mov r0, r4
 *   0x081cded2  bl #0x8309260
 *   0x081cded6  movs r0, #0x57
 *   0x081cded8  bl #0x8308d90
 *   0x081cdedc  add.w r1, r5, #0x2d
 *   0x081cdee0  mov r3, r0
 *   0x081cdee2  movs r2, #1
 *   0x081cdee4  mov r0, r4
 *   0x081cdee6  bl #0x8309260
 *   0x081cdeea  movs r0, #0x58
 *   0x081cdeec  bl #0x8308d90
 *   0x081cdef0  add.w r1, r5, #0x59
 *   0x081cdef4  mov r3, r0
 *   0x081cdef6  movs r2, #1
 *   0x081cdef8  mov r0, r4
 *   0x081cdefa  bl #0x8309260
 *   0x081cdefe  movs r0, #0x59
 *   0x081cdf00  bl #0x8308d90
 *   0x081cdf04  add.w r1, r5, #0x8c
 *   0x081cdf08  mov r3, r0
 *   0x081cdf0a  movs r2, #1
 *   0x081cdf0c  mov r0, r4
 *   0x081cdf0e  bl #0x8309260
 *   0x081cdf12  movs r0, #0x5a
 *   0x081cdf14  bl #0x8308d90
 *   0x081cdf18  add.w r1, r5, #0xb8
 *   0x081cdf1c  mov r3, r0
 *   0x081cdf1e  movs r2, #1
 *   0x081cdf20  mov r0, r4
 *   0x081cdf22  bl #0x8309260
 *   0x081cdf26  movs r0, #0x5b
 *   0x081cdf28  bl #0x8308d90
 *   0x081cdf2c  add.w r1, r5, #0xe9
 *   0x081cdf30  mov r3, r0
 *   0x081cdf32  movs r2, #1
 *   0x081cdf34  mov r0, r4
 *   0x081cdf36  bl #0x8309260
 *   0x081cdf3a  movs r0, #0x5c
 *   0x081cdf3c  bl #0x8308d90
 *   0x081cdf40  addw r1, r5, #0x117
 *   0x081cdf44  mov r3, r0
 *   0x081cdf46  movs r2, #1
 *   0x081cdf48  mov r0, r4
 *   0x081cdf4a  bl #0x8309260
 *   0x081cdf4e  movs r0, #0x5d
 *   0x081cdf50  bl #0x8308d90
 *   0x081cdf54  add.w r1, r5, #0x14a
 *   0x081cdf58  mov r3, r0
 *   0x081cdf5a  movs r2, #1
 *   0x081cdf5c  mov r0, r4
 *   0x081cdf5e  bl #0x8309260
 *   0x081cdf62  movs r0, #0x80
 *   0x081cdf64  bl #0x8308d90
 *   0x081cdf68  addw r1, r5, #0x17b
 *   0x081cdf6c  mov r3, r0
 *   0x081cdf6e  movs r2, #1
 *   0x081cdf70  mov r0, r4
 *   0x081cdf72  bl #0x8309260
 *   0x081cdf76  movs r0, #0x81
 *   0x081cdf78  bl #0x8308d90
 *   0x081cdf7c  addw r1, r5, #0x1ab
 *   0x081cdf80  mov r3, r0
 *   0x081cdf82  movs r2, #1
 *   0x081cdf84  mov r0, r4
 *   0x081cdf86  bl #0x8309260
 *   0x081cdf8a  movs r0, #0x90
 *   0x081cdf8c  bl #0x8308d90
 *   0x081cdf90  str r0, [sp, #0x24]
 *   0x081cdf92  movs r0, #0x82
 *   0x081cdf94  bl #0x8308d90
 *   0x081cdf98  mov r7, r0
 *   0x081cdf9a  movs r0, #0x83
 *   0x081cdf9c  bl #0x8308d90
 *   0x081cdfa0  ldr r3, [sp, #0x24]
 *   0x081cdfa2  strd r7, r0, [sp]
 *   0x081cdfa6  addw r1, r5, #0x1df
 *   0x081cdfaa  movs r2, #3
 *   0x081cdfac  mov r0, r4
 *   0x081cdfae  bl #0x8309260
 *   0x081cdfb2  movs r0, #0x91
 *   0x081cdfb4  bl #0x8308d90
 *   0x081cdfb8  addw r1, r5, #0x213
 *   0x081cdfbc  mov r3, r0
 *   0x081cdfbe  movs r2, #1
 *   0x081cdfc0  mov r0, r4
 *   0x081cdfc2  bl #0x8309260
 *   0x081cdfc6  movs r0, #0x92
 *   0x081cdfc8  bl #0x8308d90
 *   0x081cdfcc  addw r1, r5, #0x242
 *   0x081cdfd0  mov r3, r0
 *   0x081cdfd2  movs r2, #1
 *   0x081cdfd4  mov r0, r4
 *   0x081cdfd6  bl #0x8309260
 *   0x081cdfda  movs r0, #0x93
 *   0x081cdfdc  bl #0x8308d90
 *   0x081cdfe0  addw r1, r5, #0x271
 *   0x081cdfe4  mov r3, r0
 *   0x081cdfe6  movs r2, #1
 *   0x081cdfe8  mov r0, r4
 *   0x081cdfea  bl #0x8309260
 *   0x081cdfee  movs r0, #0x94
 *   0x081cdff0  bl #0x8308d90
 *   0x081cdff4  addw r1, r5, #0x29e
 *   0x081cdff8  mov r3, r0
 *   0x081cdffa  movs r2, #1
 *   0x081cdffc  mov r0, r4
 *   0x081cdffe  bl #0x8309260
 *   0x081ce002  movs r0, #0x95
 *   0x081ce004  bl #0x8308d90
 *   0x081ce008  addw r1, r5, #0x2ce
 *   0x081ce00c  mov r3, r0
 *   0x081ce00e  movs r2, #1
 *   0x081ce010  mov r0, r4
 *   0x081ce012  bl #0x8309260
 *   0x081ce016  movs r0, #0xa0
 *   0x081ce018  bl #0x8308d90
 *   0x081ce01c  addw r1, r5, #0x2fe
 *   0x081ce020  mov r3, r0
 *   0x081ce022  movs r2, #1
 *   0x081ce024  mov r0, r4
 *   0x081ce026  bl #0x8309260
 *   0x081ce02a  movs r0, #0xd0
 *   0x081ce02c  bl #0x8308d90
 *   0x081ce030  addw r1, r5, #0x32e
 *   0x081ce034  mov r3, r0
 *   0x081ce036  movs r2, #1
 *   0x081ce038  mov r0, r4
 *   0x081ce03a  bl #0x8309260
 *   0x081ce03e  movs r0, #0xd3
 *   0x081ce040  bl #0x8308d90
 *   0x081ce044  str r0, [sp, #0x24]
 *   0x081ce046  movs r0, #0xd4
 *   0x081ce048  bl #0x8308d90
 *   0x081ce04c  mov r7, r0
 *   0x081ce04e  movs r0, #0xd5
 *   0x081ce050  bl #0x8308d90
 *   0x081ce054  mov r8, r0
 *   0x081ce056  movs r0, #0xd6
 *   0x081ce058  bl #0x8308d90
 *   0x081ce05c  ldr r3, [sp, #0x24]
 *   0x081ce05e  str r7, [sp]
 *   0x081ce060  strd r8, r0, [sp, #4]
 *   0x081ce064  add.w r1, r5, #0x360
 *   0x081ce068  mov r0, r4
 *   0x081ce06a  movs r2, #4
 *   0x081ce06c  bl #0x8309260
 *   0x081ce070  ldr.w r3, [r6, #0x280]
 *   0x081ce074  ldr.w r2, [r6, #0x288]
 *   0x081ce078  ldr.w r1, [r6, #0x288]
 *   0x081ce07c  ldr.w r0, [r6, #0x288]
 *   0x081ce080  and r2, r2, #1
 *   0x081ce084  ubfx r1, r1, #8, #1
 *   0x081ce088  ubfx r0, r0, #0x10, #1
 *   0x081ce08c  strd r1, r0, [sp, #4]
 *   0x081ce090  str r2, [sp]
 *   0x081ce092  addw r1, r5, #0x39e
 *   0x081ce096  mov r0, r4
 *   0x081ce098  ubfx r3, r3, #8, #1
 *   0x081ce09c  movs r2, #4
 *   0x081ce09e  bl #0x830a300
 *   0x081ce0a2  ldr.w r3, [r6, #0x280]
 *   0x081ce0a6  ldr.w r2, [r6, #0x284]
 *   0x081ce0aa  ldr.w r1, [r6, #0x284]
 *   0x081ce0ae  ldr.w r0, [r6, #0x284]
 *   0x081ce0b2  and r2, r2, #1
 *   0x081ce0b6  ubfx r1, r1, #8, #1
 *   0x081ce0ba  ubfx r0, r0, #0x10, #1
 *   0x081ce0be  strd r1, r0, [sp, #4]
 *   0x081ce0c2  str r2, [sp]
 *   0x081ce0c4  and r3, r3, #1
 *   0x081ce0c8  movs r2, #4
 *   0x081ce0ca  addw r1, r5, #0x3e1
 *   0x081ce0ce  mov r0, r4
 *   0x081ce0d0  bl #0x8309260
 *   0x081ce0d4  add sp, #0x34
 *   0x081ce0d6  pop.w {r4, r5, r6, r7, r8, sb, sl, fp, pc}
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081cd740(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081cd8ac(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08308d90(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309b20(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0830a300(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_081cd8ec(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L081cd8ec;
L081cd8ec:
    *(uint32_t *)(_frame + 988) = r4;
    *(uint32_t *)(_frame + 992) = r5;
    *(uint32_t *)(_frame + 996) = r6;
    *(uint32_t *)(_frame + 1000) = r7;
    *(uint32_t *)(_frame + 1004) = r8;
    *(uint32_t *)(_frame + 1008) = r9;
    *(uint32_t *)(_frame + 1012) = r10;
    *(uint32_t *)(_frame + 1016) = r11;
    *(uint32_t *)(_frame + 1020) = lr_;
    r1 = 0x270Fu;
    r0 = 0x00000006u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309b20(r0, r1, r2, r3);
    r4 = 0x08339318u;
    r5 = 0x06000F38u;
    r3 = r0;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r5 + 0x00000777u;
    r0 = r4;
    r0 = ext_0830a300(r0, r1, r2, r3);
    r0 = 0x17C841C0u;
    r0 = ext_081cd740(r0, r1, r2, r3);
    r1 = r0;
    r0 = 0x0000000Fu;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309b20(r0, r1, r2, r3);
    r3 = 0x00061698u;
    *(volatile uint32_t *)((_frame + 936)) = (uint32_t)r0;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r5 + 0x000007B3u;
    r0 = r4;
    r0 = ext_08309260(r0, r1, r2, r3);
    r1 = 0x167Cu;
    r0 = 0x00000012u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309b20(r0, r1, r2, r3);
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r0;
    r1 = r5 + 0x000007EEu;
    r0 = r4;
    r0 = ext_08309260(r0, r1, r2, r3);
    r1 = 0x00000340u;
    r0 = 0x0000001Eu;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309b20(r0, r1, r2, r3);
    r1 = 0x2A50u;
    *(volatile uint32_t *)((_frame + 972)) = (uint32_t)r0;
    r0 = 0x0000001Fu;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309b20(r0, r1, r2, r3);
    r1 = 0x2A50u;
    r6 = r0;
    r0 = 0x0000000Au;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309b20(r0, r1, r2, r3);
    *(volatile uint32_t *)((_frame + 936)) = r6;
    *(volatile uint32_t *)((uint8_t *)((_frame + 936)) + 4) = r0;
    r6 = 0xA2020000u;
    r3 = *(volatile uint32_t *)((_frame + 972));
    r2 = 0x00000003u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r5 + 0x00000824u;
    r0 = r4;
    r0 = ext_08309260(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 560));
    r1 = 0x000003E8u;
    r3 = (r3 & 0x00000007u);
    r0 = 0x00000021u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 972)) = (uint32_t)r3;
    r0 = ext_08309b20(r0, r1, r2, r3);
    r1 = r5 + 0x0000086Du;
    r3 = *(volatile uint32_t *)((_frame + 972));
    *(volatile uint32_t *)((_frame + 936)) = (uint32_t)r0;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r4;
    r0 = ext_0830a300(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 560));
    r3 = (r3 >> 8) & 0x00000007u;
    *(volatile uint32_t *)((_frame + 972)) = (uint32_t)r3;
    r0 = ext_081cd8ac(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)((_frame + 972));
    *(volatile uint32_t *)((_frame + 936)) = (uint32_t)r0;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r5 + 0x000008A5u;
    r0 = r4;
    r0 = ext_08309260(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 560));
    r1 = 0x000003E8u;
    r3 = (r3 >> 16) & 0x00000007u;
    r0 = 0x00000024u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 972)) = (uint32_t)r3;
    r0 = ext_08309b20(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)((_frame + 972));
    *(volatile uint32_t *)((_frame + 936)) = (uint32_t)r0;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r5 + 0x000008DAu;
    r0 = r4;
    r0 = ext_08309260(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 560));
    r1 = 0x000003E8u;
    r3 = (r3 >> 24) & 0x00000007u;
    r0 = 0x00000025u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 972)) = (uint32_t)r3;
    r0 = ext_08309b20(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)((_frame + 972));
    *(volatile uint32_t *)((_frame + 936)) = (uint32_t)r0;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r5 + 0x0000090Fu;
    r0 = r4;
    r0 = ext_08309260(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 564));
    r1 = 0x000003E8u;
    r3 = (r3 & 0x00000007u);
    r0 = 0x00000028u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 972)) = (uint32_t)r3;
    r0 = ext_08309b20(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)((_frame + 972));
    *(volatile uint32_t *)((_frame + 936)) = (uint32_t)r0;
    r1 = r5 + 0x00000946u;
    r0 = r4;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 564));
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r5 + 0x0000097Eu;
    r0 = r4;
    r3 = (r3 >> 8) & 0x00000003u;
    r0 = ext_08309260(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 576));
    r1 = 0x000003E8u;
    r3 = (r3 & 0x00000001u);
    r0 = 0x0000002Fu;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 972)) = (uint32_t)r3;
    r0 = ext_08309b20(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)((_frame + 972));
    *(volatile uint32_t *)((_frame + 936)) = (uint32_t)r0;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r5 + 0x000009ABu;
    r0 = r4;
    r0 = ext_08309260(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 568));
    r1 = 0x000003E8u;
    r3 = (r3 & 0x00000007u);
    r0 = 0x00000029u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 972)) = (uint32_t)r3;
    r0 = ext_08309b20(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)((_frame + 972));
    *(volatile uint32_t *)((_frame + 936)) = (uint32_t)r0;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r5 + 0x000009E0u;
    r0 = r4;
    r0 = ext_08309260(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 568));
    r1 = 0x000003E8u;
    r3 = (r3 >> 8) & 0x00000007u;
    r0 = 0x0000002Au;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 972)) = (uint32_t)r3;
    r0 = ext_08309b20(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)((_frame + 972));
    *(volatile uint32_t *)((_frame + 936)) = (uint32_t)r0;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r5 + 0x00000A1Cu;
    r0 = r4;
    r0 = ext_08309260(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 568));
    r1 = 0x000003E8u;
    r3 = (r3 >> 16) & 0x00000007u;
    r0 = 0x0000002Bu;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 972)) = (uint32_t)r3;
    r0 = ext_08309b20(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)((_frame + 972));
    *(volatile uint32_t *)((_frame + 936)) = (uint32_t)r0;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r5 + 0x00000A57u;
    r0 = r4;
    r0 = ext_08309260(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 568));
    r1 = 0x000003E8u;
    r3 = (r3 >> 24) & 0x00000007u;
    r0 = 0x0000002Cu;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 972)) = (uint32_t)r3;
    r0 = ext_08309b20(r0, r1, r2, r3);
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = *(volatile uint32_t *)((_frame + 972));
    *(volatile uint32_t *)((_frame + 936)) = (uint32_t)r0;
    r1 = r5 + 0x00000A93u;
    r0 = r4;
    r0 = ext_08309260(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 572));
    r3 = (r3 >> 8) & 0x00000003u;
    *(volatile uint32_t *)((_frame + 972)) = (uint32_t)r3;
    r1 = 0x000003E8u;
    r0 = 0x0000002Du;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 572));
    r0 = ext_08309b20(r0, r1, r2, r3);
    r1 = 0x000003E8u;
    r8 = r0;
    r0 = 0x0000002Eu;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309b20(r0, r1, r2, r3);
    r7 = (r7 >> 16) & 0x00000003u;
    *(volatile uint32_t *)((_frame + 940)) = r8;
    *(volatile uint32_t *)((uint8_t *)((_frame + 940)) + 4) = r0;
    r3 = *(volatile uint32_t *)((_frame + 972));
    *(volatile uint32_t *)((_frame + 936)) = (uint32_t)r7;
    r2 = 0x00000004u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r5 + 0x00000ACFu;
    r0 = r4;
    r0 = ext_08309260(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 576));
    r7 = 0xA2220000u;
    r3 = (r3 >> 8) & 0x00000001u;
    r1 = 0x000003E8u;
    r0 = 0x00000030u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 972)) = (uint32_t)r3;
    r0 = ext_08309b20(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)((_frame + 972));
    *(volatile uint32_t *)((_frame + 936)) = (uint32_t)r0;
    r1 = r5 + 0x00000B0Fu;
    r0 = r4;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 516));
    r1 = r5 + 0x00000B4Bu;
    r0 = r4;
    r3 = (r3 & 0x00000001u);
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 512));
    r3 = (r3 & 0x00000003u);
    *(volatile uint32_t *)((_frame + 972)) = (uint32_t)r3;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 512));
    r7 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 512));
    r1 = 0x000003E8u;
    r0 = 0x00000035u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r8 = (r2 >> 8) & 0x00000003u;
    r0 = ext_08309b20(r0, r1, r2, r3);
    r1 = 0x000003E8u;
    r9 = r0;
    r0 = 0x00000036u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309b20(r0, r1, r2, r3);
    r1 = 0x000003E8u;
    r10 = r0;
    r0 = 0x00000037u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309b20(r0, r1, r2, r3);
    r7 = (r7 >> 16) & 0x00000003u;
    *(volatile uint32_t *)((_frame + 948)) = r10;
    *(volatile uint32_t *)((uint8_t *)((_frame + 948)) + 4) = r0;
    *(volatile uint32_t *)((_frame + 940)) = r7;
    *(volatile uint32_t *)((uint8_t *)((_frame + 940)) + 4) = r9;
    r3 = *(volatile uint32_t *)((_frame + 972));
    *(volatile uint32_t *)((_frame + 936)) = (uint32_t)r8;
    r1 = r5 + 0x00000B7Cu;
    r0 = r4;
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 772));
    r3 = (r3 & 0x00000003u);
    *(volatile uint32_t *)((_frame + 976)) = (uint32_t)r3;
    r7 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 772));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 772));
    r8 = (r2 >> 16) & 0x00000003u;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 772));
    r1 = 0x000003E8u;
    r0 = 0x00000031u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r9 = (r2 >> 24) & 0x00000003u;
    r0 = ext_08309b20(r0, r1, r2, r3);
    r1 = 0x000003E8u;
    r10 = r0;
    r0 = 0x00000032u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309b20(r0, r1, r2, r3);
    r1 = 0x000003E8u;
    r11 = r0;
    r0 = 0x00000033u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309b20(r0, r1, r2, r3);
    r1 = 0x000003E8u;
    *(volatile uint32_t *)((_frame + 972)) = (uint32_t)r0;
    r0 = 0x00000034u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309b20(r0, r1, r2, r3);
    r2 = *(volatile uint32_t *)((_frame + 972));
    r3 = *(volatile uint32_t *)((_frame + 976));
    *(volatile uint32_t *)((_frame + 960)) = (uint32_t)r0;
    r7 = (r7 >> 8) & 0x00000003u;
    *(volatile uint32_t *)((_frame + 952)) = r11;
    *(volatile uint32_t *)((uint8_t *)((_frame + 952)) + 4) = r2;
    *(volatile uint32_t *)((_frame + 944)) = r9;
    *(volatile uint32_t *)((uint8_t *)((_frame + 944)) + 4) = r10;
    *(volatile uint32_t *)((_frame + 936)) = r7;
    *(volatile uint32_t *)((uint8_t *)((_frame + 936)) + 4) = r8;
    r1 = r5 + 0x00000BBEu;
    r0 = r4;
    r2 = 0x00000008u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r3 = 0x142094A1u;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 8));
    *(volatile uint32_t *)((_frame + 964)) = (uint32_t)r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 7));
    *(volatile uint32_t *)((_frame + 960)) = (uint32_t)r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 6));
    *(volatile uint32_t *)((_frame + 956)) = (uint32_t)r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 5));
    *(volatile uint32_t *)((_frame + 952)) = (uint32_t)r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 4));
    *(volatile uint32_t *)((_frame + 948)) = (uint32_t)r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 3));
    *(volatile uint32_t *)((_frame + 944)) = (uint32_t)r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 2));
    *(volatile uint32_t *)((_frame + 940)) = (uint32_t)r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 1));
    *(volatile uint32_t *)((_frame + 936)) = (uint32_t)r2;
    r1 = r5 + 0x00000C06u;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3));
    r2 = 0x00000009u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r4;
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08308d90(r0, r1, r2, r3);
    *(volatile uint32_t *)((_frame + 972)) = (uint32_t)r0;
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L081cdc84;
L081cdc84:
    r0 = ext_08308d90(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)((_frame + 972));
    *(volatile uint32_t *)((_frame + 936)) = (uint32_t)r0;
    r1 = r5 + 0x00000C52u;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r4;
    r0 = ext_0830a300(r0, r1, r2, r3);
    r0 = 0x00000002u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08308d90(r0, r1, r2, r3);
    r1 = r5 + 0x00000C85u;
    r3 = r0;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r4;
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = 0x00000010u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08308d90(r0, r1, r2, r3);
    r1 = r5 + 0x00000CB5u;
    r3 = r0;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r4;
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = 0x00000020u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08308d90(r0, r1, r2, r3);
    *(volatile uint32_t *)((_frame + 980)) = (uint32_t)r0;
    r0 = 0x00000021u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08308d90(r0, r1, r2, r3);
    r7 = r0;
    r0 = 0x00000022u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08308d90(r0, r1, r2, r3);
    r8 = r0;
    r0 = 0x00000023u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08308d90(r0, r1, r2, r3);
    r9 = r0;
    r0 = 0x00000024u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08308d90(r0, r1, r2, r3);
    r10 = r0;
    r0 = 0x00000025u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08308d90(r0, r1, r2, r3);
    r11 = r0;
    r0 = 0x00000026u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08308d90(r0, r1, r2, r3);
    *(volatile uint32_t *)((_frame + 976)) = (uint32_t)r0;
    r0 = 0x00000027u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08308d90(r0, r1, r2, r3);
    *(volatile uint32_t *)((_frame + 972)) = (uint32_t)r0;
    r0 = 0x00000028u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08308d90(r0, r1, r2, r3);
    r2 = *(volatile uint32_t *)((_frame + 976));
    r1 = *(volatile uint32_t *)((_frame + 972));
    r3 = *(volatile uint32_t *)((_frame + 980));
    *(volatile uint32_t *)((_frame + 964)) = (uint32_t)r0;
    *(volatile uint32_t *)((_frame + 936)) = r7;
    *(volatile uint32_t *)((uint8_t *)((_frame + 936)) + 4) = r8;
    *(volatile uint32_t *)((_frame + 952)) = r11;
    *(volatile uint32_t *)((uint8_t *)((_frame + 952)) + 4) = r2;
    *(volatile uint32_t *)((_frame + 960)) = (uint32_t)r1;
    r2 = 0x00000009u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r5 + 0x00000CE4u;
    r0 = r4;
    *(volatile uint32_t *)((_frame + 944)) = r9;
    *(volatile uint32_t *)((uint8_t *)((_frame + 944)) + 4) = r10;
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = 0x00000030u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08308d90(r0, r1, r2, r3);
    r1 = r5 + 0x00000D29u;
    r3 = r0;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r4;
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = 0x00000031u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08308d90(r0, r1, r2, r3);
    r1 = r5 + 0x00000D5Au;
    r3 = r0;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r4;
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = 0x00000032u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08308d90(r0, r1, r2, r3);
    r1 = r5 + 0x00000D8Fu;
    r3 = r0;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r4;
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = 0x00000033u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08308d90(r0, r1, r2, r3);
    r1 = r5 + 0x00000DC4u;
    r3 = r0;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r4;
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = 0x00000034u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08308d90(r0, r1, r2, r3);
    r1 = r5 + 0x00000DF4u;
    r3 = r0;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r4;
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = 0x00000035u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08308d90(r0, r1, r2, r3);
    r1 = r5 + 0x00000E23u;
    r3 = r0;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r4;
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = 0x00000036u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08308d90(r0, r1, r2, r3);
    r1 = r5 + 0x00000E53u;
    r3 = r0;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r4;
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = 0x00000040u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08308d90(r0, r1, r2, r3);
    r1 = r5 + 0x00000E83u;
    r3 = r0;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r4;
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = 0x00000045u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08308d90(r0, r1, r2, r3);
    r1 = r5 + 0x00000EB3u;
    r3 = r0;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r4;
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = 0x00000046u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08308d90(r0, r1, r2, r3);
    r1 = r5 + 0x00000EE2u;
    r3 = r0;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r4;
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = 0x00000047u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08308d90(r0, r1, r2, r3);
    r1 = r5 + 0x00000F14u;
    r3 = r0;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r4;
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = 0x00000048u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08308d90(r0, r1, r2, r3);
    r1 = r5 + 0x00000F47u;
    r3 = r0;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r4;
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = 0x0000004Au;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08308d90(r0, r1, r2, r3);
    *(volatile uint32_t *)((_frame + 972)) = (uint32_t)r0;
    r0 = 0x0000004Bu;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08308d90(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)((_frame + 972));
    *(volatile uint32_t *)((_frame + 936)) = (uint32_t)r0;
    r1 = r5 + 0x00000F7Au;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r4;
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = 0x0000004Cu;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08308d90(r0, r1, r2, r3);
    r1 = r5 + 0x00000FAFu;
    r3 = r0;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r4;
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = 0x0000004Du;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08308d90(r0, r1, r2, r3);
    r1 = r5 + 0x00000FE0u;
    r3 = r0;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r4;
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = 0x00000050u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08308d90(r0, r1, r2, r3);
    r5 = 0x06002030u;
    r3 = r0;
    r1 = r5 - 0x000000E8u;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r4;
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = 0x00000051u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08308d90(r0, r1, r2, r3);
    r1 = r5 - 0x000000B8u;
    r3 = r0;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r4;
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = 0x00000052u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08308d90(r0, r1, r2, r3);
    r1 = r5 - 0x0000008Cu;
    r3 = r0;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r4;
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = 0x00000054u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08308d90(r0, r1, r2, r3);
    r1 = r5 - 0x0000005Cu;
    r3 = r0;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r4;
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = 0x00000055u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08308d90(r0, r1, r2, r3);
    r1 = r5 - 0x0000002Cu;
    r3 = r0;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r4;
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = 0x00000056u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08308d90(r0, r1, r2, r3);
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { uint64_t _s = (uint64_t)(r5) + (r2);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    r3 = r0;
    r0 = r4;
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = 0x00000057u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08308d90(r0, r1, r2, r3);
    r1 = r5 + 0x0000002Du;
    r3 = r0;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r4;
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = 0x00000058u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08308d90(r0, r1, r2, r3);
    r1 = r5 + 0x00000059u;
    r3 = r0;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r4;
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = 0x00000059u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08308d90(r0, r1, r2, r3);
    r1 = r5 + 0x0000008Cu;
    r3 = r0;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r4;
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = 0x0000005Au;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08308d90(r0, r1, r2, r3);
    r1 = r5 + 0x000000B8u;
    r3 = r0;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r4;
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = 0x0000005Bu;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08308d90(r0, r1, r2, r3);
    r1 = r5 + 0x000000E9u;
    r3 = r0;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r4;
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = 0x0000005Cu;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08308d90(r0, r1, r2, r3);
    r1 = r5 + 0x00000117u;
    r3 = r0;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r4;
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = 0x0000005Du;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08308d90(r0, r1, r2, r3);
    r1 = r5 + 0x0000014Au;
    r3 = r0;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r4;
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = 0x00000080u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08308d90(r0, r1, r2, r3);
    r1 = r5 + 0x0000017Bu;
    r3 = r0;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r4;
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = 0x00000081u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08308d90(r0, r1, r2, r3);
    r1 = r5 + 0x000001ABu;
    r3 = r0;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r4;
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = 0x00000090u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08308d90(r0, r1, r2, r3);
    *(volatile uint32_t *)((_frame + 972)) = (uint32_t)r0;
    r0 = 0x00000082u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08308d90(r0, r1, r2, r3);
    r7 = r0;
    r0 = 0x00000083u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08308d90(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)((_frame + 972));
    *(volatile uint32_t *)((_frame + 936)) = r7;
    *(volatile uint32_t *)((uint8_t *)((_frame + 936)) + 4) = r0;
    r1 = r5 + 0x000001DFu;
    r2 = 0x00000003u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r4;
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = 0x00000091u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08308d90(r0, r1, r2, r3);
    r1 = r5 + 0x00000213u;
    r3 = r0;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r4;
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = 0x00000092u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08308d90(r0, r1, r2, r3);
    r1 = r5 + 0x00000242u;
    r3 = r0;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r4;
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = 0x00000093u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08308d90(r0, r1, r2, r3);
    r1 = r5 + 0x00000271u;
    r3 = r0;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r4;
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = 0x00000094u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08308d90(r0, r1, r2, r3);
    r1 = r5 + 0x0000029Eu;
    r3 = r0;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r4;
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = 0x00000095u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08308d90(r0, r1, r2, r3);
    r1 = r5 + 0x000002CEu;
    r3 = r0;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r4;
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = 0x000000A0u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08308d90(r0, r1, r2, r3);
    r1 = r5 + 0x000002FEu;
    r3 = r0;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r4;
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = 0x000000D0u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08308d90(r0, r1, r2, r3);
    r1 = r5 + 0x0000032Eu;
    r3 = r0;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r4;
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = 0x000000D3u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08308d90(r0, r1, r2, r3);
    *(volatile uint32_t *)((_frame + 972)) = (uint32_t)r0;
    r0 = 0x000000D4u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08308d90(r0, r1, r2, r3);
    r7 = r0;
    r0 = 0x000000D5u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08308d90(r0, r1, r2, r3);
    r8 = r0;
    r0 = 0x000000D6u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08308d90(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)((_frame + 972));
    *(volatile uint32_t *)((_frame + 936)) = (uint32_t)r7;
    *(volatile uint32_t *)((_frame + 940)) = r8;
    *(volatile uint32_t *)((uint8_t *)((_frame + 940)) + 4) = r0;
    r1 = r5 + 0x00000360u;
    r0 = r4;
    r2 = 0x00000004u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 640));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 648));
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 648));
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 648));
    r2 = (r2 & 0x00000001u);
    r1 = (r1 >> 8) & 0x00000001u;
    r0 = (r0 >> 16) & 0x00000001u;
    *(volatile uint32_t *)((_frame + 940)) = r1;
    *(volatile uint32_t *)((uint8_t *)((_frame + 940)) + 4) = r0;
    *(volatile uint32_t *)((_frame + 936)) = (uint32_t)r2;
    r1 = r5 + 0x0000039Eu;
    r0 = r4;
    r3 = (r3 >> 8) & 0x00000001u;
    r2 = 0x00000004u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0830a300(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 640));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 644));
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 644));
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 644));
    r2 = (r2 & 0x00000001u);
    r1 = (r1 >> 8) & 0x00000001u;
    r0 = (r0 >> 16) & 0x00000001u;
    *(volatile uint32_t *)((_frame + 940)) = r1;
    *(volatile uint32_t *)((uint8_t *)((_frame + 940)) + 4) = r0;
    *(volatile uint32_t *)((_frame + 936)) = (uint32_t)r2;
    r3 = (r3 & 0x00000001u);
    r2 = 0x00000004u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r5 + 0x000003E1u;
    r0 = r4;
    r0 = ext_08309260(r0, r1, r2, r3);
    r4 = *(uint32_t *)(_frame + 988);
    r5 = *(uint32_t *)(_frame + 992);
    r6 = *(uint32_t *)(_frame + 996);
    r7 = *(uint32_t *)(_frame + 1000);
    r8 = *(uint32_t *)(_frame + 1004);
    r9 = *(uint32_t *)(_frame + 1008);
    r10 = *(uint32_t *)(_frame + 1012);
    r11 = *(uint32_t *)(_frame + 1016);
    return r0;
    return r0;
}

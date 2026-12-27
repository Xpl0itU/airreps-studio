/*
 * func_081fff24 — S865 CM4 image, flash 0x081FFF24, 1082 bytes.
 * GENERATED candidate (tools/gen_band.py, sim backend) from
 * the original:
 *   0x081fff24  push.w {r4, r5, r6, r7, r8, sb, sl, lr}
 *   0x081fff28  sub sp, #0x40
 *   0x081fff2a  mov r5, r0
 *   0x081fff2c  mov r4, r1
 *   0x081fff2e  bl #0x8221b84
 *   0x081fff32  ldr r1, [pc, #0x22c]
 *   0x081fff34  strd r5, r0, [sp]
 *   0x081fff38  mov r6, r0
 *   0x081fff3a  mov r3, r4
 *   0x081fff3c  ldr r0, [pc, #0x224]
 *   0x081fff3e  movs r2, #3
 *   0x081fff40  bl #0x8309260
 *   0x081fff44  cmp r5, #0
 *   0x081fff46  beq.w #0x8200110
 *   0x081fff4a  movs r2, #0x10
 *   0x081fff4c  movs r1, #0
 *   0x081fff4e  add r0, sp, #0x2c
 *   0x081fff50  bl #0x82665c0
 *   0x081fff54  ldrb r3, [r5, #0x12]
 *   0x081fff56  strb.w r3, [sp, #0x32]
 *   0x081fff5a  mov r1, r5
 *   0x081fff5c  ldr r3, [r5, #0x20]
 *   0x081fff5e  str r3, [sp, #0x34]
 *   0x081fff60  movs r0, #0
 *   0x081fff62  str r4, [sp, #0x3c]
 *   0x081fff64  bl #0x81fec5c
 *   0x081fff68  mov r1, r5
 *   0x081fff6a  movs r0, #1
 *   0x081fff6c  bl #0x81fec5c
 *   0x081fff70  movs r3, #0
 *   0x081fff72  strb r3, [r5, #0x12]
 *   0x081fff74  movs r2, #6
 *   0x081fff76  add.w r1, r5, #0xc
 *   0x081fff7a  add r0, sp, #0x2c
 *   0x081fff7c  bl #0x820c1e6
 *   0x081fff80  cmp r4, #0xb
 *   0x081fff82  it eq
 *   0x081fff84  movs r3, #0xb0
 *   0x081fff86  ldr r0, [pc, #0x1e0]
 *   0x081fff88  it eq
 *   0x081fff8a  str r3, [sp, #0x3c]
 *   0x081fff8c  movs r2, #0x14
 *   0x081fff8e  add r1, sp, #0x2c
 *   0x081fff90  bl #0x8252344
 *   0x081fff94  ldr r0, [pc, #0x1d0]
 *   0x081fff96  movs r2, #0x14
 *   0x081fff98  add r1, sp, #0x2c
 *   0x081fff9a  bl #0x81ff7fc
 *   0x081fff9e  ldrb.w r3, [r5, #0x24]
 *   0x081fffa2  lsls r7, r3, #0x1b
 *   0x081fffa4  bmi.w #0x8200116
 *   0x081fffa8  cmp r4, #4
 *   0x081fffaa  beq #0x81fffb0
 *   0x081fffac  cmp r4, #0x3a
 *   0x081fffae  bne #0x81fffc2
 *   0x081fffb0  ldr r7, [pc, #0x1b8]
 *   0x081fffb2  ldr r1, [pc, #0x1bc]
 *   0x081fffb4  ldr r3, [r7]
 *   0x081fffb6  ldr r0, [pc, #0x1ac]
 *   0x081fffb8  movs r2, #1
 *   0x081fffba  bl #0x8309260
 *   0x081fffbe  ldr r3, [r5, #0x28]
 *   0x081fffc0  str r3, [r7]
 *   0x081fffc2  ldr r0, [pc, #0x1b0]
 *   0x081fffc4  bl #0x82011a4
 *   0x081fffc8  movs r2, #0x34
 *   0x081fffca  movs r1, #0
 *   0x081fffcc  mov r0, r5
 *   0x081fffce  bl #0x820c1fc
 *   0x081fffd2  bl #0x81fa5c8
 *   0x081fffd6  cmp r0, #1
 *   0x081fffd8  mov r5, r0
 *   0x081fffda  bne #0x81ffffe
 *   0x081fffdc  ldr r7, [pc, #0x198]
 *   0x081fffde  ldr r1, [pc, #0x19c]
 *   0x081fffe0  ldrb r3, [r7]
 *   0x081fffe2  mov r2, r0
 *   0x081fffe4  ldr r0, [pc, #0x17c]
 *   0x081fffe6  bl #0x8309260
 *   0x081fffea  ldrb r3, [r7]
 *   0x081fffec  and r3, r3, #0xe7
 *   0x081ffff0  strb r3, [r7]
 *   0x081ffff2  cbnz r3, #0x81ffffe
 *   0x081ffff4  ldr r2, [pc, #0x188]
 *   0x081ffff6  ldr r0, [pc, #0x18c]
 *   0x081ffff8  mov r1, r5
 *   0x081ffffa  bl #0x82011d4
 *   0x081ffffe  tst.w r6, #0x30
 *   0x08200002  beq.w #0x82001a8
 *   0x08200006  bl #0x821e998
 *   0x0820000a  movs r2, #6
 *   0x0820000c  add r1, sp, #0x2c
 *   0x0820000e  bl #0x820c214
 *   0x08200012  mov r2, r0
 *   0x08200014  cbnz r0, #0x8200024
 *   0x08200016  ldr r1, [pc, #0x170]
 *   0x08200018  ldr r0, [pc, #0x148]
 *   0x0820001a  bl #0x8309260
 *   0x0820001e  ldr r3, [pc, #0x16c]
 *   0x08200020  movs r2, #1
 *   0x08200022  strb r2, [r3]
 *   0x08200024  cmp r4, #0x32
 *   0x08200026  beq #0x8200036
 *   0x08200028  cmp r4, #8
 *   0x0820002a  beq #0x8200036
 *   0x0820002c  and r3, r4, #0xe0
 *   0x08200030  cmp r3, #0xe0
 *   0x08200032  bne.w #0x8200156
 *   0x08200036  bl #0x821e998
 *   0x0820003a  movs r2, #6
 *   0x0820003c  add r1, sp, #0x2c
 *   0x0820003e  mov r5, r0
 *   0x08200040  add r0, sp, #0x14
 *   0x08200042  bl #0x820c1e6
 *   0x08200046  mov.w r3, #0x100
 *   0x0820004a  add r0, sp, #0x14
 *   0x0820004c  str r3, [sp, #0x1c]
 *   0x0820004e  bl #0x81ff8f0
 *   0x08200052  add r1, sp, #0x2c
 *   0x08200054  movs r0, #1
 *   0x08200056  bl #0x81fed7c
 *   0x0820005a  mov r1, r0
 *   0x0820005c  str r0, [sp, #0xc]
 *   0x0820005e  movs r0, #0
 *   0x08200060  bl #0x81fec5c
 *   0x08200064  ldr r1, [sp, #0xc]
 *   0x08200066  movs r2, #1
 *   0x08200068  movs r0, #0
 *   0x0820006a  bl #0x81febf4
 *   0x0820006e  cmp r4, #8
 *   0x08200070  bne #0x82000bc
 *   0x08200072  movs r2, #6
 *   0x08200074  add r1, sp, #0x2c
 *   0x08200076  mov r0, r5
 *   0x08200078  bl #0x820c214
 *   0x0820007c  cbz r0, #0x82000bc
 *   0x0820007e  ldr r3, [pc, #0x10c]
 *   0x08200080  ldrb r3, [r3]
 *   0x08200082  cbz r3, #0x82000bc
 *   0x08200084  bl #0x8221b84
 *   0x08200088  ldr r1, [pc, #0x104]
 *   0x0820008a  ldr r7, [pc, #0x108]
 *   0x0820008c  ldr.w sb, [pc, #0x114]
 *   0x08200090  ldr.w sl, [pc, #0xd0]
 *   0x08200094  mov r3, r0
 *   0x08200096  mov r5, r0
 *   0x08200098  movs r2, #1
 *   0x0820009a  ldr r0, [pc, #0xc8]
 *   0x0820009c  bl #0x8309260
 *   0x082000a0  ldr r3, [pc, #0xf4]
 *   0x082000a2  ldr r3, [r3]
 *   0x082000a4  ldrb.w r8, [r3]
 *   0x082000a8  ldr r3, [r7]
 *   0x082000aa  ldrb r0, [r3, #1]
 *   0x082000ac  cmp r5, #0
 *   0x082000ae  it ne
 *   0x082000b0  adds r0, #1
 *   0x082000b2  sub.w r8, r8, r0
 *   0x082000b6  movs r6, #1
 *   0x082000b8  cmp r8, r6
 *   0x082000ba  bhs #0x820011a
 *   0x082000bc  bic r4, r4, #0xe0
 *   0x082000c0  cmp r4, #2
 *   0x082000c2  bne #0x82000fc
 *   0x082000c4  ldr r1, [pc, #0xd4]
 *   0x082000c6  ldr r0, [pc, #0x9c]
 *   0x082000c8  movs r2, #0
 *   0x082000ca  bl #0x8309260
 *   0x082000ce  movs r0, #1
 *   0x082000d0  bl #0x821f59c
 *   0x082000d4  mov r4, r0
 *   0x082000d6  cbz r0, #0x82000fc
 *   0x082000d8  movs r1, #0
 *   0x082000da  bl #0x82217cc
 *   0x082000de  cbnz r0, #0x82000fc
 *   0x082000e0  movs r2, #6
 *   0x082000e2  mov r1, r4
 *   0x082000e4  add r0, sp, #0x20
 *   0x082000e6  bl #0x820c1e6
 *   0x082000ea  ldr r3, [pc, #0xa8]
 *   0x082000ec  ldr r3, [r3]
 *   0x082000ee  ldr r3, [r3, #8]
 *   0x082000f0  add r0, sp, #0x20
 *   0x082000f2  bic r3, r3, #0x100
 *   0x082000f6  str r3, [sp, #0x28]
 *   0x082000f8  bl #0x81ff8f0
 *   0x082000fc  bl #0x820204c
 *   0x08200100  cmp r0, #2
 *   0x08200102  beq #0x8200110
 *   0x08200104  movs r0, #0
 *   0x08200106  bl #0x8200390
 *   0x0820010a  movs r0, #0
 *   0x0820010c  bl #0x8201eec
 *   0x08200110  add sp, #0x40
 *   0x08200112  pop.w {r4, r5, r6, r7, r8, sb, sl, pc}
 *   0x08200116  ldr r4, [pc, #0x88]
 *   0x08200118  b #0x81fffc2
 *   0x0820011a  mov r0, r6
 *   0x0820011c  bl #0x821f59c
 *   0x08200120  mov r5, r0
 *   0x08200122  cmp r0, #0
 *   0x08200124  beq #0x82000bc
 *   0x08200126  mov r1, r0
 *   0x08200128  movs r2, #6
 *   0x0820012a  add r0, sp, #0x20
 *   0x0820012c  bl #0x820c1e6
 *   0x08200130  mov r0, r5
 *   0x08200132  bl #0x821f910
 *   0x08200136  movs r2, #1
 *   0x08200138  mov r3, r0
 *   0x0820013a  mov r1, sb
 *   0x0820013c  mov r0, sl
 *   0x0820013e  bl #0x8309260
 *   0x08200142  ldr r3, [r7]
 *   0x08200144  ldr r3, [r3, #0x10]
 *   0x08200146  add r0, sp, #0x20
 *   0x08200148  bic r3, r3, #0x100
 *   0x0820014c  str r3, [sp, #0x28]
 *   0x0820014e  adds r6, #1
 *   0x08200150  bl #0x81ff8f0
 *   0x08200154  b #0x82000b8
 *   0x08200156  movs r0, #0
 *   0x08200158  bl #0x8200390
 *   0x0820015c  b #0x82000fc
 *   0x082001a8  bl #0x8221b84
 *   0x082001ac  ldr r7, [pc, #0x1b0]
 *   0x082001ae  ldr r1, [pc, #0x1b4]
 *   0x082001b0  mov r3, r0
 *   0x082001b2  mov r5, r0
 *   0x082001b4  movs r2, #1
 *   0x082001b6  ldr r0, [pc, #0x1b0]
 *   0x082001b8  bl #0x8309260
 *   0x082001bc  ldr r3, [r7]
 *   0x082001be  sub.w r0, r5, #0x40
 *   0x082001c2  rsbs.w r8, r0, #0
 *   0x082001c6  ldrb r3, [r3, #2]
 *   0x082001c8  adc.w r8, r8, r0
 *   0x082001cc  cmp r3, r8
 *   0x082001ce  bne #0x82001da
 *   0x082001d0  movs r1, #0x24
 *   0x082001d2  mov.w r0, #0x400
 *   0x082001d6  bl #0x82777dc
 *   0x082001da  bl #0x81fa5c8
 *   0x082001de  cmp r0, #1
 *   0x082001e0  beq #0x82001ea
 *   0x082001e2  movs r1, #0xff
 *   0x082001e4  mov r0, r1
 *   0x082001e6  bl #0x81ff084
 *   0x082001ea  cmp r5, #0x40
 *   0x082001ec  bne #0x820021e
 *   0x082001ee  ldr r3, [r7]
 *   0x082001f0  ldr r6, [r3, #0xc]
 *   0x082001f2  movs r5, #0
 *   0x082001f4  cmp r6, #0
 *   0x082001f6  bne #0x820027e
 *   0x082001f8  cbz r5, #0x820021e
 *   0x082001fa  ldr r3, [r5, #0xc]!
 *   0x082001fe  ldr r1, [pc, #0x16c]
 *   0x08200200  ldr r0, [pc, #0x164]
 *   0x08200202  movs r2, #1
 *   0x08200204  bl #0x8309260
 *   0x08200208  movs r2, #6
 *   0x0820020a  mov r1, r5
 *   0x0820020c  add r0, sp, #0x20
 *   0x0820020e  bl #0x820c1e6
 *   0x08200212  mov.w r3, #0x100
 *   0x08200216  add r0, sp, #0x20
 *   0x08200218  str r3, [sp, #0x28]
 *   0x0820021a  bl #0x81ff8f0
 *   0x0820021e  ldr r6, [pc, #0x150]
 *   0x08200220  ldr r3, [r6]
 *   0x08200222  ldr r2, [r3, #0x10]
 *   0x08200224  cmp r2, #0
 *   0x08200226  beq.w #0x820034a
 *   0x0820022a  subs r1, r4, #4
 *   0x0820022c  cmp r1, #0x1e
 *   0x0820022e  bhi #0x8200238
 *   0x08200230  ldr r2, [pc, #0x140]
 *   0x08200232  lsrs r2, r1
 *   0x08200234  lsls r2, r2, #0x1f
 *   0x08200236  bmi #0x82002aa
 *   0x08200238  cmp r4, #0x3a
 *   0x0820023a  beq #0x8200248
 *   0x0820023c  ldr r2, [pc, #0x138]
 *   0x0820023e  cmp r4, r2
 *   0x08200240  beq #0x82002aa
 *   0x08200242  cmp r4, #0xb0
 *   0x08200244  bne.w #0x820034a
 *   0x08200248  ldr r3, [r7]
 *   0x0820024a  ldr r1, [r6]
 *   0x0820024c  ldrb r2, [r3, #2]
 *   0x0820024e  ldrb r1, [r1, #1]
 *   0x08200250  ldrb r3, [r3]
 *   0x08200252  subs r3, r3, r1
 *   0x08200254  cmp r2, r3
 *   0x08200256  bge #0x82002fc
 *   0x08200258  cmp r4, #4
 *   0x0820025a  bne #0x82002ca
 *   0x0820025c  movs r2, #6
 *   0x0820025e  add r1, sp, #0x2c
 *   0x08200260  add r0, sp, #0x20
 *   0x08200262  bl #0x820c1e6
 *   0x08200266  ldr r3, [pc, #0x114]
 *   0x08200268  ldr r1, [pc, #0x114]
 *   0x0820026a  ldr r3, [r3]
 *   0x0820026c  ldr r0, [pc, #0xf8]
 *   0x0820026e  str r3, [sp, #0x28]
 *   0x08200270  movs r2, #1
 *   0x08200272  bl #0x8309260
 *   0x08200276  add r0, sp, #0x20
 *   0x08200278  bl #0x81ff8f0
 *   0x0820027c  b #0x82002fc
 *   0x0820027e  ldr r2, [r6, #0x20]
 *   0x08200280  ldr r3, [r6, #0x18]
 *   0x08200282  orrs r3, r2
 *   0x08200284  ldr r2, [r6, #0x2c]
 *   0x08200286  orrs r3, r2
 *   0x08200288  lsls r1, r3, #0x17
 *   0x0820028a  bmi #0x820021e
 *   0x0820028c  ldrb r3, [r6, #0x12]
 *   0x0820028e  cmp r3, #4
 *   0x08200290  bls #0x82002a2
 *   0x08200292  cbz r5, #0x82002a6
 *   0x08200294  add.w r0, r6, #0xc
 *   0x08200298  bl #0x81fecdc
 *   0x0820029c  cmp r0, #0
 *   0x0820029e  it eq
 *   0x082002a0  mov r5, r6
 *   0x082002a2  ldr r6, [r6, #4]
 *   0x082002a4  b #0x82001f4
 *   0x082002a6  mov r5, r6
 *   0x082002a8  b #0x82002a2
 *   0x082002aa  cmp r4, #4
 *   0x082002ac  bne #0x8200248
 *   0x082002ae  ldrb r2, [r3]
 *   0x082002b0  ldrb r3, [r3, #1]
 *   0x082002b2  cmp r3, #0
 *   0x082002b4  ite ne
 *   0x082002b6  movs r3, #3
 *   0x082002b8  movs r3, #2
 *   0x082002ba  add r8, r3
 *   0x082002bc  cmp r2, r8
 *   0x082002be  blt #0x8200248
 *   0x082002c0  movs r1, #2
 *   0x082002c2  add r0, sp, #0x2c
 *   0x082002c4  bl #0x821f4a4
 *   0x082002c8  b #0x8200248
 *   0x082002ca  add r0, sp, #0x2c
 *   0x082002cc  bl #0x81febf0
 *   0x082002d0  bic r3, r4, #4
 *   0x082002d4  cmp r3, #9
 *   0x082002d6  mov r5, r0
 *   0x082002d8  beq #0x82002de
 *   0x082002da  cmp r4, #0x3a
 *   0x082002dc  bne #0x820032a
 *   0x082002de  movs r2, #6
 *   0x082002e0  add r1, sp, #0x2c
 *   0x082002e2  ldr r0, [pc, #0xa0]
 *   0x082002e4  bl #0x820c1e6
 *   0x082002e8  ldr r0, [pc, #0x9c]
 *   0x082002ea  bl #0x82011a4
 *   0x082002ee  ldr r2, [pc, #0x9c]
 *   0x082002f0  ldr r0, [pc, #0x94]
 *   0x082002f2  movs r3, #0
 *   0x082002f4  mov.w r1, #0x3e8
 *   0x082002f8  bl #0x82011d4
 *   0x082002fc  ldrb.w r3, [sp, #0x32]
 *   0x08200300  cmp r3, #4
 *   0x08200302  bls.w #0x82000fc
 *   0x08200306  movs r0, #2
 *   0x08200308  bl #0x822002c
 *   0x0820030c  cmp r0, #2
 *   0x0820030e  bne.w #0x82000fc
 *   0x08200312  movs r2, #0
 *   0x08200314  mov r1, r2
 *   0x08200316  mvn r0, #0x100
 *   0x0820031a  bl #0x81ff2dc
 *   0x0820031e  adds r0, #1
 *   0x08200320  uxtb r1, r0
 *   0x08200322  add r0, sp, #0x2c
 *   0x08200324  bl #0x821f4a4
 *   0x08200328  b #0x82000fc
 *   0x0820032a  movs r3, #0
 *   0x0820032c  movs r2, #6
 *   0x0820032e  add r1, sp, #0x2c
 *   0x08200330  add r0, sp, #0x20
 *   0x08200332  strd r3, r3, [sp, #0x20]
 *   0x08200336  str r3, [sp, #0x28]
 *   0x08200338  bl #0x820c1e6
 *   0x0820033c  ldr r3, [r6]
 *   0x0820033e  ldr r0, [r3, #0x10]
 *   0x08200340  orrs r5, r0
 *   0x08200342  bic r5, r5, #0x100
 *   0x08200346  str r5, [sp, #0x28]
 *   0x08200348  b #0x8200276
 *   0x0820034a  cmp r4, #6
 *   0x0820034c  bne #0x8200356
 *   0x0820034e  movs r1, #0
 *   0x08200350  add r0, sp, #0x2c
 *   0x08200352  bl #0x821f35c
 *   0x08200356  movs r0, #0
 *   0x08200358  bl #0x8200390
 *   0x0820035c  b #0x82002fc
 * Proof decides: this file converts nothing until the ae2_probe
 * ladder records C-byte or C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fa5c8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081febf0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081febf4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fec5c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fecdc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fed7c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081ff084(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081ff2dc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081ff7fc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081ff8f0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08200390(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082011a4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082011d4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08201eec(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820204c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820c1e6(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820c1fc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820c214(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0821e998(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0821f35c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0821f4a4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0821f59c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0821f910(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0822002c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082217cc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08221b84(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08252344(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082665c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082777dc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t func_081fff24(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L081fff24;
L081fff24:
    *(uint32_t *)(_frame + 992) = r4;
    *(uint32_t *)(_frame + 996) = r5;
    *(uint32_t *)(_frame + 1000) = r6;
    *(uint32_t *)(_frame + 1004) = r7;
    *(uint32_t *)(_frame + 1008) = r8;
    *(uint32_t *)(_frame + 1012) = r9;
    *(uint32_t *)(_frame + 1016) = r10;
    *(uint32_t *)(_frame + 1020) = lr_;
    r5 = r0;
    r4 = r1;
    r0 = ext_08221b84(r0, r1, r2, r3);
    r1 = 0x060605CCu;
    *(volatile uint32_t *)((_frame + 928)) = r5;
    *(volatile uint32_t *)((uint8_t *)((_frame + 928)) + 4) = r0;
    r6 = r0;
    r3 = r4;
    r0 = 0x08338C50u;
    r2 = 0x00000003u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r5) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000000u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08200110;
L081fff4a:
    r2 = 0x00000010u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 928) + 0x0000002Cu;
    r0 = ext_082665c0(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 18));
    *(volatile uint8_t *)((_frame + 978)) = (uint8_t)r3;
    r1 = r5;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 32));
    *(volatile uint32_t *)((_frame + 980)) = (uint32_t)r3;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 988)) = (uint32_t)r4;
    r0 = ext_081fec5c(r0, r1, r2, r3);
    r1 = r5;
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fec5c(r0, r1, r2, r3);
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 18)) = (uint8_t)r3;
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r5 + 0x0000000Cu;
    r0 = (uint32_t)(uintptr_t)(_frame + 928) + 0x0000002Cu;
    r0 = ext_0820c1e6(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r4) - (0x0000000Bu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x0000000Bu)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r3 = 0x000000B0u;
    }
    r0 = 0xF8210002u;
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        *(volatile uint32_t *)((_frame + 988)) = (uint32_t)r3;
    }
    r2 = 0x00000014u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (uint32_t)(uintptr_t)(_frame + 928) + 0x0000002Cu;
    r0 = ext_08252344(r0, r1, r2, r3);
    r0 = 0xF8210002u;
    r2 = 0x00000014u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (uint32_t)(uintptr_t)(_frame + 928) + 0x0000002Cu;
    r0 = ext_081ff7fc(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 36));
    r7 = sh_lsl(r3, 0x0000001Bu);
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (fN) goto L08200116;
L081fffa8:
    { int64_t _d = (int64_t)(r4) - (0x00000004u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000004u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081fffb0;
L081fffac:
    { int64_t _d = (int64_t)(r4) - (0x0000003Au);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x0000003Au)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081fffc2;
L081fffb0:
    r7 = 0x14231F5Cu;
    r1 = 0x0606062Du;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7));
    r0 = 0x08338C50u;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 40));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7)) = (uint32_t)r3;
L081fffc2:
    r0 = 0x88040009u;
    r0 = ext_082011a4(r0, r1, r2, r3);
    r2 = 0x00000034u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r5;
    r0 = ext_0820c1fc(r0, r1, r2, r3);
    r0 = ext_081fa5c8(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000001u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = r0;
    if (!fZ) goto L081ffffe;
L081fffdc:
    r7 = 0x14232024u;
    r1 = 0x06060699u;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7));
    r2 = r0;
    r0 = 0x08338C50u;
    r0 = ext_08309260(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7));
    r3 = (r3 & 0x000000E7u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7)) = (uint8_t)r3;
    if (r3 != 0) goto L081ffffe;
L081ffff4:
    r2 = 0x08202D39u;
    r0 = 0x8804000Bu;
    r1 = r5;
    r0 = ext_082011d4(r0, r1, r2, r3);
L081ffffe:
    _res = (r6 & 0x00000030u);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082001a8;
L08200006:
    r0 = ext_0821e998(r0, r1, r2, r3);
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (uint32_t)(uintptr_t)(_frame + 928) + 0x0000002Cu;
    r0 = ext_0820c214(r0, r1, r2, r3);
    r2 = r0;
    if (r0 != 0) goto L08200024;
L08200016:
    r1 = 0x060606FDu;
    r0 = 0x08338C50u;
    r0 = ext_08309260(r0, r1, r2, r3);
    r3 = 0x14231F44u;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3)) = (uint8_t)r2;
L08200024:
    { int64_t _d = (int64_t)(r4) - (0x00000032u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000032u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08200036;
L08200028:
    { int64_t _d = (int64_t)(r4) - (0x00000008u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000008u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08200036;
L0820002c:
    r3 = (r4 & 0x000000E0u);
    { int64_t _d = (int64_t)(r3) - (0x000000E0u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x000000E0u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08200156;
L08200036:
    r0 = ext_0821e998(r0, r1, r2, r3);
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (uint32_t)(uintptr_t)(_frame + 928) + 0x0000002Cu;
    r5 = r0;
    r0 = (uint32_t)(uintptr_t)(_frame + 928) + 0x00000014u;
    r0 = ext_0820c1e6(r0, r1, r2, r3);
    r3 = 0x00000100u;
    r0 = (uint32_t)(uintptr_t)(_frame + 928) + 0x00000014u;
    *(volatile uint32_t *)((_frame + 956)) = (uint32_t)r3;
    r0 = ext_081ff8f0(r0, r1, r2, r3);
    r1 = (uint32_t)(uintptr_t)(_frame + 928) + 0x0000002Cu;
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fed7c(r0, r1, r2, r3);
    r1 = r0;
    *(volatile uint32_t *)((_frame + 940)) = (uint32_t)r0;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fec5c(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)((_frame + 940));
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081febf4(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r4) - (0x00000008u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000008u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082000bc;
L08200072:
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (uint32_t)(uintptr_t)(_frame + 928) + 0x0000002Cu;
    r0 = r5;
    r0 = ext_0820c214(r0, r1, r2, r3);
    if (r0 == 0) goto L082000bc;
L0820007e:
    r3 = 0x14231F44u;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3));
    if (r3 == 0) goto L082000bc;
L08200084:
    r0 = ext_08221b84(r0, r1, r2, r3);
    r1 = 0x06060756u;
    r7 = 0x14231F4Cu;
    r9 = 0x0606079Cu;
    r10 = 0x08338C50u;
    r3 = r0;
    r5 = r0;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x08338C50u;
    r0 = ext_08309260(r0, r1, r2, r3);
    r3 = 0x14231F50u;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    r8 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7));
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 1));
    { int64_t _d = (int64_t)(r5) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000000u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r0 = r0 + 0x00000001u;
    }
    r8 = r8 - r0;
    r6 = 0x00000001u;
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082000b8:
    { int64_t _d = (int64_t)(r8) - (r6);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (r6)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fC) goto L0820011a;
L082000bc:
    r4 = (r4 & ~0x000000E0u);
    { int64_t _d = (int64_t)(r4) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000002u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082000fc;
L082000c4:
    r1 = 0x060607DBu;
    r0 = 0x08338C50u;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0821f59c(r0, r1, r2, r3);
    r4 = r0;
    if (r0 == 0) goto L082000fc;
L082000d8:
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082217cc(r0, r1, r2, r3);
    if (r0 != 0) goto L082000fc;
L082000e0:
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r4;
    r0 = (uint32_t)(uintptr_t)(_frame + 928) + 0x00000020u;
    r0 = ext_0820c1e6(r0, r1, r2, r3);
    r3 = 0x14231F4Cu;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 8));
    r0 = (uint32_t)(uintptr_t)(_frame + 928) + 0x00000020u;
    r3 = (r3 & ~0x00000100u);
    *(volatile uint32_t *)((_frame + 968)) = (uint32_t)r3;
    r0 = ext_081ff8f0(r0, r1, r2, r3);
L082000fc:
    r0 = ext_0820204c(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000002u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08200110;
L08200104:
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08200390(r0, r1, r2, r3);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08201eec(r0, r1, r2, r3);
L08200110:
    r4 = *(uint32_t *)(_frame + 992);
    r5 = *(uint32_t *)(_frame + 996);
    r6 = *(uint32_t *)(_frame + 1000);
    r7 = *(uint32_t *)(_frame + 1004);
    r8 = *(uint32_t *)(_frame + 1008);
    r9 = *(uint32_t *)(_frame + 1012);
    r10 = *(uint32_t *)(_frame + 1016);
    return r0;
L08200116:
    r4 = 0xF820000Fu;
    goto L081fffc2;
L0820011a:
    r0 = r6;
    r0 = ext_0821f59c(r0, r1, r2, r3);
    r5 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082000bc;
L08200126:
    r1 = r0;
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 928) + 0x00000020u;
    r0 = ext_0820c1e6(r0, r1, r2, r3);
    r0 = r5;
    r0 = ext_0821f910(r0, r1, r2, r3);
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r0;
    r1 = r9;
    r0 = r10;
    r0 = ext_08309260(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 16));
    r0 = (uint32_t)(uintptr_t)(_frame + 928) + 0x00000020u;
    r3 = (r3 & ~0x00000100u);
    *(volatile uint32_t *)((_frame + 968)) = (uint32_t)r3;
    { uint64_t _s = (uint64_t)(r6) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r6) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
    r0 = ext_081ff8f0(r0, r1, r2, r3);
    goto L082000b8;
L08200156:
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08200390(r0, r1, r2, r3);
    goto L082000fc;
L082001a8:
    r0 = ext_08221b84(r0, r1, r2, r3);
    r7 = 0x14231F50u;
    r1 = 0x06060842u;
    r3 = r0;
    r5 = r0;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x08338C50u;
    r0 = ext_08309260(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7));
    r0 = r5 - 0x00000040u;
    { int64_t _d = (int64_t)(0x00000000u) - (r0);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((0x00000000u) ^ (r0)) & ((0x00000000u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r8 = _res;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 2));
    { uint64_t _s = (uint64_t)(r8) + (r0) + fC;
      _res = (uint32_t)_s; }
    r8 = _res;
    { int64_t _d = (int64_t)(r3) - (r8);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r8)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082001da;
L082001d0:
    r1 = 0x00000024u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000400u;
    r0 = ext_082777dc(r0, r1, r2, r3);
L082001da:
    r0 = ext_081fa5c8(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000001u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082001ea;
L082001e2:
    r1 = 0x000000FFu;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r1;
    r0 = ext_081ff084(r0, r1, r2, r3);
L082001ea:
    { int64_t _d = (int64_t)(r5) - (0x00000040u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000040u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0820021e;
L082001ee:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7));
    r6 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 12));
    r5 = 0x00000000u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082001f4:
    { int64_t _d = (int64_t)(r6) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000000u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0820027e;
L082001f8:
    if (r5 == 0) goto L0820021e;
L082001fa:
    _ea = (uintptr_t)(((uint8_t *)(uintptr_t)r5 + 12));
    r3 = *(volatile uint32_t *)(((uint8_t *)_ea));
    r5 = (uint32_t)_ea;
    r1 = 0x06060888u;
    r0 = 0x08338C50u;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r5;
    r0 = (uint32_t)(uintptr_t)(_frame + 928) + 0x00000020u;
    r0 = ext_0820c1e6(r0, r1, r2, r3);
    r3 = 0x00000100u;
    r0 = (uint32_t)(uintptr_t)(_frame + 928) + 0x00000020u;
    *(volatile uint32_t *)((_frame + 968)) = (uint32_t)r3;
    r0 = ext_081ff8f0(r0, r1, r2, r3);
L0820021e:
    r6 = 0x14231F4Cu;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 16));
    { int64_t _d = (int64_t)(r2) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000000u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0820034a;
L0820022a:
    { int64_t _d = (int64_t)(r4) - (0x00000004u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000004u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    { int64_t _d = (int64_t)(r1) - (0x0000001Eu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x0000001Eu)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L08200238;
L08200230:
    r2 = 0x40000231u;
    r2 = sh_lsr(r2, r1);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r2 = sh_lsl(r2, 0x0000001Fu);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (fN) goto L082002aa;
L08200238:
    { int64_t _d = (int64_t)(r4) - (0x0000003Au);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x0000003Au)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08200248;
L0820023c:
    r2 = 0xF820000Fu;
    { int64_t _d = (int64_t)(r4) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (r2)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082002aa;
L08200242:
    { int64_t _d = (int64_t)(r4) - (0x000000B0u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x000000B0u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0820034a;
L08200248:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7));
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 2));
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + 1));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3));
    { int64_t _d = (int64_t)(r3) - (r1);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r1)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    { int64_t _d = (int64_t)(r2) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r3)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fN == fV)) goto L082002fc;
L08200258:
    { int64_t _d = (int64_t)(r4) - (0x00000004u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000004u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082002ca;
L0820025c:
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (uint32_t)(uintptr_t)(_frame + 928) + 0x0000002Cu;
    r0 = (uint32_t)(uintptr_t)(_frame + 928) + 0x00000020u;
    r0 = ext_0820c1e6(r0, r1, r2, r3);
    r3 = 0x14231F5Cu;
    r1 = 0x060608C4u;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    r0 = 0x08338C50u;
    *(volatile uint32_t *)((_frame + 968)) = (uint32_t)r3;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
L08200276:
    r0 = (uint32_t)(uintptr_t)(_frame + 928) + 0x00000020u;
    r0 = ext_081ff8f0(r0, r1, r2, r3);
    goto L082002fc;
L0820027e:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 32));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 24));
    r3 = (r3 | r2);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 44));
    r3 = (r3 | r2);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = sh_lsl(r3, 0x00000017u);
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (fN) goto L0820021e;
L0820028c:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 18));
    { int64_t _d = (int64_t)(r3) - (0x00000004u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000004u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L082002a2;
L08200292:
    if (r5 == 0) goto L082002a6;
L08200294:
    r0 = r6 + 0x0000000Cu;
    r0 = ext_081fecdc(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r5 = r6;
    }
L082002a2:
    r6 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 4));
    goto L082001f4;
L082002a6:
    r5 = r6;
    goto L082002a2;
L082002aa:
    { int64_t _d = (int64_t)(r4) - (0x00000004u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000004u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08200248;
L082002ae:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 1));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r3 = 0x00000003u;
    }
    if (fZ) {
        r3 = 0x00000002u;
    }
    r8 = r8 + r3;
    { int64_t _d = (int64_t)(r2) - (r8);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r8)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fN != fV)) goto L08200248;
L082002c0:
    r1 = 0x00000002u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 928) + 0x0000002Cu;
    r0 = ext_0821f4a4(r0, r1, r2, r3);
    goto L08200248;
L082002ca:
    r0 = (uint32_t)(uintptr_t)(_frame + 928) + 0x0000002Cu;
    r0 = ext_081febf0(r0, r1, r2, r3);
    r3 = (r4 & ~0x00000004u);
    { int64_t _d = (int64_t)(r3) - (0x00000009u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000009u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = r0;
    if (fZ) goto L082002de;
L082002da:
    { int64_t _d = (int64_t)(r4) - (0x0000003Au);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x0000003Au)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0820032a;
L082002de:
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (uint32_t)(uintptr_t)(_frame + 928) + 0x0000002Cu;
    r0 = 0x14231F54u;
    r0 = ext_0820c1e6(r0, r1, r2, r3);
    r0 = 0x88040004u;
    r0 = ext_082011a4(r0, r1, r2, r3);
    r2 = 0x081FFAADu;
    r0 = 0x88040004u;
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x000003E8u;
    r0 = ext_082011d4(r0, r1, r2, r3);
L082002fc:
    r3 = *(volatile uint8_t *)((_frame + 978));
    { int64_t _d = (int64_t)(r3) - (0x00000004u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000004u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L082000fc;
L08200306:
    r0 = 0x00000002u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0822002c(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000002u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082000fc;
L08200312:
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r2;
    r0 = ~0x00000100u;
    r0 = ext_081ff2dc(r0, r1, r2, r3);
    { uint64_t _s = (uint64_t)(r0) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r1 = r0 & 0xFFu;
    r0 = (uint32_t)(uintptr_t)(_frame + 928) + 0x0000002Cu;
    r0 = ext_0821f4a4(r0, r1, r2, r3);
    goto L082000fc;
L0820032a:
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (uint32_t)(uintptr_t)(_frame + 928) + 0x0000002Cu;
    r0 = (uint32_t)(uintptr_t)(_frame + 928) + 0x00000020u;
    *(volatile uint32_t *)((_frame + 960)) = r3;
    *(volatile uint32_t *)((uint8_t *)((_frame + 960)) + 4) = r3;
    *(volatile uint32_t *)((_frame + 968)) = (uint32_t)r3;
    r0 = ext_0820c1e6(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 16));
    r5 = (r5 | r0);
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = (r5 & ~0x00000100u);
    *(volatile uint32_t *)((_frame + 968)) = (uint32_t)r5;
    goto L08200276;
L0820034a:
    { int64_t _d = (int64_t)(r4) - (0x00000006u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000006u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08200356;
L0820034e:
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 928) + 0x0000002Cu;
    r0 = ext_0821f35c(r0, r1, r2, r3);
L08200356:
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08200390(r0, r1, r2, r3);
    goto L082002fc;
    return r0;
}

/*
 * func_08252600 — S865 CM4 image, flash 0x08252600, 2668 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x08252600  push.w {r4, r5, r6, r7, r8, sb, sl, lr}
 *   0x08252604  sub sp, #0x28
 *   0x08252606  ldrh r3, [r0, #4]
 *   0x08252608  str r3, [sp]
 *   0x0825260a  mov r5, r0
 *   0x0825260c  ldrb r3, [r0, #1]
 *   0x0825260e  ldr r0, [pc, #0x2dc]
 *   0x08252610  mov r8, r1
 *   0x08252612  mov r6, r2
 *   0x08252614  ldr r1, [pc, #0x2d8]
 *   0x08252616  movs r2, #2
 *   0x08252618  bl #0x8309260
 *   0x0825261c  bl #0x8221b84
 *   0x08252620  ldrb r3, [r5, #1]
 *   0x08252622  cmp r3, #0x5a
 *   0x08252624  mov r7, r0
 *   0x08252626  beq #0x8252636
 *   0x08252628  cmp r3, #0x5c
 *   0x0825262a  beq #0x8252636
 *   0x0825262c  movs r4, #0
 *   0x0825262e  mov r0, r4
 *   0x08252630  add sp, #0x28
 *   0x08252632  pop.w {r4, r5, r6, r7, r8, sb, sl, pc}
 *   0x08252636  ldrh r2, [r5, #4]
 *   0x08252638  movw r3, #0x2c85
 *   0x0825263c  cmp r2, r3
 *   0x0825263e  bhi #0x825262c
 *   0x08252640  cmp.w r2, #0x2c80
 *   0x08252644  bhs #0x82526a6
 *   0x08252646  movw r3, #0x2c16
 *   0x0825264a  cmp r2, r3
 *   0x0825264c  bhi #0x82526cc
 *   0x0825264e  movw r1, #0x2c14
 *   0x08252652  cmp r2, r1
 *   0x08252654  bls #0x825262c
 *   0x08252656  movw r1, #0x2c15
 *   0x0825265a  cmp r2, r1
 *   0x0825265c  beq.w #0x8252f8c
 *   0x08252660  cmp r2, r3
 *   0x08252662  bne #0x825262c
 *   0x08252664  ldrb r0, [r5]
 *   0x08252666  str r6, [sp]
 *   0x08252668  movs r3, #9
 *   0x0825266a  movs r1, #0x5b
 *   0x0825266c  lsrs r0, r0, #4
 *   0x0825266e  bl #0x81f424a
 *   0x08252672  mov r4, r0
 *   0x08252674  cmp r0, #0
 *   0x08252676  beq.w #0x8253064
 *   0x0825267a  bl #0x82497ec
 *   0x0825267e  movs r3, #0
 *   0x08252680  strb r3, [r4]
 *   0x08252682  ldrh r3, [r0]
 *   0x08252684  strh.w r3, [r4, #1]
 *   0x08252688  ldrh r3, [r0, #2]
 *   0x0825268a  strh.w r3, [r4, #3]
 *   0x0825268e  ldrh r3, [r0, #4]
 *   0x08252690  strh.w r3, [r4, #5]
 *   0x08252694  ldrh r3, [r0, #6]
 *   0x08252696  strh.w r3, [r4, #7]
 *   0x0825269a  ldrh r2, [r0, #2]
 *   0x0825269c  ldrh r3, [r0]
 *   0x0825269e  ldr r1, [pc, #0x254]
 *   0x082526a0  str r2, [sp]
 *   0x082526a2  movs r2, #2
 *   0x082526a4  b #0x8252aae
 *   0x082526a6  sub.w r3, r2, #0x2c80
 *   0x082526aa  cmp r3, #5
 *   0x082526ac  bhi #0x825262c
 *   0x082526ae  adr r1, #4
 *   0x082526b0  ldr.w pc, [r1, r3, lsl #2]
 *   0x082526cc  sub.w r3, r2, #0x2c00
 *   0x082526d0  subs r3, #0x17
 *   0x082526d2  cmp r3, #1
 *   0x082526d4  bhi #0x825262c
 *   0x082526d6  movw r3, #0x2c17
 *   0x082526da  cmp r2, r3
 *   0x082526dc  beq.w #0x8252ec8
 *   0x082526e0  movw r3, #0x2c18
 *   0x082526e4  cmp r2, r3
 *   0x082526e6  bne #0x825262c
 *   0x082526e8  ldrb r0, [r5]
 *   0x082526ea  str r6, [sp]
 *   0x082526ec  movs r3, #2
 *   0x082526ee  movs r1, #0x5b
 *   0x082526f0  lsrs r0, r0, #4
 *   0x082526f2  bl #0x81f424a
 *   0x082526f6  mov r4, r0
 *   0x082526f8  cmp r0, #0
 *   0x082526fa  beq.w #0x8252f38
 *   0x082526fe  movs r3, #0
 *   0x08252700  strb r3, [r0]
 *   0x08252702  bl #0x824fa40
 *   0x08252706  subs r0, #0
 *   0x08252708  it ne
 *   0x0825270a  movs r0, #1
 *   0x0825270c  strb r0, [r4, #1]
 *   0x0825270e  b #0x825262e
 *   0x08252710  ldrb r0, [r5]
 *   0x08252712  str r6, [sp]
 *   0x08252714  movs r3, #1
 *   0x08252716  mov.w r2, #0x2c80
 *   0x0825271a  movs r1, #0x5b
 *   0x0825271c  lsrs r0, r0, #4
 *   0x0825271e  bl #0x81f424a
 *   0x08252722  mov r4, r0
 *   0x08252724  cbz r0, #0x825272e
 *   0x08252726  bl #0x82536ec
 *   0x0825272a  strb r0, [r4]
 *   0x0825272c  b #0x825262e
 *   0x0825272e  ldr r1, [pc, #0x1c8]
 *   0x08252730  mov r2, r0
 *   0x08252732  ldr r0, [pc, #0x1b8]
 *   0x08252734  bl #0x8309260
 *   0x08252738  b #0x825262e
 *   0x0825273a  ldrh r3, [r5, #2]
 *   0x0825273c  cmp r3, #6
 *   0x0825273e  beq #0x825274c
 *   0x08252740  ldr r1, [pc, #0x1b8]
 *   0x08252742  ldr r0, [pc, #0x1a8]
 *   0x08252744  movs r2, #1
 *   0x08252746  bl #0x8309e10
 *   0x0825274a  b #0x825262c
 *   0x0825274c  ldrb r3, [r5, #9]
 *   0x0825274e  str r3, [sp, #4]
 *   0x08252750  ldrb r3, [r5, #8]
 *   0x08252752  str r3, [sp]
 *   0x08252754  movs r2, #3
 *   0x08252756  ldrh r3, [r5, #6]
 *   0x08252758  ldr r1, [pc, #0x1a4]
 *   0x0825275a  ldr r0, [pc, #0x190]
 *   0x0825275c  bl #0x8309260
 *   0x08252760  ldrh r2, [r5, #6]
 *   0x08252762  cmp r2, #0xff
 *   0x08252764  bne #0x8252786
 *   0x08252766  bl #0x8256c04
 *   0x0825276a  ldrb r0, [r5]
 *   0x0825276c  str r6, [sp]
 *   0x0825276e  movs r3, #1
 *   0x08252770  movw r2, #0x2c81
 *   0x08252774  movs r1, #0x5b
 *   0x08252776  lsrs r0, r0, #4
 *   0x08252778  bl #0x81f424a
 *   0x0825277c  mov r4, r0
 *   0x0825277e  cbz r0, #0x82527b4
 *   0x08252780  movs r3, #0
 *   0x08252782  strb r3, [r4]
 *   0x08252784  b #0x825262e
 *   0x08252786  movs r3, #0
 *   0x08252788  strd r3, r3, [sp, #0x18]
 *   0x0825278c  str r3, [sp, #0x20]
 *   0x0825278e  ldrb r3, [r5, #8]
 *   0x08252790  str r2, [sp, #0x14]
 *   0x08252792  cbz r3, #0x825279a
 *   0x08252794  movs r3, #4
 *   0x08252796  strh.w r3, [sp, #0x18]
 *   0x0825279a  ldrb r3, [r5, #9]
 *   0x0825279c  cbz r3, #0x82527aa
 *   0x0825279e  ldrh.w r3, [sp, #0x18]
 *   0x082527a2  orr r3, r3, #0x20
 *   0x082527a6  strh.w r3, [sp, #0x18]
 *   0x082527aa  movs r1, #0
 *   0x082527ac  add r0, sp, #0x14
 *   0x082527ae  bl #0x8256ac0
 *   0x082527b2  b #0x825276a
 *   0x082527b4  ldr r1, [pc, #0x14c]
 *   0x082527b6  mov r2, r0
 *   0x082527b8  b #0x8252732
 *   0x082527ba  movs r7, #0
 *   0x082527bc  strd r7, r7, [sp, #8]
 *   0x082527c0  str r7, [sp, #4]
 *   0x082527c2  ldr.w r3, [r5, #6]
 *   0x082527c6  str r3, [sp]
 *   0x082527c8  movs r2, #1
 *   0x082527ca  movs r3, #0x30
 *   0x082527cc  movs r1, #3
 *   0x082527ce  mov r0, r7
 *   0x082527d0  bl #0x824079c
 *   0x082527d4  ldrb r0, [r5]
 *   0x082527d6  str r6, [sp]
 *   0x082527d8  movs r3, #1
 *   0x082527da  movw r2, #0x2c85
 *   0x082527de  movs r1, #0x5b
 *   0x082527e0  lsrs r0, r0, #4
 *   0x082527e2  bl #0x81f424a
 *   0x082527e6  mov r4, r0
 *   0x082527e8  cmp r0, #0
 *   0x082527ea  beq.w #0x825262e
 *   0x082527ee  strb r7, [r0]
 *   0x082527f0  b #0x825262e
 *   0x082527f2  ldrb r0, [r5]
 *   0x082527f4  str r6, [sp]
 *   0x082527f6  movs r3, #3
 *   0x082527f8  movw r2, #0x2c82
 *   0x082527fc  movs r1, #0x5b
 *   0x082527fe  lsrs r0, r0, #4
 *   0x08252800  bl #0x81f424a
 *   0x08252804  mov r4, r0
 *   0x08252806  cbnz r0, #0x825280e
 *   0x08252808  ldr r1, [pc, #0xfc]
 *   0x0825280a  mov r2, r0
 *   0x0825280c  b #0x8252732
 *   0x0825280e  ldrh.w sb, [r5, #2]
 *   0x08252812  ldr r1, [pc, #0xf8]
 *   0x08252814  ldr r0, [pc, #0xd4]
 *   0x08252816  sub.w sb, sb, #4
 *   0x0825281a  uxth.w sb, sb
 *   0x0825281e  str.w sb, [sp, #4]
 *   0x08252822  ldrh r3, [r5, #6]
 *   0x08252824  str r3, [sp]
 *   0x08252826  ldrh r3, [r5, #4]
 *   0x08252828  movs r2, #3
 *   0x0825282a  bl #0x8309260
 *   0x0825282e  ldrh r3, [r5, #6]
 *   0x08252830  cmp r3, #0x13
 *   0x08252832  bhi.w #0x8252b36
 *   0x08252836  tbh [pc, r3, lsl #1]
 *   0x08252862  ldr r1, [pc, #0xac]
 *   0x08252864  ldr r0, [pc, #0x84]
 *   0x08252866  ldrb r3, [r5, #8]
 *   0x08252868  movs r2, #1
 *   0x0825286a  bl #0x8309260
 *   0x0825286e  ldrb r0, [r5, #8]
 *   0x08252870  movs r1, #1
 *   0x08252872  bl #0x8256c58
 *   0x08252876  cmp r0, #0
 *   0x08252878  bne.w #0x825262e
 *   0x0825287c  movs r3, #9
 *   0x0825287e  strb r0, [r4]
 *   0x08252880  strb r3, [r4, #1]
 *   0x08252882  strb r0, [r4, #2]
 *   0x08252884  b #0x825262e
 *   0x08252886  ands r7, r7, #0xbf
 *   0x0825288a  bne.w #0x825262e
 *   0x0825288e  ldrb r3, [r5, #8]
 *   0x08252890  ldr r1, [pc, #0x80]
 *   0x08252892  ldr r0, [pc, #0x58]
 *   0x08252894  movs r2, #1
 *   0x08252896  bl #0x8309260
 *   0x0825289a  ldrb r0, [r5, #8]
 *   0x0825289c  mov r1, r7
 *   0x0825289e  bl #0x8255ab0
 *   0x082528a2  cmp r0, #1
 *   0x082528a4  itet ne
 *   0x082528a6  movs r3, #1
 *   0x082528a8  strb r7, [r4]
 *   0x082528aa  strb r3, [r4]
 *   0x082528ac  strb r7, [r4, #1]
 *   0x082528ae  strb r7, [r4, #2]
 *   0x082528b0  b #0x825262e
 *   0x082528b2  movs r3, #1
 *   0x082528b4  mov.w sl, #0
 *   0x082528b8  cmp r7, #0x40
 *   0x082528ba  strb r3, [r4]
 *   0x082528bc  strb r3, [r4, #1]
 *   0x082528be  strb.w sl, [r4, #2]
 *   0x082528c2  bne #0x8252926
 *   0x082528c4  ldrh r1, [r5, #2]
 *   0x082528c6  str.w sl, [sp]
 *   0x082528ca  adds r1, #4
 *   0x082528cc  mov r2, r6
 *   0x082528ce  mov r3, sl
 *   0x082528d0  uxth r1, r1
 *   0x082528d2  mov r0, r5
 *   0x082528d4  bl #0x81f9548
 *   0x082528d8  ands r6, r0, #0xff
 *   0x082528dc  beq #0x825291c
 *   0x082528de  ldr r1, [pc, #0x38]
 *   0x082528e0  mov r2, sl
 *   0x082528e2  ldr r0, [pc, #8]
 *   0x082528e4  bl #0x8309260
 *   0x082528e8  strb r6, [r4]
 *   0x082528ea  b #0x825262e
 *   0x0825291c  ldr r1, [pc, #0x310]
 *   0x0825291e  ldr r0, [pc, #0x314]
 *   0x08252920  mov r2, r6
 *   0x08252922  bl #0x8309260
 *   0x08252926  movs r2, #8
 *   0x08252928  movs r1, #0
 *   0x0825292a  add r0, sp, #0x14
 *   0x0825292c  bl #0x82665c0
 *   0x08252930  cmp.w sb, #3
 *   0x08252934  itttt hi
 *   0x08252936  ldrh r3, [r5, #8]
 *   0x08252938  strh.w r3, [sp, #0x14]
 *   0x0825293c  ldrh r3, [r5, #0xa]
 *   0x0825293e  strh.w r3, [sp, #0x16]
 *   0x08252942  cmp.w sb, #7
 *   0x08252946  itttt hi
 *   0x08252948  ldrh r3, [r5, #0xc]
 *   0x0825294a  strh.w r3, [sp, #0x18]
 *   0x0825294e  ldrh r3, [r5, #0xe]
 *   0x08252950  strh.w r3, [sp, #0x1a]
 *   0x08252954  ldrh.w r3, [sp, #0x1a]
 *   0x08252958  str r3, [sp, #8]
 *   0x0825295a  ldrh.w r3, [sp, #0x18]
 *   0x0825295e  str r3, [sp, #4]
 *   0x08252960  ldrh.w r3, [sp, #0x16]
 *   0x08252964  str r3, [sp]
 *   0x08252966  ldr r1, [pc, #0x2d0]
 *   0x08252968  ldrh.w r3, [sp, #0x14]
 *   0x0825296c  ldr r0, [pc, #0x2c4]
 *   0x0825296e  str.w r8, [sp, #0xc]
 *   0x08252972  movs r2, #5
 *   0x08252974  bl #0x8309260
 *   0x08252978  ldrh.w r3, [sp, #0x14]
 *   0x0825297c  cbz r3, #0x8252988
 *   0x0825297e  ldrh.w r3, [sp, #0x16]
 *   0x08252982  cmp r3, #0
 *   0x08252984  beq.w #0x825262e
 *   0x08252988  ldrh.w r3, [sp, #0x18]
 *   0x0825298c  cbz r3, #0x8252998
 *   0x0825298e  ldrh.w r3, [sp, #0x1a]
 *   0x08252992  cmp r3, #0
 *   0x08252994  beq.w #0x825262e
 *   0x08252998  add r0, sp, #0x14
 *   0x0825299a  bl #0x82497f4
 *   0x0825299e  mov r5, r0
 *   0x082529a0  cbnz r0, #0x82529b2
 *   0x082529a2  mov r2, r0
 *   0x082529a4  ldr r1, [pc, #0x294]
 *   0x082529a6  ldr r0, [pc, #0x28c]
 *   0x082529a8  bl #0x8309260
 *   0x082529ac  bl #0x82498a8
 *   0x082529b0  b #0x8252a3e
 *   0x082529b2  ldr r1, [pc, #0x28c]
 *   0x082529b4  ldr r0, [pc, #0x27c]
 *   0x082529b6  movs r2, #0
 *   0x082529b8  bl #0x8309260
 *   0x082529bc  movs r3, #1
 *   0x082529be  b #0x8252782
 *   0x082529c0  movs r3, #1
 *   0x082529c2  strb r3, [r4]
 *   0x082529c4  mov.w r8, #0
 *   0x082529c8  movs r3, #2
 *   0x082529ca  cmp r7, #0x40
 *   0x082529cc  strb r3, [r4, #1]
 *   0x082529ce  strb.w r8, [r4, #2]
 *   0x082529d2  bne #0x82529fa
 *   0x082529d4  mov r2, r6
 *   0x082529d6  str.w r8, [sp]
 *   0x082529da  mov r3, r8
 *   0x082529dc  movs r1, #9
 *   0x082529de  mov r0, r5
 *   0x082529e0  bl #0x81f9548
 *   0x082529e4  ands r6, r0, #0xff
 *   0x082529e8  beq #0x82529f0
 *   0x082529ea  ldr r1, [pc, #0x258]
 *   0x082529ec  mov r2, r8
 *   0x082529ee  b #0x82528e2
 *   0x082529f0  ldr r1, [pc, #0x254]
 *   0x082529f2  ldr r0, [pc, #0x240]
 *   0x082529f4  mov r2, r6
 *   0x082529f6  bl #0x8309260
 *   0x082529fa  movs r0, #1
 *   0x082529fc  bl #0x8309830
 *   0x08252a00  mov r6, r0
 *   0x08252a02  cbz r0, #0x8252a42
 *   0x08252a04  ldrb r3, [r5, #8]
 *   0x08252a06  strb r3, [r0]
 *   0x08252a08  movs r7, #0
 *   0x08252a0a  movs r2, #1
 *   0x08252a0c  strd r0, r2, [sp]
 *   0x08252a10  strd r7, r7, [sp, #8]
 *   0x08252a14  movs r3, #0x20
 *   0x08252a16  movs r1, #3
 *   0x08252a18  mov r0, r7
 *   0x08252a1a  bl #0x824079c
 *   0x08252a1e  mov r5, r0
 *   0x08252a20  cbz r0, #0x8252a34
 *   0x08252a22  ldr r1, [pc, #0x228]
 *   0x08252a24  ldr r0, [pc, #0x20c]
 *   0x08252a26  mov r2, r7
 *   0x08252a28  bl #0x8309260
 *   0x08252a2c  mov r0, r6
 *   0x08252a2e  bl #0x8309e90
 *   0x08252a32  b #0x825262e
 *   0x08252a34  mov r2, r0
 *   0x08252a36  ldr r1, [pc, #0x218]
 *   0x08252a38  ldr r0, [pc, #0x1f8]
 *   0x08252a3a  bl #0x8309260
 *   0x08252a3e  strb r5, [r4]
 *   0x08252a40  b #0x825262e
 *   0x08252a42  ldr r1, [pc, #0x210]
 *   0x08252a44  mov r2, r0
 *   0x08252a46  b #0x8252732
 *   0x08252a48  movs r3, #1
 *   0x08252a4a  strb r3, [r4]
 *   0x08252a4c  movs r3, #6
 *   0x08252a4e  strb r3, [r4, #1]
 *   0x08252a50  movs r3, #0
 *   0x08252a52  strb r3, [r4, #2]
 *   0x08252a54  ldrsh.w r0, [r5, #8]
 *   0x08252a58  bl #0x8253252
 *   0x08252a5c  cmp r0, #0
 *   0x08252a5e  bne.w #0x825262e
 *   0x08252a62  b #0x825272a
 *   0x08252a64  movs r3, #1
 *   0x08252a66  strb r3, [r4]
 *   0x08252a68  movs r3, #7
 *   0x08252a6a  strb r3, [r4, #1]
 *   0x08252a6c  movs r3, #0
 *   0x08252a6e  strb r3, [r4, #2]
 *   0x08252a70  ldrb r0, [r5, #8]
 *   0x08252a72  subs r0, r0, r3
 *   0x08252a74  it ne
 *   0x08252a76  movs r0, #1
 *   0x08252a78  bl #0x825324c
 *   0x08252a7c  b #0x8252a5c
 *   0x08252a7e  movs r3, #2
 *   0x08252a80  strb r3, [r4]
 *   0x08252a82  movs r3, #8
 *   0x08252a84  strb r3, [r4, #1]
 *   0x08252a86  movs r3, #0
 *   0x08252a88  strb r3, [r4, #2]
 *   0x08252a8a  b #0x825262e
 *   0x08252a8c  ldrb r3, [r5, #8]
 *   0x08252a8e  strb.w r3, [sp, #0x14]
 *   0x08252a92  movs r2, #1
 *   0x08252a94  add r1, sp, #0x14
 *   0x08252a96  movw r0, #0xf319
 *   0x08252a9a  bl #0x81e640c
 *   0x08252a9e  ldrb.w r3, [sp, #0x14]
 *   0x08252aa2  mov r5, r0
 *   0x08252aa4  cbz r0, #0x8252ab6
 *   0x08252aa6  ldr r1, [pc, #0x1b0]
 *   0x08252aa8  str r3, [sp]
 *   0x08252aaa  movs r2, #2
 *   0x08252aac  mov r3, r0
 *   0x08252aae  ldr r0, [pc, #0x184]
 *   0x08252ab0  bl #0x8309260
 *   0x08252ab4  b #0x825262e
 *   0x08252ab6  ldr r1, [pc, #0x1a4]
 *   0x08252ab8  ldr r0, [pc, #0x178]
 *   0x08252aba  movs r2, #1
 *   0x08252abc  bl #0x8309260
 *   0x08252ac0  strd r5, r5, [sp, #8]
 *   0x08252ac4  strd r5, r5, [sp]
 *   0x08252ac8  movs r3, #7
 *   0x08252aca  movs r2, #1
 *   0x08252acc  movs r1, #4
 *   0x08252ace  mov r0, r5
 *   0x08252ad0  bl #0x824079c
 *   0x08252ad4  b #0x825262e
 *   0x08252ad6  movs r3, #0
 *   0x08252ad8  movs r2, #0x10
 *   0x08252ada  ands r7, r7, #0xbf
 *   0x08252ade  strb r2, [r4, #1]
 *   0x08252ae0  strb r3, [r4, #2]
 *   0x08252ae2  strb r3, [r4]
 *   0x08252ae4  bne.w #0x82529bc
 *   0x08252ae8  bl #0x81fe100
 *   0x08252aec  cmp r0, #0
 *   0x08252aee  beq.w #0x82529bc
 *   0x08252af2  strd r7, r7, [sp, #8]
 *   0x08252af6  str r7, [sp, #4]
 *   0x08252af8  ldrb r3, [r5, #8]
 *   0x08252afa  str r3, [sp]
 *   0x08252afc  movs r2, #1
 *   0x08252afe  movs r3, #0x4e
 *   0x08252b00  movs r1, #3
 *   0x08252b02  mov r0, r7
 *   0x08252b04  b #0x8252ad0
 *   0x08252b06  movs r3, #0x13
 *   0x08252b08  strb r3, [r4, #1]
 *   0x08252b0a  cmn.w r5, #8
 *   0x08252b0e  mov.w r3, #0
 *   0x08252b12  strb r3, [r4, #2]
 *   0x08252b14  beq #0x8252b1c
 *   0x08252b16  tst.w r7, #0xbf
 *   0x08252b1a  beq #0x8252b20
 *   0x08252b1c  movs r3, #2
 *   0x08252b1e  b #0x8252782
 *   0x08252b20  ldrb r5, [r5, #8]
 *   0x08252b22  ldr r1, [pc, #0x13c]
 *   0x08252b24  ldr r0, [pc, #0x10c]
 *   0x08252b26  mov r3, r5
 *   0x08252b28  movs r2, #1
 *   0x08252b2a  bl #0x8309260
 *   0x08252b2e  mov r0, r5
 *   0x08252b30  bl #0x8258c98
 *   0x08252b34  b #0x825272a
 *   0x08252b36  mov r0, r4
 *   0x08252b38  bl #0x81f4288
 *   0x08252b3c  b #0x825262c
 *   0x08252b3e  ldrh r3, [r5, #6]
 *   0x08252b40  str r3, [sp]
 *   0x08252b42  ldr r1, [pc, #0x120]
 *   0x08252b44  ldr r0, [pc, #0xec]
 *   0x08252b46  mov r3, r2
 *   0x08252b48  movs r2, #2
 *   0x08252b4a  bl #0x8309260
 *   0x08252b4e  ldrh r3, [r5, #6]
 *   0x08252b50  cmp r3, #0x18
 *   0x08252b52  bhi.w #0x825262c
 *   0x08252b56  adr r2, #4
 *   0x08252b58  ldr.w pc, [r2, r3, lsl #2]
 *   0x08252bc0  bl #0x8256c3e
 *   0x08252bc4  ldr r1, [pc, #0xa0]
 *   0x08252bc6  mov r3, r0
 *   0x08252bc8  movs r2, #1
 *   0x08252bca  mov r7, r0
 *   0x08252bcc  ldr r0, [pc, #0x64]
 *   0x08252bce  bl #0x8309260
 *   0x08252bd2  ldrb r0, [r5]
 *   0x08252bd4  str r6, [sp]
 *   0x08252bd6  movs r3, #4
 *   0x08252bd8  movw r2, #0x2c83
 *   0x08252bdc  movs r1, #0x5b
 *   0x08252bde  lsrs r0, r3
 *   0x08252be0  bl #0x81f424a
 *   0x08252be4  mov r4, r0
 *   0x08252be6  cmp r0, #0
 *   0x08252be8  beq.w #0x825262e
 *   0x08252bec  movs r3, #0
 *   0x08252bee  movs r2, #9
 *   0x08252bf0  strb r2, [r4, #1]
 *   0x08252bf2  strb r3, [r4, #2]
 *   0x08252bf4  strb r3, [r4]
 *   0x08252bf6  strb r7, [r4, #3]
 *   0x08252bf8  b #0x825262e
 *   0x08252bfa  ldrb r0, [r5]
 *   0x08252bfc  str r6, [sp]
 *   0x08252bfe  movs r3, #4
 *   0x08252c00  movw r2, #0x2c83
 *   0x08252c04  movs r1, #0x5b
 *   0x08252c06  lsrs r0, r3
 *   0x08252c08  bl #0x81f424a
 *   0x08252c0c  mov r4, r0
 *   0x08252c0e  cbz r0, #0x8252c7c
 *   0x08252c10  movs r5, #0
 *   0x08252c12  strb r5, [r0, #1]
 *   0x08252c14  strb r5, [r0, #2]
 *   0x08252c16  bl #0x8255b30
 *   0x08252c1a  cmp r0, #0xff
 *   0x08252c1c  mov r3, r0
 *   0x08252c1e  bne #0x8252c70
 *   0x08252c20  ldr r1, [pc, #0x48]
 *   0x08252c22  strb r0, [r4]
 *   0x08252c24  strb r0, [r4, #3]
 *   0x08252c26  movs r2, #1
 *   0x08252c28  ldr r0, [pc, #8]
 *   0x08252c2a  bl #0x8309260
 *   0x08252c2e  b #0x825262e
 *   0x08252c70  ldr r1, [pc, #0x2cc]
 *   0x08252c72  strb r5, [r4]
 *   0x08252c74  strb r0, [r4, #3]
 *   0x08252c76  mov r3, r5
 *   0x08252c78  movs r2, #1
 *   0x08252c7a  b #0x8252c28
 *   0x08252c7c  ldr r1, [pc, #0x2c4]
 *   0x08252c7e  mov r2, r0
 *   0x08252c80  b #0x8252732
 *   0x08252c82  ldrb r0, [r5]
 *   0x08252c84  str r6, [sp]
 *   0x08252c86  movs r3, #0xb
 *   0x08252c88  movw r2, #0x2c83
 *   0x08252c8c  movs r1, #0x5b
 *   0x08252c8e  lsrs r0, r0, #4
 *   0x08252c90  bl #0x81f424a
 *   0x08252c94  mov r4, r0
 *   0x08252c96  cbz r0, #0x8252cd8
 *   0x08252c98  movs r5, #0
 *   0x08252c9a  movs r3, #1
 *   0x08252c9c  strb r3, [r0, #1]
 *   0x08252c9e  strb r5, [r0, #2]
 *   0x08252ca0  bl #0x82497ec
 *   0x08252ca4  strb r5, [r4]
 *   0x08252ca6  ldrh r3, [r0]
 *   0x08252ca8  strh.w r3, [r4, #3]
 *   0x08252cac  ldrh r3, [r0, #2]
 *   0x08252cae  strh.w r3, [r4, #5]
 *   0x08252cb2  ldrh r3, [r0, #4]
 *   0x08252cb4  strh.w r3, [r4, #7]
 *   0x08252cb8  ldrh r3, [r0, #6]
 *   0x08252cba  strh.w r3, [r4, #9]
 *   0x08252cbe  ldrh r2, [r0, #6]
 *   0x08252cc0  ldrh r3, [r0]
 *   0x08252cc2  str r2, [sp, #8]
 *   0x08252cc4  ldrh r2, [r0, #4]
 *   0x08252cc6  str r2, [sp, #4]
 *   0x08252cc8  ldrh r2, [r0, #2]
 *   0x08252cca  str r2, [sp]
 *   0x08252ccc  ldr r1, [pc, #0x278]
 *   0x08252cce  ldr r0, [pc, #0x27c]
 *   0x08252cd0  movs r2, #4
 *   0x08252cd2  bl #0x8309260
 *   0x08252cd6  b #0x825262e
 *   0x08252cd8  ldr r1, [pc, #0x274]
 *   0x08252cda  mov r2, r0
 *   0x08252cdc  b #0x8252732
 *   0x08252cde  ldrb r0, [r5]
 *   0x08252ce0  str r6, [sp]
 *   0x08252ce2  movs r3, #4
 *   0x08252ce4  movw r2, #0x2c83
 *   0x08252ce8  movs r1, #0x5b
 *   0x08252cea  lsrs r0, r3
 *   0x08252cec  bl #0x81f424a
 *   0x08252cf0  mov r4, r0
 *   0x08252cf2  cbz r0, #0x8252d14
 *   0x08252cf4  movs r3, #0
 *   0x08252cf6  movs r5, #2
 *   0x08252cf8  strb r3, [r0, #2]
 *   0x08252cfa  strb r3, [r0]
 *   0x08252cfc  strb r5, [r0, #1]
 *   0x08252cfe  bl #0x824fa40
 *   0x08252d02  subs r0, #1
 *   0x08252d04  it ne
 *   0x08252d06  movs r0, #1
 *   0x08252d08  ldrb r3, [r4]
 *   0x08252d0a  strb r0, [r4, #3]
 *   0x08252d0c  ldr r1, [pc, #0x244]
 *   0x08252d0e  str r0, [sp]
 *   0x08252d10  mov r2, r5
 *   0x08252d12  b #0x8252aae
 *   0x08252d14  ldr r1, [pc, #0x240]
 *   0x08252d16  mov r2, r0
 *   0x08252d18  b #0x8252732
 *   0x08252d1a  ldrb r0, [r5]
 *   0x08252d1c  str r6, [sp]
 *   0x08252d1e  movs r3, #5
 *   0x08252d20  movw r2, #0x2c83
 *   0x08252d24  movs r1, #0x5b
 *   0x08252d26  lsrs r0, r0, #4
 *   0x08252d28  bl #0x81f424a
 *   0x08252d2c  mov r4, r0
 *   0x08252d2e  cmp r0, #0
 *   0x08252d30  beq.w #0x825262e
 *   0x08252d34  movs r3, #0
 *   0x08252d36  movs r2, #6
 *   0x08252d38  strb r3, [r0, #2]
 *   0x08252d3a  strb r3, [r0]
 *   0x08252d3c  strb r2, [r0, #1]
 *   0x08252d3e  bl #0x8253238
 *   0x08252d42  ldrh r3, [r0]
 *   0x08252d44  strh.w r3, [r4, #3]
 *   0x08252d48  b #0x825262e
 *   0x08252d4a  ldrb r0, [r5]
 *   0x08252d4c  str r6, [sp]
 *   0x08252d4e  movs r3, #4
 *   0x08252d50  movw r2, #0x2c83
 *   0x08252d54  movs r1, #0x5b
 *   0x08252d56  lsrs r0, r3
 *   0x08252d58  bl #0x81f424a
 *   0x08252d5c  mov r4, r0
 *   0x08252d5e  cmp r0, #0
 *   0x08252d60  beq.w #0x825262e
 *   0x08252d64  movs r3, #0
 *   0x08252d66  movs r2, #7
 *   0x08252d68  strb r3, [r0, #2]
 *   0x08252d6a  strb r3, [r0]
 *   0x08252d6c  strb r2, [r0, #1]
 *   0x08252d6e  bl #0x8253238
 *   0x08252d72  ldrb r3, [r0, #4]
 *   0x08252d74  strb r3, [r4, #3]
 *   0x08252d76  b #0x825262e
 *   0x08252d78  ldr r1, [pc, #0x1e0]
 *   0x08252d7a  ldr r0, [pc, #0x1d0]
 *   0x08252d7c  movs r2, #0
 *   0x08252d7e  bl #0x8309260
 *   0x08252d82  ldrb r0, [r5]
 *   0x08252d84  str r6, [sp]
 *   0x08252d86  movs r3, #4
 *   0x08252d88  movw r2, #0x2c83
 *   0x08252d8c  movs r1, #0x5b
 *   0x08252d8e  lsrs r0, r3
 *   0x08252d90  bl #0x81f424a
 *   0x08252d94  mov r4, r0
 *   0x08252d96  cbz r0, #0x8252dac
 *   0x08252d98  movs r2, #8
 *   0x08252d9a  movs r3, #0
 *   0x08252d9c  strb r2, [r0, #1]
 *   0x08252d9e  movs r2, #2
 *   0x08252da0  strb r2, [r0]
 *   0x08252da2  ldr r1, [pc, #0x1bc]
 *   0x08252da4  strb r3, [r0, #2]
 *   0x08252da6  strb r3, [r0, #3]
 *   0x08252da8  movs r2, #1
 *   0x08252daa  b #0x8252c28
 *   0x08252dac  mov r2, r0
 *   0x08252dae  ldr r1, [pc, #0x1b4]
 *   0x08252db0  ldr r0, [pc, #0x198]
 *   0x08252db2  bl #0x8309e10
 *   0x08252db6  b #0x825262e
 *   0x08252db8  ldrb r0, [r5]
 *   0x08252dba  str r6, [sp]
 *   0x08252dbc  movs r3, #1
 *   0x08252dbe  movw r2, #0x2c83
 *   0x08252dc2  movs r1, #0x5b
 *   0x08252dc4  lsrs r0, r0, #4
 *   0x08252dc6  bl #0x81f424a
 *   0x08252dca  mov r4, r0
 *   0x08252dcc  cbz r0, #0x8252dd6
 *   0x08252dce  ldrb r3, [r0]
 *   0x08252dd0  ldr r1, [pc, #0x194]
 *   0x08252dd2  movs r2, #1
 *   0x08252dd4  b #0x8252c28
 *   0x08252dd6  ldr r1, [pc, #0x194]
 *   0x08252dd8  mov r2, r0
 *   0x08252dda  b #0x8252732
 *   0x08252ddc  bl #0x824daec
 *   0x08252de0  ldr r1, [pc, #0x18c]
 *   0x08252de2  mov r3, r0
 *   0x08252de4  movs r2, #1
 *   0x08252de6  mov r7, r0
 *   0x08252de8  ldr r0, [pc, #0x160]
 *   0x08252dea  bl #0x8309260
 *   0x08252dee  ldrb r0, [r5]
 *   0x08252df0  str r6, [sp]
 *   0x08252df2  movs r3, #4
 *   0x08252df4  movw r2, #0x2c83
 *   0x08252df8  movs r1, #0x5b
 *   0x08252dfa  lsrs r0, r3
 *   0x08252dfc  bl #0x81f424a
 *   0x08252e00  mov r4, r0
 *   0x08252e02  cmp r0, #0
 *   0x08252e04  beq.w #0x825262e
 *   0x08252e08  movs r3, #0
 *   0x08252e0a  movs r2, #0x10
 *   0x08252e0c  b #0x8252bf0
 *   0x08252e0e  add r0, sp, #0x14
 *   0x08252e10  bl #0x8258d3c
 *   0x08252e14  mov r7, r0
 *   0x08252e16  ldrb r0, [r5]
 *   0x08252e18  str r6, [sp]
 *   0x08252e1a  movs r3, #4
 *   0x08252e1c  movw r2, #0x2c83
 *   0x08252e20  movs r1, #0x5b
 *   0x08252e22  lsrs r0, r3
 *   0x08252e24  bl #0x81f424a
 *   0x08252e28  mov r4, r0
 *   0x08252e2a  cmp r0, #0
 *   0x08252e2c  beq.w #0x825262e
 *   0x08252e30  movs r3, #0x13
 *   0x08252e32  strb r3, [r0, #1]
 *   0x08252e34  movs r3, #0
 *   0x08252e36  strb r3, [r0, #2]
 *   0x08252e38  strb r7, [r0]
 *   0x08252e3a  ldrb.w r3, [sp, #0x14]
 *   0x08252e3e  b #0x8252d74
 *   0x08252e40  ldrb r3, [r5, #8]
 *   0x08252e42  ldr r1, [pc, #0x130]
 *   0x08252e44  ldr r0, [pc, #0x104]
 *   0x08252e46  movs r2, #1
 *   0x08252e48  bl #0x8309260
 *   0x08252e4c  ldrb r3, [r5, #8]
 *   0x08252e4e  cmp r3, #3
 *   0x08252e50  beq #0x8252e80
 *   0x08252e52  bhi #0x8252e96
 *   0x08252e54  cbz r3, #0x8252e9a
 *   0x08252e56  cmp r3, #2
 *   0x08252e58  bne.w #0x825262c
 *   0x08252e5c  bl #0x82e65fc
 *   0x08252e60  movs r0, #0
 *   0x08252e62  mov.w r3, #0x3e8
 *   0x08252e66  strd r0, r3, [sp, #8]
 *   0x08252e6a  strd r0, r0, [sp]
 *   0x08252e6e  movs r3, #0x71
 *   0x08252e70  movs r2, #1
 *   0x08252e72  movs r1, #4
 *   0x08252e74  bl #0x824079c
 *   0x08252e78  ldrb r3, [r5, #8]
 *   0x08252e7a  cmp r3, #2
 *   0x08252e7c  beq.w #0x825262c
 *   0x08252e80  movs r2, #3
 *   0x08252e82  add r1, sp, #0x14
 *   0x08252e84  mvn r0, #0x100
 *   0x08252e88  bl #0x81ff2dc
 *   0x08252e8c  ldr r1, [pc, #0xe8]
 *   0x08252e8e  mov r4, r0
 *   0x08252e90  mov r3, r0
 *   0x08252e92  movs r2, #1
 *   0x08252e94  b #0x8252eae
 *   0x08252e96  cmp r3, #0xff
 *   0x08252e98  b #0x8252e58
 *   0x08252e9a  movs r2, #3
 *   0x08252e9c  add r1, sp, #0x14
 *   0x08252e9e  mvn r0, #0x100
 *   0x08252ea2  bl #0x81ff2dc
 *   0x08252ea6  ldr r1, [pc, #0xd4]
 *   0x08252ea8  mov r4, r0
 *   0x08252eaa  mov r3, r0
 *   0x08252eac  movs r2, #1
 *   0x08252eae  ldr r0, [pc, #0x9c]
 *   0x08252eb0  bl #0x8309260
 *   0x08252eb4  cmp r4, #0
 *   0x08252eb6  beq.w #0x825262c
 *   0x08252eba  add r0, sp, #0x14
 *   0x08252ebc  bl #0x82752d4
 *   0x08252ec0  bl #0x82776ec
 *   0x08252ec4  b.w #0x825262c
 *   0x08252ec8  ldrb r0, [r5]
 *   0x08252eca  str r6, [sp]
 *   0x08252ecc  movs r3, #1
 *   0x08252ece  movs r1, #0x5b
 *   0x08252ed0  lsrs r0, r0, #4
 *   0x08252ed2  bl #0x81f424a
 *   0x08252ed6  mov r4, r0
 *   0x08252ed8  cbz r0, #0x8252f30
 *   0x08252eda  movs r3, #1
 *   0x08252edc  strb r3, [r0]
 *   0x08252ede  bl #0x81fdb00
 *   0x08252ee2  cmp r0, #0x40
 *   0x08252ee4  bne #0x8252f02
 *   0x08252ee6  movs r7, #0
 *   0x08252ee8  mov r2, r6
 *   0x08252eea  str r7, [sp]
 *   0x08252eec  mov r3, r7
 *   0x08252eee  movs r1, #7
 *   0x08252ef0  mov r0, r5
 *   0x08252ef2  bl #0x81f9548
 *   0x08252ef6  ands r6, r0, #0xff
 *   0x08252efa  beq #0x8252f02
 *   0x08252efc  ldr r1, [pc, #0x80]
 *   0x08252efe  mov r2, r7
 *   0x08252f00  b #0x82528e2
 *   0x08252f02  movs r0, #1
 *   0x08252f04  bl #0x8309830
 *   0x08252f08  mov r6, r0
 *   0x08252f0a  cmp r0, #0
 *   0x08252f0c  beq.w #0x825262e
 *   0x08252f10  ldrb r3, [r5, #6]
 *   0x08252f12  strb r3, [r0]
 *   0x08252f14  movs r2, #1
 *   0x08252f16  movs r0, #0
 *   0x08252f18  strd r0, r0, [sp, #8]
 *   0x08252f1c  strd r6, r2, [sp]
 *   0x08252f20  movs r3, #0x20
 *   0x08252f22  movs r1, #3
 *   0x08252f24  bl #0x824079c
 *   0x08252f28  cmp r0, #0
 *   0x08252f2a  beq.w #0x825272a
 *   0x08252f2e  b #0x8252a2c
 *   0x08252f30  ldr r1, [pc, #0x50]
 *   0x08252f32  mov r2, r0
 *   0x08252f34  b.w #0x8252732
 *   0x08252f38  ldr r1, [pc, #0x4c]
 *   0x08252f3a  mov r2, r0
 *   0x08252f3c  b.w #0x8252732
 *   0x08252f8c  ldrb r0, [r5]
 *   0x08252f8e  str r6, [sp]
 *   0x08252f90  movs r3, #1
 *   0x08252f92  movs r1, #0x5b
 *   0x08252f94  lsrs r0, r0, #4
 *   0x08252f96  bl #0x81f424a
 *   0x08252f9a  mov r4, r0
 *   0x08252f9c  cmp r0, #0
 *   0x08252f9e  beq #0x825305c
 *   0x08252fa0  movs r3, #1
 *   0x08252fa2  strb r3, [r0]
 *   0x08252fa4  cmp r5, #0
 *   0x08252fa6  beq.w #0x825262e
 *   0x08252faa  bl #0x81fdb00
 *   0x08252fae  cmp r0, #0x40
 *   0x08252fb0  bne #0x8252fd2
 *   0x08252fb2  ldrh r1, [r5, #2]
 *   0x08252fb4  movs r7, #0
 *   0x08252fb6  adds r1, #4
 *   0x08252fb8  mov r2, r6
 *   0x08252fba  str r7, [sp]
 *   0x08252fbc  mov r3, r7
 *   0x08252fbe  uxth r1, r1
 *   0x08252fc0  mov r0, r5
 *   0x08252fc2  bl #0x81f9548
 *   0x08252fc6  ands r6, r0, #0xff
 *   0x08252fca  beq #0x8252fd2
 *   0x08252fcc  ldr r1, [pc, #0x9c]
 *   0x08252fce  mov r2, r7
 *   0x08252fd0  b #0x82528e2
 *   0x08252fd2  ldrh r6, [r5, #2]
 *   0x08252fd4  subs r6, #2
 *   0x08252fd6  uxth r6, r6
 *   0x08252fd8  movs r2, #8
 *   0x08252fda  movs r1, #0
 *   0x08252fdc  add r0, sp, #0x14
 *   0x08252fde  bl #0x82665c0
 *   0x08252fe2  cmp r6, #3
 *   0x08252fe4  bls.w #0x825262e
 *   0x08252fe8  ldrh r2, [r5, #6]
 *   0x08252fea  strh.w r2, [sp, #0x14]
 *   0x08252fee  uxth r3, r2
 *   0x08252ff0  ldrh r2, [r5, #8]
 *   0x08252ff2  strh.w r2, [sp, #0x16]
 *   0x08252ff6  cmp r6, #7
 *   0x08252ff8  uxth r1, r2
 *   0x08252ffa  bls #0x8253014
 *   0x08252ffc  ldrb r0, [r5, #0xb]
 *   0x08252ffe  ldrb r2, [r5, #0xa]
 *   0x08253000  orr.w r2, r2, r0, lsl #8
 *   0x08253004  strh.w r2, [sp, #0x18]
 *   0x08253008  ldrb r2, [r5, #0xc]
 *   0x0825300a  ldrb r0, [r5, #0xd]
 *   0x0825300c  orr.w r2, r2, r0, lsl #8
 *   0x08253010  strh.w r2, [sp, #0x1a]
 *   0x08253014  ldrh.w r2, [sp, #0x1a]
 *   0x08253018  str r2, [sp, #8]
 *   0x0825301a  ldrh.w r2, [sp, #0x18]
 *   0x0825301e  ldr r0, [pc, #0x50]
 *   0x08253020  str.w r8, [sp, #0xc]
 *   0x08253024  strd r1, r2, [sp]
 *   0x08253028  ldr r1, [pc, #0x48]
 *   0x0825302a  movs r2, #5
 *   0x0825302c  bl #0x8309260
 *   0x08253030  ldrh r3, [r5, #6]
 *   0x08253032  cbz r3, #0x825303c
 *   0x08253034  ldrh r3, [r5, #8]
 *   0x08253036  cmp r3, #0
 *   0x08253038  beq.w #0x825262e
 *   0x0825303c  ldrh.w r3, [sp, #0x18]
 *   0x08253040  cbz r3, #0x825304c
 *   0x08253042  ldrh.w r3, [sp, #0x1a]
 *   0x08253046  cmp r3, #0
 *   0x08253048  beq.w #0x825262e
 *   0x0825304c  add r0, sp, #0x14
 *   0x0825304e  bl #0x82497f4
 *   0x08253052  mov r5, r0
 *   0x08253054  cmp r0, #0
 *   0x08253056  bne.w #0x825262e
 *   0x0825305a  b #0x82529ac
 *   0x0825305c  ldr r1, [pc, #0x18]
 *   0x0825305e  mov r2, r0
 *   0x08253060  b.w #0x8252732
 *   0x08253064  ldr r1, [pc, #0x14]
 *   0x08253066  mov r2, r0
 *   0x08253068  b.w #0x8252732
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081e640c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081f424a(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081f4288(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081f9548(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fdb00(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fe100(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081ff2dc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08221b84(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0824079c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082497ec(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082497f4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082498a8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0824daec(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0824fa40(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08253238(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0825324c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08253252(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082536ec(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08255ab0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08255b30(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08256ac0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08256c04(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08256c3e(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08256c58(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08258c98(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08258d3c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082665c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082752d4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082776ec(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082e65fc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309830(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309e10(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309e90(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t func_08252600(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    for (volatile uint8_t *_p = _frame; _p < _frame + 1024; _p++) *_p = 0;
    (void)_frame; (void)lr_;
    goto L08252600;
L08252600:
    *(uint32_t *)(_frame + 992) = r4;
    *(uint32_t *)(_frame + 996) = r5;
    *(uint32_t *)(_frame + 1000) = r6;
    *(uint32_t *)(_frame + 1004) = r7;
    *(uint32_t *)(_frame + 1008) = r8;
    *(uint32_t *)(_frame + 1012) = r9;
    *(uint32_t *)(_frame + 1016) = r10;
    *(uint32_t *)(_frame + 1020) = lr_;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0 + 4));
    *(volatile uint32_t *)((_frame + 952)) = (uint32_t)r3;
    r5 = r0;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 1));
    r0 = 0x08339008u;
    r8 = r1;
    r6 = r2;
    r1 = 0x060AD009u;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = ext_08221b84(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 1));
    { int64_t _d = (int64_t)(r3) - (0x0000005Au);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x0000005Au)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = r0;
    if (fZ) goto L08252636;
L08252628:
    { int64_t _d = (int64_t)(r3) - (0x0000005Cu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x0000005Cu)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08252636;
L0825262c:
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0825262e:
    r0 = r4;
    r4 = *(uint32_t *)(_frame + 992);
    r5 = *(uint32_t *)(_frame + 996);
    r6 = *(uint32_t *)(_frame + 1000);
    r7 = *(uint32_t *)(_frame + 1004);
    r8 = *(uint32_t *)(_frame + 1008);
    r9 = *(uint32_t *)(_frame + 1012);
    r10 = *(uint32_t *)(_frame + 1016);
    return r0;
L08252636:
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    r3 = 0x2C85u;
    { int64_t _d = (int64_t)(r2) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r3)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L0825262c;
L08252640:
    { int64_t _d = (int64_t)(r2) - (0x00002C80u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00002C80u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fC) goto L082526a6;
L08252646:
    r3 = 0x2C16u;
    { int64_t _d = (int64_t)(r2) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r3)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L082526cc;
L0825264e:
    r1 = 0x2C14u;
    { int64_t _d = (int64_t)(r2) - (r1);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r1)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L0825262c;
L08252656:
    r1 = 0x2C15u;
    { int64_t _d = (int64_t)(r2) - (r1);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r1)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08252f8c;
L08252660:
    { int64_t _d = (int64_t)(r2) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r3)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0825262c;
L08252664:
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5));
    *(volatile uint32_t *)((_frame + 952)) = (uint32_t)r6;
    r3 = 0x00000009u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x0000005Bu;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = sh_lsr(r0, 0x00000004u);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r0 = ext_081f424a(r0, r1, r2, r3);
    r4 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08253064;
L0825267a:
    r0 = ext_082497ec(r0, r1, r2, r3);
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4)) = (uint8_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 1)) = (uint16_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0 + 2));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 3)) = (uint16_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0 + 4));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 5)) = (uint16_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0 + 6));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 7)) = (uint16_t)r3;
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0 + 2));
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0));
    r1 = 0x060ADEC8u;
    *(volatile uint32_t *)((_frame + 952)) = (uint32_t)r2;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08252aae;
L082526a6:
    r3 = r2 - 0x00002C80u;
    { int64_t _d = (int64_t)(r3) - (0x00000005u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000005u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L0825262c;
L082526ae:
    r1 = 0x082526b4u;
    switch (r3) {
    case 0: goto L08252710;
    case 1: goto L0825273a;
    case 2: goto L082527f2;
    case 3: goto L08252b3e;
    case 4: goto L0825262c;
    case 5: goto L082527ba;
    default: return r0; }
L082526cc:
    r3 = r2 - 0x00002C00u;
    { int64_t _d = (int64_t)(r3) - (0x00000017u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000017u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L0825262c;
L082526d6:
    r3 = 0x2C17u;
    { int64_t _d = (int64_t)(r2) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r3)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08252ec8;
L082526e0:
    r3 = 0x2C18u;
    { int64_t _d = (int64_t)(r2) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r3)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0825262c;
L082526e8:
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5));
    *(volatile uint32_t *)((_frame + 952)) = (uint32_t)r6;
    r3 = 0x00000002u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x0000005Bu;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = sh_lsr(r0, 0x00000004u);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r0 = ext_081f424a(r0, r1, r2, r3);
    r4 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08252f38;
L082526fe:
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0)) = (uint8_t)r3;
    r0 = ext_0824fa40(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r0 = 0x00000001u;
    }
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1)) = (uint8_t)r0;
    goto L0825262e;
L08252710:
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5));
    *(volatile uint32_t *)((_frame + 952)) = (uint32_t)r6;
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x00002C80u;
    r1 = 0x0000005Bu;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = sh_lsr(r0, 0x00000004u);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r0 = ext_081f424a(r0, r1, r2, r3);
    r4 = r0;
    if (r0 == 0) goto L0825272e;
L08252726:
    r0 = ext_082536ec(r0, r1, r2, r3);
L0825272a:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4)) = (uint8_t)r0;
    goto L0825262e;
L0825272e:
    r1 = 0x060AD05Eu;
    r2 = r0;
L08252732:
    r0 = 0x08339008u;
    r0 = ext_08309260(r0, r1, r2, r3);
    goto L0825262e;
L0825273a:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 2));
    { int64_t _d = (int64_t)(r3) - (0x00000006u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000006u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0825274c;
L08252740:
    r1 = 0x060AD0ACu;
    r0 = 0x08339008u;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309e10(r0, r1, r2, r3);
    goto L0825262c;
L0825274c:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 9));
    *(volatile uint32_t *)((_frame + 956)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 8));
    *(volatile uint32_t *)((_frame + 952)) = (uint32_t)r3;
    r2 = 0x00000003u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 6));
    r1 = 0x060AD0F3u;
    r0 = 0x08339008u;
    r0 = ext_08309260(r0, r1, r2, r3);
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 6));
    { int64_t _d = (int64_t)(r2) - (0x000000FFu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x000000FFu)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08252786;
L08252766:
    r0 = ext_08256c04(r0, r1, r2, r3);
L0825276a:
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5));
    *(volatile uint32_t *)((_frame + 952)) = (uint32_t)r6;
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x2C81u;
    r1 = 0x0000005Bu;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = sh_lsr(r0, 0x00000004u);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r0 = ext_081f424a(r0, r1, r2, r3);
    r4 = r0;
    if (r0 == 0) goto L082527b4;
L08252780:
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L08252782:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4)) = (uint8_t)r3;
    goto L0825262e;
L08252786:
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 976)) = r3;
    *(volatile uint32_t *)((uint8_t *)((_frame + 976)) + 4) = r3;
    *(volatile uint32_t *)((_frame + 984)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 8));
    *(volatile uint32_t *)((_frame + 972)) = (uint32_t)r2;
    if (r3 == 0) goto L0825279a;
L08252794:
    r3 = 0x00000004u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)((_frame + 976)) = (uint16_t)r3;
L0825279a:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 9));
    if (r3 == 0) goto L082527aa;
L0825279e:
    r3 = *(volatile uint16_t *)((_frame + 976));
    r3 = (r3 | 0x00000020u);
    *(volatile uint16_t *)((_frame + 976)) = (uint16_t)r3;
L082527aa:
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 952) + 0x00000014u;
    r0 = ext_08256ac0(r0, r1, r2, r3);
    goto L0825276a;
L082527b4:
    r1 = 0x060AD140u;
    r2 = r0;
    goto L08252732;
L082527ba:
    r7 = 0x00000000u;
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 960)) = r7;
    *(volatile uint32_t *)((uint8_t *)((_frame + 960)) + 4) = r7;
    *(volatile uint32_t *)((_frame + 956)) = (uint32_t)r7;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 6));
    *(volatile uint32_t *)((_frame + 952)) = (uint32_t)r3;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = 0x00000030u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000003u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r7;
    r0 = ext_0824079c(r0, r1, r2, r3);
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5));
    *(volatile uint32_t *)((_frame + 952)) = (uint32_t)r6;
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x2C85u;
    r1 = 0x0000005Bu;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = sh_lsr(r0, 0x00000004u);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r0 = ext_081f424a(r0, r1, r2, r3);
    r4 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0825262e;
L082527ee:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0)) = (uint8_t)r7;
    goto L0825262e;
L082527f2:
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5));
    *(volatile uint32_t *)((_frame + 952)) = (uint32_t)r6;
    r3 = 0x00000003u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x2C82u;
    r1 = 0x0000005Bu;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = sh_lsr(r0, 0x00000004u);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r0 = ext_081f424a(r0, r1, r2, r3);
    r4 = r0;
    if (r0 != 0) goto L0825280e;
L08252808:
    r1 = 0x060AD18Eu;
    r2 = r0;
    goto L08252732;
L0825280e:
    r9 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 2));
    r1 = 0x060AD1DCu;
    r0 = 0x08339008u;
    r9 = r9 - 0x00000004u;
    r9 = r9 & 0xFFFFu;
    *(volatile uint32_t *)((_frame + 956)) = (uint32_t)r9;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 6));
    *(volatile uint32_t *)((_frame + 952)) = (uint32_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    r2 = 0x00000003u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 6));
    { int64_t _d = (int64_t)(r3) - (0x00000013u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000013u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L08252b36;
L08252836:
    switch (r3) {
    case 0: goto L08252886;
    case 1: goto L082528b2;
    case 2: goto L082529c0;
    case 3: goto L08252b36;
    case 4: goto L08252b36;
    case 5: goto L08252b36;
    case 6: goto L08252a48;
    case 7: goto L08252a64;
    case 8: goto L08252a7e;
    case 9: goto L08252862;
    case 10: goto L08252a8c;
    case 11: goto L08252b36;
    case 12: goto L08252b36;
    case 13: goto L08252b36;
    case 14: goto L08252b36;
    case 15: goto L08252b36;
    case 16: goto L08252ad6;
    case 17: goto L08252b36;
    case 18: goto L08252b36;
    case 19: goto L08252b06;
    default: return r0; }
L08252862:
    r1 = 0x060AD255u;
    r0 = 0x08339008u;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 8));
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 8));
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08256c58(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0825262e;
L0825287c:
    r3 = 0x00000009u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4)) = (uint8_t)r0;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1)) = (uint8_t)r3;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 2)) = (uint8_t)r0;
    goto L0825262e;
L08252886:
    r7 = (r7 & 0x000000BFu);
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0825262e;
L0825288e:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 8));
    r1 = 0x060AD2A1u;
    r0 = 0x08339008u;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 8));
    r1 = r7;
    r0 = ext_08255ab0(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000001u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* itet: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r3 = 0x00000001u;
    }
    if (fZ) {
        *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4)) = (uint8_t)r7;
    }
    if (!fZ) {
        *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4)) = (uint8_t)r3;
    }
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1)) = (uint8_t)r7;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 2)) = (uint8_t)r7;
    goto L0825262e;
L082528b2:
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r10 = 0x00000000u;
    { int64_t _d = (int64_t)(r7) - (0x00000040u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000040u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4)) = (uint8_t)r3;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1)) = (uint8_t)r3;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 2)) = (uint8_t)r10;
    if (!fZ) goto L08252926;
L082528c4:
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 2));
    *(volatile uint32_t *)((_frame + 952)) = (uint32_t)r10;
    { uint64_t _s = (uint64_t)(r1) + (0x00000004u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r1) ^ _res) & ((0x00000004u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    r2 = r6;
    r3 = r10;
    r1 = r1 & 0xFFFFu;
    r0 = r5;
    r0 = ext_081f9548(r0, r1, r2, r3);
    r6 = (r0 & 0x000000FFu);
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0825291c;
L082528de:
    r1 = 0x060AD2E8u;
    r2 = r10;
L082528e2:
    r0 = 0x08339008u;
    r0 = ext_08309260(r0, r1, r2, r3);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4)) = (uint8_t)r6;
    goto L0825262e;
L0825291c:
    r1 = 0x060AD340u;
    r0 = 0x08339008u;
    r2 = r6;
    r0 = ext_08309260(r0, r1, r2, r3);
L08252926:
    r2 = 0x00000008u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 952) + 0x00000014u;
    r0 = ext_082665c0(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r9) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r9) ^ (0x00000003u)) & ((r9) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* itttt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((fC && !fZ)) {
        r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 8));
    }
    if ((fC && !fZ)) {
        *(volatile uint16_t *)((_frame + 972)) = (uint16_t)r3;
    }
    if ((fC && !fZ)) {
        r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 10));
    }
    if ((fC && !fZ)) {
        *(volatile uint16_t *)((_frame + 974)) = (uint16_t)r3;
    }
    { int64_t _d = (int64_t)(r9) - (0x00000007u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r9) ^ (0x00000007u)) & ((r9) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* itttt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((fC && !fZ)) {
        r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 12));
    }
    if ((fC && !fZ)) {
        *(volatile uint16_t *)((_frame + 976)) = (uint16_t)r3;
    }
    if ((fC && !fZ)) {
        r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 14));
    }
    if ((fC && !fZ)) {
        *(volatile uint16_t *)((_frame + 978)) = (uint16_t)r3;
    }
    r3 = *(volatile uint16_t *)((_frame + 978));
    *(volatile uint32_t *)((_frame + 960)) = (uint32_t)r3;
    r3 = *(volatile uint16_t *)((_frame + 976));
    *(volatile uint32_t *)((_frame + 956)) = (uint32_t)r3;
    r3 = *(volatile uint16_t *)((_frame + 974));
    *(volatile uint32_t *)((_frame + 952)) = (uint32_t)r3;
    r1 = 0x060AD399u;
    r3 = *(volatile uint16_t *)((_frame + 972));
    r0 = 0x08339008u;
    *(volatile uint32_t *)((_frame + 964)) = (uint32_t)r8;
    r2 = 0x00000005u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r3 = *(volatile uint16_t *)((_frame + 972));
    if (r3 == 0) goto L08252988;
L0825297e:
    r3 = *(volatile uint16_t *)((_frame + 974));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0825262e;
L08252988:
    r3 = *(volatile uint16_t *)((_frame + 976));
    if (r3 == 0) goto L08252998;
L0825298e:
    r3 = *(volatile uint16_t *)((_frame + 978));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0825262e;
L08252998:
    r0 = (uint32_t)(uintptr_t)(_frame + 952) + 0x00000014u;
    r0 = ext_082497f4(r0, r1, r2, r3);
    r5 = r0;
    if (r0 != 0) goto L082529b2;
L082529a2:
    r2 = r0;
    r1 = 0x060AD403u;
    r0 = 0x08339008u;
    r0 = ext_08309260(r0, r1, r2, r3);
L082529ac:
    r0 = ext_082498a8(r0, r1, r2, r3);
    goto L08252a3e;
L082529b2:
    r1 = 0x060AD44Cu;
    r0 = 0x08339008u;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
L082529bc:
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08252782;
L082529c0:
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4)) = (uint8_t)r3;
    r8 = 0x00000000u;
    r3 = 0x00000002u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { int64_t _d = (int64_t)(r7) - (0x00000040u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000040u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1)) = (uint8_t)r3;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 2)) = (uint8_t)r8;
    if (!fZ) goto L082529fa;
L082529d4:
    r2 = r6;
    *(volatile uint32_t *)((_frame + 952)) = (uint32_t)r8;
    r3 = r8;
    r1 = 0x00000009u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r5;
    r0 = ext_081f9548(r0, r1, r2, r3);
    r6 = (r0 & 0x000000FFu);
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082529f0;
L082529ea:
    r1 = 0x060AD492u;
    r2 = r8;
    goto L082528e2;
L082529f0:
    r1 = 0x060AD4EBu;
    r0 = 0x08339008u;
    r2 = r6;
    r0 = ext_08309260(r0, r1, r2, r3);
L082529fa:
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309830(r0, r1, r2, r3);
    r6 = r0;
    if (r0 == 0) goto L08252a42;
L08252a04:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 8));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0)) = (uint8_t)r3;
    r7 = 0x00000000u;
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 952)) = r0;
    *(volatile uint32_t *)((uint8_t *)((_frame + 952)) + 4) = r2;
    *(volatile uint32_t *)((_frame + 960)) = r7;
    *(volatile uint32_t *)((uint8_t *)((_frame + 960)) + 4) = r7;
    r3 = 0x00000020u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000003u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r7;
    r0 = ext_0824079c(r0, r1, r2, r3);
    r5 = r0;
    if (r0 == 0) goto L08252a34;
L08252a22:
    r1 = 0x060AD545u;
    r0 = 0x08339008u;
    r2 = r7;
    r0 = ext_08309260(r0, r1, r2, r3);
L08252a2c:
    r0 = r6;
    r0 = ext_08309e90(r0, r1, r2, r3);
    goto L0825262e;
L08252a34:
    r2 = r0;
    r1 = 0x060AD59Du;
    r0 = 0x08339008u;
    r0 = ext_08309260(r0, r1, r2, r3);
L08252a3e:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4)) = (uint8_t)r5;
    goto L0825262e;
L08252a42:
    r1 = 0x060AD5F8u;
    r2 = r0;
    goto L08252732;
L08252a48:
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4)) = (uint8_t)r3;
    r3 = 0x00000006u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1)) = (uint8_t)r3;
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 2)) = (uint8_t)r3;
    r0 = (uint32_t)(int32_t)(*(volatile int16_t *)(((uint8_t *)(uintptr_t)r5 + 8)));
    r0 = ext_08253252(r0, r1, r2, r3);
L08252a5c:
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0825262e;
L08252a62:
    goto L0825272a;
L08252a64:
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4)) = (uint8_t)r3;
    r3 = 0x00000007u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1)) = (uint8_t)r3;
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 2)) = (uint8_t)r3;
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 8));
    { int64_t _d = (int64_t)(r0) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (r3)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r0 = 0x00000001u;
    }
    r0 = ext_0825324c(r0, r1, r2, r3);
    goto L08252a5c;
L08252a7e:
    r3 = 0x00000002u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4)) = (uint8_t)r3;
    r3 = 0x00000008u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1)) = (uint8_t)r3;
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 2)) = (uint8_t)r3;
    goto L0825262e;
L08252a8c:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 8));
    *(volatile uint8_t *)((_frame + 972)) = (uint8_t)r3;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (uint32_t)(uintptr_t)(_frame + 952) + 0x00000014u;
    r0 = 0xF319u;
    r0 = ext_081e640c(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)((_frame + 972));
    r5 = r0;
    if (r0 == 0) goto L08252ab6;
L08252aa6:
    r1 = 0x060AD659u;
    *(volatile uint32_t *)((_frame + 952)) = (uint32_t)r3;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r0;
L08252aae:
    r0 = 0x08339008u;
    r0 = ext_08309260(r0, r1, r2, r3);
    goto L0825262e;
L08252ab6:
    r1 = 0x060AD6ADu;
    r0 = 0x08339008u;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    *(volatile uint32_t *)((_frame + 960)) = r5;
    *(volatile uint32_t *)((uint8_t *)((_frame + 960)) + 4) = r5;
    *(volatile uint32_t *)((_frame + 952)) = r5;
    *(volatile uint32_t *)((uint8_t *)((_frame + 952)) + 4) = r5;
    r3 = 0x00000007u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000004u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r5;
L08252ad0:
    r0 = ext_0824079c(r0, r1, r2, r3);
    goto L0825262e;
L08252ad6:
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x00000010u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = (r7 & 0x000000BFu);
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1)) = (uint8_t)r2;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 2)) = (uint8_t)r3;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4)) = (uint8_t)r3;
    if (!fZ) goto L082529bc;
L08252ae8:
    r0 = ext_081fe100(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082529bc;
L08252af2:
    *(volatile uint32_t *)((_frame + 960)) = r7;
    *(volatile uint32_t *)((uint8_t *)((_frame + 960)) + 4) = r7;
    *(volatile uint32_t *)((_frame + 956)) = (uint32_t)r7;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 8));
    *(volatile uint32_t *)((_frame + 952)) = (uint32_t)r3;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = 0x0000004Eu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000003u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r7;
    goto L08252ad0;
L08252b06:
    r3 = 0x00000013u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1)) = (uint8_t)r3;
    { uint64_t _s = (uint64_t)(r5) + (0x00000008u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000008u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = 0x00000000u;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 2)) = (uint8_t)r3;
    if (fZ) goto L08252b1c;
L08252b16:
    _res = (r7 & 0x000000BFu);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08252b20;
L08252b1c:
    r3 = 0x00000002u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08252782;
L08252b20:
    r5 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 8));
    r1 = 0x060AD6F0u;
    r0 = 0x08339008u;
    r3 = r5;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = r5;
    r0 = ext_08258c98(r0, r1, r2, r3);
    goto L0825272a;
L08252b36:
    r0 = r4;
    r0 = ext_081f4288(r0, r1, r2, r3);
    goto L0825262c;
L08252b3e:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 6));
    *(volatile uint32_t *)((_frame + 952)) = (uint32_t)r3;
    r1 = 0x060AD73Bu;
    r0 = 0x08339008u;
    r3 = r2;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 6));
    { int64_t _d = (int64_t)(r3) - (0x00000018u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000018u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L0825262c;
L08252b56:
    r2 = 0x08252b5cu;
    switch (r3) {
    case 0: goto L08252bfa;
    case 1: goto L08252c82;
    case 2: goto L08252cde;
    case 3: goto L0825262c;
    case 4: goto L0825262c;
    case 5: goto L0825262c;
    case 6: goto L08252d1a;
    case 7: goto L08252d4a;
    case 8: goto L08252d78;
    case 9: goto L08252bc0;
    case 10: goto L08252db8;
    case 11: goto L0825262c;
    case 12: goto L0825262c;
    case 13: goto L0825262c;
    case 14: goto L0825262c;
    case 15: goto L0825262c;
    case 16: goto L08252ddc;
    case 17: goto L0825262c;
    case 18: goto L0825262c;
    case 19: goto L08252e0e;
    case 20: goto L0825262c;
    case 21: goto L0825262c;
    case 22: goto L0825262c;
    case 23: goto L0825262c;
    case 24: goto L08252e40;
    default: return r0; }
L08252bc0:
    r0 = ext_08256c3e(r0, r1, r2, r3);
    r1 = 0x060AD7A7u;
    r3 = r0;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = r0;
    r0 = 0x08339008u;
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5));
    *(volatile uint32_t *)((_frame + 952)) = (uint32_t)r6;
    r3 = 0x00000004u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x2C83u;
    r1 = 0x0000005Bu;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = sh_lsr(r0, r3);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r0 = ext_081f424a(r0, r1, r2, r3);
    r4 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0825262e;
L08252bec:
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x00000009u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L08252bf0:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1)) = (uint8_t)r2;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 2)) = (uint8_t)r3;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4)) = (uint8_t)r3;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 3)) = (uint8_t)r7;
    goto L0825262e;
L08252bfa:
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5));
    *(volatile uint32_t *)((_frame + 952)) = (uint32_t)r6;
    r3 = 0x00000004u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x2C83u;
    r1 = 0x0000005Bu;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = sh_lsr(r0, r3);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r0 = ext_081f424a(r0, r1, r2, r3);
    r4 = r0;
    if (r0 == 0) goto L08252c7c;
L08252c10:
    r5 = 0x00000000u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 1)) = (uint8_t)r5;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 2)) = (uint8_t)r5;
    r0 = ext_08255b30(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x000000FFu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x000000FFu)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r0;
    if (!fZ) goto L08252c70;
L08252c20:
    r1 = 0x060AD7F3u;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4)) = (uint8_t)r0;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 3)) = (uint8_t)r0;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L08252c28:
    r0 = 0x08339008u;
    r0 = ext_08309260(r0, r1, r2, r3);
    goto L0825262e;
L08252c70:
    r1 = 0x060AD83Au;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4)) = (uint8_t)r5;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 3)) = (uint8_t)r0;
    r3 = r5;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08252c28;
L08252c7c:
    r1 = 0x060AD881u;
    r2 = r0;
    goto L08252732;
L08252c82:
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5));
    *(volatile uint32_t *)((_frame + 952)) = (uint32_t)r6;
    r3 = 0x0000000Bu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x2C83u;
    r1 = 0x0000005Bu;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = sh_lsr(r0, 0x00000004u);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r0 = ext_081f424a(r0, r1, r2, r3);
    r4 = r0;
    if (r0 == 0) goto L08252cd8;
L08252c98:
    r5 = 0x00000000u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 1)) = (uint8_t)r3;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 2)) = (uint8_t)r5;
    r0 = ext_082497ec(r0, r1, r2, r3);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4)) = (uint8_t)r5;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 3)) = (uint16_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0 + 2));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 5)) = (uint16_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0 + 4));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 7)) = (uint16_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0 + 6));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 9)) = (uint16_t)r3;
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0 + 6));
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0));
    *(volatile uint32_t *)((_frame + 960)) = (uint32_t)r2;
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0 + 4));
    *(volatile uint32_t *)((_frame + 956)) = (uint32_t)r2;
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0 + 2));
    *(volatile uint32_t *)((_frame + 952)) = (uint32_t)r2;
    r1 = 0x060AD8D1u;
    r0 = 0x08339008u;
    r2 = 0x00000004u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    goto L0825262e;
L08252cd8:
    r1 = 0x060AD933u;
    r2 = r0;
    goto L08252732;
L08252cde:
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5));
    *(volatile uint32_t *)((_frame + 952)) = (uint32_t)r6;
    r3 = 0x00000004u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x2C83u;
    r1 = 0x0000005Bu;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = sh_lsr(r0, r3);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r0 = ext_081f424a(r0, r1, r2, r3);
    r4 = r0;
    if (r0 == 0) goto L08252d14;
L08252cf4:
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = 0x00000002u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 2)) = (uint8_t)r3;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0)) = (uint8_t)r3;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 1)) = (uint8_t)r5;
    r0 = ext_0824fa40(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000001u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r0 = 0x00000001u;
    }
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 3)) = (uint8_t)r0;
    r1 = 0x060AD97Fu;
    *(volatile uint32_t *)((_frame + 952)) = (uint32_t)r0;
    r2 = r5;
    goto L08252aae;
L08252d14:
    r1 = 0x060AD9D3u;
    r2 = r0;
    goto L08252732;
L08252d1a:
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5));
    *(volatile uint32_t *)((_frame + 952)) = (uint32_t)r6;
    r3 = 0x00000005u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x2C83u;
    r1 = 0x0000005Bu;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = sh_lsr(r0, 0x00000004u);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r0 = ext_081f424a(r0, r1, r2, r3);
    r4 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0825262e;
L08252d34:
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 2)) = (uint8_t)r3;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0)) = (uint8_t)r3;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 1)) = (uint8_t)r2;
    r0 = ext_08253238(r0, r1, r2, r3);
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 3)) = (uint16_t)r3;
    goto L0825262e;
L08252d4a:
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5));
    *(volatile uint32_t *)((_frame + 952)) = (uint32_t)r6;
    r3 = 0x00000004u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x2C83u;
    r1 = 0x0000005Bu;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = sh_lsr(r0, r3);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r0 = ext_081f424a(r0, r1, r2, r3);
    r4 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0825262e;
L08252d64:
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x00000007u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 2)) = (uint8_t)r3;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0)) = (uint8_t)r3;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 1)) = (uint8_t)r2;
    r0 = ext_08253238(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 4));
L08252d74:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 3)) = (uint8_t)r3;
    goto L0825262e;
L08252d78:
    r1 = 0x060ADA23u;
    r0 = 0x08339008u;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5));
    *(volatile uint32_t *)((_frame + 952)) = (uint32_t)r6;
    r3 = 0x00000004u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x2C83u;
    r1 = 0x0000005Bu;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = sh_lsr(r0, r3);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r0 = ext_081f424a(r0, r1, r2, r3);
    r4 = r0;
    if (r0 == 0) goto L08252dac;
L08252d98:
    r2 = 0x00000008u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 1)) = (uint8_t)r2;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0)) = (uint8_t)r2;
    r1 = 0x060ADA67u;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 2)) = (uint8_t)r3;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 3)) = (uint8_t)r3;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08252c28;
L08252dac:
    r2 = r0;
    r1 = 0x060ADAB6u;
    r0 = 0x08339008u;
    r0 = ext_08309e10(r0, r1, r2, r3);
    goto L0825262e;
L08252db8:
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5));
    *(volatile uint32_t *)((_frame + 952)) = (uint32_t)r6;
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x2C83u;
    r1 = 0x0000005Bu;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = sh_lsr(r0, 0x00000004u);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r0 = ext_081f424a(r0, r1, r2, r3);
    r4 = r0;
    if (r0 == 0) goto L08252dd6;
L08252dce:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0));
    r1 = 0x060ADB02u;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08252c28;
L08252dd6:
    r1 = 0x060ADB45u;
    r2 = r0;
    goto L08252732;
L08252ddc:
    r0 = ext_0824daec(r0, r1, r2, r3);
    r1 = 0x060ADB9Cu;
    r3 = r0;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = r0;
    r0 = 0x08339008u;
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5));
    *(volatile uint32_t *)((_frame + 952)) = (uint32_t)r6;
    r3 = 0x00000004u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x2C83u;
    r1 = 0x0000005Bu;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = sh_lsr(r0, r3);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r0 = ext_081f424a(r0, r1, r2, r3);
    r4 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0825262e;
L08252e08:
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x00000010u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08252bf0;
L08252e0e:
    r0 = (uint32_t)(uintptr_t)(_frame + 952) + 0x00000014u;
    r0 = ext_08258d3c(r0, r1, r2, r3);
    r7 = r0;
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5));
    *(volatile uint32_t *)((_frame + 952)) = (uint32_t)r6;
    r3 = 0x00000004u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x2C83u;
    r1 = 0x0000005Bu;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = sh_lsr(r0, r3);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r0 = ext_081f424a(r0, r1, r2, r3);
    r4 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0825262e;
L08252e30:
    r3 = 0x00000013u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 1)) = (uint8_t)r3;
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 2)) = (uint8_t)r3;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0)) = (uint8_t)r7;
    r3 = *(volatile uint8_t *)((_frame + 972));
    goto L08252d74;
L08252e40:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 8));
    r1 = 0x060ADBE8u;
    r0 = 0x08339008u;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 8));
    { int64_t _d = (int64_t)(r3) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000003u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08252e80;
L08252e52:
    if ((fC && !fZ)) goto L08252e96;
L08252e54:
    if (r3 == 0) goto L08252e9a;
L08252e56:
    { int64_t _d = (int64_t)(r3) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000002u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
L08252e58:
    if (!fZ) goto L0825262c;
L08252e5c:
    r0 = ext_082e65fc(r0, r1, r2, r3);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = 0x000003E8u;
    *(volatile uint32_t *)((_frame + 960)) = r0;
    *(volatile uint32_t *)((uint8_t *)((_frame + 960)) + 4) = r3;
    *(volatile uint32_t *)((_frame + 952)) = r0;
    *(volatile uint32_t *)((uint8_t *)((_frame + 952)) + 4) = r0;
    r3 = 0x00000071u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000004u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0824079c(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 8));
    { int64_t _d = (int64_t)(r3) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000002u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0825262c;
L08252e80:
    r2 = 0x00000003u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (uint32_t)(uintptr_t)(_frame + 952) + 0x00000014u;
    r0 = ~0x00000100u;
    r0 = ext_081ff2dc(r0, r1, r2, r3);
    r1 = 0x060ADC86u;
    r4 = r0;
    r3 = r0;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08252eae;
L08252e96:
    { int64_t _d = (int64_t)(r3) - (0x000000FFu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x000000FFu)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08252e58;
L08252e9a:
    r2 = 0x00000003u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (uint32_t)(uintptr_t)(_frame + 952) + 0x00000014u;
    r0 = ~0x00000100u;
    r0 = ext_081ff2dc(r0, r1, r2, r3);
    r1 = 0x060ADC41u;
    r4 = r0;
    r3 = r0;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L08252eae:
    r0 = 0x08339008u;
    r0 = ext_08309260(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r4) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000000u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0825262c;
L08252eba:
    r0 = (uint32_t)(uintptr_t)(_frame + 952) + 0x00000014u;
    r0 = ext_082752d4(r0, r1, r2, r3);
    r0 = ext_082776ec(r0, r1, r2, r3);
    goto L0825262c;
L08252ec8:
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5));
    *(volatile uint32_t *)((_frame + 952)) = (uint32_t)r6;
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x0000005Bu;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = sh_lsr(r0, 0x00000004u);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r0 = ext_081f424a(r0, r1, r2, r3);
    r4 = r0;
    if (r0 == 0) goto L08252f30;
L08252eda:
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0)) = (uint8_t)r3;
    r0 = ext_081fdb00(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000040u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000040u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08252f02;
L08252ee6:
    r7 = 0x00000000u;
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = r6;
    *(volatile uint32_t *)((_frame + 952)) = (uint32_t)r7;
    r3 = r7;
    r1 = 0x00000007u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r5;
    r0 = ext_081f9548(r0, r1, r2, r3);
    r6 = (r0 & 0x000000FFu);
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08252f02;
L08252efc:
    r1 = 0x060ADCCBu;
    r2 = r7;
    goto L082528e2;
L08252f02:
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309830(r0, r1, r2, r3);
    r6 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0825262e;
L08252f10:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 6));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0)) = (uint8_t)r3;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 960)) = r0;
    *(volatile uint32_t *)((uint8_t *)((_frame + 960)) + 4) = r0;
    *(volatile uint32_t *)((_frame + 952)) = r6;
    *(volatile uint32_t *)((uint8_t *)((_frame + 952)) + 4) = r2;
    r3 = 0x00000020u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000003u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0824079c(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0825272a;
L08252f2e:
    goto L08252a2c;
L08252f30:
    r1 = 0x060ADD1Cu;
    r2 = r0;
    goto L08252732;
L08252f38:
    r1 = 0x060ADD6Au;
    r2 = r0;
    goto L08252732;
L08252f8c:
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5));
    *(volatile uint32_t *)((_frame + 952)) = (uint32_t)r6;
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x0000005Bu;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = sh_lsr(r0, 0x00000004u);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r0 = ext_081f424a(r0, r1, r2, r3);
    r4 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0825305c;
L08252fa0:
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0)) = (uint8_t)r3;
    { int64_t _d = (int64_t)(r5) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000000u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0825262e;
L08252faa:
    r0 = ext_081fdb00(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000040u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000040u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08252fd2;
L08252fb2:
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 2));
    r7 = 0x00000000u;
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { uint64_t _s = (uint64_t)(r1) + (0x00000004u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r1) ^ _res) & ((0x00000004u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    r2 = r6;
    *(volatile uint32_t *)((_frame + 952)) = (uint32_t)r7;
    r3 = r7;
    r1 = r1 & 0xFFFFu;
    r0 = r5;
    r0 = ext_081f9548(r0, r1, r2, r3);
    r6 = (r0 & 0x000000FFu);
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08252fd2;
L08252fcc:
    r1 = 0x060ADDB8u;
    r2 = r7;
    goto L082528e2;
L08252fd2:
    r6 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 2));
    { int64_t _d = (int64_t)(r6) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000002u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
    r6 = r6 & 0xFFFFu;
    r2 = 0x00000008u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 952) + 0x00000014u;
    r0 = ext_082665c0(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r6) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000003u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L0825262e;
L08252fe8:
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 6));
    *(volatile uint16_t *)((_frame + 972)) = (uint16_t)r2;
    r3 = r2 & 0xFFFFu;
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 8));
    *(volatile uint16_t *)((_frame + 974)) = (uint16_t)r2;
    { int64_t _d = (int64_t)(r6) - (0x00000007u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000007u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r2 & 0xFFFFu;
    if ((!fC || fZ)) goto L08253014;
L08252ffc:
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 11));
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 10));
    r2 = (r2 | sh_lsl(r0, 8u));
    *(volatile uint16_t *)((_frame + 976)) = (uint16_t)r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 12));
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 13));
    r2 = (r2 | sh_lsl(r0, 8u));
    *(volatile uint16_t *)((_frame + 978)) = (uint16_t)r2;
L08253014:
    r2 = *(volatile uint16_t *)((_frame + 978));
    *(volatile uint32_t *)((_frame + 960)) = (uint32_t)r2;
    r2 = *(volatile uint16_t *)((_frame + 976));
    r0 = 0x08339008u;
    *(volatile uint32_t *)((_frame + 964)) = (uint32_t)r8;
    *(volatile uint32_t *)((_frame + 952)) = r1;
    *(volatile uint32_t *)((uint8_t *)((_frame + 952)) + 4) = r2;
    r1 = 0x060ADE0Fu;
    r2 = 0x00000005u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 6));
    if (r3 == 0) goto L0825303c;
L08253034:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 8));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0825262e;
L0825303c:
    r3 = *(volatile uint16_t *)((_frame + 976));
    if (r3 == 0) goto L0825304c;
L08253042:
    r3 = *(volatile uint16_t *)((_frame + 978));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0825262e;
L0825304c:
    r0 = (uint32_t)(uintptr_t)(_frame + 952) + 0x00000014u;
    r0 = ext_082497f4(r0, r1, r2, r3);
    r5 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0825262e;
L0825305a:
    goto L082529ac;
L0825305c:
    r1 = 0x060ADE7Au;
    r2 = r0;
    goto L08252732;
L08253064:
    r1 = 0x060ADF14u;
    r2 = r0;
    goto L08252732;
    return r0;
}

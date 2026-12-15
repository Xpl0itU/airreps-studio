/*
 * func_082115cc — S865 CM4 image, flash 0x082115CC, 2368 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x082115cc  push.w {r4, r5, r6, r7, r8, lr}
 *   0x082115d0  add.w r5, r0, #-0x30000000
 *   0x082115d4  subs r3, r5, #2
 *   0x082115d6  cmp r3, #0x1b
 *   0x082115d8  sub sp, #0x30
 *   0x082115da  mov r6, r1
 *   0x082115dc  mov r4, r2
 *   0x082115de  bhi #0x821163c
 *   0x082115e0  ldr r2, [pc, #0x238]
 *   0x082115e2  ldr r1, [pc, #0x23c]
 *   0x082115e4  ldr.w r3, [r2, r3, lsl #2]
 *   0x082115e8  str r3, [sp, #4]
 *   0x082115ea  ldr r3, [pc, #0x238]
 *   0x082115ec  str r3, [sp]
 *   0x082115ee  ldr r0, [pc, #0x238]
 *   0x082115f0  movs r3, #1
 *   0x082115f2  movw r2, #0x3ef
 *   0x082115f6  bl #0x8308db0
 *   0x082115fa  subs r5, #2
 *   0x082115fc  cmp r5, #0x1b
 *   0x082115fe  bhi #0x8211664
 *   0x08211600  tbh [pc, r5, lsl #1]
 *   0x0821163c  mov r3, r0
 *   0x0821163e  ldr r1, [pc, #0x1ec]
 *   0x08211640  ldr r0, [pc, #0x1e4]
 *   0x08211642  movs r2, #1
 *   0x08211644  bl #0x8309260
 *   0x08211648  b #0x82115fa
 *   0x0821164a  ldr r3, [pc, #0x1e4]
 *   0x0821164c  ldr r0, [r3]
 *   0x0821164e  cbz r0, #0x8211654
 *   0x08211650  bl #0x8309510
 *   0x08211654  ldr r0, [r4]
 *   0x08211656  bl #0x8288c64
 *   0x0821165a  mov r3, r6
 *   0x0821165c  movs r2, #2
 *   0x0821165e  movs r1, #0
 *   0x08211660  bl #0x81fda96
 *   0x08211664  movs r0, #0
 *   0x08211666  add sp, #0x30
 *   0x08211668  pop.w {r4, r5, r6, r7, r8, pc}
 *   0x0821166c  ldrb r7, [r4, #8]
 *   0x0821166e  cmp r7, #1
 *   0x08211670  bne #0x82116d0
 *   0x08211672  ldr r0, [r4, #4]
 *   0x08211674  bl #0x8211584
 *   0x08211678  mov r5, r0
 *   0x0821167a  cmp r0, #0
 *   0x0821167c  beq #0x8211664
 *   0x0821167e  ldr r0, [r4]
 *   0x08211680  str r0, [r5, #4]
 *   0x08211682  mov r1, r7
 *   0x08211684  bl #0x8288bbc
 *   0x08211688  mov r8, r0
 *   0x0821168a  cbnz r0, #0x82116da
 *   0x0821168c  mov r0, r5
 *   0x0821168e  movs r2, #6
 *   0x08211690  strb r7, [r0], #8
 *   0x08211694  ldr r1, [r4, #4]
 *   0x08211696  bl #0x820e4aa
 *   0x0821169a  mov r0, r8
 *   0x0821169c  bl #0x8210bb8
 *   0x082116a0  ldr r1, [pc, #0x190]
 *   0x082116a2  ldr r0, [r4, #4]
 *   0x082116a4  bl #0x820eac0
 *   0x082116a8  str.w r0, [r5, #0xa4]
 *   0x082116ac  cbnz r0, #0x82116bc
 *   0x082116ae  ldr r1, [pc, #0x188]
 *   0x082116b0  movw r2, #0x411
 *   0x082116b4  add.w r0, r1, #0x40
 *   0x082116b8  bl #0x8267e20
 *   0x082116bc  mov r0, r5
 *   0x082116be  bl #0x8210f54
 *   0x082116c2  movs r2, #0
 *   0x082116c4  mov r1, r2
 *   0x082116c6  ldr.w r0, [r5, #0xa4]
 *   0x082116ca  bl #0x820ed9c
 *   0x082116ce  b #0x8211664
 *   0x082116d0  ldr r0, [r4]
 *   0x082116d2  movs r1, #0
 *   0x082116d4  bl #0x8288bbc
 *   0x082116d8  b #0x8211664
 *   0x082116da  movs r3, #0
 *   0x082116dc  str r3, [r5, #4]
 *   0x082116de  ldr r1, [pc, #0x15c]
 *   0x082116e0  ldr r0, [pc, #0x144]
 *   0x082116e2  mov r3, r6
 *   0x082116e4  mov r2, r7
 *   0x082116e6  bl #0x8309260
 *   0x082116ea  b #0x8211664
 *   0x082116ec  movs r3, #0
 *   0x082116ee  str r3, [sp, #0x14]
 *   0x082116f0  strh.w r3, [sp, #0x18]
 *   0x082116f4  bl #0x820dfe4
 *   0x082116f8  mov r7, r0
 *   0x082116fa  ldr r0, [r4]
 *   0x082116fc  bl #0x8288c64
 *   0x08211700  mov r5, r0
 *   0x08211702  ldr r0, [r4]
 *   0x08211704  bl #0x82107fc
 *   0x08211708  mov r4, r0
 *   0x0821170a  cmp r0, #0
 *   0x0821170c  beq #0x8211664
 *   0x0821170e  movs r1, #1
 *   0x08211710  bl #0x8210b48
 *   0x08211714  bl #0x82651e4
 *   0x08211718  ldrb r3, [r0, #4]
 *   0x0821171a  mov r1, r0
 *   0x0821171c  cbz r3, #0x8211724
 *   0x0821171e  ldr r0, [r4, #4]
 *   0x08211720  bl #0x8212ca4
 *   0x08211724  ldr r3, [r7]
 *   0x08211726  lsls r7, r3, #0x1f
 *   0x08211728  bpl #0x8211730
 *   0x0821172a  mov r0, r5
 *   0x0821172c  bl #0x821315c
 *   0x08211730  ldr r0, [pc, #0x10c]
 *   0x08211732  bl #0x81fcb20
 *   0x08211736  cmp r0, #0
 *   0x08211738  beq #0x8211810
 *   0x0821173a  ldr r3, [r0, #4]
 *   0x0821173c  cmp r4, r3
 *   0x0821173e  bne #0x8211810
 *   0x08211740  ldrb.w r3, [r4, #0xa8]
 *   0x08211744  ldr r2, [pc, #0xfc]
 *   0x08211746  movs r1, #0xc
 *   0x08211748  add r0, sp, #0x24
 *   0x0821174a  bl #0x83062e0
 *   0x0821174e  add r0, sp, #0x24
 *   0x08211750  ldr r7, [r4, #4]
 *   0x08211752  bl #0x820e4b2
 *   0x08211756  add r1, sp, #0x24
 *   0x08211758  uxth r2, r0
 *   0x0821175a  mov r0, r7
 *   0x0821175c  bl #0x8288c94
 *   0x08211760  movs r2, #0
 *   0x08211762  movs r1, #1
 *   0x08211764  ldr.w r0, [r4, #0xa4]
 *   0x08211768  bl #0x820ed9c
 *   0x0821176c  movs r7, #0
 *   0x0821176e  movs r3, #0xd
 *   0x08211770  ldrh r0, [r4, #0x12]
 *   0x08211772  strb.w r3, [sp, #0xc]
 *   0x08211776  str.w r7, [sp, #0xd]
 *   0x0821177a  bl #0x8213398
 *   0x0821177e  strb.w r0, [sp, #0xd]
 *   0x08211782  ldr.w r0, [r4, #0xa4]
 *   0x08211786  bl #0x820ec9c
 *   0x0821178a  add r1, sp, #0xc
 *   0x0821178c  strb.w r0, [sp, #0xf]
 *   0x08211790  mov r0, r5
 *   0x08211792  strb.w r7, [sp, #0x10]
 *   0x08211796  bl #0x82134a4
 *   0x0821179a  mov r0, r5
 *   0x0821179c  mov r3, r6
 *   0x0821179e  movs r2, #2
 *   0x082117a0  movs r1, #1
 *   0x082117a2  bl #0x81fda96
 *   0x082117a6  mov r0, r5
 *   0x082117a8  add r1, sp, #0x14
 *   0x082117aa  bl #0x821f954
 *   0x082117ae  mov r5, r0
 *   0x082117b0  cbnz r0, #0x8211806
 *   0x082117b2  ldrh.w r3, [sp, #0x14]
 *   0x082117b6  str r3, [sp]
 *   0x082117b8  ldr r1, [pc, #0x8c]
 *   0x082117ba  ldrh.w r3, [sp, #0x16]
 *   0x082117be  ldr r0, [pc, #0x68]
 *   0x082117c0  movs r2, #2
 *   0x082117c2  bl #0x8309260
 *   0x082117c6  ldrh.w r3, [sp, #0x16]
 *   0x082117ca  cmp r3, #0x47
 *   0x082117cc  bne #0x8211806
 *   0x082117ce  ldrh.w r3, [sp, #0x14]
 *   0x082117d2  cmp.w r3, #0xf000
 *   0x082117d6  bne #0x8211806
 *   0x082117d8  movs r2, #1
 *   0x082117da  add.w r1, sp, #0xb
 *   0x082117de  movw r0, #0xfc10
 *   0x082117e2  strb.w r2, [sp, #0xb]
 *   0x082117e6  bl #0x826c5e0
 *   0x082117ea  ldr r2, [pc, #0x60]
 *   0x082117ec  ldr r0, [r2]
 *   0x082117ee  ldr r1, [r2, #4]
 *   0x082117f0  add r3, sp, #0x1c
 *   0x082117f2  stm r3!, {r0, r1}
 *   0x082117f4  add r0, sp, #0x1c
 *   0x082117f6  bl #0x8275004
 *   0x082117fa  mov r0, r5
 *   0x082117fc  bl #0x82773ec
 *   0x08211800  ldr r0, [pc, #0x4c]
 *   0x08211802  bl #0x820bc84
 *   0x08211806  ldrh r1, [r4, #0x12]
 *   0x08211808  movs r0, #1
 *   0x0821180a  bl #0x821bc78
 *   0x0821180e  b #0x8211664
 *   0x08211810  ldr.w r0, [r4, #0xa4]
 *   0x08211814  bl #0x820ec9c
 *   0x08211818  mov r3, r0
 *   0x0821181a  b #0x8211744
 *   0x08211854  movs r3, #0
 *   0x08211856  ldr r0, [r4]
 *   0x08211858  str r3, [sp, #0x1c]
 *   0x0821185a  strh.w r3, [sp, #0x20]
 *   0x0821185e  bl #0x8288c64
 *   0x08211862  mov r7, r0
 *   0x08211864  bl #0x82114b8
 *   0x08211868  mov r5, r0
 *   0x0821186a  cbnz r0, #0x821187a
 *   0x0821186c  ldr r0, [r4]
 *   0x0821186e  bl #0x82107fc
 *   0x08211872  mov r5, r0
 *   0x08211874  cmp r0, #0
 *   0x08211876  beq.w #0x8211664
 *   0x0821187a  movs r4, #0
 *   0x0821187c  movs r2, #6
 *   0x0821187e  add.w r1, r5, #8
 *   0x08211882  add r0, sp, #0x24
 *   0x08211884  str r4, [sp, #0x24]
 *   0x08211886  strh.w r4, [sp, #0x28]
 *   0x0821188a  bl #0x820e4aa
 *   0x0821188e  mov r1, r4
 *   0x08211890  mov r0, r5
 *   0x08211892  bl #0x8210b48
 *   0x08211896  ldr.w r0, [r5, #0xa4]
 *   0x0821189a  mov r2, r4
 *   0x0821189c  movs r1, #2
 *   0x0821189e  bl #0x820ed9c
 *   0x082118a2  ldrh r3, [r5, #0x14]
 *   0x082118a4  lsls r0, r3, #0x1e
 *   0x082118a6  bpl #0x82118ba
 *   0x082118a8  ldr r1, [pc, #0x2f4]
 *   0x082118aa  ldr r0, [pc, #0x2f8]
 *   0x082118ac  mov r2, r4
 *   0x082118ae  bl #0x8309260
 *   0x082118b2  ldrh r3, [r5, #0x14]
 *   0x082118b4  bic r3, r3, #3
 *   0x082118b8  strh r3, [r5, #0x14]
 *   0x082118ba  movs r4, #0
 *   0x082118bc  strh r4, [r5, #0x12]
 *   0x082118be  movs r3, #0xb
 *   0x082118c0  mov r0, r4
 *   0x082118c2  strb.w r3, [sp, #0x14]
 *   0x082118c6  strb.w r4, [sp, #0x16]
 *   0x082118ca  strb.w r4, [sp, #0x18]
 *   0x082118ce  bl #0x8213398
 *   0x082118d2  add r1, sp, #0x14
 *   0x082118d4  strb.w r0, [sp, #0x15]
 *   0x082118d8  add r0, sp, #0x24
 *   0x082118da  bl #0x82134a4
 *   0x082118de  mov r3, r6
 *   0x082118e0  mov r2, r4
 *   0x082118e2  movs r1, #1
 *   0x082118e4  add r0, sp, #0x24
 *   0x082118e6  bl #0x81fda96
 *   0x082118ea  bl #0x8212ec4
 *   0x082118ee  cmp r5, r0
 *   0x082118f0  bne #0x82118f6
 *   0x082118f2  bl #0x8212ed0
 *   0x082118f6  ldr r3, [pc, #0x2b0]
 *   0x082118f8  cmp r6, r3
 *   0x082118fa  bne #0x8211902
 *   0x082118fc  add r0, sp, #0x24
 *   0x082118fe  bl #0x821484c
 *   0x08211902  add r1, sp, #0x1c
 *   0x08211904  mov r0, r7
 *   0x08211906  bl #0x821f954
 *   0x0821190a  cbnz r0, #0x8211938
 *   0x0821190c  ldrh.w r3, [sp, #0x1c]
 *   0x08211910  str r3, [sp]
 *   0x08211912  ldr r1, [pc, #0x298]
 *   0x08211914  ldrh.w r3, [sp, #0x1e]
 *   0x08211918  ldr r0, [pc, #0x288]
 *   0x0821191a  movs r2, #2
 *   0x0821191c  bl #0x8309260
 *   0x08211920  ldrh.w r3, [sp, #0x1e]
 *   0x08211924  cmp r3, #0x47
 *   0x08211926  bne #0x8211938
 *   0x08211928  ldrh.w r3, [sp, #0x1c]
 *   0x0821192c  cmp.w r3, #0xf000
 *   0x08211930  bne #0x8211938
 *   0x08211932  movs r0, #2
 *   0x08211934  bl #0x82773ec
 *   0x08211938  ldr r0, [pc, #0x274]
 *   0x0821193a  bl #0x81fcb20
 *   0x0821193e  cmp r0, #0
 *   0x08211940  beq.w #0x8211664
 *   0x08211944  ldr r3, [r0, #4]
 *   0x08211946  cmp r5, r3
 *   0x08211948  bne.w #0x8211664
 *   0x0821194c  ldr r0, [pc, #0x260]
 *   0x0821194e  b #0x8211c98
 *   0x08211950  ldr r0, [r4]
 *   0x08211952  bl #0x82107fc
 *   0x08211956  cmp r0, #0
 *   0x08211958  beq.w #0x8211664
 *   0x0821195c  ldr r3, [r4, #4]
 *   0x0821195e  strh r3, [r0, #0xe]
 *   0x08211960  b #0x8211664
 *   0x08211962  ldr r0, [r4]
 *   0x08211964  bl #0x82107fc
 *   0x08211968  cmp r0, #0
 *   0x0821196a  beq.w #0x8211664
 *   0x0821196e  ldrb r3, [r4, #4]
 *   0x08211970  strb r3, [r0, #0x10]
 *   0x08211972  b #0x8211664
 *   0x08211974  ldr r0, [r4]
 *   0x08211976  bl #0x82107fc
 *   0x0821197a  mov r5, r0
 *   0x0821197c  cmp r0, #0
 *   0x0821197e  beq.w #0x8211664
 *   0x08211982  ldrb r1, [r4, #4]
 *   0x08211984  ldr.w r0, [r0, #0xa4]
 *   0x08211988  bl #0x820ed48
 *   0x0821198c  ldrh r3, [r5, #0x14]
 *   0x0821198e  orr r3, r3, #1
 *   0x08211992  strh r3, [r5, #0x14]
 *   0x08211994  movs r1, #1
 *   0x08211996  mov r0, r5
 *   0x08211998  movs r4, #0
 *   0x0821199a  bl #0x82108c4
 *   0x0821199e  strb.w r4, [sp, #0x24]
 *   0x082119a2  bl #0x81fdb00
 *   0x082119a6  mov r6, r0
 *   0x082119a8  add.w r0, r5, #8
 *   0x082119ac  bl #0x81ff2b0
 *   0x082119b0  ldr r3, [pc, #0x200]
 *   0x082119b2  ldrb r3, [r3]
 *   0x082119b4  cbnz r3, #0x8211a2a
 *   0x082119b6  cmp r6, #0x40
 *   0x082119b8  bne #0x8211a10
 *   0x082119ba  add r1, sp, #0x24
 *   0x082119bc  bl #0x8277440
 *   0x082119c0  cbnz r0, #0x8211a10
 *   0x082119c2  ldrb.w r3, [sp, #0x24]
 *   0x082119c6  cmp r3, #1
 *   0x082119c8  beq #0x8211a10
 *   0x082119ca  bl #0x8212bc8
 *   0x082119ce  ldrh r3, [r5, #0x14]
 *   0x082119d0  orr r3, r3, #0x80
 *   0x082119d4  strh r3, [r5, #0x14]
 *   0x082119d6  bl #0x8210ae8
 *   0x082119da  cmp r0, #1
 *   0x082119dc  bls #0x82119e6
 *   0x082119de  movs r1, #0
 *   0x082119e0  movs r0, #0xff
 *   0x082119e2  bl #0x81ff830
 *   0x082119e6  movs r0, #0
 *   0x082119e8  bl #0x8211158
 *   0x082119ec  mov r1, r0
 *   0x082119ee  cbnz r0, #0x82119fa
 *   0x082119f0  ldr r3, [pc, #0x1c4]
 *   0x082119f2  ldr r0, [pc, #0x1c8]
 *   0x082119f4  movs r2, #0x64
 *   0x082119f6  bl #0x81fcd20
 *   0x082119fa  bl #0x8212ec4
 *   0x082119fe  cbnz r0, #0x8211a06
 *   0x08211a00  mov r0, r5
 *   0x08211a02  bl #0x8212e8c
 *   0x08211a06  bl #0x821a174
 *   0x08211a0a  strh.w r0, [r5, #0xaa]
 *   0x08211a0e  b #0x8211664
 *   0x08211a10  movs r2, #0
 *   0x08211a12  ldr.w r0, [r5, #0xa4]
 *   0x08211a16  movs r1, #3
 *   0x08211a18  bl #0x820ed9c
 *   0x08211a1c  movs r2, #0
 *   0x08211a1e  ldr.w r0, [r5, #0xa4]
 *   0x08211a22  movs r1, #0x82
 *   0x08211a24  bl #0x820ed9c
 *   0x08211a28  b #0x82119d6
 *   0x08211a2a  mov r2, r4
 *   0x08211a2c  ldr.w r0, [r5, #0xa4]
 *   0x08211a30  movs r1, #3
 *   0x08211a32  bl #0x820ed9c
 *   0x08211a36  mov r2, r4
 *   0x08211a38  b #0x8211a1e
 *   0x08211a3a  ldr.w r8, [r4]
 *   0x08211a3e  mov r0, r8
 *   0x08211a40  bl #0x82107fc
 *   0x08211a44  mov r5, r0
 *   0x08211a46  cmp r0, #0
 *   0x08211a48  beq.w #0x8211664
 *   0x08211a4c  ldrb r7, [r4, #4]
 *   0x08211a4e  ldr.w r6, [r0, #0xa4]
 *   0x08211a52  cmp r7, #1
 *   0x08211a54  bne #0x8211a90
 *   0x08211a56  mov r0, r8
 *   0x08211a58  bl #0x8288c64
 *   0x08211a5c  movs r3, #0xe
 *   0x08211a5e  strb.w r3, [sp, #0x24]
 *   0x08211a62  strb.w r7, [sp, #0x26]
 *   0x08211a66  mov r4, r0
 *   0x08211a68  ldr.w r0, [r5, #0xa4]
 *   0x08211a6c  bl #0x820ec9c
 *   0x08211a70  movs r7, #0
 *   0x08211a72  strb.w r0, [sp, #0x27]
 *   0x08211a76  add r1, sp, #0x24
 *   0x08211a78  mov r0, r4
 *   0x08211a7a  strb.w r7, [sp, #0x28]
 *   0x08211a7e  bl #0x82134a4
 *   0x08211a82  ldrb r3, [r6, #0xe]
 *   0x08211a84  orr r3, r3, #0x40
 *   0x08211a88  strb r3, [r6, #0xe]
 *   0x08211a8a  mov r2, r7
 *   0x08211a8c  movs r1, #5
 *   0x08211a8e  b #0x82116c6
 *   0x08211a90  ldrb r3, [r6, #0xe]
 *   0x08211a92  bic r3, r3, #0x40
 *   0x08211a96  strb r3, [r6, #0xe]
 *   0x08211a98  movs r2, #0
 *   0x08211a9a  movs r1, #6
 *   0x08211a9c  b #0x82116c6
 *   0x08211a9e  ldr r5, [r4]
 *   0x08211aa0  mov r0, r5
 *   0x08211aa2  bl #0x82107fc
 *   0x08211aa6  mov r4, r0
 *   0x08211aa8  cmp r0, #0
 *   0x08211aaa  beq.w #0x8211664
 *   0x08211aae  mov r0, r5
 *   0x08211ab0  bl #0x8288c64
 *   0x08211ab4  movs r5, #0
 *   0x08211ab6  movs r3, #0xe
 *   0x08211ab8  strb.w r3, [sp, #0x24]
 *   0x08211abc  strb.w r5, [sp, #0x26]
 *   0x08211ac0  mov r6, r0
 *   0x08211ac2  ldr.w r0, [r4, #0xa4]
 *   0x08211ac6  bl #0x820ec9c
 *   0x08211aca  add r1, sp, #0x24
 *   0x08211acc  strb.w r0, [sp, #0x27]
 *   0x08211ad0  mov r0, r6
 *   0x08211ad2  strb.w r5, [sp, #0x28]
 *   0x08211ad6  bl #0x82134a4
 *   0x08211ada  ldrh r3, [r4, #0x14]
 *   0x08211adc  ldr.w r2, [r4, #0xa4]
 *   0x08211ae0  bic r3, r3, #3
 *   0x08211ae4  strh r3, [r4, #0x14]
 *   0x08211ae6  ldrb r3, [r2, #0xe]
 *   0x08211ae8  bic r3, r3, #0x40
 *   0x08211aec  strb r3, [r2, #0xe]
 *   0x08211aee  mov r1, r5
 *   0x08211af0  mov r0, r4
 *   0x08211af2  bl #0x82108c4
 *   0x08211af6  mov r2, r5
 *   0x08211af8  ldr.w r0, [r4, #0xa4]
 *   0x08211afc  movs r1, #4
 *   0x08211afe  bl #0x820ed9c
 *   0x08211b02  mov r1, r5
 *   0x08211b04  ldr.w r0, [r4, #0xa4]
 *   0x08211b08  bl #0x820ed48
 *   0x08211b0c  add.w r0, r4, #8
 *   0x08211b10  strb.w r5, [sp, #0x1c]
 *   0x08211b14  bl #0x81ff2b0
 *   0x08211b18  add r1, sp, #0x1c
 *   0x08211b1a  bl #0x8277440
 *   0x08211b1e  cbnz r0, #0x8211b3a
 *   0x08211b20  ldrb.w r3, [sp, #0x1c]
 *   0x08211b24  cmp r3, #1
 *   0x08211b26  bne #0x8211b3a
 *   0x08211b28  ldrh r3, [r4, #0x14]
 *   0x08211b2a  lsls r1, r3, #0x18
 *   0x08211b2c  bpl #0x8211b3a
 *   0x08211b2e  bl #0x8212bc8
 *   0x08211b32  ldrh r3, [r4, #0x14]
 *   0x08211b34  bic r3, r3, #0x80
 *   0x08211b38  strh r3, [r4, #0x14]
 *   0x08211b3a  ldrh r3, [r4, #0x14]
 *   0x08211b3c  lsls r2, r3, #0x17
 *   0x08211b3e  bpl #0x8211b4c
 *   0x08211b40  bic r3, r3, #0x100
 *   0x08211b44  strh r3, [r4, #0x14]
 *   0x08211b46  mov r0, r4
 *   0x08211b48  bl #0x82109f4
 *   0x08211b4c  bl #0x8210ae8
 *   0x08211b50  cmp r0, #1
 *   0x08211b52  bhi #0x8211b5c
 *   0x08211b54  movs r1, #1
 *   0x08211b56  movs r0, #0xff
 *   0x08211b58  bl #0x81ff830
 *   0x08211b5c  bl #0x8210ae8
 *   0x08211b60  cbnz r0, #0x8211b6e
 *   0x08211b62  ldr r5, [pc, #0x5c]
 *   0x08211b64  strb.w r0, [sp, #0x14]
 *   0x08211b68  movs r6, #5
 *   0x08211b6a  subs r6, #1
 *   0x08211b6c  bne #0x8211bc4
 *   0x08211b6e  bl #0x8212ec4
 *   0x08211b72  cmp r4, r0
 *   0x08211b74  bne.w #0x8211664
 *   0x08211b78  ldrh r4, [r4, #0x12]
 *   0x08211b7a  cmp r4, #0
 *   0x08211b7c  bne.w #0x8211664
 *   0x08211b80  ldr r5, [pc, #0x3c]
 *   0x08211b82  cmp r4, #4
 *   0x08211b84  beq.w #0x8211664
 *   0x08211b88  ldrh r3, [r5, #0x14]
 *   0x08211b8a  lsls r6, r3, #0x1f
 *   0x08211b8c  bpl #0x8211b98
 *   0x08211b8e  ldrh r3, [r5, #0x12]
 *   0x08211b90  cbz r3, #0x8211b98
 *   0x08211b92  mov r0, r5
 *   0x08211b94  bl #0x8212e8c
 *   0x08211b98  adds r4, #1
 *   0x08211b9a  adds r5, #0xac
 *   0x08211b9c  b #0x8211b82
 *   0x08211bc4  add.w r0, r5, #8
 *   0x08211bc8  bl #0x81ff2b0
 *   0x08211bcc  cbz r0, #0x8211be0
 *   0x08211bce  ldrh r3, [r5, #0x14]
 *   0x08211bd0  lsls r7, r3, #0x15
 *   0x08211bd2  bpl #0x8211be0
 *   0x08211bd4  bic r3, r3, #0x400
 *   0x08211bd8  strh r3, [r5, #0x14]
 *   0x08211bda  add r1, sp, #0x14
 *   0x08211bdc  bl #0x82754a0
 *   0x08211be0  adds r5, #0xac
 *   0x08211be2  b #0x8211b6a
 *   0x08211be4  ldr r0, [r4]
 *   0x08211be6  bl #0x82107fc
 *   0x08211bea  mov r5, r0
 *   0x08211bec  cmp r0, #0
 *   0x08211bee  beq.w #0x8211664
 *   0x08211bf2  ldrb r1, [r4, #4]
 *   0x08211bf4  bl #0x82122d0
 *   0x08211bf8  ldrb r3, [r4, #4]
 *   0x08211bfa  cmp r3, #1
 *   0x08211bfc  ittt eq
 *   0x08211bfe  ldrh r3, [r5, #0x14]
 *   0x08211c00  orr r3, r3, #4
 *   0x08211c04  strh r3, [r5, #0x14]
 *   0x08211c06  ldrb r3, [r4, #4]
 *   0x08211c08  cmp r3, #0
 *   0x08211c0a  beq.w #0x8211664
 *   0x08211c0e  ldr.w r0, [r5, #0xa4]
 *   0x08211c12  bl #0x820f298
 *   0x08211c16  cmp r0, #0
 *   0x08211c18  bne.w #0x8211664
 *   0x08211c1c  ldrh r3, [r5, #0x14]
 *   0x08211c1e  and r2, r3, #3
 *   0x08211c22  cmp r2, #3
 *   0x08211c24  bne.w #0x8211664
 *   0x08211c28  bic r3, r3, #2
 *   0x08211c2c  strh r3, [r5, #0x14]
 *   0x08211c2e  mov r2, r0
 *   0x08211c30  movs r1, #0x82
 *   0x08211c32  b #0x82116c6
 *   0x08211c34  ldr r0, [r4]
 *   0x08211c36  bl #0x82107fc
 *   0x08211c3a  mov r5, r0
 *   0x08211c3c  ldrb r1, [r4, #4]
 *   0x08211c3e  bl #0x8212388
 *   0x08211c42  ldrh r3, [r5, #0x12]
 *   0x08211c44  cmp r3, #0x40
 *   0x08211c46  bne.w #0x8211664
 *   0x08211c4a  ldr.w r0, [r5, #0xa4]
 *   0x08211c4e  bl #0x820f298
 *   0x08211c52  mov r1, r0
 *   0x08211c54  cmp r0, #0
 *   0x08211c56  bne.w #0x8211664
 *   0x08211c5a  ldrh r3, [r5, #0x14]
 *   0x08211c5c  ldr.w r0, [r5, #0xa4]
 *   0x08211c60  ands r2, r3, #1
 *   0x08211c64  itet ne
 *   0x08211c66  mov r2, r1
 *   0x08211c68  movs r1, #7
 *   0x08211c6a  movs r1, #0x82
 *   0x08211c6c  b #0x82116ca
 *   0x08211c6e  ldr r0, [r4]
 *   0x08211c70  bl #0x82107fc
 *   0x08211c74  ldrb r1, [r4, #4]
 *   0x08211c76  mov r5, r0
 *   0x08211c78  bl #0x82123c4
 *   0x08211c7c  ldr r0, [pc, #0x28c]
 *   0x08211c7e  ldr r3, [pc, #0x290]
 *   0x08211c80  subs r5, r5, r0
 *   0x08211c82  asrs r5, r5, #2
 *   0x08211c84  muls r5, r3, r5
 *   0x08211c86  add.w r5, r5, #0x100
 *   0x08211c8a  mov r0, r5
 *   0x08211c8c  bl #0x81fcb20
 *   0x08211c90  cmp r0, #0
 *   0x08211c92  beq.w #0x8211664
 *   0x08211c96  mov r0, r5
 *   0x08211c98  bl #0x81fce0c
 *   0x08211c9c  b #0x8211664
 *   0x08211c9e  ldr r0, [r4]
 *   0x08211ca0  bl #0x82107fc
 *   0x08211ca4  mov r1, r4
 *   0x08211ca6  mov r5, r0
 *   0x08211ca8  bl #0x8212494
 *   0x08211cac  ldrb r3, [r4, #6]
 *   0x08211cae  cbnz r3, #0x8211cb6
 *   0x08211cb0  ldrb r3, [r4, #4]
 *   0x08211cb2  strb.w r3, [r5, #0xa2]
 *   0x08211cb6  ldrh r3, [r5, #0x14]
 *   0x08211cb8  lsls r5, r3, #0x1b
 *   0x08211cba  bpl.w #0x8211664
 *   0x08211cbe  movs r0, #0x8c
 *   0x08211cc0  bl #0x820e492
 *   0x08211cc4  mov r5, r0
 *   0x08211cc6  ldr r0, [r4]
 *   0x08211cc8  bl #0x8288c64
 *   0x08211ccc  mov r1, r0
 *   0x08211cce  cmp r5, #0
 *   0x08211cd0  beq.w #0x8211664
 *   0x08211cd4  movs r2, #6
 *   0x08211cd6  mov r0, r5
 *   0x08211cd8  bl #0x820e4aa
 *   0x08211cdc  ldrb r3, [r4, #4]
 *   0x08211cde  strb r3, [r5, #6]
 *   0x08211ce0  ldrb r3, [r4, #5]
 *   0x08211ce2  strb r3, [r5, #7]
 *   0x08211ce4  ldrb r3, [r4, #6]
 *   0x08211ce6  strb r3, [r5, #8]
 *   0x08211ce8  ldrb r3, [r4, #7]
 *   0x08211cea  strb r3, [r5, #9]
 *   0x08211cec  ldrb r3, [r4, #8]
 *   0x08211cee  strb r3, [r5, #0xa]
 *   0x08211cf0  ldrh r3, [r4, #0xa]
 *   0x08211cf2  strh r3, [r5, #0xc]
 *   0x08211cf4  movs r3, #0
 *   0x08211cf6  strb.w r3, [r5, #0x4f]
 *   0x08211cfa  movs r2, #0x40
 *   0x08211cfc  add.w r1, r4, #0xc
 *   0x08211d00  add.w r0, r5, #0xe
 *   0x08211d04  bl #0x820e4aa
 *   0x08211d08  ldr r0, [pc, #0x208]
 *   0x08211d0a  movs r2, #0x8c
 *   0x08211d0c  mov r1, r5
 *   0x08211d0e  bl #0x82522c0
 *   0x08211d12  mov r0, r5
 *   0x08211d14  bl #0x820e486
 *   0x08211d18  b #0x8211664
 *   0x08211d1a  ldr r0, [r4]
 *   0x08211d1c  bl #0x82107fc
 *   0x08211d20  cmp r0, #0
 *   0x08211d22  beq.w #0x8211664
 *   0x08211d26  ldrb r2, [r4, #4]
 *   0x08211d28  ldrh r3, [r0, #0xe]
 *   0x08211d2a  cbz r2, #0x8211d32
 *   0x08211d2c  orr r3, r3, #8
 *   0x08211d30  b #0x821195e
 *   0x08211d32  bic r3, r3, #8
 *   0x08211d36  b #0x821195e
 *   0x08211d38  ldr r0, [r4]
 *   0x08211d3a  bl #0x82107fc
 *   0x08211d3e  ldrh r3, [r0, #0x14]
 *   0x08211d40  lsls r4, r3, #0x1a
 *   0x08211d42  bmi.w #0x8211664
 *   0x08211d46  orr r3, r3, #0x20
 *   0x08211d4a  movs r2, #1
 *   0x08211d4c  strh r3, [r0, #0x14]
 *   0x08211d4e  add.w r1, r0, #8
 *   0x08211d52  mov r0, r2
 *   0x08211d54  bl #0x821b39c
 *   0x08211d58  b #0x8211664
 *   0x08211d5a  ldrb.w r3, [r4, #0x46]
 *   0x08211d5e  ldrb r1, [r4, #4]
 *   0x08211d60  ldr r0, [r4]
 *   0x08211d62  adds r2, r4, #6
 *   0x08211d64  bl #0x821092c
 *   0x08211d68  b #0x8211664
 *   0x08211d6a  ldrb.w r3, [r4, #0x47]
 *   0x08211d6e  b #0x8211d5e
 *   0x08211d70  ldr r0, [r4]
 *   0x08211d72  bl #0x82107fc
 *   0x08211d76  ldrb r3, [r4, #4]
 *   0x08211d78  strb.w r3, [r0, #0xa8]
 *   0x08211d7c  mov r5, r0
 *   0x08211d7e  ldr r0, [pc, #0x198]
 *   0x08211d80  bl #0x81fcb20
 *   0x08211d84  cmp r0, #0
 *   0x08211d86  bne.w #0x8211664
 *   0x08211d8a  ldr r3, [pc, #0x190]
 *   0x08211d8c  ldr r0, [pc, #0x188]
 *   0x08211d8e  movs r2, #0x50
 *   0x08211d90  mov r1, r5
 *   0x08211d92  bl #0x81fcd20
 *   0x08211d96  b #0x8211664
 *   0x08211d98  ldr r0, [r4]
 *   0x08211d9a  bl #0x82107fc
 *   0x08211d9e  mov r4, r0
 *   0x08211da0  cmp r0, #0
 *   0x08211da2  beq.w #0x8211664
 *   0x08211da6  ldrh r3, [r0, #0x14]
 *   0x08211da8  lsls r1, r3, #0x1b
 *   0x08211daa  bpl.w #0x8211664
 *   0x08211dae  movs r0, #0x8c
 *   0x08211db0  bl #0x820e492
 *   0x08211db4  ldrh r3, [r4, #0x14]
 *   0x08211db6  bic r3, r3, #0x10
 *   0x08211dba  strh r3, [r4, #0x14]
 *   0x08211dbc  mov r5, r0
 *   0x08211dbe  cmp r0, #0
 *   0x08211dc0  beq.w #0x8211664
 *   0x08211dc4  movs r2, #6
 *   0x08211dc6  add.w r1, r4, #8
 *   0x08211dca  bl #0x820e4aa
 *   0x08211dce  movs r3, #1
 *   0x08211dd0  strb.w r3, [r5, #0x4f]
 *   0x08211dd4  b #0x8211d08
 *   0x08211dd6  movs r0, #0x8c
 *   0x08211dd8  bl #0x820e492
 *   0x08211ddc  mov r5, r0
 *   0x08211dde  cbz r0, #0x8211e04
 *   0x08211de0  ldr r0, [r4]
 *   0x08211de2  bl #0x8288c64
 *   0x08211de6  movs r2, #6
 *   0x08211de8  mov r1, r0
 *   0x08211dea  mov r0, r5
 *   0x08211dec  bl #0x820e4aa
 *   0x08211df0  ldrb r3, [r4, #4]
 *   0x08211df2  ldr r0, [pc, #0x12c]
 *   0x08211df4  strb r3, [r5, #6]
 *   0x08211df6  movs r2, #0x8c
 *   0x08211df8  mov r1, r5
 *   0x08211dfa  bl #0x82522c0
 *   0x08211dfe  mov r0, r5
 *   0x08211e00  bl #0x820e486
 *   0x08211e04  ldr r0, [r4]
 *   0x08211e06  bl #0x82107fc
 *   0x08211e0a  mov r5, r0
 *   0x08211e0c  ldr r0, [pc, #0x114]
 *   0x08211e0e  bl #0x81fcb20
 *   0x08211e12  ldrb r3, [r4, #4]
 *   0x08211e14  cmp r3, #0
 *   0x08211e16  bne.w #0x8211664
 *   0x08211e1a  b #0x821193e
 *   0x08211e1c  movs r2, #2
 *   0x08211e1e  movs r1, #0
 *   0x08211e20  add r0, sp, #0x24
 *   0x08211e22  bl #0x820e48e
 *   0x08211e26  ldr r5, [r4, #4]
 *   0x08211e28  mov r0, r5
 *   0x08211e2a  bl #0x820e4b2
 *   0x08211e2e  ldr r1, [pc, #0xf8]
 *   0x08211e30  uxth r3, r0
 *   0x08211e32  movs r2, #1
 *   0x08211e34  ldr r0, [pc, #0xf4]
 *   0x08211e36  bl #0x8309260
 *   0x08211e3a  ldr r0, [pc, #0xf4]
 *   0x08211e3c  bl #0x81cb184
 *   0x08211e40  ldr r1, [pc, #0xec]
 *   0x08211e42  mov r2, r0
 *   0x08211e44  mov r0, r5
 *   0x08211e46  bl #0x820e4ae
 *   0x08211e4a  mov r7, r0
 *   0x08211e4c  cbz r0, #0x8211e66
 *   0x08211e4e  ldr r0, [pc, #0xe4]
 *   0x08211e50  bl #0x81cb184
 *   0x08211e54  ldr r1, [pc, #0xdc]
 *   0x08211e56  mov r2, r0
 *   0x08211e58  mov r0, r5
 *   0x08211e5a  bl #0x820e4ae
 *   0x08211e5e  cbnz r0, #0x8211eaa
 *   0x08211e60  ldr r0, [pc, #0xd0]
 *   0x08211e62  movs r7, #1
 *   0x08211e64  b #0x8211e68
 *   0x08211e66  ldr r0, [pc, #0xc8]
 *   0x08211e68  bl #0x81cb184
 *   0x08211e6c  ldr r1, [pc, #0xc8]
 *   0x08211e6e  uxtb r3, r0
 *   0x08211e70  ldrb r2, [r5, r3]
 *   0x08211e72  subs r2, #0x20
 *   0x08211e74  uxtb r2, r2
 *   0x08211e76  cmp r2, #0x1d
 *   0x08211e78  add.w r6, r5, r3
 *   0x08211e7c  bhi #0x8211e86
 *   0x08211e7e  lsr.w r2, r1, r2
 *   0x08211e82  lsls r2, r2, #0x1f
 *   0x08211e84  bmi #0x8211ee6
 *   0x08211e86  ldr r2, [pc, #0xb4]
 *   0x08211e88  ldrb.w r2, [r2, r7, lsl #3]
 *   0x08211e8c  strb.w r2, [sp, #0x24]
 *   0x08211e90  cmp r2, #2
 *   0x08211e92  bne #0x8211eaa
 *   0x08211e94  ldr r1, [pc, #0xa8]
 *   0x08211e96  ldr r0, [pc, #0x94]
 *   0x08211e98  movs r2, #1
 *   0x08211e9a  bl #0x8309260
 *   0x08211e9e  movs r1, #1
 *   0x08211ea0  mov r0, r6
 *   0x08211ea2  bl #0x820e4b6
 *   0x08211ea6  strb.w r0, [sp, #0x25]
 *   0x08211eaa  movs r0, #0x8c
 *   0x08211eac  ldr r5, [r4]
 *   0x08211eae  bl #0x820e492
 *   0x08211eb2  mov r4, r0
 *   0x08211eb4  mov r0, r5
 *   0x08211eb6  bl #0x8288c64
 *   0x08211eba  mov r1, r0
 *   0x08211ebc  cmp r4, #0
 *   0x08211ebe  beq.w #0x8211664
 *   0x08211ec2  ldrb.w r3, [sp, #0x24]
 *   0x08211ec6  cmp r3, #2
 *   0x08211ec8  bne #0x8211ee2
 *   0x08211eca  movs r2, #6
 *   0x08211ecc  mov r0, r4
 *   0x08211ece  bl #0x820e4aa
 *   0x08211ed2  ldrb.w r3, [sp, #0x25]
 *   0x08211ed6  ldr r0, [pc, #0x6c]
 *   0x08211ed8  strb r3, [r4, #6]
 *   0x08211eda  movs r2, #0x8c
 *   0x08211edc  mov r1, r4
 *   0x08211ede  bl #0x82522c0
 *   0x08211ee2  mov r0, r4
 *   0x08211ee4  b #0x8211d14
 *   0x08211ee6  adds r3, #1
 *   0x08211ee8  uxtb r3, r3
 *   0x08211eea  b #0x8211e70
 *   0x08211eec  ldrb r3, [r4, #5]
 *   0x08211eee  cmp r3, #0
 *   0x08211ef0  beq.w #0x8211664
 *   0x08211ef4  ldr r0, [r4]
 *   0x08211ef6  bl #0x82107fc
 *   0x08211efa  cmp r0, #0
 *   0x08211efc  beq.w #0x8211664
 *   0x08211f00  ldrb r3, [r0, #0x11]
 *   0x08211f02  ldrb r2, [r4, #4]
 *   0x08211f04  orrs r3, r2
 *   0x08211f06  strb r3, [r0, #0x11]
 *   0x08211f08  b.w #0x8211664
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081cb184(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fcb20(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fcd20(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fce0c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fda96(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fdb00(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081ff2b0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081ff830(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820bc84(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820dfe4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820e486(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820e48e(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820e492(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820e4aa(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820e4ae(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820e4b2(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820e4b6(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820eac0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820ec9c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820ed48(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820ed9c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820f298(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082107fc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082108c4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0821092c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082109f4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08210ae8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08210b48(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08210bb8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08210f54(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08211158(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082114b8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08211584(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082122d0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08212388(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082123c4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08212494(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08212bc8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08212ca4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08212e8c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08212ec4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08212ed0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0821315c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08213398(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082134a4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0821484c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0821a174(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0821b39c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0821bc78(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0821f954(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082522c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082651e4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08267e20(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0826c5e0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08275004(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082754a0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082773ec(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08277440(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08288bbc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08288c64(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08288c94(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083062e0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08308db0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309510(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t func_082115cc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082115cc;
L082115cc:
    *(uint32_t *)(_frame + 1000) = r4;
    *(uint32_t *)(_frame + 1004) = r5;
    *(uint32_t *)(_frame + 1008) = r6;
    *(uint32_t *)(_frame + 1012) = r7;
    *(uint32_t *)(_frame + 1016) = r8;
    *(uint32_t *)(_frame + 1020) = lr_;
    r5 = r0 + 0xD0000000u;
    { int64_t _d = (int64_t)(r5) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000002u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    { int64_t _d = (int64_t)(r3) - (0x0000001Bu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x0000001Bu)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = r1;
    r4 = r2;
    if ((fC && !fZ)) goto L0821163c;
L082115e0:
    r2 = 0x08310D8Cu;
    r1 = 0x08310D2Du;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + (r3 << 2)));
    *(volatile uint32_t *)((_frame + 956)) = (uint32_t)r3;
    r3 = 0x083109E1u;
    *(volatile uint32_t *)((_frame + 952)) = (uint32_t)r3;
    r0 = 0x08339484u;
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x03EFu;
    r0 = ext_08308db0(r0, r1, r2, r3);
L082115fa:
    { int64_t _d = (int64_t)(r5) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000002u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    { int64_t _d = (int64_t)(r5) - (0x0000001Bu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x0000001Bu)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L08211664;
L08211600:
    switch (r5) {
    case 0: goto L0821164a;
    case 1: goto L082116ec;
    case 2: goto L0821166c;
    case 3: goto L08211854;
    case 4: goto L08211974;
    case 5: goto L08211a9e;
    case 6: goto L08211950;
    case 7: goto L08211962;
    case 8: goto L08211be4;
    case 9: goto L08211c34;
    case 10: goto L08211c6e;
    case 11: goto L08211664;
    case 12: goto L08211664;
    case 13: goto L08211664;
    case 14: goto L08211664;
    case 15: goto L08211d38;
    case 16: goto L08211d6a;
    case 17: goto L08211d5a;
    case 18: goto L08211c9e;
    case 19: goto L08211dd6;
    case 20: goto L08211d70;
    case 21: goto L08211664;
    case 22: goto L08211d1a;
    case 23: goto L08211d98;
    case 24: goto L08211a3a;
    case 25: goto L08211e1c;
    case 26: goto L08211664;
    case 27: goto L08211eec;
    default: return r0; }
L0821163c:
    r3 = r0;
    r1 = 0x06075774u;
    r0 = 0x08339484u;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    goto L082115fa;
L0821164a:
    r3 = 0x14233008u;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    if (r0 == 0) goto L08211654;
L08211650:
    r0 = ext_08309510(r0, r1, r2, r3);
L08211654:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4));
    r0 = ext_08288c64(r0, r1, r2, r3);
    r3 = r6;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fda96(r0, r1, r2, r3);
L08211664:
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = *(uint32_t *)(_frame + 1000);
    r5 = *(uint32_t *)(_frame + 1004);
    r6 = *(uint32_t *)(_frame + 1008);
    r7 = *(uint32_t *)(_frame + 1012);
    r8 = *(uint32_t *)(_frame + 1016);
    return r0;
L0821166c:
    r7 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 8));
    { int64_t _d = (int64_t)(r7) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000001u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082116d0;
L08211672:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    r0 = ext_08211584(r0, r1, r2, r3);
    r5 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08211664;
L0821167e:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 4)) = (uint32_t)r0;
    r1 = r7;
    r0 = ext_08288bbc(r0, r1, r2, r3);
    r8 = r0;
    if (r0 != 0) goto L082116da;
L0821168c:
    r0 = r5;
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0)) = (uint8_t)r7;
    r0 += 8;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    r0 = ext_0820e4aa(r0, r1, r2, r3);
    r0 = r8;
    r0 = ext_08210bb8(r0, r1, r2, r3);
    r1 = 0x08210BCDu;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    r0 = ext_0820eac0(r0, r1, r2, r3);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 164)) = (uint32_t)r0;
    if (r0 != 0) goto L082116bc;
L082116ae:
    r1 = 0x060757A7u;
    r2 = 0x0411u;
    r0 = r1 + 0x00000040u;
    r0 = ext_08267e20(r0, r1, r2, r3);
L082116bc:
    r0 = r5;
    r0 = ext_08210f54(r0, r1, r2, r3);
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r2;
L082116c6:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 164));
L082116ca:
    r0 = ext_0820ed9c(r0, r1, r2, r3);
    goto L08211664;
L082116d0:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4));
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08288bbc(r0, r1, r2, r3);
    goto L08211664;
L082116da:
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 4)) = (uint32_t)r3;
    r1 = 0x06075808u;
    r0 = 0x08339484u;
    r3 = r6;
    r2 = r7;
    r0 = ext_08309260(r0, r1, r2, r3);
    goto L08211664;
L082116ec:
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 972)) = (uint32_t)r3;
    *(volatile uint16_t *)((_frame + 976)) = (uint16_t)r3;
    r0 = ext_0820dfe4(r0, r1, r2, r3);
    r7 = r0;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4));
    r0 = ext_08288c64(r0, r1, r2, r3);
    r5 = r0;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4));
    r0 = ext_082107fc(r0, r1, r2, r3);
    r4 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08211664;
L0821170e:
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08210b48(r0, r1, r2, r3);
    r0 = ext_082651e4(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 4));
    r1 = r0;
    if (r3 == 0) goto L08211724;
L0821171e:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    r0 = ext_08212ca4(r0, r1, r2, r3);
L08211724:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7));
    r7 = sh_lsl(r3, 0x0000001Fu);
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L08211730;
L0821172a:
    r0 = r5;
    r0 = ext_0821315c(r0, r1, r2, r3);
L08211730:
    r0 = 0x8801001Eu;
    r0 = ext_081fcb20(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08211810;
L0821173a:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 4));
    { int64_t _d = (int64_t)(r4) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (r3)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08211810;
L08211740:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 168));
L08211744:
    r2 = 0x08310984u;
    r1 = 0x0000000Cu;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 952) + 0x00000024u;
    r0 = ext_083062e0(r0, r1, r2, r3);
    r0 = (uint32_t)(uintptr_t)(_frame + 952) + 0x00000024u;
    r7 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    r0 = ext_0820e4b2(r0, r1, r2, r3);
    r1 = (uint32_t)(uintptr_t)(_frame + 952) + 0x00000024u;
    r2 = r0 & 0xFFFFu;
    r0 = r7;
    r0 = ext_08288c94(r0, r1, r2, r3);
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 164));
    r0 = ext_0820ed9c(r0, r1, r2, r3);
    r7 = 0x00000000u;
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = 0x0000000Du;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 18));
    *(volatile uint8_t *)((_frame + 964)) = (uint8_t)r3;
    *(volatile uint32_t *)((_frame + 965)) = (uint32_t)r7;
    r0 = ext_08213398(r0, r1, r2, r3);
    *(volatile uint8_t *)((_frame + 965)) = (uint8_t)r0;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 164));
    r0 = ext_0820ec9c(r0, r1, r2, r3);
    r1 = (uint32_t)(uintptr_t)(_frame + 952) + 0x0000000Cu;
    *(volatile uint8_t *)((_frame + 967)) = (uint8_t)r0;
    r0 = r5;
    *(volatile uint8_t *)((_frame + 968)) = (uint8_t)r7;
    r0 = ext_082134a4(r0, r1, r2, r3);
    r0 = r5;
    r3 = r6;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fda96(r0, r1, r2, r3);
    r0 = r5;
    r1 = (uint32_t)(uintptr_t)(_frame + 952) + 0x00000014u;
    r0 = ext_0821f954(r0, r1, r2, r3);
    r5 = r0;
    if (r0 != 0) goto L08211806;
L082117b2:
    r3 = *(volatile uint16_t *)((_frame + 972));
    *(volatile uint32_t *)((_frame + 952)) = (uint32_t)r3;
    r1 = 0x06075850u;
    r3 = *(volatile uint16_t *)((_frame + 974));
    r0 = 0x08339484u;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r3 = *(volatile uint16_t *)((_frame + 974));
    { int64_t _d = (int64_t)(r3) - (0x00000047u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000047u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08211806;
L082117ce:
    r3 = *(volatile uint16_t *)((_frame + 972));
    { int64_t _d = (int64_t)(r3) - (0x0000F000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x0000F000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08211806;
L082117d8:
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (uint32_t)(uintptr_t)(_frame + 952) + 0x0000000Bu;
    r0 = 0xFC10u;
    *(volatile uint8_t *)((_frame + 963)) = (uint8_t)r2;
    r0 = ext_0826c5e0(r0, r1, r2, r3);
    r2 = 0x0830A63Eu;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2));
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 4));
    r3 = (uint32_t)(uintptr_t)(_frame + 952) + 0x0000001Cu;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)r3 + 0) = r0;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)r3 + 4) = r1;
    r3 += 8;
    r0 = (uint32_t)(uintptr_t)(_frame + 952) + 0x0000001Cu;
    r0 = ext_08275004(r0, r1, r2, r3);
    r0 = r5;
    r0 = ext_082773ec(r0, r1, r2, r3);
    r0 = 0x0821082Du;
    r0 = ext_0820bc84(r0, r1, r2, r3);
L08211806:
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 18));
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0821bc78(r0, r1, r2, r3);
    goto L08211664;
L08211810:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 164));
    r0 = ext_0820ec9c(r0, r1, r2, r3);
    r3 = r0;
    goto L08211744;
L08211854:
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4));
    *(volatile uint32_t *)((_frame + 980)) = (uint32_t)r3;
    *(volatile uint16_t *)((_frame + 984)) = (uint16_t)r3;
    r0 = ext_08288c64(r0, r1, r2, r3);
    r7 = r0;
    r0 = ext_082114b8(r0, r1, r2, r3);
    r5 = r0;
    if (r0 != 0) goto L0821187a;
L0821186c:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4));
    r0 = ext_082107fc(r0, r1, r2, r3);
    r5 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08211664;
L0821187a:
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r5 + 0x00000008u;
    r0 = (uint32_t)(uintptr_t)(_frame + 952) + 0x00000024u;
    *(volatile uint32_t *)((_frame + 988)) = (uint32_t)r4;
    *(volatile uint16_t *)((_frame + 992)) = (uint16_t)r4;
    r0 = ext_0820e4aa(r0, r1, r2, r3);
    r1 = r4;
    r0 = r5;
    r0 = ext_08210b48(r0, r1, r2, r3);
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 164));
    r2 = r4;
    r1 = 0x00000002u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0820ed9c(r0, r1, r2, r3);
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 20));
    r0 = sh_lsl(r3, 0x0000001Eu);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L082118ba;
L082118a8:
    r1 = 0x060758ABu;
    r0 = 0x08339484u;
    r2 = r4;
    r0 = ext_08309260(r0, r1, r2, r3);
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 20));
    r3 = (r3 & ~0x00000003u);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 20)) = (uint16_t)r3;
L082118ba:
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 18)) = (uint16_t)r4;
    r3 = 0x0000000Bu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r4;
    *(volatile uint8_t *)((_frame + 972)) = (uint8_t)r3;
    *(volatile uint8_t *)((_frame + 974)) = (uint8_t)r4;
    *(volatile uint8_t *)((_frame + 976)) = (uint8_t)r4;
    r0 = ext_08213398(r0, r1, r2, r3);
    r1 = (uint32_t)(uintptr_t)(_frame + 952) + 0x00000014u;
    *(volatile uint8_t *)((_frame + 973)) = (uint8_t)r0;
    r0 = (uint32_t)(uintptr_t)(_frame + 952) + 0x00000024u;
    r0 = ext_082134a4(r0, r1, r2, r3);
    r3 = r6;
    r2 = r4;
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 952) + 0x00000024u;
    r0 = ext_081fda96(r0, r1, r2, r3);
    r0 = ext_08212ec4(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r5) - (r0);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (r0)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082118f6;
L082118f2:
    r0 = ext_08212ed0(r0, r1, r2, r3);
L082118f6:
    r3 = 0x03FFFFF5u;
    { int64_t _d = (int64_t)(r6) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (r3)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08211902;
L082118fc:
    r0 = (uint32_t)(uintptr_t)(_frame + 952) + 0x00000024u;
    r0 = ext_0821484c(r0, r1, r2, r3);
L08211902:
    r1 = (uint32_t)(uintptr_t)(_frame + 952) + 0x0000001Cu;
    r0 = r7;
    r0 = ext_0821f954(r0, r1, r2, r3);
    if (r0 != 0) goto L08211938;
L0821190c:
    r3 = *(volatile uint16_t *)((_frame + 980));
    *(volatile uint32_t *)((_frame + 952)) = (uint32_t)r3;
    r1 = 0x060758FDu;
    r3 = *(volatile uint16_t *)((_frame + 982));
    r0 = 0x08339484u;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r3 = *(volatile uint16_t *)((_frame + 982));
    { int64_t _d = (int64_t)(r3) - (0x00000047u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000047u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08211938;
L08211928:
    r3 = *(volatile uint16_t *)((_frame + 980));
    { int64_t _d = (int64_t)(r3) - (0x0000F000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x0000F000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08211938;
L08211932:
    r0 = 0x00000002u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082773ec(r0, r1, r2, r3);
L08211938:
    r0 = 0x88010029u;
    r0 = ext_081fcb20(r0, r1, r2, r3);
L0821193e:
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08211664;
L08211944:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 4));
    { int64_t _d = (int64_t)(r5) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (r3)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08211664;
L0821194c:
    r0 = 0x88010029u;
    goto L08211c98;
L08211950:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4));
    r0 = ext_082107fc(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08211664;
L0821195c:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 4));
L0821195e:
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0 + 14)) = (uint16_t)r3;
    goto L08211664;
L08211962:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4));
    r0 = ext_082107fc(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08211664;
L0821196e:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 16)) = (uint8_t)r3;
    goto L08211664;
L08211974:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4));
    r0 = ext_082107fc(r0, r1, r2, r3);
    r5 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08211664;
L08211982:
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 164));
    r0 = ext_0820ed48(r0, r1, r2, r3);
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 20));
    r3 = (r3 | 0x00000001u);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 20)) = (uint16_t)r3;
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r5;
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082108c4(r0, r1, r2, r3);
    *(volatile uint8_t *)((_frame + 988)) = (uint8_t)r4;
    r0 = ext_081fdb00(r0, r1, r2, r3);
    r6 = r0;
    r0 = r5 + 0x00000008u;
    r0 = ext_081ff2b0(r0, r1, r2, r3);
    r3 = 0x14232CE8u;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3));
    if (r3 != 0) goto L08211a2a;
L082119b6:
    { int64_t _d = (int64_t)(r6) - (0x00000040u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000040u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08211a10;
L082119ba:
    r1 = (uint32_t)(uintptr_t)(_frame + 952) + 0x00000024u;
    r0 = ext_08277440(r0, r1, r2, r3);
    if (r0 != 0) goto L08211a10;
L082119c2:
    r3 = *(volatile uint8_t *)((_frame + 988));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08211a10;
L082119ca:
    r0 = ext_08212bc8(r0, r1, r2, r3);
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 20));
    r3 = (r3 | 0x00000080u);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 20)) = (uint16_t)r3;
L082119d6:
    r0 = ext_08210ae8(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000001u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L082119e6;
L082119de:
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x000000FFu;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081ff830(r0, r1, r2, r3);
L082119e6:
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08211158(r0, r1, r2, r3);
    r1 = r0;
    if (r0 != 0) goto L082119fa;
L082119f0:
    r3 = 0x082111B1u;
    r0 = 0x88010023u;
    r2 = 0x00000064u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fcd20(r0, r1, r2, r3);
L082119fa:
    r0 = ext_08212ec4(r0, r1, r2, r3);
    if (r0 != 0) goto L08211a06;
L08211a00:
    r0 = r5;
    r0 = ext_08212e8c(r0, r1, r2, r3);
L08211a06:
    r0 = ext_0821a174(r0, r1, r2, r3);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 170)) = (uint16_t)r0;
    goto L08211664;
L08211a10:
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 164));
    r1 = 0x00000003u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0820ed9c(r0, r1, r2, r3);
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L08211a1e:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 164));
    r1 = 0x00000082u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0820ed9c(r0, r1, r2, r3);
    goto L082119d6;
L08211a2a:
    r2 = r4;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 164));
    r1 = 0x00000003u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0820ed9c(r0, r1, r2, r3);
    r2 = r4;
    goto L08211a1e;
L08211a3a:
    r8 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4));
    r0 = r8;
    r0 = ext_082107fc(r0, r1, r2, r3);
    r5 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08211664;
L08211a4c:
    r7 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    r6 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 164));
    { int64_t _d = (int64_t)(r7) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000001u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08211a90;
L08211a56:
    r0 = r8;
    r0 = ext_08288c64(r0, r1, r2, r3);
    r3 = 0x0000000Eu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)((_frame + 988)) = (uint8_t)r3;
    *(volatile uint8_t *)((_frame + 990)) = (uint8_t)r7;
    r4 = r0;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 164));
    r0 = ext_0820ec9c(r0, r1, r2, r3);
    r7 = 0x00000000u;
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)((_frame + 991)) = (uint8_t)r0;
    r1 = (uint32_t)(uintptr_t)(_frame + 952) + 0x00000024u;
    r0 = r4;
    *(volatile uint8_t *)((_frame + 992)) = (uint8_t)r7;
    r0 = ext_082134a4(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 14));
    r3 = (r3 | 0x00000040u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 14)) = (uint8_t)r3;
    r2 = r7;
    r1 = 0x00000005u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082116c6;
L08211a90:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 14));
    r3 = (r3 & ~0x00000040u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 14)) = (uint8_t)r3;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000006u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082116c6;
L08211a9e:
    r5 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4));
    r0 = r5;
    r0 = ext_082107fc(r0, r1, r2, r3);
    r4 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08211664;
L08211aae:
    r0 = r5;
    r0 = ext_08288c64(r0, r1, r2, r3);
    r5 = 0x00000000u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = 0x0000000Eu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)((_frame + 988)) = (uint8_t)r3;
    *(volatile uint8_t *)((_frame + 990)) = (uint8_t)r5;
    r6 = r0;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 164));
    r0 = ext_0820ec9c(r0, r1, r2, r3);
    r1 = (uint32_t)(uintptr_t)(_frame + 952) + 0x00000024u;
    *(volatile uint8_t *)((_frame + 991)) = (uint8_t)r0;
    r0 = r6;
    *(volatile uint8_t *)((_frame + 992)) = (uint8_t)r5;
    r0 = ext_082134a4(r0, r1, r2, r3);
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 20));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 164));
    r3 = (r3 & ~0x00000003u);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 20)) = (uint16_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 14));
    r3 = (r3 & ~0x00000040u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 14)) = (uint8_t)r3;
    r1 = r5;
    r0 = r4;
    r0 = ext_082108c4(r0, r1, r2, r3);
    r2 = r5;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 164));
    r1 = 0x00000004u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0820ed9c(r0, r1, r2, r3);
    r1 = r5;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 164));
    r0 = ext_0820ed48(r0, r1, r2, r3);
    r0 = r4 + 0x00000008u;
    *(volatile uint8_t *)((_frame + 980)) = (uint8_t)r5;
    r0 = ext_081ff2b0(r0, r1, r2, r3);
    r1 = (uint32_t)(uintptr_t)(_frame + 952) + 0x0000001Cu;
    r0 = ext_08277440(r0, r1, r2, r3);
    if (r0 != 0) goto L08211b3a;
L08211b20:
    r3 = *(volatile uint8_t *)((_frame + 980));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08211b3a;
L08211b28:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 20));
    r1 = sh_lsl(r3, 0x00000018u);
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L08211b3a;
L08211b2e:
    r0 = ext_08212bc8(r0, r1, r2, r3);
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 20));
    r3 = (r3 & ~0x00000080u);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 20)) = (uint16_t)r3;
L08211b3a:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 20));
    r2 = sh_lsl(r3, 0x00000017u);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L08211b4c;
L08211b40:
    r3 = (r3 & ~0x00000100u);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 20)) = (uint16_t)r3;
    r0 = r4;
    r0 = ext_082109f4(r0, r1, r2, r3);
L08211b4c:
    r0 = ext_08210ae8(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000001u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L08211b5c;
L08211b54:
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x000000FFu;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081ff830(r0, r1, r2, r3);
L08211b5c:
    r0 = ext_08210ae8(r0, r1, r2, r3);
    if (r0 != 0) goto L08211b6e;
L08211b62:
    r5 = 0x14232D58u;
    *(volatile uint8_t *)((_frame + 972)) = (uint8_t)r0;
    r6 = 0x00000005u;
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L08211b6a:
    { int64_t _d = (int64_t)(r6) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000001u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
    if (!fZ) goto L08211bc4;
L08211b6e:
    r0 = ext_08212ec4(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r4) - (r0);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (r0)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08211664;
L08211b78:
    r4 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 18));
    { int64_t _d = (int64_t)(r4) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000000u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08211664;
L08211b80:
    r5 = 0x14232D58u;
L08211b82:
    { int64_t _d = (int64_t)(r4) - (0x00000004u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000004u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08211664;
L08211b88:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 20));
    r6 = sh_lsl(r3, 0x0000001Fu);
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L08211b98;
L08211b8e:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 18));
    if (r3 == 0) goto L08211b98;
L08211b92:
    r0 = r5;
    r0 = ext_08212e8c(r0, r1, r2, r3);
L08211b98:
    { uint64_t _s = (uint64_t)(r4) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    { uint64_t _s = (uint64_t)(r5) + (0x000000ACu);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x000000ACu) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    goto L08211b82;
L08211bc4:
    r0 = r5 + 0x00000008u;
    r0 = ext_081ff2b0(r0, r1, r2, r3);
    if (r0 == 0) goto L08211be0;
L08211bce:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 20));
    r7 = sh_lsl(r3, 0x00000015u);
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L08211be0;
L08211bd4:
    r3 = (r3 & ~0x00000400u);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 20)) = (uint16_t)r3;
    r1 = (uint32_t)(uintptr_t)(_frame + 952) + 0x00000014u;
    r0 = ext_082754a0(r0, r1, r2, r3);
L08211be0:
    { uint64_t _s = (uint64_t)(r5) + (0x000000ACu);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x000000ACu) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    goto L08211b6a;
L08211be4:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4));
    r0 = ext_082107fc(r0, r1, r2, r3);
    r5 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08211664;
L08211bf2:
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    r0 = ext_082122d0(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ittt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 20));
    }
    if (fZ) {
        r3 = (r3 | 0x00000004u);
    }
    if (fZ) {
        *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 20)) = (uint16_t)r3;
    }
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08211664;
L08211c0e:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 164));
    r0 = ext_0820f298(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08211664;
L08211c1c:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 20));
    r2 = (r3 & 0x00000003u);
    { int64_t _d = (int64_t)(r2) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000003u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08211664;
L08211c28:
    r3 = (r3 & ~0x00000002u);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 20)) = (uint16_t)r3;
    r2 = r0;
    r1 = 0x00000082u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082116c6;
L08211c34:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4));
    r0 = ext_082107fc(r0, r1, r2, r3);
    r5 = r0;
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    r0 = ext_08212388(r0, r1, r2, r3);
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 18));
    { int64_t _d = (int64_t)(r3) - (0x00000040u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000040u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08211664;
L08211c4a:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 164));
    r0 = ext_0820f298(r0, r1, r2, r3);
    r1 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08211664;
L08211c5a:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 20));
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 164));
    r2 = (r3 & 0x00000001u);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* itet: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r2 = r1;
    }
    if (fZ) {
        r1 = 0x00000007u;
    }
    if (!fZ) {
        r1 = 0x00000082u;
    }
    goto L082116ca;
L08211c6e:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4));
    r0 = ext_082107fc(r0, r1, r2, r3);
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    r5 = r0;
    r0 = ext_082123c4(r0, r1, r2, r3);
    r0 = 0x14232D58u;
    r3 = 0x2FA0BE83u;
    { int64_t _d = (int64_t)(r5) - (r0);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (r0)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    r5 = sh_asr(r5, 0x00000002u);
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r5 = r3 * r5;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = r5 + 0x00000100u;
    r0 = r5;
    r0 = ext_081fcb20(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08211664;
L08211c96:
    r0 = r5;
L08211c98:
    r0 = ext_081fce0c(r0, r1, r2, r3);
    goto L08211664;
L08211c9e:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4));
    r0 = ext_082107fc(r0, r1, r2, r3);
    r1 = r4;
    r5 = r0;
    r0 = ext_08212494(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 6));
    if (r3 != 0) goto L08211cb6;
L08211cb0:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 162)) = (uint8_t)r3;
L08211cb6:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 20));
    r5 = sh_lsl(r3, 0x0000001Bu);
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L08211664;
L08211cbe:
    r0 = 0x0000008Cu;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0820e492(r0, r1, r2, r3);
    r5 = r0;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4));
    r0 = ext_08288c64(r0, r1, r2, r3);
    r1 = r0;
    { int64_t _d = (int64_t)(r5) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000000u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08211664;
L08211cd4:
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r5;
    r0 = ext_0820e4aa(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 6)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 5));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 7)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 6));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 8)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 7));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 9)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 8));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 10)) = (uint8_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 10));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 12)) = (uint16_t)r3;
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 79)) = (uint8_t)r3;
    r2 = 0x00000040u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r4 + 0x0000000Cu;
    r0 = r5 + 0x0000000Eu;
    r0 = ext_0820e4aa(r0, r1, r2, r3);
L08211d08:
    r0 = 0xF8122004u;
    r2 = 0x0000008Cu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r5;
    r0 = ext_082522c0(r0, r1, r2, r3);
    r0 = r5;
L08211d14:
    r0 = ext_0820e486(r0, r1, r2, r3);
    goto L08211664;
L08211d1a:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4));
    r0 = ext_082107fc(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08211664;
L08211d26:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0 + 14));
    if (r2 == 0) goto L08211d32;
L08211d2c:
    r3 = (r3 | 0x00000008u);
    goto L0821195e;
L08211d32:
    r3 = (r3 & ~0x00000008u);
    goto L0821195e;
L08211d38:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4));
    r0 = ext_082107fc(r0, r1, r2, r3);
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0 + 20));
    r4 = sh_lsl(r3, 0x0000001Au);
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (fN) goto L08211664;
L08211d46:
    r3 = (r3 | 0x00000020u);
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0 + 20)) = (uint16_t)r3;
    r1 = r0 + 0x00000008u;
    r0 = r2;
    r0 = ext_0821b39c(r0, r1, r2, r3);
    goto L08211664;
L08211d5a:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 70));
L08211d5e:
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4));
    { uint64_t _s = (uint64_t)(r4) + (0x00000006u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000006u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    r0 = ext_0821092c(r0, r1, r2, r3);
    goto L08211664;
L08211d6a:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 71));
    goto L08211d5e;
L08211d70:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4));
    r0 = ext_082107fc(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 168)) = (uint8_t)r3;
    r5 = r0;
    r0 = 0x8801001Eu;
    r0 = ext_081fcb20(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08211664;
L08211d8a:
    r3 = 0x08210EF1u;
    r0 = 0x8801001Eu;
    r2 = 0x00000050u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r5;
    r0 = ext_081fcd20(r0, r1, r2, r3);
    goto L08211664;
L08211d98:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4));
    r0 = ext_082107fc(r0, r1, r2, r3);
    r4 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08211664;
L08211da6:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0 + 20));
    r1 = sh_lsl(r3, 0x0000001Bu);
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L08211664;
L08211dae:
    r0 = 0x0000008Cu;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0820e492(r0, r1, r2, r3);
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 20));
    r3 = (r3 & ~0x00000010u);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 20)) = (uint16_t)r3;
    r5 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08211664;
L08211dc4:
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r4 + 0x00000008u;
    r0 = ext_0820e4aa(r0, r1, r2, r3);
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 79)) = (uint8_t)r3;
    goto L08211d08;
L08211dd6:
    r0 = 0x0000008Cu;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0820e492(r0, r1, r2, r3);
    r5 = r0;
    if (r0 == 0) goto L08211e04;
L08211de0:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4));
    r0 = ext_08288c64(r0, r1, r2, r3);
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r0;
    r0 = r5;
    r0 = ext_0820e4aa(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    r0 = 0xF8122003u;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 6)) = (uint8_t)r3;
    r2 = 0x0000008Cu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r5;
    r0 = ext_082522c0(r0, r1, r2, r3);
    r0 = r5;
    r0 = ext_0820e486(r0, r1, r2, r3);
L08211e04:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4));
    r0 = ext_082107fc(r0, r1, r2, r3);
    r5 = r0;
    r0 = 0x88010029u;
    r0 = ext_081fcb20(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08211664;
L08211e1a:
    goto L0821193e;
L08211e1c:
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 952) + 0x00000024u;
    r0 = ext_0820e48e(r0, r1, r2, r3);
    r5 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    r0 = r5;
    r0 = ext_0820e4b2(r0, r1, r2, r3);
    r1 = 0x06075959u;
    r3 = r0 & 0xFFFFu;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x08339484u;
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = 0x083109D2u;
    r0 = ext_081cb184(r0, r1, r2, r3);
    r1 = 0x083109D2u;
    r2 = r0;
    r0 = r5;
    r0 = ext_0820e4ae(r0, r1, r2, r3);
    r7 = r0;
    if (r0 == 0) goto L08211e66;
L08211e4e:
    r0 = 0x083109D8u;
    r0 = ext_081cb184(r0, r1, r2, r3);
    r1 = 0x083109D8u;
    r2 = r0;
    r0 = r5;
    r0 = ext_0820e4ae(r0, r1, r2, r3);
    if (r0 != 0) goto L08211eaa;
L08211e60:
    r0 = 0x083109D8u;
    r7 = 0x00000001u;
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08211e68;
L08211e66:
    r0 = 0x083109D2u;
L08211e68:
    r0 = ext_081cb184(r0, r1, r2, r3);
    r1 = 0x24000001u;
    r3 = r0 & 0xFFu;
L08211e70:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + r3));
    { int64_t _d = (int64_t)(r2) - (0x00000020u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000020u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    r2 = r2 & 0xFFu;
    { int64_t _d = (int64_t)(r2) - (0x0000001Du);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x0000001Du)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = r5 + r3;
    if ((fC && !fZ)) goto L08211e86;
L08211e7e:
    r2 = r1 >> (r2 & 0xFFu);
    r2 = sh_lsl(r2, 0x0000001Fu);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (fN) goto L08211ee6;
L08211e86:
    r2 = 0x08310D4Cu;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + (r7 << 3)));
    *(volatile uint8_t *)((_frame + 988)) = (uint8_t)r2;
    { int64_t _d = (int64_t)(r2) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000002u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08211eaa;
L08211e94:
    r1 = 0x06075990u;
    r0 = 0x08339484u;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r6;
    r0 = ext_0820e4b6(r0, r1, r2, r3);
    *(volatile uint8_t *)((_frame + 989)) = (uint8_t)r0;
L08211eaa:
    r0 = 0x0000008Cu;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4));
    r0 = ext_0820e492(r0, r1, r2, r3);
    r4 = r0;
    r0 = r5;
    r0 = ext_08288c64(r0, r1, r2, r3);
    r1 = r0;
    { int64_t _d = (int64_t)(r4) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000000u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08211664;
L08211ec2:
    r3 = *(volatile uint8_t *)((_frame + 988));
    { int64_t _d = (int64_t)(r3) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000002u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08211ee2;
L08211eca:
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r4;
    r0 = ext_0820e4aa(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)((_frame + 989));
    r0 = 0xF8122006u;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 6)) = (uint8_t)r3;
    r2 = 0x0000008Cu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r4;
    r0 = ext_082522c0(r0, r1, r2, r3);
L08211ee2:
    r0 = r4;
    goto L08211d14;
L08211ee6:
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r3 = r3 & 0xFFu;
    goto L08211e70;
L08211eec:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 5));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08211664;
L08211ef4:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4));
    r0 = ext_082107fc(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08211664;
L08211f00:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 17));
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    r3 = (r3 | r2);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 17)) = (uint8_t)r3;
    goto L08211664;
    return r0;
}

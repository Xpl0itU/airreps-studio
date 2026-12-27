/*
 * boot_08003720 — boot region, flash 0x08003720, entry of shared-body
 * unit span [0x08003720, 0x08003F3E).
 * GENERATED candidate (Task HO, gen_band.py sim backend with the
 * descent floor at the unit base) from the original:
 *   0x08003720  push.w {r4, r5, r6, r7, r8, sb, sl, fp, lr}
 *   0x08003724  sub sp, #0x44
 *   0x08003726  ldr r3, [r0, #0x2c]
 *   0x08003728  str r3, [sp, #0x24]
 *   0x0800372a  ldr r3, [r0, #0x28]
 *   0x0800372c  str r3, [sp, #8]
 *   0x0800372e  ldr r3, [sp, #0x24]
 *   0x08003730  ldr.w fp, [r0, #0x18]
 *   0x08003734  str r1, [sp, #0x28]
 *   0x08003736  mov r4, r0
 *   0x08003738  str r2, [sp, #0x3c]
 *   0x0800373a  cbnz r3, #0x800374e
 *   0x0800373c  ldr r2, [sp, #8]
 *   0x0800373e  ldr r3, [r0, #4]
 *   0x08003740  subs r3, r3, r2
 *   0x08003742  sub.w r2, r1, fp
 *   0x08003746  cmp r2, r3
 *   0x08003748  itt hi
 *   0x0800374a  add r3, fp
 *   0x0800374c  str r3, [sp, #0x28]
 *   0x0800374e  ldr r3, [r4, #0x30]
 *   0x08003750  str r3, [sp, #4]
 *   0x08003752  ldr r3, [r4, #0x34]
 *   0x08003754  str r3, [sp, #0xc]
 *   0x08003756  ldr r3, [r4, #0x38]
 *   0x08003758  str r3, [sp, #0x10]
 *   0x0800375a  ldr r3, [r4, #0x3c]
 *   0x0800375c  str r3, [sp, #0x1c]
 *   0x0800375e  ldrb r3, [r4]
 *   0x08003760  str r3, [sp, #0x30]
 *   0x08003762  ldr r0, [sp, #0x30]
 *   0x08003764  ldrb r2, [r4, #1]
 *   0x08003766  ldrb r7, [r4, #2]
 *   0x08003768  ldr r1, [r4, #0xc]
 *   0x0800376a  ldr.w sb, [r4, #0x40]
 *   0x0800376e  mov.w r3, #0x100
 *   0x08003772  lsl.w r2, r3, r2
 *   0x08003776  lsrs r3, r0
 *   0x08003778  subs r3, r2, r3
 *   0x0800377a  str r3, [sp, #0x34]
 *   0x0800377c  ldr r3, [r4, #0x10]
 *   0x0800377e  str r3, [sp, #0x14]
 *   0x08003780  mov.w r0, #-1
 *   0x08003784  ldr r3, [r4, #0x14]
 *   0x08003786  str r3, [sp, #0x18]
 *   0x08003788  lsls r0, r7
 *   0x0800378a  ldrd r3, r5, [r4, #0x1c]
 *   0x0800378e  mvns r0, r0
 *   0x08003790  ldr r2, [r4, #0x24]
 *   0x08003792  str r0, [sp, #0x38]
 *   0x08003794  mov.w sl, #0
 *   0x08003798  ldr r0, [sp, #0x38]
 *   0x0800379a  ldr r7, [sp, #8]
 *   0x0800379c  ands r7, r0
 *   0x0800379e  lsls r0, r7, #4
 *   0x080037a0  add.w r7, sb, r7, lsl #4
 *   0x080037a4  add.w r7, r7, #-0x80000000
 *   0x080037a8  cmp.w r5, #0x1000000
 *   0x080037ac  sub.w r7, r7, #0x100
 *   0x080037b0  str r0, [sp, #0x2c]
 *   0x080037b2  it lo
 *   0x080037b4  ldrb r0, [r3], #1
 *   0x080037b8  ldrh.w lr, [r1, r7, lsl #1]
 *   0x080037bc  itt lo
 *   0x080037be  lsls r5, r5, #8
 *   0x080037c0  orr.w r2, r0, r2, lsl #8
 *   0x080037c4  lsrs r0, r5, #0xb
 *   0x080037c6  mul r0, lr, r0
 *   0x080037ca  cmp r0, r2
 *   0x080037cc  lsl.w ip, r7, #1
 *   0x080037d0  bls.w #0x8003938
 *   0x080037d4  rsb.w r5, lr, #0x800
 *   0x080037d8  add.w lr, lr, r5, lsr #5
 *   0x080037dc  strh.w lr, [r1, r7, lsl #1]
 *   0x080037e0  ldr r5, [sp, #0x24]
 *   0x080037e2  ldr r7, [sp, #8]
 *   0x080037e4  orrs r5, r7
 *   0x080037e6  add.w ip, r1, #0x280
 *   0x080037ea  beq #0x800380c
 *   0x080037ec  lsls r7, r7, #8
 *   0x080037ee  cmp.w fp, #0
 *   0x080037f2  bne #0x8003884
 *   0x080037f4  ldr r5, [sp, #0x18]
 *   0x080037f6  subs r5, #1
 *   0x080037f8  ldr r6, [sp, #0x14]
 *   0x080037fa  ldrb r5, [r6, r5]
 *   0x080037fc  ldr r6, [sp, #0x34]
 *   0x080037fe  add r5, r7
 *   0x08003800  ands r5, r6
 *   0x08003802  ldr r6, [sp, #0x30]
 *   0x08003804  movs r7, #6
 *   0x08003806  lsls r5, r6
 *   0x08003808  mla ip, r7, r5, ip
 *   0x0800380c  ldr r5, [sp, #8]
 *   0x0800380e  cmp.w sb, #6
 *   0x08003812  add.w r5, r5, #1
 *   0x08003816  str r5, [sp, #8]
 *   0x08003818  bhi #0x800389c
 *   0x0800381a  cmp.w sb, #3
 *   0x0800381e  ite ls
 *   0x08003820  sub.w sb, sb, sb
 *   0x08003824  sub.w sb, sb, #3
 *   0x08003828  movs r5, #1
 *   0x0800382a  cmp.w r0, #0x1000000
 *   0x0800382e  lsl.w r5, r5, #1
 *   0x08003832  it lo
 *   0x08003834  ldrb lr, [r3], #1
 *   0x08003838  ldrh.w r7, [ip, r5]
 *   0x0800383c  itt lo
 *   0x0800383e  lsls r0, r0, #8
 *   0x08003840  orr.w r2, lr, r2, lsl #8
 *   0x08003844  lsr.w lr, r0, #0xb
 *   0x08003848  mul lr, r7, lr
 *   0x0800384c  cmp lr, r2
 *   0x0800384e  add.w r8, ip, r5
 *   0x08003852  bls #0x800388a
 *   0x08003854  rsb.w r0, r7, #0x800
 *   0x08003858  add.w r7, r7, r0, lsr #5
 *   0x0800385c  uxth r7, r7
 *   0x0800385e  mov r0, lr
 *   0x08003860  cmp r5, #0xff
 *   0x08003862  strh.w r7, [r8]
 *   0x08003866  bls #0x800382a
 *   0x08003868  ldr r6, [sp, #0x14]
 *   0x0800386a  strb.w r5, [r6, fp]
 *   0x0800386e  mov r5, r0
 *   0x08003870  add.w fp, fp, #1
 *   0x08003874  ldr r0, [sp, #0x28]
 *   0x08003876  cmp r0, fp
 *   0x08003878  bls.w #0x8003e34
 *   0x0800387c  ldr r0, [sp, #0x3c]
 *   0x0800387e  cmp r0, r3
 *   0x08003880  bhi #0x8003798
 *   0x08003882  b #0x8003e34
 *   0x08003884  add.w r5, fp, #-1
 *   0x08003888  b #0x80037f8
 *   0x0800388a  sub.w r7, r7, r7, lsr #5
 *   0x0800388e  sub.w r0, r0, lr
 *   0x08003892  sub.w r2, r2, lr
 *   0x08003896  uxth r7, r7
 *   0x08003898  adds r5, #1
 *   0x0800389a  b #0x8003860
 *   0x0800389c  ldr r7, [sp, #4]
 *   0x0800389e  ldr r6, [sp, #0x18]
 *   0x080038a0  ldr r5, [sp, #4]
 *   0x080038a2  cmp fp, r7
 *   0x080038a4  it hs
 *   0x080038a6  movs r6, #0
 *   0x080038a8  mov r7, r6
 *   0x080038aa  ldr r6, [sp, #0x14]
 *   0x080038ac  sub.w r5, fp, r5
 *   0x080038b0  add r5, r6
 *   0x080038b2  cmp.w sb, #0xa
 *   0x080038b6  ldrb r5, [r5, r7]
 *   0x080038b8  str r5, [sp, #0x20]
 *   0x080038ba  ite lo
 *   0x080038bc  movs r5, #3
 *   0x080038be  movs r5, #6
 *   0x080038c0  sub.w sb, sb, r5
 *   0x080038c4  mov.w r8, #0x100
 *   0x080038c8  movs r5, #1
 *   0x080038ca  ldr r6, [sp, #0x20]
 *   0x080038cc  lsls r6, r6, #1
 *   0x080038ce  add.w r7, r8, r5
 *   0x080038d2  str r6, [sp, #0x20]
 *   0x080038d4  and.w r6, r6, r8
 *   0x080038d8  cmp.w r0, #0x1000000
 *   0x080038dc  add r7, r6
 *   0x080038de  it lo
 *   0x080038e0  ldrb lr, [r3], #1
 *   0x080038e4  str r6, [sp, #0x2c]
 *   0x080038e6  it lo
 *   0x080038e8  lsls r0, r0, #8
 *   0x080038ea  add.w r6, ip, r7, lsl #1
 *   0x080038ee  ldrh.w r7, [ip, r7, lsl #1]
 *   0x080038f2  it lo
 *   0x080038f4  orr.w r2, lr, r2, lsl #8
 *   0x080038f8  lsr.w lr, r0, #0xb
 *   0x080038fc  mul lr, r7, lr
 *   0x08003900  cmp lr, r2
 *   0x08003902  lsl.w r5, r5, #1
 *   0x08003906  bls #0x8003922
 *   0x08003908  rsb.w r0, r7, #0x800
 *   0x0800390c  add.w r7, r7, r0, lsr #5
 *   0x08003910  ldr r0, [sp, #0x2c]
 *   0x08003912  uxth r7, r7
 *   0x08003914  eor.w r8, r8, r0
 *   0x08003918  mov r0, lr
 *   0x0800391a  cmp r5, #0xff
 *   0x0800391c  strh r7, [r6]
 *   0x0800391e  bls #0x80038ca
 *   0x08003920  b #0x8003868
 *   0x08003922  sub.w r7, r7, r7, lsr #5
 *   0x08003926  ldr.w r8, [sp, #0x2c]
 *   0x0800392a  sub.w r0, r0, lr
 *   0x0800392e  sub.w r2, r2, lr
 *   0x08003932  uxth r7, r7
 *   0x08003934  adds r5, #1
 *   0x08003936  b #0x800391a
 *   0x08003938  sub.w lr, lr, lr, lsr #5
 *   0x0800393c  subs r5, r5, r0
 *   0x0800393e  strh.w lr, [r1, r7, lsl #1]
 *   0x08003942  cmp.w r5, #0x1000000
 *   0x08003946  add.w r8, sb, #0x10
 *   0x0800394a  sub.w r2, r2, r0
 *   0x0800394e  it lo
 *   0x08003950  ldrb r0, [r3], #1
 *   0x08003954  ldrh.w lr, [r1, r8, lsl #1]
 *   0x08003958  itt lo
 *   0x0800395a  lsls r5, r5, #8
 *   0x0800395c  orr.w r2, r0, r2, lsl #8
 *   0x08003960  lsrs r0, r5, #0xb
 *   0x08003962  mul r0, lr, r0
 *   0x08003966  cmp r0, r2
 *   0x08003968  lsl.w r7, r8, #1
 *   0x0800396c  bls.w #0x8003b08
 *   0x08003970  rsb.w r5, lr, #0x800
 *   0x08003974  add.w lr, lr, r5, lsr #5
 *   0x08003978  strh.w lr, [r1, r8, lsl #1]
 *   0x0800397c  ldr r5, [sp, #4]
 *   0x0800397e  str r5, [sp, #0x20]
 *   0x08003980  add.w sb, sb, #0xc
 *   0x08003984  sub.w r7, r1, #0x600
 *   0x08003988  cmp.w r0, #0x1000000
 *   0x0800398c  it lo
 *   0x0800398e  ldrb r5, [r3], #1
 *   0x08003992  ldrh r6, [r7]
 *   0x08003994  itt lo
 *   0x08003996  lsls r0, r0, #8
 *   0x08003998  orr.w r2, r5, r2, lsl #8
 *   0x0800399c  lsrs r5, r0, #0xb
 *   0x0800399e  muls r5, r6, r5
 *   0x080039a0  cmp r5, r2
 *   0x080039a2  bls.w #0x8003c7c
 *   0x080039a6  rsb.w r0, r6, #0x800
 *   0x080039aa  add.w r6, r6, r0, lsr #5
 *   0x080039ae  ldr r0, [sp, #0x2c]
 *   0x080039b0  strh r6, [r7]
 *   0x080039b2  mov.w ip, #0
 *   0x080039b6  add.w r6, r7, r0, lsl #1
 *   0x080039ba  mov.w r8, #8
 *   0x080039be  movs r0, #1
 *   0x080039c0  cmp.w r5, #0x1000000
 *   0x080039c4  lsl.w r0, r0, #1
 *   0x080039c8  it lo
 *   0x080039ca  ldrb lr, [r3], #1
 *   0x080039ce  ldrh r7, [r6, r0]
 *   0x080039d0  itt lo
 *   0x080039d2  lsls r5, r5, #8
 *   0x080039d4  orr.w r2, lr, r2, lsl #8
 *   0x080039d8  lsr.w lr, r5, #0xb
 *   0x080039dc  mul lr, r7, lr
 *   0x080039e0  cmp lr, r2
 *   0x080039e2  add.w sl, r6, r0
 *   0x080039e6  bls.w #0x8003cd4
 *   0x080039ea  rsb.w r5, r7, #0x800
 *   0x080039ee  add.w r7, r7, r5, lsr #5
 *   0x080039f2  uxth r7, r7
 *   0x080039f4  mov r5, lr
 *   0x080039f6  cmp r0, r8
 *   0x080039f8  strh.w r7, [sl]
 *   0x080039fc  blo #0x80039c0
 *   0x080039fe  sub.w ip, ip, r8
 *   0x08003a02  cmp.w sb, #0xb
 *   0x08003a06  add.w sl, ip, r0
 *   0x08003a0a  bls.w #0x8003eb8
 *   0x08003a0e  cmp.w sl, #3
 *   0x08003a12  itte ls
 *   0x08003a14  add.w ip, sl, #1
 *   0x08003a18  lsl.w ip, ip, #7
 *   0x08003a1c  mov.w ip, #0x200
 *   0x08003a20  movs r0, #1
 *   0x08003a22  lsls r0, r0, #1
 *   0x08003a24  cmp.w r5, #0x1000000
 *   0x08003a28  add.w lr, ip, r0
 *   0x08003a2c  it lo
 *   0x08003a2e  ldrb r7, [r3], #1
 *   0x08003a32  ldrh.w r6, [r1, lr]
 *   0x08003a36  itt lo
 *   0x08003a38  lsls r5, r5, #8
 *   0x08003a3a  orr.w r2, r7, r2, lsl #8
 *   0x08003a3e  lsrs r7, r5, #0xb
 *   0x08003a40  muls r7, r6, r7
 *   0x08003a42  cmp r7, r2
 *   0x08003a44  bls.w #0x8003ce6
 *   0x08003a48  rsb.w r5, r6, #0x800
 *   0x08003a4c  add.w r6, r6, r5, lsr #5
 *   0x08003a50  uxth r6, r6
 *   0x08003a52  mov r5, r7
 *   0x08003a54  cmp r0, #0x3f
 *   0x08003a56  strh.w r6, [r1, lr]
 *   0x08003a5a  bls #0x8003a22
 *   0x08003a5c  subs r0, #0x40
 *   0x08003a5e  cmp r0, #3
 *   0x08003a60  bls #0x8003ad0
 *   0x08003a62  and r8, r0, #1
 *   0x08003a66  cmp r0, #0xd
 *   0x08003a68  lsr.w r7, r0, #1
 *   0x08003a6c  orr r8, r8, #2
 *   0x08003a70  bhi.w #0x8003d08
 *   0x08003a74  subs r7, #1
 *   0x08003a76  lsl.w r8, r8, r7
 *   0x08003a7a  add.w r6, r8, #1
 *   0x08003a7e  movs r0, #1
 *   0x08003a80  lsl.w r8, r6, #1
 *   0x08003a84  sub.w r8, r8, #0xd00
 *   0x08003a88  cmp.w r5, #0x1000000
 *   0x08003a8c  str r0, [sp, #4]
 *   0x08003a8e  itt lo
 *   0x08003a90  lsls r5, r5, #8
 *   0x08003a92  ldrb r0, [r3], #1
 *   0x08003a96  ldrh.w ip, [r1, r8]
 *   0x08003a9a  lsr.w lr, r5, #0xb
 *   0x08003a9e  it lo
 *   0x08003aa0  orr.w r2, r0, r2, lsl #8
 *   0x08003aa4  mul lr, ip, lr
 *   0x08003aa8  ldr r0, [sp, #4]
 *   0x08003aaa  cmp lr, r2
 *   0x08003aac  lsl.w r0, r0, #1
 *   0x08003ab0  bls.w #0x8003cf4
 *   0x08003ab4  rsb.w r5, ip, #0x800
 *   0x08003ab8  add.w ip, ip, r5, lsr #5
 *   0x08003abc  ldr r5, [sp, #4]
 *   0x08003abe  uxth.w ip, ip
 *   0x08003ac2  add r6, r5
 *   0x08003ac4  mov r5, lr
 *   0x08003ac6  subs r7, #1
 *   0x08003ac8  strh.w ip, [r1, r8]
 *   0x08003acc  bne #0x8003a80
 *   0x08003ace  subs r0, r6, r0
 *   0x08003ad0  adds r6, r0, #1
 *   0x08003ad2  str r6, [sp, #4]
 *   0x08003ad4  ldr r6, [sp, #0x24]
 *   0x08003ad6  mov ip, r6
 *   0x08003ad8  ldr r6, [sp, #8]
 *   0x08003ada  cmp.w sb, #0x13
 *   0x08003ade  ite lo
 *   0x08003ae0  mov.w sb, #7
 *   0x08003ae4  mov.w sb, #0xa
 *   0x08003ae8  cmp.w ip, #0
 *   0x08003aec  it eq
 *   0x08003aee  mov ip, r6
 *   0x08003af0  cmp r0, ip
 *   0x08003af2  blo.w #0x8003f10
 *   0x08003af6  ldr r1, [sp, #0x10]
 *   0x08003af8  str r1, [sp, #0x1c]
 *   0x08003afa  ldr r1, [sp, #0xc]
 *   0x08003afc  str r1, [sp, #0x10]
 *   0x08003afe  ldr r1, [sp, #0x20]
 *   0x08003b00  str r1, [sp, #0xc]
 *   0x08003b02  addw sl, sl, #0x202
 *   0x08003b06  b #0x8003e34
 *   0x08003b08  sub.w lr, lr, lr, lsr #5
 *   0x08003b0c  subs r5, r5, r0
 *   0x08003b0e  strh.w lr, [r1, r8, lsl #1]
 *   0x08003b12  cmp.w r5, #0x1000000
 *   0x08003b16  add.w r8, r7, #0x18
 *   0x08003b1a  sub.w r2, r2, r0
 *   0x08003b1e  it lo
 *   0x08003b20  ldrb r0, [r3], #1
 *   0x08003b24  ldrh.w lr, [r1, r8]
 *   0x08003b28  itt lo
 *   0x08003b2a  lsls r5, r5, #8
 *   0x08003b2c  orr.w r2, r0, r2, lsl #8
 *   0x08003b30  lsrs r0, r5, #0xb
 *   0x08003b32  mul r0, lr, r0
 *   0x08003b36  cmp r0, r2
 *   0x08003b38  bls #0x8003bdc
 *   0x08003b3a  rsb.w r5, lr, #0x800
 *   0x08003b3e  add.w lr, lr, r5, lsr #5
 *   0x08003b42  strh.w lr, [r1, r8]
 *   0x08003b46  cmp.w r0, #0x1000000
 *   0x08003b4a  sub.w ip, ip, #0xa00
 *   0x08003b4e  it lo
 *   0x08003b50  ldrb r5, [r3], #1
 *   0x08003b54  ldrh.w r7, [r1, ip]
 *   0x08003b58  itt lo
 *   0x08003b5a  lsls r0, r0, #8
 *   0x08003b5c  orr.w r2, r5, r2, lsl #8
 *   0x08003b60  lsrs r5, r0, #0xb
 *   0x08003b62  muls r5, r7, r5
 *   0x08003b64  cmp r5, r2
 *   0x08003b66  bls #0x8003bac
 *   0x08003b68  rsb.w r0, r7, #0x800
 *   0x08003b6c  add.w r7, r7, r0, lsr #5
 *   0x08003b70  strh.w r7, [r1, ip]
 *   0x08003b74  ldr r6, [sp, #0x18]
 *   0x08003b76  ldr r7, [sp, #4]
 *   0x08003b78  ldr r0, [sp, #4]
 *   0x08003b7a  cmp fp, r7
 *   0x08003b7c  it hs
 *   0x08003b7e  movs r6, #0
 *   0x08003b80  mov r7, r6
 *   0x08003b82  ldr r6, [sp, #0x14]
 *   0x08003b84  sub.w r0, fp, r0
 *   0x08003b88  add r0, r6
 *   0x08003b8a  cmp.w sb, #7
 *   0x08003b8e  ldrb r0, [r0, r7]
 *   0x08003b90  strb.w r0, [r6, fp]
 *   0x08003b94  ldr r0, [sp, #8]
 *   0x08003b96  add.w r0, r0, #1
 *   0x08003b9a  add.w fp, fp, #1
 *   0x08003b9e  str r0, [sp, #8]
 *   0x08003ba0  ite lo
 *   0x08003ba2  mov.w sb, #9
 *   0x08003ba6  mov.w sb, #0xb
 *   0x08003baa  b #0x8003874
 *   0x08003bac  sub.w r7, r7, r7, lsr #5
 *   0x08003bb0  ldr r6, [sp, #4]
 *   0x08003bb2  strh.w r7, [r1, ip]
 *   0x08003bb6  subs r0, r0, r5
 *   0x08003bb8  subs r2, r2, r5
 *   0x08003bba  ldr r5, [sp, #0xc]
 *   0x08003bbc  str r5, [sp, #4]
 *   0x08003bbe  str r6, [sp, #0xc]
 *   0x08003bc0  ldr r5, [sp, #0xc]
 *   0x08003bc2  str r5, [sp, #0x20]
 *   0x08003bc4  cmp.w sb, #7
 *   0x08003bc8  ldr r5, [sp, #4]
 *   0x08003bca  str r5, [sp, #0xc]
 *   0x08003bcc  ite lo
 *   0x08003bce  mov.w sb, #8
 *   0x08003bd2  mov.w sb, #0xb
 *   0x08003bd6  sub.w r7, r1, #0xa00
 *   0x08003bda  b #0x8003988
 *   0x08003bdc  sub.w lr, lr, lr, lsr #5
 *   0x08003be0  subs r5, r5, r0
 *   0x08003be2  strh.w lr, [r1, r8]
 *   0x08003be6  cmp.w r5, #0x1000000
 *   0x08003bea  add.w lr, r7, #0x30
 *   0x08003bee  sub.w r2, r2, r0
 *   0x08003bf2  it lo
 *   0x08003bf4  ldrb r0, [r3], #1
 *   0x08003bf8  ldrh.w ip, [r1, lr]
 *   0x08003bfc  itt lo
 *   0x08003bfe  lsls r5, r5, #8
 *   0x08003c00  orr.w r2, r0, r2, lsl #8
 *   0x08003c04  lsrs r0, r5, #0xb
 *   0x08003c06  mul r0, ip, r0
 *   0x08003c0a  cmp r0, r2
 *   0x08003c0c  bls #0x8003c1c
 *   0x08003c0e  rsb.w r5, ip, #0x800
 *   0x08003c12  add.w ip, ip, r5, lsr #5
 *   0x08003c16  strh.w ip, [r1, lr]
 *   0x08003c1a  b #0x8003bc0
 *   0x08003c1c  sub.w ip, ip, ip, lsr #5
 *   0x08003c20  subs r5, r5, r0
 *   0x08003c22  strh.w ip, [r1, lr]
 *   0x08003c26  cmp.w r5, #0x1000000
 *   0x08003c2a  add.w r7, r7, #0x48
 *   0x08003c2e  sub.w r2, r2, r0
 *   0x08003c32  it lo
 *   0x08003c34  ldrb r0, [r3], #1
 *   0x08003c38  ldrh.w ip, [r1, r7]
 *   0x08003c3c  itt lo
 *   0x08003c3e  lsls r5, r5, #8
 *   0x08003c40  orr.w r2, r0, r2, lsl #8
 *   0x08003c44  lsrs r0, r5, #0xb
 *   0x08003c46  mul r0, ip, r0
 *   0x08003c4a  cmp r0, r2
 *   0x08003c4c  bls #0x8003c64
 *   0x08003c4e  rsb.w r5, ip, #0x800
 *   0x08003c52  add.w ip, ip, r5, lsr #5
 *   0x08003c56  ldrd r5, r6, [sp, #0xc]
 *   0x08003c5a  strh.w ip, [r1, r7]
 *   0x08003c5e  str r6, [sp, #0xc]
 *   0x08003c60  str r5, [sp, #0x10]
 *   0x08003c62  b #0x8003bc0
 *   0x08003c64  ldr r6, [sp, #0x1c]
 *   0x08003c66  subs r2, r2, r0
 *   0x08003c68  sub.w ip, ip, ip, lsr #5
 *   0x08003c6c  subs r0, r5, r0
 *   0x08003c6e  ldr r5, [sp, #0xc]
 *   0x08003c70  str r6, [sp, #0xc]
 *   0x08003c72  ldr r6, [sp, #0x10]
 *   0x08003c74  strh.w ip, [r1, r7]
 *   0x08003c78  str r6, [sp, #0x1c]
 *   0x08003c7a  b #0x8003c60
 *   0x08003c7c  subs r0, r0, r5
 *   0x08003c7e  sub.w r6, r6, r6, lsr #5
 *   0x08003c82  cmp.w r0, #0x1000000
 *   0x08003c86  strh r6, [r7]
 *   0x08003c88  sub.w r2, r2, r5
 *   0x08003c8c  it lo
 *   0x08003c8e  ldrb r5, [r3], #1
 *   0x08003c92  ldrh r6, [r7, #0x10]
 *   0x08003c94  itt lo
 *   0x08003c96  lsls r0, r0, #8
 *   0x08003c98  orr.w r2, r5, r2, lsl #8
 *   0x08003c9c  lsrs r5, r0, #0xb
 *   0x08003c9e  muls r5, r6, r5
 *   0x08003ca0  cmp r5, r2
 *   0x08003ca2  bls #0x8003cbc
 *   0x08003ca4  rsb.w r0, r6, #0x800
 *   0x08003ca8  add.w r6, r6, r0, lsr #5
 *   0x08003cac  strh r6, [r7, #0x10]
 *   0x08003cae  ldr r6, [sp, #0x2c]
 *   0x08003cb0  adds r6, #8
 *   0x08003cb2  add.w r6, r7, r6, lsl #1
 *   0x08003cb6  mov.w ip, #8
 *   0x08003cba  b #0x80039ba
 *   0x08003cbc  sub.w r6, r6, r6, lsr #5
 *   0x08003cc0  subs r2, r2, r5
 *   0x08003cc2  strh r6, [r7, #0x10]
 *   0x08003cc4  subs r5, r0, r5
 *   0x08003cc6  add.w r6, r7, #0x200
 *   0x08003cca  mov.w ip, #0x10
 *   0x08003cce  mov.w r8, #0x100
 *   0x08003cd2  b #0x80039be
 *   0x08003cd4  sub.w r7, r7, r7, lsr #5
 *   0x08003cd8  sub.w r5, r5, lr
 *   0x08003cdc  sub.w r2, r2, lr
 *   0x08003ce0  uxth r7, r7
 *   0x08003ce2  adds r0, #1
 *   0x08003ce4  b #0x80039f6
 *   0x08003ce6  sub.w r6, r6, r6, lsr #5
 *   0x08003cea  subs r5, r5, r7
 *   0x08003cec  subs r2, r2, r7
 *   0x08003cee  uxth r6, r6
 *   0x08003cf0  adds r0, #1
 *   0x08003cf2  b #0x8003a54
 *   0x08003cf4  sub.w ip, ip, ip, lsr #5
 *   0x08003cf8  sub.w r5, r5, lr
 *   0x08003cfc  sub.w r2, r2, lr
 *   0x08003d00  uxth.w ip, ip
 *   0x08003d04  add r6, r0
 *   0x08003d06  b #0x8003ac6
 *   0x08003d08  subs r7, #5
 *   0x08003d0a  cmp.w r5, #0x1000000
 *   0x08003d0e  ittt lo
 *   0x08003d10  ldrb r0, [r3], #1
 *   0x08003d14  lsls r5, r5, #8
 *   0x08003d16  orr.w r2, r0, r2, lsl #8
 *   0x08003d1a  lsrs r5, r5, #1
 *   0x08003d1c  subs r2, r2, r5
 *   0x08003d1e  lsl.w r8, r8, #1
 *   0x08003d22  add.w r8, r8, #1
 *   0x08003d26  and.w r0, r5, r2, asr #31
 *   0x08003d2a  subs r7, #1
 *   0x08003d2c  add.w r8, r8, r2, asr #31
 *   0x08003d30  add r2, r0
 *   0x08003d32  bne #0x8003d0a
 *   0x08003d34  cmp.w r5, #0x1000000
 *   0x08003d38  it lo
 *   0x08003d3a  ldrb r0, [r3], #1
 *   0x08003d3e  ldrh r6, [r1, #2]
 *   0x08003d40  it lo
 *   0x08003d42  lsls r5, r5, #8
 *   0x08003d44  lsr.w r7, r5, #0xb
 *   0x08003d48  it lo
 *   0x08003d4a  orr.w r2, r0, r2, lsl #8
 *   0x08003d4e  muls r7, r6, r7
 *   0x08003d50  cmp r7, r2
 *   0x08003d52  lsl.w r8, r8, #4
 *   0x08003d56  bls.w #0x8003e8a
 *   0x08003d5a  rsb.w r0, r6, #0x800
 *   0x08003d5e  add.w r6, r6, r0, lsr #5
 *   0x08003d62  uxth r6, r6
 *   0x08003d64  movs r0, #2
 *   0x08003d66  cmp.w r7, #0x1000000
 *   0x08003d6a  strh r6, [r1, #2]
 *   0x08003d6c  it lo
 *   0x08003d6e  ldrb r5, [r3], #1
 *   0x08003d72  ldrh.w ip, [r1, r0, lsl #1]
 *   0x08003d76  itt lo
 *   0x08003d78  lsls r7, r7, #8
 *   0x08003d7a  orr.w r2, r5, r2, lsl #8
 *   0x08003d7e  lsrs r5, r7, #0xb
 *   0x08003d80  mul r5, ip, r5
 *   0x08003d84  cmp r5, r2
 *   0x08003d86  lsl.w lr, r0, #1
 *   0x08003d8a  bls.w #0x8003e98
 *   0x08003d8e  rsb.w r6, ip, #0x800
 *   0x08003d92  add.w ip, ip, r6, lsr #5
 *   0x08003d96  uxth.w ip, ip
 *   0x08003d9a  adds r0, #2
 *   0x08003d9c  strh.w ip, [r1, lr]
 *   0x08003da0  cmp.w r5, #0x1000000
 *   0x08003da4  it lo
 *   0x08003da6  ldrb r6, [r3], #1
 *   0x08003daa  ldrh.w ip, [r1, r0, lsl #1]
 *   0x08003dae  it lo
 *   0x08003db0  lsls r5, r5, #8
 *   0x08003db2  lsr.w r7, r5, #0xb
 *   0x08003db6  it lo
 *   0x08003db8  orr.w r2, r6, r2, lsl #8
 *   0x08003dbc  mul r7, ip, r7
 *   0x08003dc0  cmp r7, r2
 *   0x08003dc2  lsl.w lr, r0, #1
 *   0x08003dc6  bls #0x8003ea8
 *   0x08003dc8  rsb.w r5, ip, #0x800
 *   0x08003dcc  add.w ip, ip, r5, lsr #5
 *   0x08003dd0  uxth.w ip, ip
 *   0x08003dd4  adds r0, #4
 *   0x08003dd6  strh.w ip, [r1, lr]
 *   0x08003dda  cmp.w r7, #0x1000000
 *   0x08003dde  it lo
 *   0x08003de0  ldrb r5, [r3], #1
 *   0x08003de4  ldrh.w r6, [r1, r0, lsl #1]
 *   0x08003de8  itt lo
 *   0x08003dea  lsls r7, r7, #8
 *   0x08003dec  orr.w r2, r5, r2, lsl #8
 *   0x08003df0  lsrs r5, r7, #0xb
 *   0x08003df2  muls r5, r6, r5
 *   0x08003df4  cmp r5, r2
 *   0x08003df6  it hi
 *   0x08003df8  rsb.w r7, r6, #0x800
 *   0x08003dfc  lsl.w ip, r0, #1
 *   0x08003e00  itett hi
 *   0x08003e02  add.w r6, r6, r7, lsr #5
 *   0x08003e06  sub.w r6, r6, r6, lsr #5
 *   0x08003e0a  subs r0, #8
 *   0x08003e0c  uxth r6, r6
 *   0x08003e0e  it ls
 *   0x08003e10  uxth r6, r6
 *   0x08003e12  orr.w r0, r8, r0
 *   0x08003e16  it ls
 *   0x08003e18  subs r2, r2, r5
 *   0x08003e1a  strh.w r6, [r1, ip]
 *   0x08003e1e  it ls
 *   0x08003e20  subs r5, r7, r5
 *   0x08003e22  adds r6, r0, #1
 *   0x08003e24  bne.w #0x8003ad0
 *   0x08003e28  ldr r1, [sp, #0x20]
 *   0x08003e2a  str r1, [sp, #4]
 *   0x08003e2c  sub.w sb, sb, #0xc
 *   0x08003e30  mov.w sl, #0x112
 *   0x08003e34  cmp.w r5, #0x1000000
 *   0x08003e38  it lo
 *   0x08003e3a  ldrb r1, [r3], #1
 *   0x08003e3e  str.w sl, [r4, #0x44]
 *   0x08003e42  it lo
 *   0x08003e44  lsls r5, r5, #8
 *   0x08003e46  strd r3, r5, [r4, #0x1c]
 *   0x08003e4a  ldr r3, [sp, #8]
 *   0x08003e4c  str r3, [r4, #0x28]
 *   0x08003e4e  ldr r3, [sp, #4]
 *   0x08003e50  str r3, [r4, #0x30]
 *   0x08003e52  ldr r3, [sp, #0xc]
 *   0x08003e54  str r3, [r4, #0x34]
 *   0x08003e56  ldr r3, [sp, #0x10]
 *   0x08003e58  str r3, [r4, #0x38]
 *   0x08003e5a  ldr r3, [sp, #0x1c]
 *   0x08003e5c  str.w fp, [r4, #0x18]
 *   0x08003e60  strd r3, sb, [r4, #0x3c]
 *   0x08003e64  ldr r3, [r4, #0x2c]
 *   0x08003e66  it lo
 *   0x08003e68  orr.w r2, r1, r2, lsl #8
 *   0x08003e6c  cmp.w sl, #0x200
 *   0x08003e70  str r2, [r4, #0x24]
 *   0x08003e72  ite lo
 *   0x08003e74  movs r0, #0
 *   0x08003e76  movs r0, #1
 *   0x08003e78  cbnz r3, #0x8003e84
 *   0x08003e7a  ldr r3, [r4, #4]
 *   0x08003e7c  ldr r2, [sp, #8]
 *   0x08003e7e  cmp r2, r3
 *   0x08003e80  it hs
 *   0x08003e82  str r3, [r4, #0x2c]
 *   0x08003e84  add sp, #0x44
 *   0x08003e86  pop.w {r4, r5, r6, r7, r8, sb, sl, fp, pc}
 *   0x08003e8a  sub.w r6, r6, r6, lsr #5
 *   0x08003e8e  subs r2, r2, r7
 *   0x08003e90  uxth r6, r6
 *   0x08003e92  subs r7, r5, r7
 *   0x08003e94  movs r0, #3
 *   0x08003e96  b #0x8003d66
 *   0x08003e98  sub.w ip, ip, ip, lsr #5
 *   0x08003e9c  subs r2, r2, r5
 *   0x08003e9e  uxth.w ip, ip
 *   0x08003ea2  adds r0, #4
 *   0x08003ea4  subs r5, r7, r5
 *   0x08003ea6  b #0x8003d9c
 *   0x08003ea8  sub.w ip, ip, ip, lsr #5
 *   0x08003eac  subs r2, r2, r7
 *   0x08003eae  uxth.w ip, ip
 *   0x08003eb2  adds r0, #8
 *   0x08003eb4  subs r7, r5, r7
 *   0x08003eb6  b #0x8003dd6
 *   0x08003eb8  ldr r0, [sp, #0x20]
 *   0x08003eba  str r0, [sp, #4]
 *   0x08003ebc  ldr r0, [sp, #0x28]
 *   0x08003ebe  subs.w ip, r0, fp
 *   0x08003ec2  add.w sl, sl, #2
 *   0x08003ec6  beq #0x8003e34
 *   0x08003ec8  ldr r7, [sp, #4]
 *   0x08003eca  ldr r0, [sp, #4]
 *   0x08003ecc  ldr r6, [sp, #0x18]
 *   0x08003ece  cmp ip, sl
 *   0x08003ed0  it hs
 *   0x08003ed2  mov ip, sl
 *   0x08003ed4  sub.w r0, fp, r0
 *   0x08003ed8  cmp fp, r7
 *   0x08003eda  it hs
 *   0x08003edc  movs r6, #0
 *   0x08003ede  add r0, r6
 *   0x08003ee0  ldr r6, [sp, #8]
 *   0x08003ee2  add r6, ip
 *   0x08003ee4  str r6, [sp, #8]
 *   0x08003ee6  ldr r6, [sp, #0x18]
 *   0x08003ee8  subs r7, r6, r0
 *   0x08003eea  ldr r6, [sp, #0x14]
 *   0x08003eec  cmp ip, r7
 *   0x08003eee  sub.w sl, sl, ip
 *   0x08003ef2  add.w r7, r6, fp
 *   0x08003ef6  bhi #0x8003f1e
 *   0x08003ef8  sub.w r0, r0, fp
 *   0x08003efc  add.w lr, r7, ip
 *   0x08003f00  add fp, ip
 *   0x08003f02  ldrb.w ip, [r7, r0]
 *   0x08003f06  strb ip, [r7], #1
 *   0x08003f0a  cmp lr, r7
 *   0x08003f0c  bne #0x8003f02
 *   0x08003f0e  b #0x8003874
 *   0x08003f10  ldr r0, [sp, #0x10]
 *   0x08003f12  str r0, [sp, #0x1c]
 *   0x08003f14  ldr r0, [sp, #0xc]
 *   0x08003f16  str r0, [sp, #0x10]
 *   0x08003f18  ldr r0, [sp, #0x20]
 *   0x08003f1a  str r0, [sp, #0xc]
 *   0x08003f1c  b #0x8003ebc
 *   0x08003f1e  add.w lr, ip, r7
 *   0x08003f22  ldr r6, [sp, #0x14]
 *   0x08003f24  ldrb.w r8, [r6, r0]
 *   0x08003f28  strb r8, [r7], #1
 *   0x08003f2c  ldr r6, [sp, #0x18]
 *   0x08003f2e  adds r0, #1
 *   0x08003f30  cmp r6, r0
 *   0x08003f32  it eq
 *   0x08003f34  movs r0, #0
 *   0x08003f36  cmp lr, r7
 *   0x08003f38  bne #0x8003f22
 *   0x08003f3a  add fp, ip
 *   0x08003f3c  b #0x8003874
 * Proof decides: this file converts nothing until
 * bootregion_probe.py records C-semantic for the entry.
 */
#include <stdint.h>
#include <stddef.h>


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
__attribute__((section(".text.func_08003720"), used))
uint32_t boot_08003720(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08003720;
L08003720:
    *(uint32_t *)(_frame + 988) = r4;
    *(uint32_t *)(_frame + 992) = r5;
    *(uint32_t *)(_frame + 996) = r6;
    *(uint32_t *)(_frame + 1000) = r7;
    *(uint32_t *)(_frame + 1004) = r8;
    *(uint32_t *)(_frame + 1008) = r9;
    *(uint32_t *)(_frame + 1012) = r10;
    *(uint32_t *)(_frame + 1016) = r11;
    *(uint32_t *)(_frame + 1020) = lr_;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 44));
    *(volatile uint32_t *)((_frame + 956)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 40));
    *(volatile uint32_t *)((_frame + 928)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)((_frame + 956));
    r11 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 24));
    *(volatile uint32_t *)((_frame + 960)) = (uint32_t)r1;
    r4 = r0;
    *(volatile uint32_t *)((_frame + 980)) = (uint32_t)r2;
    if (r3 != 0) goto L0800374e;
L0800373c:
    r2 = *(volatile uint32_t *)((_frame + 928));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 4));
    { int64_t _d = (int64_t)(r3) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r2)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r2 = r1 - r11;
    { int64_t _d = (int64_t)(r2) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r3)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* itt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((fC && !fZ)) {
        r3 = r3 + r11;
    }
    if ((fC && !fZ)) {
        *(volatile uint32_t *)((_frame + 960)) = (uint32_t)r3;
    }
L0800374e:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 48));
    *(volatile uint32_t *)((_frame + 924)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 52));
    *(volatile uint32_t *)((_frame + 932)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 56));
    *(volatile uint32_t *)((_frame + 936)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 60));
    *(volatile uint32_t *)((_frame + 948)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4));
    *(volatile uint32_t *)((_frame + 968)) = (uint32_t)r3;
    r0 = *(volatile uint32_t *)((_frame + 968));
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1));
    r7 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 2));
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 12));
    r9 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 64));
    r3 = 0x00000100u;
    r2 = r3 << (r2 & 0xFFu);
    r3 = sh_lsr(r3, r0);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    { int64_t _d = (int64_t)(r2) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r3)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    *(volatile uint32_t *)((_frame + 972)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 16));
    *(volatile uint32_t *)((_frame + 940)) = (uint32_t)r3;
    r0 = 0xFFFFFFFFu;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 20));
    *(volatile uint32_t *)((_frame + 944)) = (uint32_t)r3;
    r0 = sh_lsl(r0, r7);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 28));
    r5 = *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r4 + 28)) + 4);
    r0 = ~r0;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 36));
    *(volatile uint32_t *)((_frame + 976)) = (uint32_t)r0;
    r10 = 0x00000000u;
L08003798:
    r0 = *(volatile uint32_t *)((_frame + 976));
    r7 = *(volatile uint32_t *)((_frame + 928));
    r7 = (r7 & r0);
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = sh_lsl(r7, 0x00000004u);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r7 = r9 + sh_lsl(r7, 4u);
    r7 = r7 + 0x80000000u;
    { int64_t _d = (int64_t)(r5) - (0x01000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x01000000u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = r7 - 0x00000100u;
    *(volatile uint32_t *)((_frame + 964)) = (uint32_t)r0;
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fC) {
        r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3));
        r3 += 1;
    }
    lr_ = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r1 + (r7 << 1)));
    /* itt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fC) {
        r5 = r5 << (0x00000008u & 0xFFu);
    }
    if (!fC) {
        r2 = (r0 | sh_lsl(r2, 8u));
    }
    r0 = sh_lsr(r5, 0x0000000Bu);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r0 = lr_ * r0;
    { int64_t _d = (int64_t)(r0) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (r2)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r12 = r7 << (0x00000001u & 0xFFu);
    if ((!fC || fZ)) goto L08003938;
L080037d4:
    r5 = 0x00000800u - lr_;
    lr_ = lr_ + sh_lsr(r5, 5u);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r1 + (r7 << 1))) = (uint16_t)lr_;
    r5 = *(volatile uint32_t *)((_frame + 956));
    r7 = *(volatile uint32_t *)((_frame + 928));
    r5 = (r5 | r7);
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r12 = r1 + 0x00000280u;
    if (fZ) goto L0800380c;
L080037ec:
    r7 = sh_lsl(r7, 0x00000008u);
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    { int64_t _d = (int64_t)(r11) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r11) ^ (0x00000000u)) & ((r11) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08003884;
L080037f4:
    r5 = *(volatile uint32_t *)((_frame + 944));
    { int64_t _d = (int64_t)(r5) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000001u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
L080037f8:
    r6 = *(volatile uint32_t *)((_frame + 940));
    r5 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + r5));
    r6 = *(volatile uint32_t *)((_frame + 972));
    r5 = r5 + r7;
    r5 = (r5 & r6);
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = *(volatile uint32_t *)((_frame + 968));
    r7 = 0x00000006u;
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = sh_lsl(r5, r6);
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r12 = r7 * r5 + r12;
L0800380c:
    r5 = *(volatile uint32_t *)((_frame + 928));
    { int64_t _d = (int64_t)(r9) - (0x00000006u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r9) ^ (0x00000006u)) & ((r9) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = r5 + 0x00000001u;
    *(volatile uint32_t *)((_frame + 928)) = (uint32_t)r5;
    if ((fC && !fZ)) goto L0800389c;
L0800381a:
    { int64_t _d = (int64_t)(r9) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r9) ^ (0x00000003u)) & ((r9) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((!fC || fZ)) {
        r9 = r9 - r9;
    }
    if ((fC && !fZ)) {
        r9 = r9 - 0x00000003u;
    }
    r5 = 0x00000001u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0800382a:
    { int64_t _d = (int64_t)(r0) - (0x01000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x01000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = r5 << (0x00000001u & 0xFFu);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fC) {
        lr_ = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3));
        r3 += 1;
    }
    r7 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r12 + r5));
    /* itt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fC) {
        r0 = r0 << (0x00000008u & 0xFFu);
    }
    if (!fC) {
        r2 = (lr_ | sh_lsl(r2, 8u));
    }
    lr_ = r0 >> (0x0000000Bu & 0xFFu);
    lr_ = r7 * lr_;
    { int64_t _d = (int64_t)(lr_) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((lr_) ^ (r2)) & ((lr_) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r8 = r12 + r5;
    if ((!fC || fZ)) goto L0800388a;
L08003854:
    r0 = 0x00000800u - r7;
    r7 = r7 + sh_lsr(r0, 5u);
    r7 = r7 & 0xFFFFu;
    r0 = lr_;
L08003860:
    { int64_t _d = (int64_t)(r5) - (0x000000FFu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x000000FFu)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r8)) = (uint16_t)r7;
    if ((!fC || fZ)) goto L0800382a;
L08003868:
    r6 = *(volatile uint32_t *)((_frame + 940));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + r11)) = (uint8_t)r5;
    r5 = r0;
    r11 = r11 + 0x00000001u;
L08003874:
    r0 = *(volatile uint32_t *)((_frame + 960));
    { int64_t _d = (int64_t)(r0) - (r11);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (r11)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L08003e34;
L0800387c:
    r0 = *(volatile uint32_t *)((_frame + 980));
    { int64_t _d = (int64_t)(r0) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (r3)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L08003798;
L08003882:
    goto L08003e34;
L08003884:
    r5 = r11 + 0xFFFFFFFFu;
    goto L080037f8;
L0800388a:
    r7 = r7 - sh_lsr(r7, 5u);
    r0 = r0 - lr_;
    r2 = r2 - lr_;
    r7 = r7 & 0xFFFFu;
    { uint64_t _s = (uint64_t)(r5) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    goto L08003860;
L0800389c:
    r7 = *(volatile uint32_t *)((_frame + 924));
    r6 = *(volatile uint32_t *)((_frame + 944));
    r5 = *(volatile uint32_t *)((_frame + 924));
    { int64_t _d = (int64_t)(r11) - (r7);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r11) ^ (r7)) & ((r11) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fC) {
        r6 = 0x00000000u;
    }
    r7 = r6;
    r6 = *(volatile uint32_t *)((_frame + 940));
    r5 = r11 - r5;
    r5 = r5 + r6;
    { int64_t _d = (int64_t)(r9) - (0x0000000Au);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r9) ^ (0x0000000Au)) & ((r9) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + r7));
    *(volatile uint32_t *)((_frame + 952)) = (uint32_t)r5;
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fC) {
        r5 = 0x00000003u;
    }
    if (fC) {
        r5 = 0x00000006u;
    }
    r9 = r9 - r5;
    r8 = 0x00000100u;
    r5 = 0x00000001u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L080038ca:
    r6 = *(volatile uint32_t *)((_frame + 952));
    r6 = sh_lsl(r6, 0x00000001u);
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r7 = r8 + r5;
    *(volatile uint32_t *)((_frame + 952)) = (uint32_t)r6;
    r6 = (r6 & r8);
    { int64_t _d = (int64_t)(r0) - (0x01000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x01000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = r7 + r6;
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fC) {
        lr_ = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3));
        r3 += 1;
    }
    *(volatile uint32_t *)((_frame + 964)) = (uint32_t)r6;
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fC) {
        r0 = r0 << (0x00000008u & 0xFFu);
    }
    r6 = r12 + sh_lsl(r7, 1u);
    r7 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r12 + (r7 << 1)));
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fC) {
        r2 = (lr_ | sh_lsl(r2, 8u));
    }
    lr_ = r0 >> (0x0000000Bu & 0xFFu);
    lr_ = r7 * lr_;
    { int64_t _d = (int64_t)(lr_) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((lr_) ^ (r2)) & ((lr_) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = r5 << (0x00000001u & 0xFFu);
    if ((!fC || fZ)) goto L08003922;
L08003908:
    r0 = 0x00000800u - r7;
    r7 = r7 + sh_lsr(r0, 5u);
    r0 = *(volatile uint32_t *)((_frame + 964));
    r7 = r7 & 0xFFFFu;
    r8 = (r8 ^ r0);
    r0 = lr_;
L0800391a:
    { int64_t _d = (int64_t)(r5) - (0x000000FFu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x000000FFu)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6)) = (uint16_t)r7;
    if ((!fC || fZ)) goto L080038ca;
L08003920:
    goto L08003868;
L08003922:
    r7 = r7 - sh_lsr(r7, 5u);
    r8 = *(volatile uint32_t *)((_frame + 964));
    r0 = r0 - lr_;
    r2 = r2 - lr_;
    r7 = r7 & 0xFFFFu;
    { uint64_t _s = (uint64_t)(r5) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    goto L0800391a;
L08003938:
    lr_ = lr_ - sh_lsr(lr_, 5u);
    { int64_t _d = (int64_t)(r5) - (r0);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (r0)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r1 + (r7 << 1))) = (uint16_t)lr_;
    { int64_t _d = (int64_t)(r5) - (0x01000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x01000000u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r8 = r9 + 0x00000010u;
    r2 = r2 - r0;
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fC) {
        r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3));
        r3 += 1;
    }
    lr_ = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r1 + (r8 << 1)));
    /* itt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fC) {
        r5 = r5 << (0x00000008u & 0xFFu);
    }
    if (!fC) {
        r2 = (r0 | sh_lsl(r2, 8u));
    }
    r0 = sh_lsr(r5, 0x0000000Bu);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r0 = lr_ * r0;
    { int64_t _d = (int64_t)(r0) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (r2)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = r8 << (0x00000001u & 0xFFu);
    if ((!fC || fZ)) goto L08003b08;
L08003970:
    r5 = 0x00000800u - lr_;
    lr_ = lr_ + sh_lsr(r5, 5u);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r1 + (r8 << 1))) = (uint16_t)lr_;
    r5 = *(volatile uint32_t *)((_frame + 924));
    *(volatile uint32_t *)((_frame + 952)) = (uint32_t)r5;
    r9 = r9 + 0x0000000Cu;
    r7 = r1 - 0x00000600u;
L08003988:
    { int64_t _d = (int64_t)(r0) - (0x01000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x01000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fC) {
        r5 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3));
        r3 += 1;
    }
    r6 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r7));
    /* itt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fC) {
        r0 = r0 << (0x00000008u & 0xFFu);
    }
    if (!fC) {
        r2 = (r5 | sh_lsl(r2, 8u));
    }
    r5 = sh_lsr(r0, 0x0000000Bu);
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r5 = r6 * r5;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { int64_t _d = (int64_t)(r5) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (r2)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L08003c7c;
L080039a6:
    r0 = 0x00000800u - r6;
    r6 = r6 + sh_lsr(r0, 5u);
    r0 = *(volatile uint32_t *)((_frame + 964));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r7)) = (uint16_t)r6;
    r12 = 0x00000000u;
    r6 = r7 + sh_lsl(r0, 1u);
L080039ba:
    r8 = 0x00000008u;
L080039be:
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L080039c0:
    { int64_t _d = (int64_t)(r5) - (0x01000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x01000000u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r0 << (0x00000001u & 0xFFu);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fC) {
        lr_ = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3));
        r3 += 1;
    }
    r7 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6 + r0));
    /* itt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fC) {
        r5 = r5 << (0x00000008u & 0xFFu);
    }
    if (!fC) {
        r2 = (lr_ | sh_lsl(r2, 8u));
    }
    lr_ = r5 >> (0x0000000Bu & 0xFFu);
    lr_ = r7 * lr_;
    { int64_t _d = (int64_t)(lr_) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((lr_) ^ (r2)) & ((lr_) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r10 = r6 + r0;
    if ((!fC || fZ)) goto L08003cd4;
L080039ea:
    r5 = 0x00000800u - r7;
    r7 = r7 + sh_lsr(r5, 5u);
    r7 = r7 & 0xFFFFu;
    r5 = lr_;
L080039f6:
    { int64_t _d = (int64_t)(r0) - (r8);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (r8)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r10)) = (uint16_t)r7;
    if (!fC) goto L080039c0;
L080039fe:
    r12 = r12 - r8;
    { int64_t _d = (int64_t)(r9) - (0x0000000Bu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r9) ^ (0x0000000Bu)) & ((r9) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r10 = r12 + r0;
    if ((!fC || fZ)) goto L08003eb8;
L08003a0e:
    { int64_t _d = (int64_t)(r10) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r10) ^ (0x00000003u)) & ((r10) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* itte: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((!fC || fZ)) {
        r12 = r10 + 0x00000001u;
    }
    if ((!fC || fZ)) {
        r12 = r12 << (0x00000007u & 0xFFu);
    }
    if ((fC && !fZ)) {
        r12 = 0x00000200u;
    }
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L08003a22:
    r0 = sh_lsl(r0, 0x00000001u);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    { int64_t _d = (int64_t)(r5) - (0x01000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x01000000u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    lr_ = r12 + r0;
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fC) {
        r7 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3));
        r3 += 1;
    }
    r6 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r1 + lr_));
    /* itt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fC) {
        r5 = r5 << (0x00000008u & 0xFFu);
    }
    if (!fC) {
        r2 = (r7 | sh_lsl(r2, 8u));
    }
    r7 = sh_lsr(r5, 0x0000000Bu);
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r7 = r6 * r7;
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { int64_t _d = (int64_t)(r7) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (r2)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L08003ce6;
L08003a48:
    r5 = 0x00000800u - r6;
    r6 = r6 + sh_lsr(r5, 5u);
    r6 = r6 & 0xFFFFu;
    r5 = r7;
L08003a54:
    { int64_t _d = (int64_t)(r0) - (0x0000003Fu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x0000003Fu)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r1 + lr_)) = (uint16_t)r6;
    if ((!fC || fZ)) goto L08003a22;
L08003a5c:
    { int64_t _d = (int64_t)(r0) - (0x00000040u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000040u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    { int64_t _d = (int64_t)(r0) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000003u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L08003ad0;
L08003a62:
    r8 = (r0 & 0x00000001u);
    { int64_t _d = (int64_t)(r0) - (0x0000000Du);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x0000000Du)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = r0 >> (0x00000001u & 0xFFu);
    r8 = (r8 | 0x00000002u);
    if ((fC && !fZ)) goto L08003d08;
L08003a74:
    { int64_t _d = (int64_t)(r7) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000001u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = _res;
    r8 = r8 << (r7 & 0xFFu);
    r6 = r8 + 0x00000001u;
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L08003a80:
    r8 = r6 << (0x00000001u & 0xFFu);
    r8 = r8 - 0x00000D00u;
    { int64_t _d = (int64_t)(r5) - (0x01000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x01000000u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 924)) = (uint32_t)r0;
    /* itt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fC) {
        r5 = r5 << (0x00000008u & 0xFFu);
    }
    if (!fC) {
        r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3));
        r3 += 1;
    }
    r12 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r1 + r8));
    lr_ = r5 >> (0x0000000Bu & 0xFFu);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fC) {
        r2 = (r0 | sh_lsl(r2, 8u));
    }
    lr_ = r12 * lr_;
    r0 = *(volatile uint32_t *)((_frame + 924));
    { int64_t _d = (int64_t)(lr_) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((lr_) ^ (r2)) & ((lr_) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r0 << (0x00000001u & 0xFFu);
    if ((!fC || fZ)) goto L08003cf4;
L08003ab4:
    r5 = 0x00000800u - r12;
    r12 = r12 + sh_lsr(r5, 5u);
    r5 = *(volatile uint32_t *)((_frame + 924));
    r12 = r12 & 0xFFFFu;
    r6 = r6 + r5;
    r5 = lr_;
L08003ac6:
    { int64_t _d = (int64_t)(r7) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000001u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = _res;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r1 + r8)) = (uint16_t)r12;
    if (!fZ) goto L08003a80;
L08003ace:
    { int64_t _d = (int64_t)(r6) - (r0);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (r0)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
L08003ad0:
    { uint64_t _s = (uint64_t)(r0) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
    *(volatile uint32_t *)((_frame + 924)) = (uint32_t)r6;
    r6 = *(volatile uint32_t *)((_frame + 956));
    r12 = r6;
    r6 = *(volatile uint32_t *)((_frame + 928));
    { int64_t _d = (int64_t)(r9) - (0x00000013u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r9) ^ (0x00000013u)) & ((r9) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fC) {
        r9 = 0x00000007u;
    }
    if (fC) {
        r9 = 0x0000000Au;
    }
    { int64_t _d = (int64_t)(r12) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r12) ^ (0x00000000u)) & ((r12) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r12 = r6;
    }
    { int64_t _d = (int64_t)(r0) - (r12);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (r12)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fC) goto L08003f10;
L08003af6:
    r1 = *(volatile uint32_t *)((_frame + 936));
    *(volatile uint32_t *)((_frame + 948)) = (uint32_t)r1;
    r1 = *(volatile uint32_t *)((_frame + 932));
    *(volatile uint32_t *)((_frame + 936)) = (uint32_t)r1;
    r1 = *(volatile uint32_t *)((_frame + 952));
    *(volatile uint32_t *)((_frame + 932)) = (uint32_t)r1;
    r10 = r10 + 0x00000202u;
    goto L08003e34;
L08003b08:
    lr_ = lr_ - sh_lsr(lr_, 5u);
    { int64_t _d = (int64_t)(r5) - (r0);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (r0)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r1 + (r8 << 1))) = (uint16_t)lr_;
    { int64_t _d = (int64_t)(r5) - (0x01000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x01000000u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r8 = r7 + 0x00000018u;
    r2 = r2 - r0;
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fC) {
        r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3));
        r3 += 1;
    }
    lr_ = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r1 + r8));
    /* itt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fC) {
        r5 = r5 << (0x00000008u & 0xFFu);
    }
    if (!fC) {
        r2 = (r0 | sh_lsl(r2, 8u));
    }
    r0 = sh_lsr(r5, 0x0000000Bu);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r0 = lr_ * r0;
    { int64_t _d = (int64_t)(r0) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (r2)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L08003bdc;
L08003b3a:
    r5 = 0x00000800u - lr_;
    lr_ = lr_ + sh_lsr(r5, 5u);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r1 + r8)) = (uint16_t)lr_;
    { int64_t _d = (int64_t)(r0) - (0x01000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x01000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r12 = r12 - 0x00000A00u;
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fC) {
        r5 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3));
        r3 += 1;
    }
    r7 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r1 + r12));
    /* itt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fC) {
        r0 = r0 << (0x00000008u & 0xFFu);
    }
    if (!fC) {
        r2 = (r5 | sh_lsl(r2, 8u));
    }
    r5 = sh_lsr(r0, 0x0000000Bu);
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r5 = r7 * r5;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { int64_t _d = (int64_t)(r5) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (r2)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L08003bac;
L08003b68:
    r0 = 0x00000800u - r7;
    r7 = r7 + sh_lsr(r0, 5u);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r1 + r12)) = (uint16_t)r7;
    r6 = *(volatile uint32_t *)((_frame + 944));
    r7 = *(volatile uint32_t *)((_frame + 924));
    r0 = *(volatile uint32_t *)((_frame + 924));
    { int64_t _d = (int64_t)(r11) - (r7);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r11) ^ (r7)) & ((r11) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fC) {
        r6 = 0x00000000u;
    }
    r7 = r6;
    r6 = *(volatile uint32_t *)((_frame + 940));
    r0 = r11 - r0;
    r0 = r0 + r6;
    { int64_t _d = (int64_t)(r9) - (0x00000007u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r9) ^ (0x00000007u)) & ((r9) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + r7));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + r11)) = (uint8_t)r0;
    r0 = *(volatile uint32_t *)((_frame + 928));
    r0 = r0 + 0x00000001u;
    r11 = r11 + 0x00000001u;
    *(volatile uint32_t *)((_frame + 928)) = (uint32_t)r0;
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fC) {
        r9 = 0x00000009u;
    }
    if (fC) {
        r9 = 0x0000000Bu;
    }
    goto L08003874;
L08003bac:
    r7 = r7 - sh_lsr(r7, 5u);
    r6 = *(volatile uint32_t *)((_frame + 924));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r1 + r12)) = (uint16_t)r7;
    { int64_t _d = (int64_t)(r0) - (r5);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (r5)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    { int64_t _d = (int64_t)(r2) - (r5);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r5)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    r5 = *(volatile uint32_t *)((_frame + 932));
    *(volatile uint32_t *)((_frame + 924)) = (uint32_t)r5;
    *(volatile uint32_t *)((_frame + 932)) = (uint32_t)r6;
L08003bc0:
    r5 = *(volatile uint32_t *)((_frame + 932));
    *(volatile uint32_t *)((_frame + 952)) = (uint32_t)r5;
    { int64_t _d = (int64_t)(r9) - (0x00000007u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r9) ^ (0x00000007u)) & ((r9) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = *(volatile uint32_t *)((_frame + 924));
    *(volatile uint32_t *)((_frame + 932)) = (uint32_t)r5;
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fC) {
        r9 = 0x00000008u;
    }
    if (fC) {
        r9 = 0x0000000Bu;
    }
    r7 = r1 - 0x00000A00u;
    goto L08003988;
L08003bdc:
    lr_ = lr_ - sh_lsr(lr_, 5u);
    { int64_t _d = (int64_t)(r5) - (r0);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (r0)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r1 + r8)) = (uint16_t)lr_;
    { int64_t _d = (int64_t)(r5) - (0x01000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x01000000u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    lr_ = r7 + 0x00000030u;
    r2 = r2 - r0;
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fC) {
        r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3));
        r3 += 1;
    }
    r12 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r1 + lr_));
    /* itt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fC) {
        r5 = r5 << (0x00000008u & 0xFFu);
    }
    if (!fC) {
        r2 = (r0 | sh_lsl(r2, 8u));
    }
    r0 = sh_lsr(r5, 0x0000000Bu);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r0 = r12 * r0;
    { int64_t _d = (int64_t)(r0) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (r2)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L08003c1c;
L08003c0e:
    r5 = 0x00000800u - r12;
    r12 = r12 + sh_lsr(r5, 5u);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r1 + lr_)) = (uint16_t)r12;
    goto L08003bc0;
L08003c1c:
    r12 = r12 - sh_lsr(r12, 5u);
    { int64_t _d = (int64_t)(r5) - (r0);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (r0)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r1 + lr_)) = (uint16_t)r12;
    { int64_t _d = (int64_t)(r5) - (0x01000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x01000000u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = r7 + 0x00000048u;
    r2 = r2 - r0;
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fC) {
        r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3));
        r3 += 1;
    }
    r12 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r1 + r7));
    /* itt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fC) {
        r5 = r5 << (0x00000008u & 0xFFu);
    }
    if (!fC) {
        r2 = (r0 | sh_lsl(r2, 8u));
    }
    r0 = sh_lsr(r5, 0x0000000Bu);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r0 = r12 * r0;
    { int64_t _d = (int64_t)(r0) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (r2)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L08003c64;
L08003c4e:
    r5 = 0x00000800u - r12;
    r12 = r12 + sh_lsr(r5, 5u);
    r5 = *(volatile uint32_t *)((_frame + 932));
    r6 = *(volatile uint32_t *)((uint8_t *)((_frame + 932)) + 4);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r1 + r7)) = (uint16_t)r12;
    *(volatile uint32_t *)((_frame + 932)) = (uint32_t)r6;
L08003c60:
    *(volatile uint32_t *)((_frame + 936)) = (uint32_t)r5;
    goto L08003bc0;
L08003c64:
    r6 = *(volatile uint32_t *)((_frame + 948));
    { int64_t _d = (int64_t)(r2) - (r0);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r0)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    r12 = r12 - sh_lsr(r12, 5u);
    { int64_t _d = (int64_t)(r5) - (r0);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (r0)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r5 = *(volatile uint32_t *)((_frame + 932));
    *(volatile uint32_t *)((_frame + 932)) = (uint32_t)r6;
    r6 = *(volatile uint32_t *)((_frame + 936));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r1 + r7)) = (uint16_t)r12;
    *(volatile uint32_t *)((_frame + 948)) = (uint32_t)r6;
    goto L08003c60;
L08003c7c:
    { int64_t _d = (int64_t)(r0) - (r5);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (r5)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r6 = r6 - sh_lsr(r6, 5u);
    { int64_t _d = (int64_t)(r0) - (0x01000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x01000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r7)) = (uint16_t)r6;
    r2 = r2 - r5;
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fC) {
        r5 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3));
        r3 += 1;
    }
    r6 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r7 + 16));
    /* itt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fC) {
        r0 = r0 << (0x00000008u & 0xFFu);
    }
    if (!fC) {
        r2 = (r5 | sh_lsl(r2, 8u));
    }
    r5 = sh_lsr(r0, 0x0000000Bu);
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r5 = r6 * r5;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { int64_t _d = (int64_t)(r5) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (r2)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L08003cbc;
L08003ca4:
    r0 = 0x00000800u - r6;
    r6 = r6 + sh_lsr(r0, 5u);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r7 + 16)) = (uint16_t)r6;
    r6 = *(volatile uint32_t *)((_frame + 964));
    { uint64_t _s = (uint64_t)(r6) + (0x00000008u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r6) ^ _res) & ((0x00000008u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
    r6 = r7 + sh_lsl(r6, 1u);
    r12 = 0x00000008u;
    goto L080039ba;
L08003cbc:
    r6 = r6 - sh_lsr(r6, 5u);
    { int64_t _d = (int64_t)(r2) - (r5);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r5)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r7 + 16)) = (uint16_t)r6;
    { int64_t _d = (int64_t)(r0) - (r5);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (r5)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    r6 = r7 + 0x00000200u;
    r12 = 0x00000010u;
    r8 = 0x00000100u;
    goto L080039be;
L08003cd4:
    r7 = r7 - sh_lsr(r7, 5u);
    r5 = r5 - lr_;
    r2 = r2 - lr_;
    r7 = r7 & 0xFFFFu;
    { uint64_t _s = (uint64_t)(r0) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    goto L080039f6;
L08003ce6:
    r6 = r6 - sh_lsr(r6, 5u);
    { int64_t _d = (int64_t)(r5) - (r7);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (r7)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    { int64_t _d = (int64_t)(r2) - (r7);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r7)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    r6 = r6 & 0xFFFFu;
    { uint64_t _s = (uint64_t)(r0) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    goto L08003a54;
L08003cf4:
    r12 = r12 - sh_lsr(r12, 5u);
    r5 = r5 - lr_;
    r2 = r2 - lr_;
    r12 = r12 & 0xFFFFu;
    r6 = r6 + r0;
    goto L08003ac6;
L08003d08:
    { int64_t _d = (int64_t)(r7) - (0x00000005u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000005u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = _res;
L08003d0a:
    { int64_t _d = (int64_t)(r5) - (0x01000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x01000000u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ittt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fC) {
        r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3));
        r3 += 1;
    }
    if (!fC) {
        r5 = r5 << (0x00000008u & 0xFFu);
    }
    if (!fC) {
        r2 = (r0 | sh_lsl(r2, 8u));
    }
    r5 = sh_lsr(r5, 0x00000001u);
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    { int64_t _d = (int64_t)(r2) - (r5);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r5)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    r8 = r8 << (0x00000001u & 0xFFu);
    r8 = r8 + 0x00000001u;
    r0 = (r5 & sh_asr(r2, 31u));
    { int64_t _d = (int64_t)(r7) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000001u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = _res;
    r8 = r8 + sh_asr(r2, 31u);
    r2 = r2 + r0;
    if (!fZ) goto L08003d0a;
L08003d34:
    { int64_t _d = (int64_t)(r5) - (0x01000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x01000000u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fC) {
        r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3));
        r3 += 1;
    }
    r6 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r1 + 2));
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fC) {
        r5 = r5 << (0x00000008u & 0xFFu);
    }
    r7 = r5 >> (0x0000000Bu & 0xFFu);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fC) {
        r2 = (r0 | sh_lsl(r2, 8u));
    }
    r7 = r6 * r7;
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { int64_t _d = (int64_t)(r7) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (r2)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r8 = r8 << (0x00000004u & 0xFFu);
    if ((!fC || fZ)) goto L08003e8a;
L08003d5a:
    r0 = 0x00000800u - r6;
    r6 = r6 + sh_lsr(r0, 5u);
    r6 = r6 & 0xFFFFu;
    r0 = 0x00000002u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L08003d66:
    { int64_t _d = (int64_t)(r7) - (0x01000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x01000000u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r1 + 2)) = (uint16_t)r6;
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fC) {
        r5 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3));
        r3 += 1;
    }
    r12 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r1 + (r0 << 1)));
    /* itt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fC) {
        r7 = r7 << (0x00000008u & 0xFFu);
    }
    if (!fC) {
        r2 = (r5 | sh_lsl(r2, 8u));
    }
    r5 = sh_lsr(r7, 0x0000000Bu);
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r5 = r12 * r5;
    { int64_t _d = (int64_t)(r5) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (r2)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    lr_ = r0 << (0x00000001u & 0xFFu);
    if ((!fC || fZ)) goto L08003e98;
L08003d8e:
    r6 = 0x00000800u - r12;
    r12 = r12 + sh_lsr(r6, 5u);
    r12 = r12 & 0xFFFFu;
    { uint64_t _s = (uint64_t)(r0) + (0x00000002u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000002u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
L08003d9c:
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r1 + lr_)) = (uint16_t)r12;
    { int64_t _d = (int64_t)(r5) - (0x01000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x01000000u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fC) {
        r6 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3));
        r3 += 1;
    }
    r12 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r1 + (r0 << 1)));
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fC) {
        r5 = r5 << (0x00000008u & 0xFFu);
    }
    r7 = r5 >> (0x0000000Bu & 0xFFu);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fC) {
        r2 = (r6 | sh_lsl(r2, 8u));
    }
    r7 = r12 * r7;
    { int64_t _d = (int64_t)(r7) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (r2)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    lr_ = r0 << (0x00000001u & 0xFFu);
    if ((!fC || fZ)) goto L08003ea8;
L08003dc8:
    r5 = 0x00000800u - r12;
    r12 = r12 + sh_lsr(r5, 5u);
    r12 = r12 & 0xFFFFu;
    { uint64_t _s = (uint64_t)(r0) + (0x00000004u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000004u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
L08003dd6:
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r1 + lr_)) = (uint16_t)r12;
    { int64_t _d = (int64_t)(r7) - (0x01000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x01000000u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fC) {
        r5 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3));
        r3 += 1;
    }
    r6 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r1 + (r0 << 1)));
    /* itt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fC) {
        r7 = r7 << (0x00000008u & 0xFFu);
    }
    if (!fC) {
        r2 = (r5 | sh_lsl(r2, 8u));
    }
    r5 = sh_lsr(r7, 0x0000000Bu);
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r5 = r6 * r5;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { int64_t _d = (int64_t)(r5) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (r2)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((fC && !fZ)) {
        r7 = 0x00000800u - r6;
    }
    r12 = r0 << (0x00000001u & 0xFFu);
    /* itett: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((fC && !fZ)) {
        r6 = r6 + sh_lsr(r7, 5u);
    }
    if ((!fC || fZ)) {
        r6 = r6 - sh_lsr(r6, 5u);
    }
    if ((fC && !fZ)) {
        r0 = r0 - 0x00000008u;
    }
    if ((fC && !fZ)) {
        r6 = r6 & 0xFFFFu;
    }
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((!fC || fZ)) {
        r6 = r6 & 0xFFFFu;
    }
    r0 = (r8 | r0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((!fC || fZ)) {
        r2 = r2 - r5;
    }
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r1 + r12)) = (uint16_t)r6;
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((!fC || fZ)) {
        r5 = r7 - r5;
    }
    { uint64_t _s = (uint64_t)(r0) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
    if (!fZ) goto L08003ad0;
L08003e28:
    r1 = *(volatile uint32_t *)((_frame + 952));
    *(volatile uint32_t *)((_frame + 924)) = (uint32_t)r1;
    r9 = r9 - 0x0000000Cu;
    r10 = 0x00000112u;
L08003e34:
    { int64_t _d = (int64_t)(r5) - (0x01000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x01000000u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fC) {
        r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3));
        r3 += 1;
    }
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 68)) = (uint32_t)r10;
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fC) {
        r5 = r5 << (0x00000008u & 0xFFu);
    }
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 28)) = r3;
    *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r4 + 28)) + 4) = r5;
    r3 = *(volatile uint32_t *)((_frame + 928));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 40)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)((_frame + 924));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 48)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)((_frame + 932));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 52)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)((_frame + 936));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 56)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)((_frame + 948));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 24)) = (uint32_t)r11;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 60)) = r3;
    *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r4 + 60)) + 4) = r9;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 44));
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fC) {
        r2 = (r1 | sh_lsl(r2, 8u));
    }
    { int64_t _d = (int64_t)(r10) - (0x00000200u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r10) ^ (0x00000200u)) & ((r10) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 36)) = (uint32_t)r2;
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fC) {
        r0 = 0x00000000u;
    }
    if (fC) {
        r0 = 0x00000001u;
    }
    if (r3 != 0) goto L08003e84;
L08003e7a:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    r2 = *(volatile uint32_t *)((_frame + 928));
    { int64_t _d = (int64_t)(r2) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r3)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fC) {
        *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 44)) = (uint32_t)r3;
    }
L08003e84:
    r4 = *(uint32_t *)(_frame + 988);
    r5 = *(uint32_t *)(_frame + 992);
    r6 = *(uint32_t *)(_frame + 996);
    r7 = *(uint32_t *)(_frame + 1000);
    r8 = *(uint32_t *)(_frame + 1004);
    r9 = *(uint32_t *)(_frame + 1008);
    r10 = *(uint32_t *)(_frame + 1012);
    r11 = *(uint32_t *)(_frame + 1016);
    return r0;
L08003e8a:
    r6 = r6 - sh_lsr(r6, 5u);
    { int64_t _d = (int64_t)(r2) - (r7);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r7)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    r6 = r6 & 0xFFFFu;
    { int64_t _d = (int64_t)(r5) - (r7);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (r7)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = _res;
    r0 = 0x00000003u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08003d66;
L08003e98:
    r12 = r12 - sh_lsr(r12, 5u);
    { int64_t _d = (int64_t)(r2) - (r5);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r5)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    r12 = r12 & 0xFFFFu;
    { uint64_t _s = (uint64_t)(r0) + (0x00000004u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000004u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    { int64_t _d = (int64_t)(r7) - (r5);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (r5)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    goto L08003d9c;
L08003ea8:
    r12 = r12 - sh_lsr(r12, 5u);
    { int64_t _d = (int64_t)(r2) - (r7);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r7)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    r12 = r12 & 0xFFFFu;
    { uint64_t _s = (uint64_t)(r0) + (0x00000008u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000008u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    { int64_t _d = (int64_t)(r5) - (r7);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (r7)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = _res;
    goto L08003dd6;
L08003eb8:
    r0 = *(volatile uint32_t *)((_frame + 952));
    *(volatile uint32_t *)((_frame + 924)) = (uint32_t)r0;
L08003ebc:
    r0 = *(volatile uint32_t *)((_frame + 960));
    { int64_t _d = (int64_t)(r0) - (r11);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (r11)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r12 = _res;
    r10 = r10 + 0x00000002u;
    if (fZ) goto L08003e34;
L08003ec8:
    r7 = *(volatile uint32_t *)((_frame + 924));
    r0 = *(volatile uint32_t *)((_frame + 924));
    r6 = *(volatile uint32_t *)((_frame + 944));
    { int64_t _d = (int64_t)(r12) - (r10);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r12) ^ (r10)) & ((r12) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fC) {
        r12 = r10;
    }
    r0 = r11 - r0;
    { int64_t _d = (int64_t)(r11) - (r7);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r11) ^ (r7)) & ((r11) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fC) {
        r6 = 0x00000000u;
    }
    r0 = r0 + r6;
    r6 = *(volatile uint32_t *)((_frame + 928));
    r6 = r6 + r12;
    *(volatile uint32_t *)((_frame + 928)) = (uint32_t)r6;
    r6 = *(volatile uint32_t *)((_frame + 944));
    { int64_t _d = (int64_t)(r6) - (r0);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (r0)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = _res;
    r6 = *(volatile uint32_t *)((_frame + 940));
    { int64_t _d = (int64_t)(r12) - (r7);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r12) ^ (r7)) & ((r12) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r10 = r10 - r12;
    r7 = r6 + r11;
    if ((fC && !fZ)) goto L08003f1e;
L08003ef8:
    r0 = r0 - r11;
    lr_ = r7 + r12;
    r11 = r11 + r12;
L08003f02:
    r12 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + r0));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7)) = (uint8_t)r12;
    r7 += 1;
    { int64_t _d = (int64_t)(lr_) - (r7);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((lr_) ^ (r7)) & ((lr_) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08003f02;
L08003f0e:
    goto L08003874;
L08003f10:
    r0 = *(volatile uint32_t *)((_frame + 936));
    *(volatile uint32_t *)((_frame + 948)) = (uint32_t)r0;
    r0 = *(volatile uint32_t *)((_frame + 932));
    *(volatile uint32_t *)((_frame + 936)) = (uint32_t)r0;
    r0 = *(volatile uint32_t *)((_frame + 952));
    *(volatile uint32_t *)((_frame + 932)) = (uint32_t)r0;
    goto L08003ebc;
L08003f1e:
    lr_ = r12 + r7;
L08003f22:
    r6 = *(volatile uint32_t *)((_frame + 940));
    r8 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + r0));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7)) = (uint8_t)r8;
    r7 += 1;
    r6 = *(volatile uint32_t *)((_frame + 944));
    { uint64_t _s = (uint64_t)(r0) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    { int64_t _d = (int64_t)(r6) - (r0);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (r0)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r0 = 0x00000000u;
    }
    { int64_t _d = (int64_t)(lr_) - (r7);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((lr_) ^ (r7)) & ((lr_) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08003f22;
L08003f3a:
    r11 = r11 + r12;
    goto L08003874;
    return r0;
}

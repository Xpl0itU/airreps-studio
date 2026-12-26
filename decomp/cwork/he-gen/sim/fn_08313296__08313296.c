/*
 * fn_08313296 — S865 CM4 image, flash 0x08313296, 888 bytes.
 * GENERATED candidate (tools/gen_band.py, sim backend) from
 * the original:
 *   0x08313296  ldr r7, [pc, #0x80]
 *   0x08313298  mov r6, r8
 *   0x0831329a  strb r0, [r0, r0]
 *   0x0831329c  ldr r1, [pc, #0x148]
 *   0x0831329e  ldr r3, [pc, #0x10c]
 *   0x083132a0  cmp r4, sb
 *   0x083132a2  orrs r0, r0
 *   0x083132a4  adds r1, #0x43
 *   0x083132a6  orrs r0, r0
 *   0x083132a8  adds r2, #0x43
 *   0x083132aa  orrs r0, r0
 *   0x083132ac  ldrsh r6, [r2, r5]
 *   0x083132ae  ldr r6, [pc, #0x124]
 *   0x083132b0  lsls r4, r2, #1
 *   0x083132b2  cmp r2, sl
 *   0x083132b4  ldr r0, [pc, #0x10c]
 *   0x083132b6  lsls r7, r0, #1
 *   0x083132b8  add r3, r8
 *   0x083132ba  lsls r0, r2, #1
 *   0x083132bc  muls r4, r0, r4
 *   0x083132be  lsls r0, r2, #1
 *   0x083132c0  str r1, [r1, r1]
 *   0x083132c2  add r1, r8
 *   0x083132c4  ldrsh r2, [r6, r4]
 *   0x083132c6  str r1, [r1, r1]
 *   0x083132c8  add r1, r8
 *   0x083132ca  movs r4, r6
 *   0x083132cc  str r1, [r1, r1]
 *   0x083132ce  ldr r7, [pc, #0x120]
 *   0x083132d0  cmp r6, sb
 *   0x083132d2  adds r5, #0x5f
 *   0x083132d4  ldrsh r6, [r2, r5]
 *   0x083132d6  asrs r1, r6
 *   0x083132d8  ldr r6, [pc, #0]
 *   0x083132da  ldr r6, [pc, #0x13c]
 *   0x083132dc  strh r5, [r5, r4]
 *   0x083132de  add r4, sl
 *   0x083132e0  add r0, r0
 *   0x083132e2  cmp r7, #0x50
 *   0x083132e4  ldr r5, [pc, #0x110]
 *   0x083132e6  mov r7, fp
 *   0x083132e8  ldr r4, [r5, #0x74]
 *   0x083132ea  strb r1, [r4, #0x11]
 *   0x083132ec  ldr r1, [r5, #0x64]
 *   0x083132ee  lsls r7, r4, #1
 *   0x083132f0  ldr r6, [pc, #0x154]
 *   0x083132f2  rsbs r1, r0, #0
 *   0x083132f4  cmp r4, sb
 *   0x083132f6  strb r7, [r3, r1]
 *   0x083132f8  ldrsh r7, [r1, r5]
 *   0x083132fa  add r1, sb
 *   0x083132fc  ldr r6, [pc, #0x114]
 *   0x083132fe  ldr r1, [pc, #0x150]
 *   0x08313300  ldr r6, [r0, r5]
 *   0x08313302  str r0, [r0, #0x10]
 *   0x08313304  str r4, [r6, #0x34]
 *   0x08313306  ldrsh r1, [r5, r5]
 *   0x08313308  ldr r3, [r4, #4]
 *   0x0831330a  strb r1, [r4, #9]
 *   0x0831330c  str r7, [r4, #0x54]
 *   0x0831330e  lsls r2, r6, #1
 *   0x08313310  ldr r0, [r6, #0x54]
 *   0x08313312  ldrsh r5, [r6, r5]
 *   0x08313314  strb r4, [r4, #0x15]
 *   0x08313316  strb r5, [r5, #1]
 *   0x08313318  str r7, [r3, #0x24]
 *   0x0831331a  strb r1, [r4, #0x11]
 *   0x0831331c  str r4, [r6, #0x54]
 *   0x0831331e  ldrb r2, [r6, #5]
 *   0x08313320  cmp r3, #0
 *   0x08313322  muls r5, r0, r5
 *   0x08313324  ldr r2, [r2, r5]
 *   0x08313326  strb r0, [r2, r1]
 *   0x08313328  subs r5, #0x4f
 *   0x0831332a  movs r2, #0x28
 *   0x0831332c  asrs r4, r7
 *   0x0831332e  strh r5, [r0, r5]
 *   0x08313330  movs r0, #0x2c
 *   0x08313332  str r3, [r1, #0x54]
 *   0x08313334  movs r0, #0x79
 *   0x08313336  str r4, [r1, #0x54]
 *   0x08313338  str r6, [r5, #0x74]
 *   0x0831333a  ldr r4, [r6, #4]
 *   0x0831333c  movs r0, #0x2c
 *   0x0831333e  ldr r5, [r1, #0x74]
 *   0x08313340  str r4, [r4, #0x54]
 *   0x08313342  movs r2, #0x3e
 *   0x08313344  lsrs r1, r5, #0x14
 *   0x08313346  ldr r7, [pc, #0x28]
 *   0x08313348  lsrs r3, r1, #0x15
 *   0x0831334a  movs r2, r1
 *   0x0831334c  strh r5, [r0, r1]
 *   0x0831334e  ldr r7, [pc, #0x148]
 *   0x08313350  subs r2, #0x52
 *   0x08313352  strb r0, [r4, r0]
 *   0x08313354  str r1, [r3, r1]
 *   0x08313356  movs r0, #0x45
 *   0x08313358  ldr r3, [r6, #4]
 *   0x0831335a  strb r7, [r5, #0x15]
 *   0x0831335c  str r4, [r5, #0x44]
 *   0x0831335e  str r0, [r4, #0x20]
 *   0x08313360  movs r0, #0x65
 *   0x08313362  cmp r1, r8
 *   0x08313364  lsrs r3, r2, #0x15
 *   0x08313366  movs r2, r1
 *   0x08313368  strh r5, [r0, r1]
 *   0x0831336a  ldr r7, [pc, #0x148]
 *   0x0831336c  subs r2, #0x52
 *   0x0831336e  ldr r3, [pc, #0x80]
 *   0x08313370  ldr r5, [r0, r5]
 *   0x08313372  ldr r4, [pc, #0x80]
 *   0x08313374  ldr r6, [pc, #0x114]
 *   0x08313376  strb r7, [r0, r1]
 *   0x08313378  movs r0, #0x48
 *   0x0831337a  ldr r3, [r6, #4]
 *   0x0831337c  strb r7, [r5, #0x15]
 *   0x0831337e  str r4, [r5, #0x44]
 *   0x08313380  str r0, [r4, #0x20]
 *   0x08313382  movs r0, #0x65
 *   0x08313384  adds r2, #0x31
 *   0x08313386  cmp r7, #0x38
 *   0x08313388  subs r1, #0x31
 *   0x0831338a  cmp r7, #0x32
 *   0x0831338c  adds r5, #0x32
 *   0x0831338e  lsrs r6, r6, #0x14
 *   0x08313390  movs r2, r1
 *   0x08313392  strh r5, [r0, r1]
 *   0x08313394  ldr r7, [pc, #0x148]
 *   0x08313396  subs r2, #0x52
 *   0x08313398  ldr r5, [pc, #0x80]
 *   0x0831339a  add r7, sb
 *   0x0831339c  movs r0, #0x45
 *   0x0831339e  ldr r3, [r6, #4]
 *   0x083133a0  strb r7, [r5, #0x15]
 *   0x083133a2  str r4, [r5, #0x44]
 *   0x083133a4  str r0, [r4, #0x20]
 *   0x083133a6  movs r0, #0x65
 *   0x083133a8  rsbs r3, r0, #0
 *   0x083133aa  cmp r7, #0x43
 *   0x083133ac  muls r5, r0, r5
 *   0x083133ae  cmp r7, #0x42
 *   0x083133b0  ldr r4, [pc, #0x104]
 *   0x083133b2  lsrs r4, r1, #0x15
 *   0x083133b4  movs r2, r1
 *   0x083133b6  cmp r1, r8
 *   0x083133b8  lsls r3, r2, #1
 *   0x083133ba  adds r2, #0x31
 *   0x083133bc  movs r0, r7
 *   0x083133be  strh r5, [r0, r1]
 *   0x083133c0  ldr r7, [pc, #0x148]
 *   0x083133c2  subs r2, #0x52
 *   0x083133c4  asrs r0, r4
 *   0x083133c6  strh r5, [r0, r5]
 *   0x083133c8  orrs r0, r4
 *   0x083133ca  muls r2, r0, r2
 *   0x083133cc  cmp r7, r5
 *   0x083133ce  rsbs r3, r0, #0
 *   0x083133d0  strb r0, [r4, r0]
 *   0x083133d2  strb r5, [r0, #0xd]
 *   0x083133d4  movs r0, #0x74
 *   0x083133d6  adds r2, #0x31
 *   0x083133d8  str r0, [r7, #0x20]
 *   0x083133da  str r0, [r4, #0x60]
 *   0x083133dc  ldr r1, [r4, #0x14]
 *   0x083133de  lsrs r4, r5, #0x15
 *   0x083133e0  movs r2, r1
 *   0x083133e2  cmp r1, r8
 *   0x083133e4  movs r0, #0x53
 *   0x083133e6  rsbs r3, r0, #0
 *   0x083133e8  cmp r7, #0x43
 *   0x083133ea  muls r5, r0, r5
 *   0x083133ec  movs r0, #0x42
 *   0x083133ee  cmp r4, sl
 *   0x083133f0  strb r3, [r6, #0x11]
 *   0x083133f2  adds r1, #0x20
 *   0x083133f4  subs r0, #0x32
 *   0x083133f6  movs r0, #0x62
 *   0x083133f8  ldr r7, [r5, #0x34]
 *   0x083133fa  lsrs r5, r1, #8
 *   0x083133fc  adds r1, #0
 *   0x083133fe  adds r2, #0x39
 *   0x08313400  cmp r0, r0
 *   0x08313402  strh r2, [r2, r1]
 *   0x08313404  strh r7, [r1, r1]
 *   0x08313406  movs r0, #0x3a
 *   0x08313408  cmp r1, r8
 *   0x0831340a  movs r0, #0x53
 *   0x0831340c  rsbs r3, r0, #0
 *   0x0831340e  cmp r7, #0x43
 *   0x08313410  muls r5, r0, r5
 *   0x08313412  movs r0, #0x42
 *   0x08313414  cmp r4, sl
 *   0x08313416  strb r3, [r6, #0x11]
 *   0x08313418  adds r1, #0x20
 *   0x0831341a  adds r2, #0x39
 *   0x0831341c  movs r0, #0x62
 *   0x0831341e  str r6, [r4, #0x14]
 *   0x08313420  ldr r1, [r5, #0x44]
 *   0x08313422  lsrs r5, r1, #8
 *   0x08313424  asrs r0, r0
 *   0x08313426  strh r5, [r0, r5]
 *   0x08313428  orrs r0, r4
 *   0x0831342a  muls r2, r0, r2
 *   0x0831342c  cmp r7, r5
 *   0x0831342e  rsbs r3, r0, #0
 *   0x08313430  strb r0, [r4, r0]
 *   0x08313432  strb r5, [r0, #0xd]
 *   0x08313434  movs r0, #0x74
 *   0x08313436  subs r1, #0x31
 *   0x08313438  str r2, [r6, #0x20]
 *   0x0831343a  ldr r0, [r4, #0x70]
 *   0x0831343c  lsrs r3, r5, #0x15
 *   0x0831343e  movs r2, r1
 *   0x08313440  strh r5, [r0, r1]
 *   0x08313442  ldr r7, [pc, #0x148]
 *   0x08313444  subs r2, #0x52
 *   0x08313446  asrs r0, r4
 *   0x08313448  strh r5, [r0, r5]
 *   0x0831344a  orrs r0, r4
 *   0x0831344c  muls r2, r0, r2
 *   0x0831344e  cmp r7, r5
 *   0x08313450  rsbs r3, r0, #0
 *   0x08313452  strb r0, [r4, r0]
 *   0x08313454  strb r5, [r0, #0xd]
 *   0x08313456  movs r0, #0x74
 *   0x08313458  adds r5, #0x32
 *   0x0831345a  str r6, [r6, #0x20]
 *   0x0831345c  str r0, [r4, #0x60]
 *   0x0831345e  ldr r1, [r4, #0x14]
 *   0x08313460  lsrs r4, r5, #0x15
 *   0x08313462  movs r2, r1
 *   0x08313464  cmp r1, r8
 *   0x08313466  movs r0, #0x53
 *   0x08313468  rsbs r3, r0, #0
 *   0x0831346a  cmp r7, #0x43
 *   0x0831346c  muls r5, r0, r5
 *   0x0831346e  movs r0, #0x42
 *   0x08313470  cmp r4, sl
 *   0x08313472  strb r3, [r6, #0x11]
 *   0x08313474  adds r2, #0x20
 *   0x08313476  adds r6, #0x35
 *   0x08313478  movs r0, #0x62
 *   0x0831347a  ldr r7, [r5, #0x34]
 *   0x0831347c  lsrs r5, r1, #8
 *   0x0831347e  cmp r0, r0
 *   0x08313480  strh r2, [r2, r1]
 *   0x08313482  strh r7, [r1, r1]
 *   0x08313484  movs r0, #0x3a
 *   0x08313486  strb r1, [r0, r1]
 *   0x08313488  ldr r1, [pc, #0x10c]
 *   0x0831348a  lsrs r5, r1, #8
 *   0x0831348c  str r0, [r0, #0x10]
 *   0x0831348e  mov r3, r6
 *   0x08313490  strb r0, [r5, r5]
 *   0x08313492  adds r1, #0x38
 *   0x08313494  strb r3, [r0, #0x1d]
 *   0x08313496  adds r6, #0x68
 *   0x08313498  str r3, [r6, r0]
 *   0x0831349a  adds r3, #0x76
 *   0x0831349c  ldr r5, [pc, #0x118]
 *   0x0831349e  ldr r3, [pc, #0x150]
 *   0x083134a0  adds r0, #0x30
 *   0x083134a2  adds r0, #0x30
 *   0x083134a4  adds r2, #0x30
 *   0x083134a6  adds r1, #0x30
 *   0x083134a8  adds r0, #0x34
 *   0x083134aa  adds r1, #0x38
 *   0x083134ac  ldr r5, [pc, #0xd4]
 *   0x083134ae  ldr r3, [pc, #0x150]
 *   0x083134b0  adds r0, #0x30
 *   0x083134b2  adds r0, #0x30
 *   0x083134b4  adds r2, #0x30
 *   0x083134b6  adds r1, #0x30
 *   0x083134b8  adds r0, #0x34
 *   0x083134ba  adds r1, #0x38
 *   0x083134bc  ldr r5, [pc, #0xd4]
 *   0x083134be  ldr r3, [pc, #0x2a8]
 *   0x083134c0  adds r5, #0xef
 *   0x083134c2  cmp r0, r8
 *   0x083134c4  ldr r5, [pc, #0x140]
 *   0x083134c6  ldr r3, [pc, #0x150]
 *   0x083134c8  adds r0, #0x30
 *   0x083134ca  adds r0, #0x30
 *   0x083134cc  adds r2, #0x30
 *   0x083134ce  adds r1, #0x30
 *   0x083134d0  adds r0, #0x34
 *   0x083134d2  adds r1, #0x38
 *   0x083134d4  ldr r5, [pc, #0xd4]
 *   0x083134d6  ldr r3, [pc, #0x2a8]
 *   0x083134d8  adds r5, #0xef
 *   0x083134da  cmp r0, r8
 *   0x083134dc  add r2, sp, #0x140
 *   0x083134de  adds r1, #0x50
 *   0x083134e0  ldm r5, {r1, r3, r4, r5, r7}
 *   0x083134e2  adds r1, #0x38
 *   0x083134e4  asrs r5, r6
 *   0x083134e6  cmp r3, #0x54
 *   0x083134e8  adcs r5, r0
 *   0x083134ea  add r5, sl
 *   0x083134ec  ldr r7, [pc, #0x124]
 *   0x083134ee  add r5, r7
 *   0x083134f0  ldr r5, [pc, #0x154]
 *   0x083134f2  ldr r5, [r1, r5]
 *   0x083134f4  asrs r0, r0
 *   0x083134f6  cmp r3, #0x54
 *   0x083134f8  adcs r5, r0
 *   0x083134fa  add r5, sl
 *   0x083134fc  ldr r7, [pc, #0x124]
 *   0x083134fe  strh r5, [r7, r0]
 *   0x08313500  adcs r5, r0
 *   0x08313502  lsls r4, r0, #1
 *   0x08313504  ldr r5, [r4, #0x40]
 *   0x08313506  lsls r0, r7, #1
 *   0x08313508  strb r1, [r0, r1]
 *   0x0831350a  cmp r3, r5
 *   0x0831350c  strb r1, [r0, r5]
 *   0x0831350e  ldr r1, [pc, #0x110]
 *   0x08313510  subs r5, #0x4f
 *   0x08313512  ldr r0, [pc, #0x10c]
 *   0x08313514  ldr r6, [pc, #0x104]
 *   0x08313516  cmp r7, r8
 *   0x08313518  ldr r0, [pc, #0x17c]
 *   0x0831351a  ldr r1, [pc, #0x15c]
 *   0x0831351c  ldrsh r7, [r1, r5]
 *   0x0831351e  ldr r1, [pc, #0x134]
 *   0x08313520  ldrsh r3, [r0, r5]
 *   0x08313522  ldr r4, [r2, r5]
 *   0x08313524  cmp r0, sl
 *   0x08313526  strh r7, [r3, r5]
 *   0x08313528  ldr r4, [pc, #0x114]
 *   0x0831352a  muls r5, r0, r5
 *   0x0831352c  lsls r4, r2, #1
 *   0x0831352e  ldr r5, [r4]
 *   0x08313530  lsls r4, r4, #1
 *   0x08313532  strb r1, [r0, r1]
 *   0x08313534  cmp r3, r5
 *   0x08313536  strb r1, [r0, r5]
 *   0x08313538  ldr r1, [pc, #0x110]
 *   0x0831353a  subs r5, #0x4f
 *   0x0831353c  cmp r2, sl
 *   0x0831353e  ldr r7, [pc, #0x10c]
 *   0x08313540  add r2, sl
 *   0x08313542  asrs r0, r0
 *   0x08313544  cmp r3, #0x54
 *   0x08313546  adcs r5, r0
 *   0x08313548  add r5, sl
 *   0x0831354a  ldr r7, [pc, #0x124]
 *   0x0831354c  ldrsb r5, [r7, r4]
 *   0x0831354e  cmp r7, sl
 *   0x08313550  asrs r0, r0
 *   0x08313552  cmp r3, #0x54
 *   0x08313554  adcs r5, r0
 *   0x08313556  add r5, sl
 *   0x08313558  ldr r7, [pc, #0x124]
 *   0x0831355a  strh r5, [r7, r0]
 *   0x0831355c  muls r5, r0, r5
 *   0x0831355e  strh r7, [r3, r5]
 *   0x08313560  strb r5, [r0, r1]
 *   0x08313562  strh r7, [r3, r5]
 *   0x08313564  lsls r2, r2, #1
 *   0x08313566  adds r6, #0x31
 *   0x08313568  lsls r3, r1, #1
 *   0x0831356a  adds r2, #0x33
 *   0x0831356c  lsls r3, r1, #1
 *   0x0831356e  subs r0, #0x34
 *   0x08313570  lsls r3, r1, #1
 *   0x08313572  strb r1, [r0, r1]
 *   0x08313574  cmp r3, r5
 *   0x08313576  strb r1, [r0, r5]
 *   0x08313578  ldr r1, [pc, #0x110]
 *   0x0831357a  subs r5, #0x4f
 *   0x0831357c  add r1, r8
 *   0x0831357e  str r1, [r0, r1]
 *   0x08313580  ldr r1, [pc, #0x150]
 *   0x08313582  cmp r6, sl
 *   0x08313584  adcs r7, r3
 *   0x08313586  muls r6, r1, r6
 *   0x08313588  strh r7, [r3, r5]
 *   0x0831358a  strh r4, [r2, r1]
 *   0x0831358c  adcs r5, r0
 *   0x0831358e  lsls r5, r1, #1
 *   0x08313590  strb r1, [r0, r1]
 *   0x08313592  cmp r3, r5
 *   0x08313594  strb r1, [r0, r5]
 *   0x08313596  ldr r1, [pc, #0x110]
 *   0x08313598  subs r5, #0x4f
 *   0x0831359a  strb r5, [r1, r5]
 *   0x0831359c  strb r4, [r1, r1]
 *   0x0831359e  ldr r5, [pc, #0x124]
 *   0x083135a0  muls r1, r1, r1
 *   0x083135a2  strh r7, [r3, r5]
 *   0x083135a4  ldr r4, [pc, #0x114]
 *   0x083135a6  movs r5, #0
 *   0x083135a8  ldrh r2, [r5, r4]
 *   0x083135aa  cmp r4, #0x5e
 *   0x083135ac  cmp r4, #0x5d
 *   0x083135ae  ldr r5, [r4]
 *   0x083135b0  cmp r4, #0x75
 *   0x083135b2  ldr r5, [r4, #0x40]
 *   0x083135b4  cmp r4, #0x75
 *   0x083135b6  ldr r5, [r4]
 *   0x083135b8  cmp r4, #0x75
 *   0x083135ba  asrs r0, r0
 *   0x083135bc  cmp r3, #0x54
 *   0x083135be  adcs r5, r0
 *   0x083135c0  add r5, sl
 *   0x083135c2  ldr r7, [pc, #0x124]
 *   0x083135c4  ldr r5, [pc, #0xf4]
 *   0x083135c6  ldr r4, [pc, #0x154]
 *   0x083135c8  ldr r1, [pc, #0x150]
 *   0x083135ca  ldr r1, [pc, #0x134]
 *   0x083135cc  ldrsh r3, [r0, r5]
 *   0x083135ce  cmp r2, sl
 *   0x083135d0  cmp r3, sl
 *   0x083135d2  lsls r4, r2, #1
 *   0x083135d4  strb r1, [r0, r1]
 *   0x083135d6  cmp r3, r5
 *   0x083135d8  strb r1, [r0, r5]
 *   0x083135da  ldr r1, [pc, #0x110]
 *   0x083135dc  subs r5, #0x4f
 *   0x083135de  strb r1, [r0, r5]
 *   0x083135e0  ldrsh r4, [r0, r5]
 *   0x083135e2  cmp r3, sl
 *   0x083135e4  ldrsh r4, [r2, r5]
 *   0x083135e6  cmp r4, r8
 *   0x083135e8  ldr r1, [pc, #0x158]
 *   0x083135ea  cmp r3, r8
 *   0x083135ec  ldr r4, [pc, #0x17c]
 *   0x083135ee  mov r5, r8
 *   0x083135f0  lsls r4, r2, #1
 *   0x083135f2  strb r1, [r0, r1]
 *   0x083135f4  cmp r3, r5
 *   0x083135f6  strb r1, [r0, r5]
 *   0x083135f8  ldr r1, [pc, #0x110]
 *   0x083135fa  subs r5, #0x4f
 *   0x083135fc  strb r1, [r0, r5]
 *   0x083135fe  ldrsh r4, [r0, r5]
 *   0x08313600  cmp r3, sl
 *   0x08313602  ldrsh r4, [r2, r5]
 *   0x08313604  cmp r4, r8
 *   0x08313606  ldr r1, [pc, #0x158]
 *   0x08313608  cmp r3, r8
 *   0x0831360a  strh r7, [r3, r1]
 *   0x0831360c  bx sb
 * Proof decides: this file converts nothing until the ae2_probe
 * ladder records C-byte or C-semantic for it.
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
uint32_t fn_08313296(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08313296;
L08313296:
    r7 = 0x7461625Fu;
    r6 = r8;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + r0)) = (uint8_t)r0;
    r1 = 0x43452F43u;
    r3 = 0x2F424345u;
    { int64_t _d = (int64_t)(r4) - (r9);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (r9)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (r0 | r0);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { uint64_t _s = (uint64_t)(r1) + (0x00000043u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r1) ^ _res) & ((0x00000043u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    r0 = (r0 | r0);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { uint64_t _s = (uint64_t)(r2) + (0x00000043u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r2) ^ _res) & ((0x00000043u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    r0 = (r0 | r0);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = (uint32_t)(int32_t)(*(volatile int16_t *)(((uint8_t *)(uintptr_t)r2 + r5)));
    r6 = 0x32312074u;
    r4 = sh_lsl(r2, 0x00000001u);
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    { int64_t _d = (int64_t)(r2) - (r10);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r10)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x53454120u;
    r7 = sh_lsl(r0, 0x00000001u);
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r3 = r3 + r8;
    r0 = sh_lsl(r2, 0x00000001u);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r4 = r0 * r4;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = sh_lsl(r2, 0x00000001u);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + r1)) = (uint32_t)r1;
    r1 = r1 + r8;
    r2 = (uint32_t)(int32_t)(*(volatile int16_t *)(((uint8_t *)(uintptr_t)r6 + r4)));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + r1)) = (uint32_t)r1;
    r1 = r1 + r8;
    r4 = r6;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + r1)) = (uint32_t)r1;
    r7 = 0x31207473u;
    { int64_t _d = (int64_t)(r6) - (r9);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (r9)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { uint64_t _s = (uint64_t)(r5) + (0x0000005Fu);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x0000005Fu) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    r6 = (uint32_t)(int32_t)(*(volatile int16_t *)(((uint8_t *)(uintptr_t)r2 + r5)));
    r1 = sh_asr(r1, r6);
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r6 = 0x4454532Du;
    r6 = 0x32393120u;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + r4)) = (uint16_t)r5;
    r4 = r4 + r10;
    r0 = r0 + r0;
    { int64_t _d = (int64_t)(r7) - (0x00000050u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000050u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = 0x0A0D6B6Fu;
    r7 = r11;
    r4 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 116));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 17)) = (uint8_t)r1;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 100));
    r7 = sh_lsl(r4, 0x00000001u);
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r6 = 0x43205345u;
    { int64_t _d = (int64_t)(0x00000000u) - (r0);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((0x00000000u) ^ (r0)) & ((0x00000000u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    { int64_t _d = (int64_t)(r4) - (r9);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (r9)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + r1)) = (uint8_t)r7;
    r7 = (uint32_t)(int32_t)(*(volatile int16_t *)(((uint8_t *)(uintptr_t)r1 + r5)));
    r1 = r1 + r9;
    r6 = 0x74734554u;
    r1 = 0x54204243u;
    r6 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + r5));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 16)) = (uint32_t)r0;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 52)) = (uint32_t)r4;
    r1 = (uint32_t)(int32_t)(*(volatile int16_t *)(((uint8_t *)(uintptr_t)r5 + r5)));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 9)) = (uint8_t)r1;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 84)) = (uint32_t)r7;
    r2 = sh_lsl(r6, 0x00000001u);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 84));
    r5 = (uint32_t)(int32_t)(*(volatile int16_t *)(((uint8_t *)(uintptr_t)r6 + r5)));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 21)) = (uint8_t)r4;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 1)) = (uint8_t)r5;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 36)) = (uint32_t)r7;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 17)) = (uint8_t)r1;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 84)) = (uint32_t)r4;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 5));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = r0 * r5;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + r5));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + r1)) = (uint8_t)r0;
    { int64_t _d = (int64_t)(r5) - (0x0000004Fu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x0000004Fu)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    r2 = 0x00000028u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = sh_asr(r4, r7);
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0 + r5)) = (uint16_t)r5;
    r0 = 0x0000002Cu;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 84)) = (uint32_t)r3;
    r0 = 0x00000079u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 84)) = (uint32_t)r4;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 116)) = (uint32_t)r6;
    r4 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 4));
    r0 = 0x0000002Cu;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 116));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 84)) = (uint32_t)r4;
    r2 = 0x0000003Eu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = sh_lsr(r5, 0x00000014u);
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r7 = 0x4C205945u;
    r3 = sh_lsr(r1, 0x00000015u);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r2 = r1;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0 + r1)) = (uint16_t)r5;
    r7 = 0x33765033u;
    { int64_t _d = (int64_t)(r2) - (0x00000052u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000052u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + r0)) = (uint8_t)r0;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + r1)) = (uint32_t)r1;
    r0 = 0x00000045u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 4));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 21)) = (uint8_t)r7;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 68)) = (uint32_t)r4;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 32)) = (uint32_t)r0;
    r0 = 0x00000065u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { int64_t _d = (int64_t)(r1) - (r8);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (r8)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = sh_lsr(r2, 0x00000015u);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r2 = r1;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0 + r1)) = (uint16_t)r5;
    r7 = 0x31303230u;
    { int64_t _d = (int64_t)(r2) - (0x00000052u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000052u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    r3 = 0x31207473u;
    r5 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + r5));
    r4 = 0x20623832u;
    r6 = 0x46336100u;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + r1)) = (uint8_t)r7;
    r0 = 0x00000048u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 4));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 21)) = (uint8_t)r7;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 68)) = (uint32_t)r4;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 32)) = (uint32_t)r0;
    r0 = 0x00000065u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { uint64_t _s = (uint64_t)(r2) + (0x00000031u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r2) ^ _res) & ((0x00000031u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    { int64_t _d = (int64_t)(r7) - (0x00000038u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000038u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { int64_t _d = (int64_t)(r1) - (0x00000031u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000031u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    { int64_t _d = (int64_t)(r7) - (0x00000032u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000032u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { uint64_t _s = (uint64_t)(r5) + (0x00000032u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000032u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    r6 = sh_lsr(r6, 0x00000014u);
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r2 = r1;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0 + r1)) = (uint16_t)r5;
    r7 = 0x3138CDBAu;
    { int64_t _d = (int64_t)(r2) - (0x00000052u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000052u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    r5 = 0x61662062u;
    r7 = r7 + r9;
    r0 = 0x00000045u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 4));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 21)) = (uint8_t)r7;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 68)) = (uint32_t)r4;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 32)) = (uint32_t)r0;
    r0 = 0x00000065u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { int64_t _d = (int64_t)(0x00000000u) - (r0);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((0x00000000u) ^ (r0)) & ((0x00000000u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    { int64_t _d = (int64_t)(r7) - (0x00000043u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000043u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = r0 * r5;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { int64_t _d = (int64_t)(r7) - (0x00000042u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000042u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = 0x31383034u;
    r4 = sh_lsr(r1, 0x00000015u);
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r2 = r1;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { int64_t _d = (int64_t)(r1) - (r8);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (r8)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = sh_lsl(r2, 0x00000001u);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    { uint64_t _s = (uint64_t)(r2) + (0x00000031u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r2) ^ _res) & ((0x00000031u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    r0 = r7;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0 + r1)) = (uint16_t)r5;
    r7 = 0x49445541u;
    { int64_t _d = (int64_t)(r2) - (0x00000052u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000052u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    r0 = sh_asr(r0, r4);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0 + r5)) = (uint16_t)r5;
    r0 = (r0 | r4);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = r0 * r2;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { int64_t _d = (int64_t)(r7) - (r5);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (r5)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { int64_t _d = (int64_t)(0x00000000u) - (r0);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((0x00000000u) ^ (r0)) & ((0x00000000u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + r0)) = (uint8_t)r0;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 13)) = (uint8_t)r5;
    r0 = 0x00000074u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { uint64_t _s = (uint64_t)(r2) + (0x00000031u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r2) ^ _res) & ((0x00000031u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 32)) = (uint32_t)r0;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 96)) = (uint32_t)r0;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 20));
    r4 = sh_lsr(r5, 0x00000015u);
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r2 = r1;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { int64_t _d = (int64_t)(r1) - (r8);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (r8)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000053u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { int64_t _d = (int64_t)(0x00000000u) - (r0);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((0x00000000u) ^ (r0)) & ((0x00000000u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    { int64_t _d = (int64_t)(r7) - (0x00000043u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000043u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = r0 * r5;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000042u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { int64_t _d = (int64_t)(r4) - (r10);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (r10)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 17)) = (uint8_t)r3;
    { uint64_t _s = (uint64_t)(r1) + (0x00000020u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r1) ^ _res) & ((0x00000020u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    { int64_t _d = (int64_t)(r0) - (0x00000032u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000032u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r0 = 0x00000062u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 52));
    r5 = sh_lsr(r1, 0x00000008u);
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    { uint64_t _s = (uint64_t)(r1) + (0x00000000u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r1) ^ _res) & ((0x00000000u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    { uint64_t _s = (uint64_t)(r2) + (0x00000039u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r2) ^ _res) & ((0x00000039u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    { int64_t _d = (int64_t)(r0) - (r0);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (r0)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2 + r1)) = (uint16_t)r2;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r1 + r1)) = (uint16_t)r7;
    r0 = 0x0000003Au;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { int64_t _d = (int64_t)(r1) - (r8);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (r8)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000053u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { int64_t _d = (int64_t)(0x00000000u) - (r0);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((0x00000000u) ^ (r0)) & ((0x00000000u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    { int64_t _d = (int64_t)(r7) - (0x00000043u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000043u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = r0 * r5;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000042u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { int64_t _d = (int64_t)(r4) - (r10);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (r10)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 17)) = (uint8_t)r3;
    { uint64_t _s = (uint64_t)(r1) + (0x00000020u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r1) ^ _res) & ((0x00000020u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    { uint64_t _s = (uint64_t)(r2) + (0x00000039u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r2) ^ _res) & ((0x00000039u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    r0 = 0x00000062u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 20)) = (uint32_t)r6;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 68));
    r5 = sh_lsr(r1, 0x00000008u);
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r0 = sh_asr(r0, r0);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0 + r5)) = (uint16_t)r5;
    r0 = (r0 | r4);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = r0 * r2;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { int64_t _d = (int64_t)(r7) - (r5);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (r5)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { int64_t _d = (int64_t)(0x00000000u) - (r0);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((0x00000000u) ^ (r0)) & ((0x00000000u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + r0)) = (uint8_t)r0;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 13)) = (uint8_t)r5;
    r0 = 0x00000074u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { int64_t _d = (int64_t)(r1) - (0x00000031u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000031u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 32)) = (uint32_t)r2;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 112));
    r3 = sh_lsr(r5, 0x00000015u);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r2 = r1;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0 + r1)) = (uint16_t)r5;
    r7 = 0x004D4145u;
    { int64_t _d = (int64_t)(r2) - (0x00000052u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000052u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    r0 = sh_asr(r0, r4);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0 + r5)) = (uint16_t)r5;
    r0 = (r0 | r4);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = r0 * r2;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { int64_t _d = (int64_t)(r7) - (r5);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (r5)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { int64_t _d = (int64_t)(0x00000000u) - (r0);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((0x00000000u) ^ (r0)) & ((0x00000000u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + r0)) = (uint8_t)r0;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 13)) = (uint8_t)r5;
    r0 = 0x00000074u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { uint64_t _s = (uint64_t)(r5) + (0x00000032u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000032u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 32)) = (uint32_t)r6;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 96)) = (uint32_t)r0;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 20));
    r4 = sh_lsr(r5, 0x00000015u);
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r2 = r1;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { int64_t _d = (int64_t)(r1) - (r8);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (r8)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000053u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { int64_t _d = (int64_t)(0x00000000u) - (r0);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((0x00000000u) ^ (r0)) & ((0x00000000u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    { int64_t _d = (int64_t)(r7) - (0x00000043u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000043u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = r0 * r5;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000042u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { int64_t _d = (int64_t)(r4) - (r10);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (r10)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 17)) = (uint8_t)r3;
    { uint64_t _s = (uint64_t)(r2) + (0x00000020u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r2) ^ _res) & ((0x00000020u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    { uint64_t _s = (uint64_t)(r6) + (0x00000035u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r6) ^ _res) & ((0x00000035u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
    r0 = 0x00000062u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 52));
    r5 = sh_lsr(r1, 0x00000008u);
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    { int64_t _d = (int64_t)(r0) - (r0);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (r0)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2 + r1)) = (uint16_t)r2;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r1 + r1)) = (uint16_t)r7;
    r0 = 0x0000003Au;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + r1)) = (uint8_t)r1;
    r1 = 0x554D3D4Fu;
    r5 = sh_lsr(r1, 0x00000008u);
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 16)) = (uint32_t)r0;
    r3 = r6;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + r5)) = (uint8_t)r0;
    { uint64_t _s = (uint64_t)(r1) + (0x00000038u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r1) ^ _res) & ((0x00000038u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 29)) = (uint8_t)r3;
    { uint64_t _s = (uint64_t)(r6) + (0x00000068u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r6) ^ _res) & ((0x00000068u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + r0)) = (uint32_t)r3;
    { uint64_t _s = (uint64_t)(r3) + (0x00000076u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000076u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r5 = 0x41002C75u;
    r3 = 0x54410054u;
    { uint64_t _s = (uint64_t)(r0) + (0x00000030u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000030u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    { uint64_t _s = (uint64_t)(r0) + (0x00000030u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000030u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    { uint64_t _s = (uint64_t)(r2) + (0x00000030u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r2) ^ _res) & ((0x00000030u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    { uint64_t _s = (uint64_t)(r1) + (0x00000030u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r1) ^ _res) & ((0x00000030u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    { uint64_t _s = (uint64_t)(r0) + (0x00000034u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000034u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    { uint64_t _s = (uint64_t)(r1) + (0x00000038u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r1) ^ _res) & ((0x00000038u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    r5 = 0x434E415Fu;
    r3 = 0x5F544553u;
    { uint64_t _s = (uint64_t)(r0) + (0x00000030u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000030u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    { uint64_t _s = (uint64_t)(r0) + (0x00000030u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000030u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    { uint64_t _s = (uint64_t)(r2) + (0x00000030u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r2) ^ _res) & ((0x00000030u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    { uint64_t _s = (uint64_t)(r1) + (0x00000030u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r1) ^ _res) & ((0x00000030u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    { uint64_t _s = (uint64_t)(r0) + (0x00000034u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000034u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    { uint64_t _s = (uint64_t)(r1) + (0x00000038u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r1) ^ _res) & ((0x00000038u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    r5 = 0x49445541u;
    r3 = 0x5F4D4145u;
    { uint64_t _s = (uint64_t)(r5) + (0x000000EFu);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x000000EFu) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    { int64_t _d = (int64_t)(r0) - (r8);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (r8)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = 0x525F4543u;
    r3 = 0x413D4F49u;
    { uint64_t _s = (uint64_t)(r0) + (0x00000030u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000030u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    { uint64_t _s = (uint64_t)(r0) + (0x00000030u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000030u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    { uint64_t _s = (uint64_t)(r2) + (0x00000030u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r2) ^ _res) & ((0x00000030u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    { uint64_t _s = (uint64_t)(r1) + (0x00000030u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r1) ^ _res) & ((0x00000030u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    { uint64_t _s = (uint64_t)(r0) + (0x00000034u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000034u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    { uint64_t _s = (uint64_t)(r1) + (0x00000038u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r1) ^ _res) & ((0x00000038u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    r5 = 0x68252C5Du;
    r3 = 0x5F4D4145u;
    { uint64_t _s = (uint64_t)(r5) + (0x000000EFu);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x000000EFu) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    { int64_t _d = (int64_t)(r0) - (r8);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (r8)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = (uint32_t)(uintptr_t)(_frame + 1024) + 0x00000140u;
    { uint64_t _s = (uint64_t)(r1) + (0x00000050u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r1) ^ _res) & ((0x00000050u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    _ea = (uintptr_t)r5;
    r1 = *(volatile uint32_t *)((uint8_t *)_ea + 0);
    r3 = *(volatile uint32_t *)((uint8_t *)_ea + 4);
    r4 = *(volatile uint32_t *)((uint8_t *)_ea + 8);
    r5 = *(volatile uint32_t *)((uint8_t *)_ea + 12);
    r7 = *(volatile uint32_t *)((uint8_t *)_ea + 16);
    { uint64_t _s = (uint64_t)(r1) + (0x00000038u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r1) ^ _res) & ((0x00000038u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    r5 = sh_asr(r5, r6);
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    { int64_t _d = (int64_t)(r3) - (0x00000054u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000054u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { uint64_t _s = (uint64_t)(r5) + (r0) + fC;
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    r5 = r5 + r10;
    r7 = 0x44554145u;
    r5 = r5 + r7;
    r5 = 0x43494D5Fu;
    r5 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + r5));
    r0 = sh_asr(r0, r0);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    { int64_t _d = (int64_t)(r3) - (0x00000054u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000054u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { uint64_t _s = (uint64_t)(r5) + (r0) + fC;
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    r5 = r5 + r10;
    r7 = 0x55505455u;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r7 + r0)) = (uint16_t)r5;
    { uint64_t _s = (uint64_t)(r5) + (r0) + fC;
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    r4 = sh_lsl(r0, 0x00000001u);
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r5 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 64));
    r0 = sh_lsl(r7, 0x00000001u);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + r1)) = (uint8_t)r1;
    { int64_t _d = (int64_t)(r3) - (r5);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r5)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + r5)) = (uint8_t)r1;
    r1 = 0x4F5F5445u;
    { int64_t _d = (int64_t)(r5) - (0x0000004Fu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x0000004Fu)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    r0 = 0x4F5F5445u;
    r6 = 0x535F4455u;
    { int64_t _d = (int64_t)(r7) - (r8);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (r8)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x535F5445u;
    r1 = 0x3D4F4944u;
    r7 = (uint32_t)(int32_t)(*(volatile int16_t *)(((uint8_t *)(uintptr_t)r1 + r5)));
    r1 = 0x5441002Cu;
    r3 = (uint32_t)(int32_t)(*(volatile int16_t *)(((uint8_t *)(uintptr_t)r0 + r5)));
    r4 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + r5));
    { int64_t _d = (int64_t)(r0) - (r10);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (r10)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + r5)) = (uint16_t)r7;
    r4 = 0x4455413Du;
    r5 = r0 * r5;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = sh_lsl(r2, 0x00000001u);
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r5 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4));
    r4 = sh_lsl(r4, 0x00000001u);
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + r1)) = (uint8_t)r1;
    { int64_t _d = (int64_t)(r3) - (r5);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r5)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + r5)) = (uint8_t)r1;
    r1 = 0x4148435Fu;
    { int64_t _d = (int64_t)(r5) - (0x0000004Fu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x0000004Fu)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    { int64_t _d = (int64_t)(r2) - (r10);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r10)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = 0x4148435Fu;
    r2 = r2 + r10;
    r0 = sh_asr(r0, r0);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    { int64_t _d = (int64_t)(r3) - (0x00000054u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000054u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { uint64_t _s = (uint64_t)(r5) + (r0) + fC;
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    r5 = r5 + r10;
    r7 = 0x54410064u;
    r5 = (uint32_t)(int32_t)(*(volatile int8_t *)(((uint8_t *)(uintptr_t)r7 + r4)));
    { int64_t _d = (int64_t)(r7) - (r10);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (r10)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = sh_asr(r0, r0);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    { int64_t _d = (int64_t)(r3) - (0x00000054u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000054u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { uint64_t _s = (uint64_t)(r5) + (r0) + fC;
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    r5 = r5 + r10;
    r7 = 0x5F544553u;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r7 + r0)) = (uint16_t)r5;
    r5 = r0 * r5;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + r5)) = (uint16_t)r7;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + r1)) = (uint8_t)r5;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + r5)) = (uint16_t)r7;
    r2 = sh_lsl(r2, 0x00000001u);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    { uint64_t _s = (uint64_t)(r6) + (0x00000031u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r6) ^ _res) & ((0x00000031u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
    r3 = sh_lsl(r1, 0x00000001u);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    { uint64_t _s = (uint64_t)(r2) + (0x00000033u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r2) ^ _res) & ((0x00000033u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    r3 = sh_lsl(r1, 0x00000001u);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    { int64_t _d = (int64_t)(r0) - (0x00000034u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000034u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r3 = sh_lsl(r1, 0x00000001u);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + r1)) = (uint8_t)r1;
    { int64_t _d = (int64_t)(r3) - (r5);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r5)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + r5)) = (uint8_t)r1;
    r1 = 0x44554145u;
    { int64_t _d = (int64_t)(r5) - (0x0000004Fu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x0000004Fu)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    r1 = r1 + r8;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + r1)) = (uint32_t)r1;
    r1 = 0x4E4F5F45u;
    { int64_t _d = (int64_t)(r6) - (r10);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (r10)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { uint64_t _s = (uint64_t)(r7) + (r3) + fC;
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r7) ^ _res) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = _res;
    r6 = r1 * r6;
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + r5)) = (uint16_t)r7;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2 + r1)) = (uint16_t)r4;
    { uint64_t _s = (uint64_t)(r5) + (r0) + fC;
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    r5 = sh_lsl(r1, 0x00000001u);
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + r1)) = (uint8_t)r1;
    { int64_t _d = (int64_t)(r3) - (r5);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r5)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + r5)) = (uint8_t)r1;
    r1 = 0x00454C42u;
    { int64_t _d = (int64_t)(r5) - (0x0000004Fu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x0000004Fu)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + r5)) = (uint8_t)r5;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + r1)) = (uint8_t)r4;
    r5 = 0x63250045u;
    r1 = r1 * r1;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + r5)) = (uint16_t)r7;
    r4 = 0x565F454Eu;
    r5 = 0x00000000u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + r4));
    { int64_t _d = (int64_t)(r4) - (0x0000005Eu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x0000005Eu)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { int64_t _d = (int64_t)(r4) - (0x0000005Du);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x0000005Du)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4));
    { int64_t _d = (int64_t)(r4) - (0x00000075u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000075u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 64));
    { int64_t _d = (int64_t)(r4) - (0x00000075u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000075u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4));
    { int64_t _d = (int64_t)(r4) - (0x00000075u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000075u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = sh_asr(r0, r0);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    { int64_t _d = (int64_t)(r3) - (0x00000054u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000054u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { uint64_t _s = (uint64_t)(r5) + (r0) + fC;
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    r5 = r5 + r10;
    r7 = 0x49445541u;
    r5 = 0x565F454Eu;
    r4 = 0x5441004Cu;
    r1 = 0x5441004Cu;
    r1 = 0x3D4F4944u;
    r3 = (uint32_t)(int32_t)(*(volatile int16_t *)(((uint8_t *)(uintptr_t)r0 + r5)));
    { int64_t _d = (int64_t)(r2) - (r10);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r10)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { int64_t _d = (int64_t)(r3) - (r10);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r10)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = sh_lsl(r2, 0x00000001u);
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + r1)) = (uint8_t)r1;
    { int64_t _d = (int64_t)(r3) - (r5);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r5)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + r5)) = (uint8_t)r1;
    r1 = 0x50563D4Fu;
    { int64_t _d = (int64_t)(r5) - (0x0000004Fu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x0000004Fu)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + r5)) = (uint8_t)r1;
    r4 = (uint32_t)(int32_t)(*(volatile int16_t *)(((uint8_t *)(uintptr_t)r0 + r5)));
    { int64_t _d = (int64_t)(r3) - (r10);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r10)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = (uint32_t)(int32_t)(*(volatile int16_t *)(((uint8_t *)(uintptr_t)r2 + r5)));
    { int64_t _d = (int64_t)(r4) - (r8);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (r8)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x3D4F4944u;
    { int64_t _d = (int64_t)(r3) - (r8);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r8)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = 0x41004E49u;
    r5 = r8;
    r4 = sh_lsl(r2, 0x00000001u);
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + r1)) = (uint8_t)r1;
    { int64_t _d = (int64_t)(r3) - (r5);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r5)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + r5)) = (uint8_t)r1;
    r1 = 0x41004E4Fu;
    { int64_t _d = (int64_t)(r5) - (0x0000004Fu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x0000004Fu)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + r5)) = (uint8_t)r1;
    r4 = (uint32_t)(int32_t)(*(volatile int16_t *)(((uint8_t *)(uintptr_t)r0 + r5)));
    { int64_t _d = (int64_t)(r3) - (r10);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r10)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = (uint32_t)(int32_t)(*(volatile int16_t *)(((uint8_t *)(uintptr_t)r2 + r5)));
    { int64_t _d = (int64_t)(r4) - (r8);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (r8)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x4C4F563Du;
    { int64_t _d = (int64_t)(r3) - (r8);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r8)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + r1)) = (uint16_t)r7;
    return r0;
    return r0;
}

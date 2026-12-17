/*
 * func_0820cdbc — S865 CM4 image, flash 0x0820CDBC, 3828 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x0820cdbc  push.w {r4, r5, r6, r7, r8, sb, sl, fp, lr}
 *   0x0820cdc0  mov r4, r0
 *   0x0820cdc2  sub sp, #0x3c
 *   0x0820cdc4  mov.w r0, #0x408
 *   0x0820cdc8  bl #0x820e492
 *   0x0820cdcc  mov r6, r0
 *   0x0820cdce  cbnz r0, #0x820cde4
 *   0x0820cdd0  mov r2, r0
 *   0x0820cdd2  ldr r1, [pc, #0x2c0]
 *   0x0820cdd4  ldr r0, [pc, #0x2c0]
 *   0x0820cdd6  bl #0x8309260
 *   0x0820cdda  mov.w r0, #-1
 *   0x0820cdde  add sp, #0x3c
 *   0x0820cde0  pop.w {r4, r5, r6, r7, r8, sb, sl, fp, pc}
 *   0x0820cde4  mov.w r2, #0x408
 *   0x0820cde8  movs r1, #0
 *   0x0820cdea  bl #0x820e48e
 *   0x0820cdee  ldrb r3, [r4, #0x10]
 *   0x0820cdf0  cmp r3, #2
 *   0x0820cdf2  bne.w #0x820dcaa
 *   0x0820cdf6  ldr r0, [r4]
 *   0x0820cdf8  ldr r1, [pc, #0x2a0]
 *   0x0820cdfa  movs r2, #6
 *   0x0820cdfc  adds r0, #5
 *   0x0820cdfe  bl #0x820e4ae
 *   0x0820ce02  mov r1, r0
 *   0x0820ce04  cmp r0, #0
 *   0x0820ce06  bne.w #0x820dcaa
 *   0x0820ce0a  movs r0, #0xf
 *   0x0820ce0c  ldr r5, [r4]
 *   0x0820ce0e  bl #0x82186b8
 *   0x0820ce12  add.w r4, r5, #0xc
 *   0x0820ce16  ldr r3, [pc, #0x288]
 *   0x0820ce18  ldr r1, [pc, #0x288]
 *   0x0820ce1a  str r3, [sp]
 *   0x0820ce1c  mov.w r2, #0x144
 *   0x0820ce20  movs r3, #1
 *   0x0820ce22  mov r7, r0
 *   0x0820ce24  str r4, [sp, #4]
 *   0x0820ce26  ldr r0, [pc, #0x270]
 *   0x0820ce28  bl #0x8308db0
 *   0x0820ce2c  ldr r0, [pc, #0x278]
 *   0x0820ce2e  bl #0x820e4b2
 *   0x0820ce32  ldr r1, [pc, #0x274]
 *   0x0820ce34  mov r2, r0
 *   0x0820ce36  mov r0, r4
 *   0x0820ce38  bl #0x820e4ae
 *   0x0820ce3c  cbnz r0, #0x820ce48
 *   0x0820ce3e  ldr r1, [pc, #0x26c]
 *   0x0820ce40  ldr r0, [pc, #0x26c]
 *   0x0820ce42  bl #0x820cb74
 *   0x0820ce46  b #0x820ce68
 *   0x0820ce48  ldr r0, [pc, #0x268]
 *   0x0820ce4a  bl #0x820e4b2
 *   0x0820ce4e  ldr r1, [pc, #0x264]
 *   0x0820ce50  mov r2, r0
 *   0x0820ce52  mov r0, r4
 *   0x0820ce54  bl #0x820e4ae
 *   0x0820ce58  cbnz r0, #0x820ce86
 *   0x0820ce5a  ldrb r3, [r5, #0x12]
 *   0x0820ce5c  add r0, sp, #0x1c
 *   0x0820ce5e  subs r3, #0x30
 *   0x0820ce60  strb.w r3, [sp, #0x1c]
 *   0x0820ce64  bl #0x8212b4c
 *   0x0820ce68  ldr r0, [pc, #0x24c]
 *   0x0820ce6a  bl #0x820e4b2
 *   0x0820ce6e  ldr r1, [pc, #0x248]
 *   0x0820ce70  mov r2, r0
 *   0x0820ce72  mov r0, r4
 *   0x0820ce74  bl #0x820e4ae
 *   0x0820ce78  mov r1, r0
 *   0x0820ce7a  cmp r0, #0
 *   0x0820ce7c  bne #0x820cefe
 *   0x0820ce7e  ldr r0, [pc, #0x23c]
 *   0x0820ce80  bl #0x820cb74
 *   0x0820ce84  b #0x820d230
 *   0x0820ce86  ldr r0, [pc, #0x238]
 *   0x0820ce88  bl #0x820e4b2
 *   0x0820ce8c  ldr r1, [pc, #0x230]
 *   0x0820ce8e  mov r2, r0
 *   0x0820ce90  mov r0, r4
 *   0x0820ce92  bl #0x820e4ae
 *   0x0820ce96  cbnz r0, #0x820ce9e
 *   0x0820ce98  bl #0x8212b9c
 *   0x0820ce9c  b #0x820ce68
 *   0x0820ce9e  ldr r0, [pc, #0x224]
 *   0x0820cea0  bl #0x820e4b2
 *   0x0820cea4  ldr r1, [pc, #0x21c]
 *   0x0820cea6  mov r2, r0
 *   0x0820cea8  mov r0, r4
 *   0x0820ceaa  bl #0x820e4ae
 *   0x0820ceae  cbnz r0, #0x820ced0
 *   0x0820ceb0  ldr r3, [pc, #0x214]
 *   0x0820ceb2  ldr.w r8, [pc, #0x280]
 *   0x0820ceb6  ldr r1, [r3]
 *   0x0820ceb8  ldrb.w sb, [r5, #0x11]
 *   0x0820cebc  adds r1, #8
 *   0x0820cebe  movs r2, #6
 *   0x0820cec0  mov r0, r8
 *   0x0820cec2  bl #0x820e4aa
 *   0x0820cec6  ldr r0, [pc, #0x204]
 *   0x0820cec8  strb.w sb, [r8, #6]
 *   0x0820cecc  mov r1, r8
 *   0x0820cece  b #0x820ce42
 *   0x0820ced0  ldr r0, [pc, #0x1fc]
 *   0x0820ced2  bl #0x820e4b2
 *   0x0820ced6  ldr r1, [pc, #0x1f8]
 *   0x0820ced8  mov r2, r0
 *   0x0820ceda  mov r0, r4
 *   0x0820cedc  bl #0x820e4ae
 *   0x0820cee0  cmp r0, #0
 *   0x0820cee2  bne #0x820ce68
 *   0x0820cee4  ldr r3, [pc, #0x1e0]
 *   0x0820cee6  ldr r3, [r3]
 *   0x0820cee8  mov r0, r4
 *   0x0820ceea  ldr.w r8, [r3, #4]
 *   0x0820ceee  bl #0x81cb184
 *   0x0820cef2  mov r1, r4
 *   0x0820cef4  uxth r2, r0
 *   0x0820cef6  mov r0, r8
 *   0x0820cef8  bl #0x8288c94
 *   0x0820cefc  b #0x820ce68
 *   0x0820cefe  ldr r0, [pc, #0x1d4]
 *   0x0820cf00  bl #0x820e4b2
 *   0x0820cf04  ldr r1, [pc, #0x1cc]
 *   0x0820cf06  mov r2, r0
 *   0x0820cf08  mov r0, r4
 *   0x0820cf0a  bl #0x820e4ae
 *   0x0820cf0e  mov r1, r0
 *   0x0820cf10  cbnz r0, #0x820cf16
 *   0x0820cf12  ldr r0, [pc, #0x1c4]
 *   0x0820cf14  b #0x820ce80
 *   0x0820cf16  ldr r0, [pc, #0x1c4]
 *   0x0820cf18  bl #0x820e4b2
 *   0x0820cf1c  ldr r1, [pc, #0x1bc]
 *   0x0820cf1e  mov r2, r0
 *   0x0820cf20  mov r0, r4
 *   0x0820cf22  bl #0x820e4ae
 *   0x0820cf26  mov r1, r0
 *   0x0820cf28  cbnz r0, #0x820cf2e
 *   0x0820cf2a  ldr r0, [pc, #0x1b4]
 *   0x0820cf2c  b #0x820ce80
 *   0x0820cf2e  ldr r0, [pc, #0x1b4]
 *   0x0820cf30  bl #0x820e4b2
 *   0x0820cf34  ldr r1, [pc, #0x1ac]
 *   0x0820cf36  mov r2, r0
 *   0x0820cf38  mov r0, r4
 *   0x0820cf3a  bl #0x820e4ae
 *   0x0820cf3e  mov r1, r0
 *   0x0820cf40  cbnz r0, #0x820cf46
 *   0x0820cf42  ldr r0, [pc, #0x1a4]
 *   0x0820cf44  b #0x820ce80
 *   0x0820cf46  ldr r0, [pc, #0x1a4]
 *   0x0820cf48  bl #0x820e4b2
 *   0x0820cf4c  ldr r1, [pc, #0x19c]
 *   0x0820cf4e  mov r2, r0
 *   0x0820cf50  mov r0, r4
 *   0x0820cf52  bl #0x820e4ae
 *   0x0820cf56  mov sb, r0
 *   0x0820cf58  cmp r0, #0
 *   0x0820cf5a  bne #0x820cfd8
 *   0x0820cf5c  str r0, [sp, #0x1c]
 *   0x0820cf5e  strh.w r0, [sp, #0x20]
 *   0x0820cf62  ldr r0, [pc, #0x18c]
 *   0x0820cf64  bl #0x81cb184
 *   0x0820cf68  add r0, r4
 *   0x0820cf6a  str.w sb, [sp, #0x10]
 *   0x0820cf6e  ldrb r3, [r0, #2]
 *   0x0820cf70  cmp r3, #0x3a
 *   0x0820cf72  beq #0x820cfa8
 *   0x0820cf74  sub.w r2, r3, #0x2d
 *   0x0820cf78  rsbs r3, r2, #0
 *   0x0820cf7a  adcs r3, r2
 *   0x0820cf7c  ldrb r2, [r0, #1]
 *   0x0820cf7e  ldr.w sl, [pc, #0x1b8]
 *   0x0820cf82  ldr.w fp, [pc, #0x1b8]
 *   0x0820cf86  cmp r2, #0x78
 *   0x0820cf88  ite ne
 *   0x0820cf8a  mov.w r8, #0
 *   0x0820cf8e  mov.w r8, #2
 *   0x0820cf92  adds r3, #2
 *   0x0820cf94  add.w sb, sp, #0x22
 *   0x0820cf98  str r3, [sp, #0xc]
 *   0x0820cf9a  add r8, r0
 *   0x0820cf9c  add r3, sp, #0x1c
 *   0x0820cf9e  cmp sb, r3
 *   0x0820cfa0  bne #0x820cfac
 *   0x0820cfa2  ldr r0, [pc, #0x150]
 *   0x0820cfa4  mov r1, sb
 *   0x0820cfa6  b #0x820ce80
 *   0x0820cfa8  movs r3, #1
 *   0x0820cfaa  b #0x820cf7c
 *   0x0820cfac  add r2, sp, #0x10
 *   0x0820cfae  mov r1, sl
 *   0x0820cfb0  mov r0, r8
 *   0x0820cfb2  bl #0x8306388
 *   0x0820cfb6  cmp r0, #0
 *   0x0820cfb8  bgt #0x820cfcc
 *   0x0820cfba  ldr r3, [pc, #0x13c]
 *   0x0820cfbc  str r3, [sp]
 *   0x0820cfbe  ldr r0, [pc, #0xd8]
 *   0x0820cfc0  movs r3, #1
 *   0x0820cfc2  movw r2, #0x127
 *   0x0820cfc6  mov r1, fp
 *   0x0820cfc8  bl #0x8308db0
 *   0x0820cfcc  ldr r3, [sp, #0x10]
 *   0x0820cfce  strb r3, [sb, #-0x1]!
 *   0x0820cfd2  ldr r3, [sp, #0xc]
 *   0x0820cfd4  add r8, r3
 *   0x0820cfd6  b #0x820cf9c
 *   0x0820cfd8  ldr r0, [pc, #0x120]
 *   0x0820cfda  bl #0x820e4b2
 *   0x0820cfde  ldr r1, [pc, #0x11c]
 *   0x0820cfe0  mov r2, r0
 *   0x0820cfe2  mov r0, r4
 *   0x0820cfe4  bl #0x820e4ae
 *   0x0820cfe8  mov r1, r0
 *   0x0820cfea  cbnz r0, #0x820cff0
 *   0x0820cfec  ldr r0, [pc, #0x110]
 *   0x0820cfee  b #0x820ce80
 *   0x0820cff0  ldr r0, [pc, #0x110]
 *   0x0820cff2  bl #0x820e4b2
 *   0x0820cff6  ldr r1, [pc, #0x10c]
 *   0x0820cff8  mov r2, r0
 *   0x0820cffa  mov r0, r4
 *   0x0820cffc  bl #0x820e4ae
 *   0x0820d000  mov r1, r0
 *   0x0820d002  cbnz r0, #0x820d008
 *   0x0820d004  ldr r0, [pc, #0x100]
 *   0x0820d006  b #0x820ce80
 *   0x0820d008  ldr r0, [pc, #0x100]
 *   0x0820d00a  bl #0x820e4b2
 *   0x0820d00e  ldr r1, [pc, #0xfc]
 *   0x0820d010  mov r2, r0
 *   0x0820d012  mov r0, r4
 *   0x0820d014  bl #0x820e4ae
 *   0x0820d018  mov r1, r0
 *   0x0820d01a  cbnz r0, #0x820d020
 *   0x0820d01c  ldr r0, [pc, #0xf0]
 *   0x0820d01e  b #0x820ce80
 *   0x0820d020  ldr r0, [pc, #0xf0]
 *   0x0820d022  bl #0x820e4b2
 *   0x0820d026  ldr r1, [pc, #0xec]
 *   0x0820d028  mov r2, r0
 *   0x0820d02a  mov r0, r4
 *   0x0820d02c  bl #0x820e4ae
 *   0x0820d030  mov r1, r0
 *   0x0820d032  cbnz r0, #0x820d038
 *   0x0820d034  ldr r0, [pc, #0xe0]
 *   0x0820d036  b #0x820ce80
 *   0x0820d038  ldr r0, [pc, #0xe0]
 *   0x0820d03a  bl #0x820e4b2
 *   0x0820d03e  ldr r1, [pc, #0xdc]
 *   0x0820d040  mov r2, r0
 *   0x0820d042  mov r0, r4
 *   0x0820d044  bl #0x820e4ae
 *   0x0820d048  cbnz r0, #0x820d050
 *   0x0820d04a  ldr r0, [pc, #0xd4]
 *   0x0820d04c  movs r1, #0
 *   0x0820d04e  b #0x820ce80
 *   0x0820d050  ldr r0, [pc, #0xd0]
 *   0x0820d052  bl #0x820e4b2
 *   0x0820d056  ldr r1, [pc, #0xcc]
 *   0x0820d058  mov r2, r0
 *   0x0820d05a  mov r0, r4
 *   0x0820d05c  bl #0x820e4ae
 *   0x0820d060  cbnz r0, #0x820d070
 *   0x0820d062  ldrb r3, [r5, #0xf]
 *   0x0820d064  ldr r0, [pc, #0xc0]
 *   0x0820d066  subs r3, #0x30
 *   0x0820d068  strb.w r3, [sp, #0x1c]
 *   0x0820d06c  add r1, sp, #0x1c
 *   0x0820d06e  b #0x820ce80
 *   0x0820d070  ldr r0, [pc, #0xb8]
 *   0x0820d072  bl #0x820e4b2
 *   0x0820d076  ldr r1, [pc, #0xb4]
 *   0x0820d078  mov r2, r0
 *   0x0820d07a  mov r0, r4
 *   0x0820d07c  bl #0x820e4ae
 *   0x0820d080  cmp r0, #0
 *   0x0820d082  bne #0x820d140
 *   0x0820d084  ldrb r3, [r5, #0xf]
 *   0x0820d086  ldr r0, [pc, #0xa8]
 *   0x0820d088  subs r3, #0x30
 *   0x0820d08a  strb.w r3, [sp, #0x1c]
 *   0x0820d08e  add r1, sp, #0x1c
 *   0x0820d090  b #0x820ce80
 *   0x0820d140  ldr r0, [pc, #0x298]
 *   0x0820d142  bl #0x820e4b2
 *   0x0820d146  ldr r1, [pc, #0x294]
 *   0x0820d148  mov r2, r0
 *   0x0820d14a  mov r0, r4
 *   0x0820d14c  bl #0x820e4ae
 *   0x0820d150  mov r1, r0
 *   0x0820d152  cbnz r0, #0x820d158
 *   0x0820d154  ldr r0, [pc, #0x288]
 *   0x0820d156  b #0x820ce80
 *   0x0820d158  ldr r0, [pc, #0x288]
 *   0x0820d15a  bl #0x820e4b2
 *   0x0820d15e  ldr r1, [pc, #0x284]
 *   0x0820d160  mov r2, r0
 *   0x0820d162  mov r0, r4
 *   0x0820d164  bl #0x820e4ae
 *   0x0820d168  mov r1, r0
 *   0x0820d16a  cbnz r0, #0x820d170
 *   0x0820d16c  ldr r0, [pc, #0x278]
 *   0x0820d16e  b #0x820ce80
 *   0x0820d170  ldr r0, [pc, #0x278]
 *   0x0820d172  bl #0x820e4b2
 *   0x0820d176  ldr r1, [pc, #0x274]
 *   0x0820d178  mov r2, r0
 *   0x0820d17a  mov r0, r4
 *   0x0820d17c  bl #0x820e4ae
 *   0x0820d180  cbnz r0, #0x820d194
 *   0x0820d182  ldrb r3, [r5, #0xf]
 *   0x0820d184  ldr r0, [pc, #0x268]
 *   0x0820d186  subs r3, #0x30
 *   0x0820d188  it ne
 *   0x0820d18a  movs r3, #1
 *   0x0820d18c  strb.w r3, [sp, #0x1c]
 *   0x0820d190  add r1, sp, #0x1c
 *   0x0820d192  b #0x820ce80
 *   0x0820d194  ldr r0, [pc, #0x25c]
 *   0x0820d196  bl #0x820e4b2
 *   0x0820d19a  ldr r1, [pc, #0x258]
 *   0x0820d19c  mov r2, r0
 *   0x0820d19e  mov r0, r4
 *   0x0820d1a0  bl #0x820e4ae
 *   0x0820d1a4  cbnz r0, #0x820d1b8
 *   0x0820d1a6  ldrb r3, [r5, #0x10]
 *   0x0820d1a8  ldr r0, [pc, #0x24c]
 *   0x0820d1aa  subs r3, #0x30
 *   0x0820d1ac  it ne
 *   0x0820d1ae  movs r3, #1
 *   0x0820d1b0  strb.w r3, [sp, #0x1c]
 *   0x0820d1b4  add r1, sp, #0x1c
 *   0x0820d1b6  b #0x820ce80
 *   0x0820d1b8  ldr r0, [pc, #0x240]
 *   0x0820d1ba  bl #0x820e4b2
 *   0x0820d1be  ldr r1, [pc, #0x23c]
 *   0x0820d1c0  mov r2, r0
 *   0x0820d1c2  mov r0, r4
 *   0x0820d1c4  bl #0x820e4ae
 *   0x0820d1c8  mov r1, r0
 *   0x0820d1ca  cbnz r0, #0x820d1d0
 *   0x0820d1cc  ldr r0, [pc, #0x230]
 *   0x0820d1ce  b #0x820ce80
 *   0x0820d1d0  ldr r0, [pc, #0x230]
 *   0x0820d1d2  bl #0x820e4b2
 *   0x0820d1d6  ldr r1, [pc, #0x22c]
 *   0x0820d1d8  mov r2, r0
 *   0x0820d1da  mov r0, r4
 *   0x0820d1dc  bl #0x820e4ae
 *   0x0820d1e0  mov r1, r0
 *   0x0820d1e2  cbnz r0, #0x820d1e8
 *   0x0820d1e4  ldr r0, [pc, #0x220]
 *   0x0820d1e6  b #0x820ce80
 *   0x0820d1e8  ldr r0, [pc, #0x220]
 *   0x0820d1ea  bl #0x820e4b2
 *   0x0820d1ee  ldr r1, [pc, #0x21c]
 *   0x0820d1f0  mov r2, r0
 *   0x0820d1f2  mov r0, r4
 *   0x0820d1f4  bl #0x820e4ae
 *   0x0820d1f8  mov r1, r0
 *   0x0820d1fa  cbnz r0, #0x820d200
 *   0x0820d1fc  ldr r0, [pc, #0x210]
 *   0x0820d1fe  b #0x820ce80
 *   0x0820d200  ldr r0, [pc, #0x210]
 *   0x0820d202  bl #0x820e4b2
 *   0x0820d206  ldr r1, [pc, #0x20c]
 *   0x0820d208  mov r2, r0
 *   0x0820d20a  mov r0, r4
 *   0x0820d20c  bl #0x820e4ae
 *   0x0820d210  cbnz r0, #0x820d218
 *   0x0820d212  ldr r0, [pc, #0x204]
 *   0x0820d214  movs r1, #0
 *   0x0820d216  b #0x820ce80
 *   0x0820d218  ldr r0, [pc, #0x200]
 *   0x0820d21a  bl #0x820e4b2
 *   0x0820d21e  ldr r1, [pc, #0x1fc]
 *   0x0820d220  mov r2, r0
 *   0x0820d222  mov r0, r4
 *   0x0820d224  bl #0x820e4ae
 *   0x0820d228  cbnz r0, #0x820d24e
 *   0x0820d22a  movs r0, #1
 *   0x0820d22c  bl #0x828b074
 *   0x0820d230  ldr r0, [pc, #0x1ec]
 *   0x0820d232  bl #0x820e4b2
 *   0x0820d236  ldr r1, [pc, #0x1e8]
 *   0x0820d238  mov r2, r0
 *   0x0820d23a  mov r0, r4
 *   0x0820d23c  bl #0x820e4ae
 *   0x0820d240  mov r1, r0
 *   0x0820d242  cmp r0, #0
 *   0x0820d244  bne #0x820d2c0
 *   0x0820d246  ldr r0, [pc, #0x1dc]
 *   0x0820d248  bl #0x820cb74
 *   0x0820d24c  b #0x820d396
 *   0x0820d24e  ldr r0, [pc, #0x1d8]
 *   0x0820d250  bl #0x820e4b2
 *   0x0820d254  ldr r1, [pc, #0x1d0]
 *   0x0820d256  mov r2, r0
 *   0x0820d258  mov r0, r4
 *   0x0820d25a  bl #0x820e4ae
 *   0x0820d25e  cmp r0, #0
 *   0x0820d260  beq #0x820d22c
 *   0x0820d262  ldr r0, [pc, #0x1c8]
 *   0x0820d264  bl #0x820e4b2
 *   0x0820d268  ldr r1, [pc, #0x1c0]
 *   0x0820d26a  mov r2, r0
 *   0x0820d26c  mov r0, r4
 *   0x0820d26e  bl #0x820e4ae
 *   0x0820d272  mov r1, r0
 *   0x0820d274  cbnz r0, #0x820d286
 *   0x0820d276  movs r2, #0xa
 *   0x0820d278  add.w r0, r5, #0x12
 *   0x0820d27c  bl #0x8306788
 *   0x0820d280  ldr r3, [pc, #0x1ac]
 *   0x0820d282  str r0, [r3]
 *   0x0820d284  b #0x820d230
 *   0x0820d286  ldr r0, [pc, #0x1ac]
 *   0x0820d288  bl #0x820e4b2
 *   0x0820d28c  ldr r1, [pc, #0x1a4]
 *   0x0820d28e  mov r2, r0
 *   0x0820d290  mov r0, r4
 *   0x0820d292  bl #0x820e4ae
 *   0x0820d296  cbnz r0, #0x820d2a6
 *   0x0820d298  ldrb r3, [r5, #0x13]
 *   0x0820d29a  ldr r0, [pc, #0x19c]
 *   0x0820d29c  subs r3, #0x30
 *   0x0820d29e  strb.w r3, [sp, #0x1c]
 *   0x0820d2a2  add r1, sp, #0x1c
 *   0x0820d2a4  b #0x820ce80
 *   0x0820d2a6  ldr r0, [pc, #0x194]
 *   0x0820d2a8  bl #0x820e4b2
 *   0x0820d2ac  ldr r1, [pc, #0x18c]
 *   0x0820d2ae  mov r2, r0
 *   0x0820d2b0  mov r0, r4
 *   0x0820d2b2  bl #0x820e4ae
 *   0x0820d2b6  mov r1, r0
 *   0x0820d2b8  cmp r0, #0
 *   0x0820d2ba  bne #0x820d230
 *   0x0820d2bc  ldr r0, [pc, #0x180]
 *   0x0820d2be  b #0x820ce80
 *   0x0820d2c0  ldr r0, [pc, #0x180]
 *   0x0820d2c2  bl #0x820e4b2
 *   0x0820d2c6  ldr r1, [pc, #0x17c]
 *   0x0820d2c8  mov r2, r0
 *   0x0820d2ca  mov r0, r4
 *   0x0820d2cc  bl #0x820e4ae
 *   0x0820d2d0  mov r1, r0
 *   0x0820d2d2  cbnz r0, #0x820d2d8
 *   0x0820d2d4  ldr r0, [pc, #0x170]
 *   0x0820d2d6  b #0x820d248
 *   0x0820d2d8  ldr r0, [pc, #0x170]
 *   0x0820d2da  bl #0x820e4b2
 *   0x0820d2de  ldr r1, [pc, #0x16c]
 *   0x0820d2e0  mov r2, r0
 *   0x0820d2e2  mov r0, r4
 *   0x0820d2e4  bl #0x820e4ae
 *   0x0820d2e8  mov r1, r0
 *   0x0820d2ea  cbnz r0, #0x820d2f0
 *   0x0820d2ec  ldr r0, [pc, #0x160]
 *   0x0820d2ee  b #0x820d248
 *   0x0820d2f0  ldr r0, [pc, #0x160]
 *   0x0820d2f2  bl #0x820e4b2
 *   0x0820d2f6  ldr r1, [pc, #0x15c]
 *   0x0820d2f8  mov r2, r0
 *   0x0820d2fa  mov r0, r4
 *   0x0820d2fc  bl #0x820e4ae
 *   0x0820d300  mov r1, r0
 *   0x0820d302  cbnz r0, #0x820d308
 *   0x0820d304  ldr r0, [pc, #0x150]
 *   0x0820d306  b #0x820d248
 *   0x0820d308  ldr r0, [pc, #0x150]
 *   0x0820d30a  bl #0x820e4b2
 *   0x0820d30e  ldr r1, [pc, #0x14c]
 *   0x0820d310  mov r2, r0
 *   0x0820d312  mov r0, r4
 *   0x0820d314  bl #0x820e4ae
 *   0x0820d318  mov r1, r0
 *   0x0820d31a  cbnz r0, #0x820d320
 *   0x0820d31c  ldr r0, [pc, #0x140]
 *   0x0820d31e  b #0x820d248
 *   0x0820d320  ldr r0, [pc, #0x140]
 *   0x0820d322  bl #0x820e4b2
 *   0x0820d326  ldr r1, [pc, #0x13c]
 *   0x0820d328  mov r2, r0
 *   0x0820d32a  mov r0, r4
 *   0x0820d32c  bl #0x820e4ae
 *   0x0820d330  mov r1, r0
 *   0x0820d332  cbnz r0, #0x820d338
 *   0x0820d334  ldr r0, [pc, #0x130]
 *   0x0820d336  b #0x820d248
 *   0x0820d338  ldr r0, [pc, #0x130]
 *   0x0820d33a  bl #0x820e4b2
 *   0x0820d33e  ldr r1, [pc, #0x12c]
 *   0x0820d340  mov r2, r0
 *   0x0820d342  mov r0, r4
 *   0x0820d344  bl #0x820e4ae
 *   0x0820d348  mov r1, r0
 *   0x0820d34a  cbnz r0, #0x820d350
 *   0x0820d34c  ldr r0, [pc, #0x120]
 *   0x0820d34e  b #0x820d248
 *   0x0820d350  ldr r0, [pc, #0x120]
 *   0x0820d352  bl #0x820e4b2
 *   0x0820d356  ldr r1, [pc, #0x11c]
 *   0x0820d358  mov r2, r0
 *   0x0820d35a  mov r0, r4
 *   0x0820d35c  bl #0x820e4ae
 *   0x0820d360  mov r1, r0
 *   0x0820d362  cbnz r0, #0x820d368
 *   0x0820d364  ldr r0, [pc, #0x110]
 *   0x0820d366  b #0x820d248
 *   0x0820d368  ldr r0, [pc, #0x110]
 *   0x0820d36a  bl #0x820e4b2
 *   0x0820d36e  ldr r1, [pc, #0x10c]
 *   0x0820d370  mov r2, r0
 *   0x0820d372  mov r0, r4
 *   0x0820d374  bl #0x820e4ae
 *   0x0820d378  mov r1, r0
 *   0x0820d37a  cbnz r0, #0x820d380
 *   0x0820d37c  ldr r0, [pc, #0x100]
 *   0x0820d37e  b #0x820d248
 *   0x0820d380  ldr r0, [pc, #0x100]
 *   0x0820d382  bl #0x820e4b2
 *   0x0820d386  ldr r1, [pc, #0xfc]
 *   0x0820d388  mov r2, r0
 *   0x0820d38a  mov r0, r4
 *   0x0820d38c  bl #0x820e4ae
 *   0x0820d390  cbnz r0, #0x820d3c0
 *   0x0820d392  bl #0x82176e0
 *   0x0820d396  ldr r1, [pc, #0xf0]
 *   0x0820d398  ldr r0, [pc, #0xf0]
 *   0x0820d39a  movs r2, #0
 *   0x0820d39c  bl #0x8309260
 *   0x0820d3a0  movs r3, #0x40
 *   0x0820d3a2  str.w r3, [r6, #0x404]
 *   0x0820d3a6  mov r0, r6
 *   0x0820d3a8  bl #0x81cb184
 *   0x0820d3ac  strh.w r0, [r6, #0x400]
 *   0x0820d3b0  mov r0, r6
 *   0x0820d3b2  bl #0x822b1f4
 *   0x0820d3b6  mov r0, r6
 *   0x0820d3b8  bl #0x820e486
 *   0x0820d3bc  movs r0, #0
 *   0x0820d3be  b #0x820cdde
 *   0x0820d3c0  ldr r0, [pc, #0xcc]
 *   0x0820d3c2  bl #0x820e4b2
 *   0x0820d3c6  ldr r1, [pc, #0xc8]
 *   0x0820d3c8  mov r2, r0
 *   0x0820d3ca  mov r0, r4
 *   0x0820d3cc  bl #0x820e4ae
 *   0x0820d3d0  cmp r0, #0
 *   0x0820d3d2  bne #0x820d494
 *   0x0820d3d4  bl #0x8217706
 *   0x0820d3d8  b #0x820d396
 *   0x0820d494  ldr r0, [pc, #0x274]
 *   0x0820d496  bl #0x820e4b2
 *   0x0820d49a  ldr r1, [pc, #0x270]
 *   0x0820d49c  mov r2, r0
 *   0x0820d49e  mov r0, r4
 *   0x0820d4a0  bl #0x820e4ae
 *   0x0820d4a4  cbnz r0, #0x820d4aa
 *   0x0820d4a6  movs r0, #1
 *   0x0820d4a8  b #0x820d3d4
 *   0x0820d4aa  ldr r0, [pc, #0x264]
 *   0x0820d4ac  bl #0x820e4b2
 *   0x0820d4b0  ldr r1, [pc, #0x25c]
 *   0x0820d4b2  mov r2, r0
 *   0x0820d4b4  mov r0, r4
 *   0x0820d4b6  bl #0x820e4ae
 *   0x0820d4ba  mov r8, r0
 *   0x0820d4bc  cbnz r0, #0x820d4ce
 *   0x0820d4be  bl #0x82194d4
 *   0x0820d4c2  ldr r1, [pc, #0x250]
 *   0x0820d4c4  ldr r0, [pc, #0x250]
 *   0x0820d4c6  mov r2, r8
 *   0x0820d4c8  bl #0x8309260
 *   0x0820d4cc  b #0x820d396
 *   0x0820d4ce  ldr r0, [pc, #0x24c]
 *   0x0820d4d0  bl #0x820e4b2
 *   0x0820d4d4  ldr r1, [pc, #0x244]
 *   0x0820d4d6  mov r2, r0
 *   0x0820d4d8  mov r0, r4
 *   0x0820d4da  bl #0x820e4ae
 *   0x0820d4de  cbnz r0, #0x820d4e6
 *   0x0820d4e0  bl #0x82163d0
 *   0x0820d4e4  b #0x820d396
 *   0x0820d4e6  ldr r0, [pc, #0x238]
 *   0x0820d4e8  bl #0x820e4b2
 *   0x0820d4ec  ldr r1, [pc, #0x230]
 *   0x0820d4ee  mov r2, r0
 *   0x0820d4f0  mov r0, r4
 *   0x0820d4f2  bl #0x820e4ae
 *   0x0820d4f6  mov r1, r0
 *   0x0820d4f8  cbnz r0, #0x820d50a
 *   0x0820d4fa  movs r2, #0xa
 *   0x0820d4fc  add.w r0, r5, #0x17
 *   0x0820d500  bl #0x8306788
 *   0x0820d504  bl #0x82194d8
 *   0x0820d508  b #0x820d396
 *   0x0820d50a  ldr r0, [pc, #0x218]
 *   0x0820d50c  bl #0x820e4b2
 *   0x0820d510  ldr r1, [pc, #0x210]
 *   0x0820d512  mov r2, r0
 *   0x0820d514  mov r0, r4
 *   0x0820d516  bl #0x820e4ae
 *   0x0820d51a  cbnz r0, #0x820d52e
 *   0x0820d51c  bl #0x8218d7c
 *   0x0820d520  ldr r1, [pc, #0x204]
 *   0x0820d522  mov r3, r0
 *   0x0820d524  movs r2, #1
 *   0x0820d526  ldr r0, [pc, #0x1f0]
 *   0x0820d528  bl #0x8309260
 *   0x0820d52c  b #0x820d396
 *   0x0820d52e  ldr r0, [pc, #0x1fc]
 *   0x0820d530  bl #0x820e4b2
 *   0x0820d534  ldr r1, [pc, #0x1f4]
 *   0x0820d536  mov r2, r0
 *   0x0820d538  mov r0, r4
 *   0x0820d53a  bl #0x820e4ae
 *   0x0820d53e  mov r1, r0
 *   0x0820d540  cbnz r0, #0x820d552
 *   0x0820d542  movs r2, #0xa
 *   0x0820d544  add.w r0, r5, #0x1a
 *   0x0820d548  bl #0x8306788
 *   0x0820d54c  bl #0x8219a4c
 *   0x0820d550  b #0x820d396
 *   0x0820d552  ldr r0, [pc, #0x1dc]
 *   0x0820d554  bl #0x820e4b2
 *   0x0820d558  ldr r1, [pc, #0x1d4]
 *   0x0820d55a  mov r2, r0
 *   0x0820d55c  mov r0, r4
 *   0x0820d55e  bl #0x820e4ae
 *   0x0820d562  cbnz r0, #0x820d56e
 *   0x0820d564  movw r1, #0xffff
 *   0x0820d568  bl #0x82163cc
 *   0x0820d56c  b #0x820d396
 *   0x0820d56e  ldr r0, [pc, #0x1c4]
 *   0x0820d570  bl #0x820e4b2
 *   0x0820d574  ldr r1, [pc, #0x1bc]
 *   0x0820d576  mov r2, r0
 *   0x0820d578  mov r0, r4
 *   0x0820d57a  bl #0x820e4ae
 *   0x0820d57e  cbnz r0, #0x820d58e
 *   0x0820d580  cbz r7, #0x820d58e
 *   0x0820d582  ldr r0, [r7, #0x68]
 *   0x0820d584  movs r2, #0
 *   0x0820d586  movs r1, #0xd
 *   0x0820d588  bl #0x8292f94
 *   0x0820d58c  b #0x820d396
 *   0x0820d58e  ldr r0, [pc, #0x1a8]
 *   0x0820d590  bl #0x820e4b2
 *   0x0820d594  ldr r1, [pc, #0x1a0]
 *   0x0820d596  mov r2, r0
 *   0x0820d598  mov r0, r4
 *   0x0820d59a  bl #0x820e4ae
 *   0x0820d59e  cbnz r0, #0x820d5ac
 *   0x0820d5a0  cbz r7, #0x820d5ac
 *   0x0820d5a2  ldr r0, [r7, #0x68]
 *   0x0820d5a4  movs r1, #0xa
 *   0x0820d5a6  bl #0x82931a0
 *   0x0820d5aa  b #0x820d396
 *   0x0820d5ac  ldr r0, [pc, #0x18c]
 *   0x0820d5ae  bl #0x820e4b2
 *   0x0820d5b2  ldr r1, [pc, #0x188]
 *   0x0820d5b4  mov r2, r0
 *   0x0820d5b6  mov r0, r4
 *   0x0820d5b8  bl #0x820e4ae
 *   0x0820d5bc  cbnz r0, #0x820d5e6
 *   0x0820d5be  movs r0, #1
 *   0x0820d5c0  bl #0x8219828
 *   0x0820d5c4  cbz r0, #0x820d5e0
 *   0x0820d5c6  ldrb r3, [r0]
 *   0x0820d5c8  cbz r3, #0x820d5e0
 *   0x0820d5ca  adds r1, r0, #1
 *   0x0820d5cc  movs r0, #2
 *   0x0820d5ce  bl #0x82186b8
 *   0x0820d5d2  cmp r0, #0
 *   0x0820d5d4  beq.w #0x820d396
 *   0x0820d5d8  ldr r0, [r0, #0x60]
 *   0x0820d5da  bl #0x828db40
 *   0x0820d5de  b #0x820d396
 *   0x0820d5e0  movs r1, #0
 *   0x0820d5e2  movs r0, #0xf
 *   0x0820d5e4  b #0x820d5ce
 *   0x0820d5e6  ldr r0, [pc, #0x158]
 *   0x0820d5e8  bl #0x820e4b2
 *   0x0820d5ec  ldr r1, [pc, #0x150]
 *   0x0820d5ee  mov r2, r0
 *   0x0820d5f0  mov r0, r4
 *   0x0820d5f2  bl #0x820e4ae
 *   0x0820d5f6  cbnz r0, #0x820d62a
 *   0x0820d5f8  movs r0, #1
 *   0x0820d5fa  bl #0x8219828
 *   0x0820d5fe  mov r4, r0
 *   0x0820d600  bl #0x82186b0
 *   0x0820d604  ldr r0, [r0, #4]
 *   0x0820d606  cbnz r0, #0x820d61c
 *   0x0820d608  cbz r4, #0x820d624
 *   0x0820d60a  ldrb r3, [r4]
 *   0x0820d60c  cbz r3, #0x820d624
 *   0x0820d60e  adds r1, r4, #1
 *   0x0820d610  movs r0, #2
 *   0x0820d612  bl #0x82186b8
 *   0x0820d616  cmp r0, #0
 *   0x0820d618  beq.w #0x820d396
 *   0x0820d61c  ldr r0, [r0, #0x60]
 *   0x0820d61e  bl #0x828dbe8
 *   0x0820d622  b #0x820d396
 *   0x0820d624  movs r1, #0
 *   0x0820d626  movs r0, #0xf
 *   0x0820d628  b #0x820d612
 *   0x0820d62a  ldr r0, [pc, #0x118]
 *   0x0820d62c  bl #0x820e4b2
 *   0x0820d630  ldr r1, [pc, #0x110]
 *   0x0820d632  mov r2, r0
 *   0x0820d634  mov r0, r4
 *   0x0820d636  bl #0x820e4ae
 *   0x0820d63a  cbnz r0, #0x820d68c
 *   0x0820d63c  bl #0x8219dd4
 *   0x0820d640  mov r5, r0
 *   0x0820d642  mov.w r0, #0x408
 *   0x0820d646  bl #0x820e492
 *   0x0820d64a  mov r4, r0
 *   0x0820d64c  cbz r0, #0x820d676
 *   0x0820d64e  ldr r2, [pc, #0xf8]
 *   0x0820d650  mov r3, r5
 *   0x0820d652  mov.w r1, #0x400
 *   0x0820d656  bl #0x83062e0
 *   0x0820d65a  mov r0, r4
 *   0x0820d65c  bl #0x81cb184
 *   0x0820d660  movs r3, #0x40
 *   0x0820d662  strh.w r0, [r4, #0x400]
 *   0x0820d666  str.w r3, [r4, #0x404]
 *   0x0820d66a  mov r0, r4
 *   0x0820d66c  bl #0x822b1f4
 *   0x0820d670  mov r0, r4
 *   0x0820d672  bl #0x820e486
 *   0x0820d676  ldr r3, [pc, #0xd4]
 *   0x0820d678  str r3, [sp]
 *   0x0820d67a  ldr r1, [pc, #0xd4]
 *   0x0820d67c  ldr r0, [pc, #0x98]
 *   0x0820d67e  str r5, [sp, #4]
 *   0x0820d680  movs r3, #1
 *   0x0820d682  movw r2, #0x349
 *   0x0820d686  bl #0x8308db0
 *   0x0820d68a  b #0x820d396
 *   0x0820d68c  ldr r0, [pc, #0xc4]
 *   0x0820d68e  bl #0x820e4b2
 *   0x0820d692  ldr r1, [pc, #0xc0]
 *   0x0820d694  mov r2, r0
 *   0x0820d696  mov r0, r4
 *   0x0820d698  bl #0x820e4ae
 *   0x0820d69c  cbnz r0, #0x820d6d6
 *   0x0820d69e  add r0, sp, #0x1c
 *   0x0820d6a0  bl #0x8216b64
 *   0x0820d6a4  mov.w r0, #0x408
 *   0x0820d6a8  bl #0x820e492
 *   0x0820d6ac  ldrb.w r2, [sp, #0x1c]
 *   0x0820d6b0  mov r4, r0
 *   0x0820d6b2  add.w r1, sp, #0x1d
 *   0x0820d6b6  bl #0x820e4aa
 *   0x0820d6ba  ldrb.w r3, [sp, #0x1c]
 *   0x0820d6be  strh.w r3, [r4, #0x400]
 *   0x0820d6c2  movs r3, #0x40
 *   0x0820d6c4  str.w r3, [r4, #0x404]
 *   0x0820d6c8  mov r0, r4
 *   0x0820d6ca  bl #0x822b1f4
 *   0x0820d6ce  mov r0, r4
 *   0x0820d6d0  bl #0x820e486
 *   0x0820d6d4  b #0x820d396
 *   0x0820d6d6  ldr r0, [pc, #0x80]
 *   0x0820d6d8  bl #0x820e4b2
 *   0x0820d6dc  ldr r1, [pc, #0x78]
 *   0x0820d6de  mov r2, r0
 *   0x0820d6e0  mov r0, r4
 *   0x0820d6e2  bl #0x820e4ae
 *   0x0820d6e6  cbnz r0, #0x820d6f0
 *   0x0820d6e8  movs r0, #6
 *   0x0820d6ea  bl #0x821c848
 *   0x0820d6ee  b #0x820d396
 *   0x0820d6f0  ldr r0, [pc, #0x68]
 *   0x0820d6f2  bl #0x820e4b2
 *   0x0820d6f6  ldr r1, [pc, #0x64]
 *   0x0820d6f8  mov r2, r0
 *   0x0820d6fa  mov r0, r4
 *   0x0820d6fc  bl #0x820e4ae
 *   0x0820d700  cbnz r0, #0x820d760
 *   0x0820d702  movs r0, #1
 *   0x0820d704  bl #0x8215634
 *   0x0820d708  b #0x820d396
 *   0x0820d760  ldr r0, [pc, #0x298]
 *   0x0820d762  bl #0x820e4b2
 *   0x0820d766  ldr r1, [pc, #0x294]
 *   0x0820d768  mov r2, r0
 *   0x0820d76a  mov r0, r4
 *   0x0820d76c  bl #0x820e4ae
 *   0x0820d770  cmp r0, #0
 *   0x0820d772  beq #0x820d704
 *   0x0820d774  ldr r0, [pc, #0x288]
 *   0x0820d776  bl #0x820e4b2
 *   0x0820d77a  ldr r1, [pc, #0x284]
 *   0x0820d77c  mov r2, r0
 *   0x0820d77e  mov r0, r4
 *   0x0820d780  bl #0x820e4ae
 *   0x0820d784  cbnz r0, #0x820d7c2
 *   0x0820d786  cmp r7, #0
 *   0x0820d788  beq.w #0x820d396
 *   0x0820d78c  ldr r0, [r7, #0x60]
 *   0x0820d78e  cbz r0, #0x820d7be
 *   0x0820d790  bl #0x828dad4
 *   0x0820d794  mov r4, r0
 *   0x0820d796  ldr r0, [r7, #0x78]
 *   0x0820d798  cbz r0, #0x820d7aa
 *   0x0820d79a  bl #0x8293a88
 *   0x0820d79e  mov r4, r0
 *   0x0820d7a0  cbnz r0, #0x820d7aa
 *   0x0820d7a2  ldr r0, [r7, #0x68]
 *   0x0820d7a4  cbz r0, #0x820d7aa
 *   0x0820d7a6  bl #0x8291c2c
 *   0x0820d7aa  str r4, [sp, #4]
 *   0x0820d7ac  ldr r3, [r7, #0x68]
 *   0x0820d7ae  str r3, [sp]
 *   0x0820d7b0  ldr r3, [r7, #0x78]
 *   0x0820d7b2  ldr r1, [pc, #0x250]
 *   0x0820d7b4  ldr r0, [pc, #0x250]
 *   0x0820d7b6  movs r2, #3
 *   0x0820d7b8  bl #0x8309260
 *   0x0820d7bc  b #0x820d396
 *   0x0820d7be  ldr r4, [pc, #0x24c]
 *   0x0820d7c0  b #0x820d796
 *   0x0820d7c2  ldr r0, [pc, #0x24c]
 *   0x0820d7c4  bl #0x820e4b2
 *   0x0820d7c8  ldr r1, [pc, #0x244]
 *   0x0820d7ca  mov r2, r0
 *   0x0820d7cc  mov r0, r4
 *   0x0820d7ce  bl #0x820e4ae
 *   0x0820d7d2  cbnz r0, #0x820d7e4
 *   0x0820d7d4  mov.w r3, #0x100
 *   0x0820d7d8  add r0, sp, #0x1c
 *   0x0820d7da  strh.w r3, [sp, #0x1c]
 *   0x0820d7de  bl #0x8291764
 *   0x0820d7e2  b #0x820d396
 *   0x0820d7e4  ldr r0, [pc, #0x22c]
 *   0x0820d7e6  bl #0x820e4b2
 *   0x0820d7ea  ldr r1, [pc, #0x228]
 *   0x0820d7ec  mov r2, r0
 *   0x0820d7ee  mov r0, r4
 *   0x0820d7f0  bl #0x820e4ae
 *   0x0820d7f4  cbnz r0, #0x820d806
 *   0x0820d7f6  ldr r1, [pc, #0x220]
 *   0x0820d7f8  mov.w r2, #0x220
 *   0x0820d7fc  add.w r0, r1, #0x41
 *   0x0820d800  bl #0x8267e20
 *   0x0820d804  b #0x820d396
 *   0x0820d806  ldr r0, [pc, #0x214]
 *   0x0820d808  bl #0x820e4b2
 *   0x0820d80c  ldr r1, [pc, #0x20c]
 *   0x0820d80e  mov r2, r0
 *   0x0820d810  mov r0, r4
 *   0x0820d812  bl #0x820e4ae
 *   0x0820d816  cbnz r0, #0x820d81e
 *   0x0820d818  ldr r3, [pc, #0x204]
 *   0x0820d81a  movs r2, #1
 *   0x0820d81c  b #0x820d834
 *   0x0820d81e  ldr r0, [pc, #0x204]
 *   0x0820d820  bl #0x820e4b2
 *   0x0820d824  ldr r1, [pc, #0x1fc]
 *   0x0820d826  mov r2, r0
 *   0x0820d828  mov r0, r4
 *   0x0820d82a  bl #0x820e4ae
 *   0x0820d82e  cbnz r0, #0x820d838
 *   0x0820d830  ldr r3, [pc, #0x1ec]
 *   0x0820d832  movs r2, #2
 *   0x0820d834  strb r2, [r3]
 *   0x0820d836  b #0x820d396
 *   0x0820d838  ldr r0, [pc, #0x1ec]
 *   0x0820d83a  bl #0x820e4b2
 *   0x0820d83e  ldr r1, [pc, #0x1e8]
 *   0x0820d840  mov r2, r0
 *   0x0820d842  mov r0, r4
 *   0x0820d844  bl #0x820e4ae
 *   0x0820d848  cbnz r0, #0x820d85c
 *   0x0820d84a  add.w r0, r5, #0x13
 *   0x0820d84e  bl #0x8305484
 *   0x0820d852  add r1, sp, #0x1c
 *   0x0820d854  strb.w r0, [sp, #0x1c]
 *   0x0820d858  ldr r0, [pc, #0x1d0]
 *   0x0820d85a  b #0x820d248
 *   0x0820d85c  ldr r0, [pc, #0x1d0]
 *   0x0820d85e  bl #0x820e4b2
 *   0x0820d862  ldr r1, [pc, #0x1cc]
 *   0x0820d864  mov r2, r0
 *   0x0820d866  mov r0, r4
 *   0x0820d868  bl #0x820e4ae
 *   0x0820d86c  cbnz r0, #0x820d874
 *   0x0820d86e  bl #0x8283290
 *   0x0820d872  b #0x820d396
 *   0x0820d874  ldr r0, [pc, #0x1bc]
 *   0x0820d876  bl #0x820e4b2
 *   0x0820d87a  ldr r1, [pc, #0x1b8]
 *   0x0820d87c  mov r2, r0
 *   0x0820d87e  mov r0, r4
 *   0x0820d880  bl #0x820e4ae
 *   0x0820d884  cbnz r0, #0x820d890
 *   0x0820d886  strb.w r0, [sp, #0x1c]
 *   0x0820d88a  ldr r0, [pc, #0x1ac]
 *   0x0820d88c  add r1, sp, #0x1c
 *   0x0820d88e  b #0x820d248
 *   0x0820d890  ldr r0, [pc, #0x1a8]
 *   0x0820d892  bl #0x820e4b2
 *   0x0820d896  ldr r1, [pc, #0x1a4]
 *   0x0820d898  mov r2, r0
 *   0x0820d89a  mov r0, r4
 *   0x0820d89c  bl #0x820e4ae
 *   0x0820d8a0  cbnz r0, #0x820d8aa
 *   0x0820d8a2  movs r3, #1
 *   0x0820d8a4  strb.w r3, [sp, #0x1c]
 *   0x0820d8a8  b #0x820d88a
 *   0x0820d8aa  ldr r0, [pc, #0x194]
 *   0x0820d8ac  bl #0x820e4b2
 *   0x0820d8b0  ldr r1, [pc, #0x18c]
 *   0x0820d8b2  mov r2, r0
 *   0x0820d8b4  mov r0, r4
 *   0x0820d8b6  bl #0x820e4ae
 *   0x0820d8ba  cbnz r0, #0x820d8c6
 *   0x0820d8bc  strb.w r0, [sp, #0x1c]
 *   0x0820d8c0  ldr r0, [pc, #0x180]
 *   0x0820d8c2  add r1, sp, #0x1c
 *   0x0820d8c4  b #0x820d248
 *   0x0820d8c6  ldr r0, [pc, #0x180]
 *   0x0820d8c8  bl #0x820e4b2
 *   0x0820d8cc  ldr r1, [pc, #0x178]
 *   0x0820d8ce  mov r2, r0
 *   0x0820d8d0  mov r0, r4
 *   0x0820d8d2  bl #0x820e4ae
 *   0x0820d8d6  cbnz r0, #0x820d8e0
 *   0x0820d8d8  movs r3, #1
 *   0x0820d8da  strb.w r3, [sp, #0x1c]
 *   0x0820d8de  b #0x820d8c0
 *   0x0820d8e0  ldr r0, [pc, #0x168]
 *   0x0820d8e2  bl #0x820e4b2
 *   0x0820d8e6  ldr r1, [pc, #0x164]
 *   0x0820d8e8  mov r2, r0
 *   0x0820d8ea  mov r0, r4
 *   0x0820d8ec  bl #0x820e4ae
 *   0x0820d8f0  cbnz r0, #0x820d924
 *   0x0820d8f2  movs r3, #0x1c
 *   0x0820d8f4  strh.w r3, [sp, #0x16]
 *   0x0820d8f8  ldr r3, [pc, #0x154]
 *   0x0820d8fa  str r0, [sp, #0x10]
 *   0x0820d8fc  add r2, sp, #0x1c
 *   0x0820d8fe  strh.w r0, [sp, #0x14]
 *   0x0820d902  add.w r7, r3, #0x18
 *   0x0820d906  mov r5, r2
 *   0x0820d908  ldr r0, [r3]
 *   0x0820d90a  ldr r1, [r3, #4]
 *   0x0820d90c  mov r4, r2
 *   0x0820d90e  stm r4!, {r0, r1}
 *   0x0820d910  adds r3, #8
 *   0x0820d912  cmp r3, r7
 *   0x0820d914  mov r2, r4
 *   0x0820d916  bne #0x820d908
 *   0x0820d918  ldr r0, [r3]
 *   0x0820d91a  str r0, [r4]
 *   0x0820d91c  add r1, sp, #0x10
 *   0x0820d91e  ldr r0, [pc, #0x134]
 *   0x0820d920  str r5, [sp, #0x18]
 *   0x0820d922  b #0x820d248
 *   0x0820d924  ldr r0, [pc, #0x130]
 *   0x0820d926  bl #0x820e4b2
 *   0x0820d92a  ldr r1, [pc, #0x12c]
 *   0x0820d92c  mov r2, r0
 *   0x0820d92e  mov r0, r4
 *   0x0820d930  bl #0x820e4ae
 *   0x0820d934  cbnz r0, #0x820d93c
 *   0x0820d936  ldr r0, [pc, #0x124]
 *   0x0820d938  movs r1, #0
 *   0x0820d93a  b #0x820d248
 *   0x0820d93c  ldr r0, [pc, #0x120]
 *   0x0820d93e  bl #0x820e4b2
 *   0x0820d942  ldr r1, [pc, #0x11c]
 *   0x0820d944  mov r2, r0
 *   0x0820d946  mov r0, r4
 *   0x0820d948  bl #0x820e4ae
 *   0x0820d94c  mov r1, r0
 *   0x0820d94e  cbnz r0, #0x820d96c
 *   0x0820d950  ldrb r4, [r5, #0x11]
 *   0x0820d952  subs r4, #0x30
 *   0x0820d954  strd r0, r0, [sp, #0x1c]
 *   0x0820d958  uxtb r4, r4
 *   0x0820d95a  movs r2, #8
 *   0x0820d95c  add r0, sp, #0x1c
 *   0x0820d95e  bl #0x820e48e
 *   0x0820d962  ldr r0, [pc, #0x100]
 *   0x0820d964  strb.w r4, [sp, #0x20]
 *   0x0820d968  add r1, sp, #0x1c
 *   0x0820d96a  b #0x820d248
 *   0x0820d96c  ldr r0, [pc, #0xf8]
 *   0x0820d96e  bl #0x820e4b2
 *   0x0820d972  ldr r1, [pc, #0xf4]
 *   0x0820d974  mov r2, r0
 *   0x0820d976  mov r0, r4
 *   0x0820d978  bl #0x820e4ae
 *   0x0820d97c  cbnz r0, #0x820d998
 *   0x0820d97e  movs r3, #5
 *   0x0820d980  strh.w r0, [sp, #0x21]
 *   0x0820d984  strb.w r0, [sp, #0x23]
 *   0x0820d988  str r0, [sp, #0x1c]
 *   0x0820d98a  strb.w r0, [sp, #0x20]
 *   0x0820d98e  str r0, [sp, #0x24]
 *   0x0820d990  str r3, [sp, #0x28]
 *   0x0820d992  ldr r0, [pc, #0xd8]
 *   0x0820d994  add r1, sp, #0x1c
 *   0x0820d996  b #0x820d248
 *   0x0820d998  ldr r0, [pc, #0xd4]
 *   0x0820d99a  bl #0x820e4b2
 *   0x0820d99e  ldr r1, [pc, #0xd0]
 *   0x0820d9a0  mov r2, r0
 *   0x0820d9a2  mov r0, r4
 *   0x0820d9a4  bl #0x820e4ae
 *   0x0820d9a8  mov r1, r0
 *   0x0820d9aa  cbnz r0, #0x820d9b2
 *   0x0820d9ac  bl #0x8211064
 *   0x0820d9b0  b #0x820d396
 *   0x0820d9b2  ldr r0, [pc, #0xc0]
 *   0x0820d9b4  bl #0x820e4b2
 *   0x0820d9b8  ldr r1, [pc, #0xb8]
 *   0x0820d9ba  mov r2, r0
 *   0x0820d9bc  mov r0, r4
 *   0x0820d9be  bl #0x820e4ae
 *   0x0820d9c2  mov r1, r0
 *   0x0820d9c4  cbnz r0, #0x820d9ca
 *   0x0820d9c6  movs r0, #1
 *   0x0820d9c8  b #0x820d9ac
 *   0x0820d9ca  ldr r0, [pc, #0xac]
 *   0x0820d9cc  bl #0x820e4b2
 *   0x0820d9d0  ldr r1, [pc, #0xa4]
 *   0x0820d9d2  mov r2, r0
 *   0x0820d9d4  mov r0, r4
 *   0x0820d9d6  bl #0x820e4ae
 *   0x0820d9da  cbnz r0, #0x820d9e0
 *   0x0820d9dc  movs r1, #1
 *   0x0820d9de  b #0x820d9ac
 *   0x0820d9e0  ldr r0, [pc, #0x98]
 *   0x0820d9e2  bl #0x820e4b2
 *   0x0820d9e6  ldr r1, [pc, #0x94]
 *   0x0820d9e8  mov r2, r0
 *   0x0820d9ea  mov r0, r4
 *   0x0820d9ec  bl #0x820e4ae
 *   0x0820d9f0  cmp r0, #0
 *   0x0820d9f2  bne #0x820da80
 *   0x0820d9f4  movs r1, #1
 *   0x0820d9f6  mov r0, r1
 *   0x0820d9f8  b #0x820d9ac
 *   0x0820da80  ldr r0, [pc, #0x22c]
 *   0x0820da82  bl #0x820e4b2
 *   0x0820da86  ldr r1, [pc, #0x228]
 *   0x0820da88  mov r2, r0
 *   0x0820da8a  mov r0, r4
 *   0x0820da8c  bl #0x820e4ae
 *   0x0820da90  cbnz r0, #0x820da96
 *   0x0820da92  ldr r3, [pc, #0x220]
 *   0x0820da94  b #0x820d81a
 *   0x0820da96  ldr r0, [pc, #0x220]
 *   0x0820da98  bl #0x820e4b2
 *   0x0820da9c  ldr r1, [pc, #0x218]
 *   0x0820da9e  mov r2, r0
 *   0x0820daa0  mov r0, r4
 *   0x0820daa2  bl #0x820e4ae
 *   0x0820daa6  cbnz r0, #0x820dae4
 *   0x0820daa8  bl #0x8212e1c
 *   0x0820daac  str r0, [sp, #0xc]
 *   0x0820daae  mov.w r0, #0x408
 *   0x0820dab2  bl #0x820e492
 *   0x0820dab6  ldr r3, [sp, #0xc]
 *   0x0820dab8  ldr r1, [pc, #0x200]
 *   0x0820daba  mov r4, r0
 *   0x0820dabc  movs r2, #1
 *   0x0820dabe  ldr r0, [pc, #0x200]
 *   0x0820dac0  bl #0x8309260
 *   0x0820dac4  cmp r4, #0
 *   0x0820dac6  beq.w #0x820d396
 *   0x0820daca  ldr r3, [sp, #0xc]
 *   0x0820dacc  ldr r2, [pc, #0x1f4]
 *   0x0820dace  mov.w r1, #0x400
 *   0x0820dad2  mov r0, r4
 *   0x0820dad4  bl #0x83062e0
 *   0x0820dad8  mov r0, r4
 *   0x0820dada  bl #0x820e4b2
 *   0x0820dade  strh.w r0, [r4, #0x400]
 *   0x0820dae2  b #0x820d6c2
 *   0x0820dae4  ldr r0, [pc, #0x1e0]
 *   0x0820dae6  bl #0x820e4b2
 *   0x0820daea  ldr r1, [pc, #0x1dc]
 *   0x0820daec  mov r2, r0
 *   0x0820daee  mov r0, r4
 *   0x0820daf0  bl #0x820e4ae
 *   0x0820daf4  cbnz r0, #0x820dafe
 *   0x0820daf6  movs r0, #1
 *   0x0820daf8  bl #0x828b2e4
 *   0x0820dafc  b #0x820d396
 *   0x0820dafe  ldr r0, [pc, #0x1cc]
 *   0x0820db00  bl #0x820e4b2
 *   0x0820db04  ldr r1, [pc, #0x1c4]
 *   0x0820db06  mov r2, r0
 *   0x0820db08  mov r0, r4
 *   0x0820db0a  bl #0x820e4ae
 *   0x0820db0e  cmp r0, #0
 *   0x0820db10  beq #0x820daf8
 *   0x0820db12  ldr r0, [pc, #0x1bc]
 *   0x0820db14  bl #0x820e4b2
 *   0x0820db18  ldr r1, [pc, #0x1b4]
 *   0x0820db1a  mov r2, r0
 *   0x0820db1c  mov r0, r4
 *   0x0820db1e  bl #0x820e4ae
 *   0x0820db22  mov r1, r0
 *   0x0820db24  cbnz r0, #0x820db50
 *   0x0820db26  movs r2, #0x10
 *   0x0820db28  add r0, sp, #0x1c
 *   0x0820db2a  bl #0x82665c0
 *   0x0820db2e  ldr r2, [pc, #0x1a4]
 *   0x0820db30  ldr r0, [r2]
 *   0x0820db32  ldrb r2, [r2, #4]
 *   0x0820db34  strb.w r2, [sp, #0x14]
 *   0x0820db38  movs r2, #0x32
 *   0x0820db3a  add r3, sp, #0x10
 *   0x0820db3c  str r0, [sp, #0x10]
 *   0x0820db3e  strb.w r2, [sp, #0x1c]
 *   0x0820db42  add r0, sp, #0x1c
 *   0x0820db44  movs r2, #5
 *   0x0820db46  str r2, [sp, #0x24]
 *   0x0820db48  str r3, [sp, #0x2c]
 *   0x0820db4a  bl #0x820c974
 *   0x0820db4e  b #0x820d396
 *   0x0820db50  ldr r0, [pc, #0x184]
 *   0x0820db52  bl #0x820e4b2
 *   0x0820db56  ldr r1, [pc, #0x180]
 *   0x0820db58  mov r2, r0
 *   0x0820db5a  mov r0, r4
 *   0x0820db5c  bl #0x820e4ae
 *   0x0820db60  mov r7, r0
 *   0x0820db62  cbnz r0, #0x820dba2
 *   0x0820db64  bl #0x820cbe8
 *   0x0820db68  ldr r0, [pc, #0x170]
 *   0x0820db6a  bl #0x820e4b2
 *   0x0820db6e  ldrb r2, [r4, r0]
 *   0x0820db70  adds r1, r4, r0
 *   0x0820db72  subs r2, #0x30
 *   0x0820db74  adds r1, #1
 *   0x0820db76  uxtb r3, r2
 *   0x0820db78  cmp r3, #9
 *   0x0820db7a  bls #0x820db8e
 *   0x0820db7c  ldr r3, [pc, #0x160]
 *   0x0820db7e  str r7, [r3]
 *   0x0820db80  ldr r3, [pc, #0x160]
 *   0x0820db82  movs r2, #1
 *   0x0820db84  movs r0, #0
 *   0x0820db86  strb r2, [r3]
 *   0x0820db88  bl #0x820cc20
 *   0x0820db8c  b #0x820d396
 *   0x0820db8e  add.w r0, r7, r7, lsl #2
 *   0x0820db92  add.w r3, r3, r0, lsl #1
 *   0x0820db96  uxth r7, r3
 *   0x0820db98  ldrb r3, [r1], #1
 *   0x0820db9c  subs r3, #0x30
 *   0x0820db9e  uxtb r3, r3
 *   0x0820dba0  b #0x820db78
 *   0x0820dba2  ldr r0, [pc, #0x144]
 *   0x0820dba4  bl #0x820e4b2
 *   0x0820dba8  ldr r1, [pc, #0x13c]
 *   0x0820dbaa  mov r2, r0
 *   0x0820dbac  mov r0, r4
 *   0x0820dbae  bl #0x820e4ae
 *   0x0820dbb2  cbnz r0, #0x820dbc2
 *   0x0820dbb4  bl #0x828b074
 *   0x0820dbb8  movs r0, #1
 *   0x0820dbba  bl #0x828d230
 *   0x0820dbbe  b.w #0x820d396
 *   0x0820dbc2  ldr r0, [pc, #0x128]
 *   0x0820dbc4  bl #0x820e4b2
 *   0x0820dbc8  ldr r1, [pc, #0x120]
 *   0x0820dbca  mov r2, r0
 *   0x0820dbcc  mov r0, r4
 *   0x0820dbce  bl #0x820e4ae
 *   0x0820dbd2  mov r7, r0
 *   0x0820dbd4  cbnz r0, #0x820dbe0
 *   0x0820dbd6  movs r0, #1
 *   0x0820dbd8  bl #0x828b074
 *   0x0820dbdc  mov r0, r7
 *   0x0820dbde  b #0x820dbba
 *   0x0820dbe0  ldr r0, [pc, #0x10c]
 *   0x0820dbe2  bl #0x820e4b2
 *   0x0820dbe6  ldr r1, [pc, #0x108]
 *   0x0820dbe8  mov r2, r0
 *   0x0820dbea  mov r0, r4
 *   0x0820dbec  bl #0x820e4ae
 *   0x0820dbf0  cbnz r0, #0x820dbfa
 *   0x0820dbf2  bl #0x821477c
 *   0x0820dbf6  b.w #0x820d396
 *   0x0820dbfa  ldr r0, [pc, #0xf8]
 *   0x0820dbfc  bl #0x820e4b2
 *   0x0820dc00  ldr r1, [pc, #0xf0]
 *   0x0820dc02  mov r2, r0
 *   0x0820dc04  mov r0, r4
 *   0x0820dc06  bl #0x820e4ae
 *   0x0820dc0a  mov r1, r0
 *   0x0820dc0c  cbnz r0, #0x820dc22
 *   0x0820dc0e  movs r2, #0xa
 *   0x0820dc10  add.w r0, r5, #0x1d
 *   0x0820dc14  bl #0x8306788
 *   0x0820dc18  add r1, sp, #0x1c
 *   0x0820dc1a  str r0, [sp, #0x1c]
 *   0x0820dc1c  ldr r0, [pc, #0xd8]
 *   0x0820dc1e  b.w #0x820d248
 *   0x0820dc22  ldr r0, [pc, #0xd8]
 *   0x0820dc24  bl #0x820e4b2
 *   0x0820dc28  ldr r1, [pc, #0xd0]
 *   0x0820dc2a  mov r2, r0
 *   0x0820dc2c  mov r0, r4
 *   0x0820dc2e  bl #0x820e4ae
 *   0x0820dc32  mov r1, r0
 *   0x0820dc34  cbnz r0, #0x820dc48
 *   0x0820dc36  movs r2, #0xa
 *   0x0820dc38  add.w r0, r5, #0x19
 *   0x0820dc3c  bl #0x8306788
 *   0x0820dc40  bl #0x828dcac
 *   0x0820dc44  b.w #0x820d396
 *   0x0820dc48  ldr r0, [pc, #0xb4]
 *   0x0820dc4a  bl #0x820e4b2
 *   0x0820dc4e  ldr r1, [pc, #0xb0]
 *   0x0820dc50  mov r2, r0
 *   0x0820dc52  mov r0, r4
 *   0x0820dc54  bl #0x820e4ae
 *   0x0820dc58  mov r7, r0
 *   0x0820dc5a  cbnz r0, #0x820dc74
 *   0x0820dc5c  mov r1, r0
 *   0x0820dc5e  movs r2, #0xa
 *   0x0820dc60  add.w r0, r5, #0x17
 *   0x0820dc64  bl #0x8306788
 *   0x0820dc68  uxtb r1, r0
 *   0x0820dc6a  mov r0, r7
 *   0x0820dc6c  bl #0x820e268
 *   0x0820dc70  b.w #0x820d396
 *   0x0820dc74  ldr r0, [pc, #0x8c]
 *   0x0820dc76  bl #0x820e4b2
 *   0x0820dc7a  ldr r1, [pc, #0x88]
 *   0x0820dc7c  mov r2, r0
 *   0x0820dc7e  mov r0, r4
 *   0x0820dc80  bl #0x820e4ae
 *   0x0820dc84  mov r1, r0
 *   0x0820dc86  cmp r0, #0
 *   0x0820dc88  bne.w #0x820d396
 *   0x0820dc8c  movs r2, #0xa
 *   0x0820dc8e  add.w r0, r5, #0x17
 *   0x0820dc92  bl #0x8306788
 *   0x0820dc96  add r1, sp, #0x1c
 *   0x0820dc98  strb.w r0, [sp, #0x1c]
 *   0x0820dc9c  ldr r0, [pc, #0x68]
 *   0x0820dc9e  bl #0x820cb74
 *   0x0820dca2  ldr r0, [pc, #0x68]
 *   0x0820dca4  add r1, sp, #0x1c
 *   0x0820dca6  b.w #0x820d248
 *   0x0820dcaa  movs r3, #0x80
 *   0x0820dcac  b.w #0x820d3a2
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081cb184(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820c974(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820cb74(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820cbe8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820cc20(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820e268(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820e486(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820e48e(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820e492(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820e4aa(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820e4ae(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820e4b2(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08211064(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08212b4c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08212b9c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08212e1c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0821477c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08215634(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082163cc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082163d0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08216b64(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082176e0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08217706(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082186b0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082186b8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08218d7c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082194d4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082194d8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08219828(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08219a4c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08219dd4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0821c848(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0822b1f4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082665c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08267e20(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08283290(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08288c94(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0828b074(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0828b2e4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0828d230(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0828dad4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0828db40(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0828dbe8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0828dcac(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08291764(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08291c2c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08292f94(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082931a0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08293a88(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08305484(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083062e0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08306388(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08306788(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08308db0(uint32_t, uint32_t, uint32_t, uint32_t);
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
uint32_t func_0820cdbc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0820cdbc;
L0820cdbc:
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
    r0 = 0x00000408u;
    r0 = ext_0820e492(r0, r1, r2, r3);
    r6 = r0;
    if (r0 != 0) goto L0820cde4;
L0820cdd0:
    r2 = r0;
    r1 = 0x06071623u;
    r0 = 0x08339484u;
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = 0xFFFFFFFFu;
L0820cdde:
    r4 = *(uint32_t *)(_frame + 988);
    r5 = *(uint32_t *)(_frame + 992);
    r6 = *(uint32_t *)(_frame + 996);
    r7 = *(uint32_t *)(_frame + 1000);
    r8 = *(uint32_t *)(_frame + 1004);
    r9 = *(uint32_t *)(_frame + 1008);
    r10 = *(uint32_t *)(_frame + 1012);
    r11 = *(uint32_t *)(_frame + 1016);
    return r0;
L0820cde4:
    r2 = 0x00000408u;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0820e48e(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 16));
    { int64_t _d = (int64_t)(r3) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000002u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0820dcaa;
L0820cdf6:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4));
    r1 = 0x08310878u;
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { uint64_t _s = (uint64_t)(r0) + (0x00000005u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000005u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r0 = ext_0820e4ae(r0, r1, r2, r3);
    r1 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0820dcaa;
L0820ce0a:
    r0 = 0x0000000Fu;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4));
    r0 = ext_082186b8(r0, r1, r2, r3);
    r4 = r5 + 0x0000000Cu;
    r3 = 0x083104CAu;
    r1 = 0x083108B9u;
    *(volatile uint32_t *)((_frame + 928)) = (uint32_t)r3;
    r2 = 0x00000144u;
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = r0;
    *(volatile uint32_t *)((_frame + 932)) = (uint32_t)r4;
    r0 = 0x08339484u;
    r0 = ext_08308db0(r0, r1, r2, r3);
    r0 = 0x083104E1u;
    r0 = ext_0820e4b2(r0, r1, r2, r3);
    r1 = 0x083104E1u;
    r2 = r0;
    r0 = r4;
    r0 = ext_0820e4ae(r0, r1, r2, r3);
    if (r0 != 0) goto L0820ce48;
L0820ce3e:
    r1 = 0x083104E7u;
    r0 = 0xF8120012u;
L0820ce42:
    r0 = ext_0820cb74(r0, r1, r2, r3);
    goto L0820ce68;
L0820ce48:
    r0 = 0x083104EFu;
    r0 = ext_0820e4b2(r0, r1, r2, r3);
    r1 = 0x083104EFu;
    r2 = r0;
    r0 = r4;
    r0 = ext_0820e4ae(r0, r1, r2, r3);
    if (r0 != 0) goto L0820ce86;
L0820ce5a:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 18));
    r0 = (uint32_t)(uintptr_t)(_frame + 928) + 0x0000001Cu;
    { int64_t _d = (int64_t)(r3) - (0x00000030u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000030u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    *(volatile uint8_t *)((_frame + 956)) = (uint8_t)r3;
    r0 = ext_08212b4c(r0, r1, r2, r3);
L0820ce68:
    r0 = 0x08310617u;
    r0 = ext_0820e4b2(r0, r1, r2, r3);
    r1 = 0x08310617u;
    r2 = r0;
    r0 = r4;
    r0 = ext_0820e4ae(r0, r1, r2, r3);
    r1 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0820cefe;
L0820ce7e:
    r0 = 0xF8120001u;
L0820ce80:
    r0 = ext_0820cb74(r0, r1, r2, r3);
    goto L0820d230;
L0820ce86:
    r0 = 0x083104F5u;
    r0 = ext_0820e4b2(r0, r1, r2, r3);
    r1 = 0x083104F5u;
    r2 = r0;
    r0 = r4;
    r0 = ext_0820e4ae(r0, r1, r2, r3);
    if (r0 != 0) goto L0820ce9e;
L0820ce98:
    r0 = ext_08212b9c(r0, r1, r2, r3);
    goto L0820ce68;
L0820ce9e:
    r0 = 0x083104F9u;
    r0 = ext_0820e4b2(r0, r1, r2, r3);
    r1 = 0x083104F9u;
    r2 = r0;
    r0 = r4;
    r0 = ext_0820e4ae(r0, r1, r2, r3);
    if (r0 != 0) goto L0820ced0;
L0820ceb0:
    r3 = 0x1423300Cu;
    r8 = 0x14232CDCu;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    r9 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 17));
    { uint64_t _s = (uint64_t)(r1) + (0x00000008u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r1) ^ _res) & ((0x00000008u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r8;
    r0 = ext_0820e4aa(r0, r1, r2, r3);
    r0 = 0xF8120011u;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + 6)) = (uint8_t)r9;
    r1 = r8;
    goto L0820ce42;
L0820ced0:
    r0 = 0x083104FEu;
    r0 = ext_0820e4b2(r0, r1, r2, r3);
    r1 = 0x083104FEu;
    r2 = r0;
    r0 = r4;
    r0 = ext_0820e4ae(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0820ce68;
L0820cee4:
    r3 = 0x1423300Cu;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    r0 = r4;
    r8 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 4));
    r0 = ext_081cb184(r0, r1, r2, r3);
    r1 = r4;
    r2 = r0 & 0xFFFFu;
    r0 = r8;
    r0 = ext_08288c94(r0, r1, r2, r3);
    goto L0820ce68;
L0820cefe:
    r0 = 0x08310506u;
    r0 = ext_0820e4b2(r0, r1, r2, r3);
    r1 = 0x08310506u;
    r2 = r0;
    r0 = r4;
    r0 = ext_0820e4ae(r0, r1, r2, r3);
    r1 = r0;
    if (r0 != 0) goto L0820cf16;
L0820cf12:
    r0 = 0xF8120002u;
    goto L0820ce80;
L0820cf16:
    r0 = 0x0831050Au;
    r0 = ext_0820e4b2(r0, r1, r2, r3);
    r1 = 0x0831050Au;
    r2 = r0;
    r0 = r4;
    r0 = ext_0820e4ae(r0, r1, r2, r3);
    r1 = r0;
    if (r0 != 0) goto L0820cf2e;
L0820cf2a:
    r0 = 0xF8120003u;
    goto L0820ce80;
L0820cf2e:
    r0 = 0x0831050Eu;
    r0 = ext_0820e4b2(r0, r1, r2, r3);
    r1 = 0x0831050Eu;
    r2 = r0;
    r0 = r4;
    r0 = ext_0820e4ae(r0, r1, r2, r3);
    r1 = r0;
    if (r0 != 0) goto L0820cf46;
L0820cf42:
    r0 = 0xF8120004u;
    goto L0820ce80;
L0820cf46:
    r0 = 0x08310512u;
    r0 = ext_0820e4b2(r0, r1, r2, r3);
    r1 = 0x08310512u;
    r2 = r0;
    r0 = r4;
    r0 = ext_0820e4ae(r0, r1, r2, r3);
    r9 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0820cfd8;
L0820cf5c:
    *(volatile uint32_t *)((_frame + 956)) = (uint32_t)r0;
    *(volatile uint16_t *)((_frame + 960)) = (uint16_t)r0;
    r0 = 0x08310516u;
    r0 = ext_081cb184(r0, r1, r2, r3);
    r0 = r0 + r4;
    *(volatile uint32_t *)((_frame + 944)) = (uint32_t)r9;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 2));
    { int64_t _d = (int64_t)(r3) - (0x0000003Au);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x0000003Au)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0820cfa8;
L0820cf74:
    r2 = r3 - 0x0000002Du;
    { int64_t _d = (int64_t)(0x00000000u) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((0x00000000u) ^ (r2)) & ((0x00000000u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    { uint64_t _s = (uint64_t)(r3) + (r2) + fC;
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
L0820cf7c:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 1));
    r10 = 0x083177B5u;
    r11 = 0x08310898u;
    { int64_t _d = (int64_t)(r2) - (0x00000078u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000078u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r8 = 0x00000000u;
    }
    if (fZ) {
        r8 = 0x00000002u;
    }
    { uint64_t _s = (uint64_t)(r3) + (0x00000002u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000002u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r9 = (uint32_t)(uintptr_t)(_frame + 928) + 0x00000022u;
    *(volatile uint32_t *)((_frame + 940)) = (uint32_t)r3;
    r8 = r8 + r0;
L0820cf9c:
    r3 = (uint32_t)(uintptr_t)(_frame + 928) + 0x0000001Cu;
    { int64_t _d = (int64_t)(r9) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r9) ^ (r3)) & ((r9) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0820cfac;
L0820cfa2:
    r0 = 0xF8120006u;
    r1 = r9;
    goto L0820ce80;
L0820cfa8:
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0820cf7c;
L0820cfac:
    r2 = (uint32_t)(uintptr_t)(_frame + 928) + 0x00000010u;
    r1 = r10;
    r0 = r8;
    r0 = ext_08306388(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fZ && (fN == fV))) goto L0820cfcc;
L0820cfba:
    r3 = 0x0831051Bu;
    *(volatile uint32_t *)((_frame + 928)) = (uint32_t)r3;
    r0 = 0x08339484u;
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x0127u;
    r1 = r11;
    r0 = ext_08308db0(r0, r1, r2, r3);
L0820cfcc:
    r3 = *(volatile uint32_t *)((_frame + 944));
    _ea = (uintptr_t)(((uint8_t *)(uintptr_t)r9 + -1));
    *(volatile uint8_t *)(((uint8_t *)_ea)) = (uint8_t)r3;
    r9 = (uint32_t)_ea;
    r3 = *(volatile uint32_t *)((_frame + 940));
    r8 = r8 + r3;
    goto L0820cf9c;
L0820cfd8:
    r0 = 0x0831053Au;
    r0 = ext_0820e4b2(r0, r1, r2, r3);
    r1 = 0x0831053Au;
    r2 = r0;
    r0 = r4;
    r0 = ext_0820e4ae(r0, r1, r2, r3);
    r1 = r0;
    if (r0 != 0) goto L0820cff0;
L0820cfec:
    r0 = 0xF8120008u;
    goto L0820ce80;
L0820cff0:
    r0 = 0x0831053Eu;
    r0 = ext_0820e4b2(r0, r1, r2, r3);
    r1 = 0x0831053Eu;
    r2 = r0;
    r0 = r4;
    r0 = ext_0820e4ae(r0, r1, r2, r3);
    r1 = r0;
    if (r0 != 0) goto L0820d008;
L0820d004:
    r0 = 0xF8120009u;
    goto L0820ce80;
L0820d008:
    r0 = 0x08310542u;
    r0 = ext_0820e4b2(r0, r1, r2, r3);
    r1 = 0x08310542u;
    r2 = r0;
    r0 = r4;
    r0 = ext_0820e4ae(r0, r1, r2, r3);
    r1 = r0;
    if (r0 != 0) goto L0820d020;
L0820d01c:
    r0 = 0xF812000Bu;
    goto L0820ce80;
L0820d020:
    r0 = 0x08310546u;
    r0 = ext_0820e4b2(r0, r1, r2, r3);
    r1 = 0x08310546u;
    r2 = r0;
    r0 = r4;
    r0 = ext_0820e4ae(r0, r1, r2, r3);
    r1 = r0;
    if (r0 != 0) goto L0820d038;
L0820d034:
    r0 = 0xF8120007u;
    goto L0820ce80;
L0820d038:
    r0 = 0x0831054Au;
    r0 = ext_0820e4b2(r0, r1, r2, r3);
    r1 = 0x0831054Au;
    r2 = r0;
    r0 = r4;
    r0 = ext_0820e4ae(r0, r1, r2, r3);
    if (r0 != 0) goto L0820d050;
L0820d04a:
    r0 = 0xF812000Fu;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0820ce80;
L0820d050:
    r0 = 0x0831054Eu;
    r0 = ext_0820e4b2(r0, r1, r2, r3);
    r1 = 0x0831054Eu;
    r2 = r0;
    r0 = r4;
    r0 = ext_0820e4ae(r0, r1, r2, r3);
    if (r0 != 0) goto L0820d070;
L0820d062:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 15));
    r0 = 0xF812000Au;
    { int64_t _d = (int64_t)(r3) - (0x00000030u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000030u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    *(volatile uint8_t *)((_frame + 956)) = (uint8_t)r3;
    r1 = (uint32_t)(uintptr_t)(_frame + 928) + 0x0000001Cu;
    goto L0820ce80;
L0820d070:
    r0 = 0x08310552u;
    r0 = ext_0820e4b2(r0, r1, r2, r3);
    r1 = 0x08310552u;
    r2 = r0;
    r0 = r4;
    r0 = ext_0820e4ae(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0820d140;
L0820d084:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 15));
    r0 = 0xF812000Cu;
    { int64_t _d = (int64_t)(r3) - (0x00000030u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000030u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    *(volatile uint8_t *)((_frame + 956)) = (uint8_t)r3;
    r1 = (uint32_t)(uintptr_t)(_frame + 928) + 0x0000001Cu;
    goto L0820ce80;
L0820d140:
    r0 = 0x08310556u;
    r0 = ext_0820e4b2(r0, r1, r2, r3);
    r1 = 0x08310556u;
    r2 = r0;
    r0 = r4;
    r0 = ext_0820e4ae(r0, r1, r2, r3);
    r1 = r0;
    if (r0 != 0) goto L0820d158;
L0820d154:
    r0 = 0xF812000Du;
    goto L0820ce80;
L0820d158:
    r0 = 0x0831352Au;
    r0 = ext_0820e4b2(r0, r1, r2, r3);
    r1 = 0x0831352Au;
    r2 = r0;
    r0 = r4;
    r0 = ext_0820e4ae(r0, r1, r2, r3);
    r1 = r0;
    if (r0 != 0) goto L0820d170;
L0820d16c:
    r0 = 0xF812000Eu;
    goto L0820ce80;
L0820d170:
    r0 = 0x0832D552u;
    r0 = ext_0820e4b2(r0, r1, r2, r3);
    r1 = 0x0832D552u;
    r2 = r0;
    r0 = r4;
    r0 = ext_0820e4ae(r0, r1, r2, r3);
    if (r0 != 0) goto L0820d194;
L0820d182:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 15));
    r0 = 0xF8120010u;
    { int64_t _d = (int64_t)(r3) - (0x00000030u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000030u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r3 = 0x00000001u;
    }
    *(volatile uint8_t *)((_frame + 956)) = (uint8_t)r3;
    r1 = (uint32_t)(uintptr_t)(_frame + 928) + 0x0000001Cu;
    goto L0820ce80;
L0820d194:
    r0 = 0x0831055Bu;
    r0 = ext_0820e4b2(r0, r1, r2, r3);
    r1 = 0x0831055Bu;
    r2 = r0;
    r0 = r4;
    r0 = ext_0820e4ae(r0, r1, r2, r3);
    if (r0 != 0) goto L0820d1b8;
L0820d1a6:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 16));
    r0 = 0xF812001Au;
    { int64_t _d = (int64_t)(r3) - (0x00000030u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000030u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r3 = 0x00000001u;
    }
    *(volatile uint8_t *)((_frame + 956)) = (uint8_t)r3;
    r1 = (uint32_t)(uintptr_t)(_frame + 928) + 0x0000001Cu;
    goto L0820ce80;
L0820d1b8:
    r0 = 0x08310560u;
    r0 = ext_0820e4b2(r0, r1, r2, r3);
    r1 = 0x08310560u;
    r2 = r0;
    r0 = r4;
    r0 = ext_0820e4ae(r0, r1, r2, r3);
    r1 = r0;
    if (r0 != 0) goto L0820d1d0;
L0820d1cc:
    r0 = 0xF8120014u;
    goto L0820ce80;
L0820d1d0:
    r0 = 0x08310568u;
    r0 = ext_0820e4b2(r0, r1, r2, r3);
    r1 = 0x08310568u;
    r2 = r0;
    r0 = r4;
    r0 = ext_0820e4ae(r0, r1, r2, r3);
    r1 = r0;
    if (r0 != 0) goto L0820d1e8;
L0820d1e4:
    r0 = 0xF8120015u;
    goto L0820ce80;
L0820d1e8:
    r0 = 0x08310570u;
    r0 = ext_0820e4b2(r0, r1, r2, r3);
    r1 = 0x08310570u;
    r2 = r0;
    r0 = r4;
    r0 = ext_0820e4ae(r0, r1, r2, r3);
    r1 = r0;
    if (r0 != 0) goto L0820d200;
L0820d1fc:
    r0 = 0xF8120017u;
    goto L0820ce80;
L0820d200:
    r0 = 0x08310579u;
    r0 = ext_0820e4b2(r0, r1, r2, r3);
    r1 = 0x08310579u;
    r2 = r0;
    r0 = r4;
    r0 = ext_0820e4ae(r0, r1, r2, r3);
    if (r0 != 0) goto L0820d218;
L0820d212:
    r0 = 0xF8120016u;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0820ce80;
L0820d218:
    r0 = 0x08310582u;
    r0 = ext_0820e4b2(r0, r1, r2, r3);
    r1 = 0x08310582u;
    r2 = r0;
    r0 = r4;
    r0 = ext_0820e4ae(r0, r1, r2, r3);
    if (r0 != 0) goto L0820d24e;
L0820d22a:
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0820d22c:
    r0 = ext_0828b074(r0, r1, r2, r3);
L0820d230:
    r0 = 0x083105BDu;
    r0 = ext_0820e4b2(r0, r1, r2, r3);
    r1 = 0x083105BDu;
    r2 = r0;
    r0 = r4;
    r0 = ext_0820e4ae(r0, r1, r2, r3);
    r1 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0820d2c0;
L0820d246:
    r0 = 0xF8150004u;
L0820d248:
    r0 = ext_0820cb74(r0, r1, r2, r3);
    goto L0820d396;
L0820d24e:
    r0 = 0x08310587u;
    r0 = ext_0820e4b2(r0, r1, r2, r3);
    r1 = 0x08310587u;
    r2 = r0;
    r0 = r4;
    r0 = ext_0820e4ae(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0820d22c;
L0820d262:
    r0 = 0x0831058Cu;
    r0 = ext_0820e4b2(r0, r1, r2, r3);
    r1 = 0x0831058Cu;
    r2 = r0;
    r0 = r4;
    r0 = ext_0820e4ae(r0, r1, r2, r3);
    r1 = r0;
    if (r0 != 0) goto L0820d286;
L0820d276:
    r2 = 0x0000000Au;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r5 + 0x00000012u;
    r0 = ext_08306788(r0, r1, r2, r3);
    r3 = 0x14233008u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3)) = (uint32_t)r0;
    goto L0820d230;
L0820d286:
    r0 = 0x08310593u;
    r0 = ext_0820e4b2(r0, r1, r2, r3);
    r1 = 0x08310593u;
    r2 = r0;
    r0 = r4;
    r0 = ext_0820e4ae(r0, r1, r2, r3);
    if (r0 != 0) goto L0820d2a6;
L0820d298:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 19));
    r0 = 0xF8120013u;
    { int64_t _d = (int64_t)(r3) - (0x00000030u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000030u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    *(volatile uint8_t *)((_frame + 956)) = (uint8_t)r3;
    r1 = (uint32_t)(uintptr_t)(_frame + 928) + 0x0000001Cu;
    goto L0820ce80;
L0820d2a6:
    r0 = 0x083109DCu;
    r0 = ext_0820e4b2(r0, r1, r2, r3);
    r1 = 0x083109DCu;
    r2 = r0;
    r0 = r4;
    r0 = ext_0820e4ae(r0, r1, r2, r3);
    r1 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0820d230;
L0820d2bc:
    r0 = 0xF8120018u;
    goto L0820ce80;
L0820d2c0:
    r0 = 0x083105C4u;
    r0 = ext_0820e4b2(r0, r1, r2, r3);
    r1 = 0x083105C4u;
    r2 = r0;
    r0 = r4;
    r0 = ext_0820e4ae(r0, r1, r2, r3);
    r1 = r0;
    if (r0 != 0) goto L0820d2d8;
L0820d2d4:
    r0 = 0xF8150005u;
    goto L0820d248;
L0820d2d8:
    r0 = 0x08310765u;
    r0 = ext_0820e4b2(r0, r1, r2, r3);
    r1 = 0x08310765u;
    r2 = r0;
    r0 = r4;
    r0 = ext_0820e4ae(r0, r1, r2, r3);
    r1 = r0;
    if (r0 != 0) goto L0820d2f0;
L0820d2ec:
    r0 = 0xF8150007u;
    goto L0820d248;
L0820d2f0:
    r0 = 0x0831075Du;
    r0 = ext_0820e4b2(r0, r1, r2, r3);
    r1 = 0x0831075Du;
    r2 = r0;
    r0 = r4;
    r0 = ext_0820e4ae(r0, r1, r2, r3);
    r1 = r0;
    if (r0 != 0) goto L0820d308;
L0820d304:
    r0 = 0xF8150006u;
    goto L0820d248;
L0820d308:
    r0 = 0x0831059Bu;
    r0 = ext_0820e4b2(r0, r1, r2, r3);
    r1 = 0x0831059Bu;
    r2 = r0;
    r0 = r4;
    r0 = ext_0820e4ae(r0, r1, r2, r3);
    r1 = r0;
    if (r0 != 0) goto L0820d320;
L0820d31c:
    r0 = 0xF8150002u;
    goto L0820d248;
L0820d320:
    r0 = 0x083105A0u;
    r0 = ext_0820e4b2(r0, r1, r2, r3);
    r1 = 0x083105A0u;
    r2 = r0;
    r0 = r4;
    r0 = ext_0820e4ae(r0, r1, r2, r3);
    r1 = r0;
    if (r0 != 0) goto L0820d338;
L0820d334:
    r0 = 0xF8150003u;
    goto L0820d248;
L0820d338:
    r0 = 0x083105A5u;
    r0 = ext_0820e4b2(r0, r1, r2, r3);
    r1 = 0x083105A5u;
    r2 = r0;
    r0 = r4;
    r0 = ext_0820e4ae(r0, r1, r2, r3);
    r1 = r0;
    if (r0 != 0) goto L0820d350;
L0820d34c:
    r0 = 0xF8150008u;
    goto L0820d248;
L0820d350:
    r0 = 0x083105B0u;
    r0 = ext_0820e4b2(r0, r1, r2, r3);
    r1 = 0x083105B0u;
    r2 = r0;
    r0 = r4;
    r0 = ext_0820e4ae(r0, r1, r2, r3);
    r1 = r0;
    if (r0 != 0) goto L0820d368;
L0820d364:
    r0 = 0xF8150000u;
    goto L0820d248;
L0820d368:
    r0 = 0x083105AAu;
    r0 = ext_0820e4b2(r0, r1, r2, r3);
    r1 = 0x083105AAu;
    r2 = r0;
    r0 = r4;
    r0 = ext_0820e4ae(r0, r1, r2, r3);
    r1 = r0;
    if (r0 != 0) goto L0820d380;
L0820d37c:
    r0 = 0xF8150001u;
    goto L0820d248;
L0820d380:
    r0 = 0x083105B5u;
    r0 = ext_0820e4b2(r0, r1, r2, r3);
    r1 = 0x083105B5u;
    r2 = r0;
    r0 = r4;
    r0 = ext_0820e4ae(r0, r1, r2, r3);
    if (r0 != 0) goto L0820d3c0;
L0820d392:
    r0 = ext_082176e0(r0, r1, r2, r3);
L0820d396:
    r1 = 0x06071797u;
    r0 = 0x08339484u;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r3 = 0x00000040u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0820d3a2:
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 1028)) = (uint32_t)r3;
    r0 = r6;
    r0 = ext_081cb184(r0, r1, r2, r3);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6 + 1024)) = (uint16_t)r0;
    r0 = r6;
    r0 = ext_0822b1f4(r0, r1, r2, r3);
    r0 = r6;
    r0 = ext_0820e486(r0, r1, r2, r3);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0820cdde;
L0820d3c0:
    r0 = 0x083105BAu;
    r0 = ext_0820e4b2(r0, r1, r2, r3);
    r1 = 0x083105BAu;
    r2 = r0;
    r0 = r4;
    r0 = ext_0820e4ae(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0820d494;
L0820d3d4:
    r0 = ext_08217706(r0, r1, r2, r3);
    goto L0820d396;
L0820d494:
    r0 = 0x083105C1u;
    r0 = ext_0820e4b2(r0, r1, r2, r3);
    r1 = 0x083105C1u;
    r2 = r0;
    r0 = r4;
    r0 = ext_0820e4ae(r0, r1, r2, r3);
    if (r0 != 0) goto L0820d4aa;
L0820d4a6:
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0820d3d4;
L0820d4aa:
    r0 = 0x083105C8u;
    r0 = ext_0820e4b2(r0, r1, r2, r3);
    r1 = 0x083105C8u;
    r2 = r0;
    r0 = r4;
    r0 = ext_0820e4ae(r0, r1, r2, r3);
    r8 = r0;
    if (r0 != 0) goto L0820d4ce;
L0820d4be:
    r0 = ext_082194d4(r0, r1, r2, r3);
    r1 = 0x06071665u;
    r0 = 0x08339484u;
    r2 = r8;
    r0 = ext_08309260(r0, r1, r2, r3);
    goto L0820d396;
L0820d4ce:
    r0 = 0x083105D3u;
    r0 = ext_0820e4b2(r0, r1, r2, r3);
    r1 = 0x083105D3u;
    r2 = r0;
    r0 = r4;
    r0 = ext_0820e4ae(r0, r1, r2, r3);
    if (r0 != 0) goto L0820d4e6;
L0820d4e0:
    r0 = ext_082163d0(r0, r1, r2, r3);
    goto L0820d396;
L0820d4e6:
    r0 = 0x083105E0u;
    r0 = ext_0820e4b2(r0, r1, r2, r3);
    r1 = 0x083105E0u;
    r2 = r0;
    r0 = r4;
    r0 = ext_0820e4ae(r0, r1, r2, r3);
    r1 = r0;
    if (r0 != 0) goto L0820d50a;
L0820d4fa:
    r2 = 0x0000000Au;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r5 + 0x00000017u;
    r0 = ext_08306788(r0, r1, r2, r3);
    r0 = ext_082194d8(r0, r1, r2, r3);
    goto L0820d396;
L0820d50a:
    r0 = 0x083105ECu;
    r0 = ext_0820e4b2(r0, r1, r2, r3);
    r1 = 0x083105ECu;
    r2 = r0;
    r0 = r4;
    r0 = ext_0820e4ae(r0, r1, r2, r3);
    if (r0 != 0) goto L0820d52e;
L0820d51c:
    r0 = ext_08218d7c(r0, r1, r2, r3);
    r1 = 0x06071690u;
    r3 = r0;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x08339484u;
    r0 = ext_08309260(r0, r1, r2, r3);
    goto L0820d396;
L0820d52e:
    r0 = 0x083105FDu;
    r0 = ext_0820e4b2(r0, r1, r2, r3);
    r1 = 0x083105FDu;
    r2 = r0;
    r0 = r4;
    r0 = ext_0820e4ae(r0, r1, r2, r3);
    r1 = r0;
    if (r0 != 0) goto L0820d552;
L0820d542:
    r2 = 0x0000000Au;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r5 + 0x0000001Au;
    r0 = ext_08306788(r0, r1, r2, r3);
    r0 = ext_08219a4c(r0, r1, r2, r3);
    goto L0820d396;
L0820d552:
    r0 = 0x0831060Cu;
    r0 = ext_0820e4b2(r0, r1, r2, r3);
    r1 = 0x0831060Cu;
    r2 = r0;
    r0 = r4;
    r0 = ext_0820e4ae(r0, r1, r2, r3);
    if (r0 != 0) goto L0820d56e;
L0820d564:
    r1 = 0xFFFFu;
    r0 = ext_082163cc(r0, r1, r2, r3);
    goto L0820d396;
L0820d56e:
    r0 = 0x0831061Bu;
    r0 = ext_0820e4b2(r0, r1, r2, r3);
    r1 = 0x0831061Bu;
    r2 = r0;
    r0 = r4;
    r0 = ext_0820e4ae(r0, r1, r2, r3);
    if (r0 != 0) goto L0820d58e;
L0820d580:
    if (r7 == 0) goto L0820d58e;
L0820d582:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 104));
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x0000000Du;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08292f94(r0, r1, r2, r3);
    goto L0820d396;
L0820d58e:
    r0 = 0x0831062Au;
    r0 = ext_0820e4b2(r0, r1, r2, r3);
    r1 = 0x0831062Au;
    r2 = r0;
    r0 = r4;
    r0 = ext_0820e4ae(r0, r1, r2, r3);
    if (r0 != 0) goto L0820d5ac;
L0820d5a0:
    if (r7 == 0) goto L0820d5ac;
L0820d5a2:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 104));
    r1 = 0x0000000Au;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082931a0(r0, r1, r2, r3);
    goto L0820d396;
L0820d5ac:
    r0 = 0x08310637u;
    r0 = ext_0820e4b2(r0, r1, r2, r3);
    r1 = 0x08310637u;
    r2 = r0;
    r0 = r4;
    r0 = ext_0820e4ae(r0, r1, r2, r3);
    if (r0 != 0) goto L0820d5e6;
L0820d5be:
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08219828(r0, r1, r2, r3);
    if (r0 == 0) goto L0820d5e0;
L0820d5c6:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0));
    if (r3 == 0) goto L0820d5e0;
L0820d5ca:
    { uint64_t _s = (uint64_t)(r0) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    r0 = 0x00000002u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0820d5ce:
    r0 = ext_082186b8(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0820d396;
L0820d5d8:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 96));
    r0 = ext_0828db40(r0, r1, r2, r3);
    goto L0820d396;
L0820d5e0:
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x0000000Fu;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0820d5ce;
L0820d5e6:
    r0 = 0x08310647u;
    r0 = ext_0820e4b2(r0, r1, r2, r3);
    r1 = 0x08310647u;
    r2 = r0;
    r0 = r4;
    r0 = ext_0820e4ae(r0, r1, r2, r3);
    if (r0 != 0) goto L0820d62a;
L0820d5f8:
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08219828(r0, r1, r2, r3);
    r4 = r0;
    r0 = ext_082186b0(r0, r1, r2, r3);
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 4));
    if (r0 != 0) goto L0820d61c;
L0820d608:
    if (r4 == 0) goto L0820d624;
L0820d60a:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4));
    if (r3 == 0) goto L0820d624;
L0820d60e:
    { uint64_t _s = (uint64_t)(r4) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    r0 = 0x00000002u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0820d612:
    r0 = ext_082186b8(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0820d396;
L0820d61c:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 96));
    r0 = ext_0828dbe8(r0, r1, r2, r3);
    goto L0820d396;
L0820d624:
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x0000000Fu;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0820d612;
L0820d62a:
    r0 = 0x08310659u;
    r0 = ext_0820e4b2(r0, r1, r2, r3);
    r1 = 0x08310659u;
    r2 = r0;
    r0 = r4;
    r0 = ext_0820e4ae(r0, r1, r2, r3);
    if (r0 != 0) goto L0820d68c;
L0820d63c:
    r0 = ext_08219dd4(r0, r1, r2, r3);
    r5 = r0;
    r0 = 0x00000408u;
    r0 = ext_0820e492(r0, r1, r2, r3);
    r4 = r0;
    if (r0 == 0) goto L0820d676;
L0820d64e:
    r2 = 0x08310669u;
    r3 = r5;
    r1 = 0x00000400u;
    r0 = ext_083062e0(r0, r1, r2, r3);
    r0 = r4;
    r0 = ext_081cb184(r0, r1, r2, r3);
    r3 = 0x00000040u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 1024)) = (uint16_t)r0;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 1028)) = (uint32_t)r3;
    r0 = r4;
    r0 = ext_0822b1f4(r0, r1, r2, r3);
    r0 = r4;
    r0 = ext_0820e486(r0, r1, r2, r3);
L0820d676:
    r3 = 0x08310680u;
    *(volatile uint32_t *)((_frame + 928)) = (uint32_t)r3;
    r1 = 0x083108CFu;
    r0 = 0x08339484u;
    *(volatile uint32_t *)((_frame + 932)) = (uint32_t)r5;
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x0349u;
    r0 = ext_08308db0(r0, r1, r2, r3);
    goto L0820d396;
L0820d68c:
    r0 = 0x0831068Fu;
    r0 = ext_0820e4b2(r0, r1, r2, r3);
    r1 = 0x0831068Fu;
    r2 = r0;
    r0 = r4;
    r0 = ext_0820e4ae(r0, r1, r2, r3);
    if (r0 != 0) goto L0820d6d6;
L0820d69e:
    r0 = (uint32_t)(uintptr_t)(_frame + 928) + 0x0000001Cu;
    r0 = ext_08216b64(r0, r1, r2, r3);
    r0 = 0x00000408u;
    r0 = ext_0820e492(r0, r1, r2, r3);
    r2 = *(volatile uint8_t *)((_frame + 956));
    r4 = r0;
    r1 = (uint32_t)(uintptr_t)(_frame + 928) + 0x0000001Du;
    r0 = ext_0820e4aa(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)((_frame + 956));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 1024)) = (uint16_t)r3;
L0820d6c2:
    r3 = 0x00000040u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 1028)) = (uint32_t)r3;
    r0 = r4;
    r0 = ext_0822b1f4(r0, r1, r2, r3);
    r0 = r4;
    r0 = ext_0820e486(r0, r1, r2, r3);
    goto L0820d396;
L0820d6d6:
    r0 = 0x0831069Fu;
    r0 = ext_0820e4b2(r0, r1, r2, r3);
    r1 = 0x0831069Fu;
    r2 = r0;
    r0 = r4;
    r0 = ext_0820e4ae(r0, r1, r2, r3);
    if (r0 != 0) goto L0820d6f0;
L0820d6e8:
    r0 = 0x00000006u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0821c848(r0, r1, r2, r3);
    goto L0820d396;
L0820d6f0:
    r0 = 0x083106AEu;
    r0 = ext_0820e4b2(r0, r1, r2, r3);
    r1 = 0x083106AEu;
    r2 = r0;
    r0 = r4;
    r0 = ext_0820e4ae(r0, r1, r2, r3);
    if (r0 != 0) goto L0820d760;
L0820d702:
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0820d704:
    r0 = ext_08215634(r0, r1, r2, r3);
    goto L0820d396;
L0820d760:
    r0 = 0x083106B5u;
    r0 = ext_0820e4b2(r0, r1, r2, r3);
    r1 = 0x083106B5u;
    r2 = r0;
    r0 = r4;
    r0 = ext_0820e4ae(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0820d704;
L0820d774:
    r0 = 0x083106BDu;
    r0 = ext_0820e4b2(r0, r1, r2, r3);
    r1 = 0x083106BDu;
    r2 = r0;
    r0 = r4;
    r0 = ext_0820e4ae(r0, r1, r2, r3);
    if (r0 != 0) goto L0820d7c2;
L0820d786:
    { int64_t _d = (int64_t)(r7) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000000u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0820d396;
L0820d78c:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 96));
    if (r0 == 0) goto L0820d7be;
L0820d790:
    r0 = ext_0828dad4(r0, r1, r2, r3);
    r4 = r0;
L0820d796:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 120));
    if (r0 == 0) goto L0820d7aa;
L0820d79a:
    r0 = ext_08293a88(r0, r1, r2, r3);
    r4 = r0;
    if (r0 != 0) goto L0820d7aa;
L0820d7a2:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 104));
    if (r0 == 0) goto L0820d7aa;
L0820d7a6:
    r0 = ext_08291c2c(r0, r1, r2, r3);
L0820d7aa:
    *(volatile uint32_t *)((_frame + 932)) = (uint32_t)r4;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 104));
    *(volatile uint32_t *)((_frame + 928)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 120));
    r1 = 0x060716C8u;
    r0 = 0x08339484u;
    r2 = 0x00000003u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    goto L0820d396;
L0820d7be:
    r4 = 0x03FFFFF1u;
    goto L0820d796;
L0820d7c2:
    r0 = 0x083106CAu;
    r0 = ext_0820e4b2(r0, r1, r2, r3);
    r1 = 0x083106CAu;
    r2 = r0;
    r0 = r4;
    r0 = ext_0820e4ae(r0, r1, r2, r3);
    if (r0 != 0) goto L0820d7e4;
L0820d7d4:
    r3 = 0x00000100u;
    r0 = (uint32_t)(uintptr_t)(_frame + 928) + 0x0000001Cu;
    *(volatile uint16_t *)((_frame + 956)) = (uint16_t)r3;
    r0 = ext_08291764(r0, r1, r2, r3);
    goto L0820d396;
L0820d7e4:
    r0 = 0x0830E838u;
    r0 = ext_0820e4b2(r0, r1, r2, r3);
    r1 = 0x0830E838u;
    r2 = r0;
    r0 = r4;
    r0 = ext_0820e4ae(r0, r1, r2, r3);
    if (r0 != 0) goto L0820d806;
L0820d7f6:
    r1 = 0x06071719u;
    r2 = 0x00000220u;
    r0 = r1 + 0x00000041u;
    r0 = ext_08267e20(r0, r1, r2, r3);
    goto L0820d396;
L0820d806:
    r0 = 0x083106D7u;
    r0 = ext_0820e4b2(r0, r1, r2, r3);
    r1 = 0x083106D7u;
    r2 = r0;
    r0 = r4;
    r0 = ext_0820e4ae(r0, r1, r2, r3);
    if (r0 != 0) goto L0820d81e;
L0820d818:
    r3 = 0x1420731Cu;
L0820d81a:
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0820d834;
L0820d81e:
    r0 = 0x083106DCu;
    r0 = ext_0820e4b2(r0, r1, r2, r3);
    r1 = 0x083106DCu;
    r2 = r0;
    r0 = r4;
    r0 = ext_0820e4ae(r0, r1, r2, r3);
    if (r0 != 0) goto L0820d838;
L0820d830:
    r3 = 0x1420731Cu;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0820d834:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3)) = (uint8_t)r2;
    goto L0820d396;
L0820d838:
    r0 = 0x083106E1u;
    r0 = ext_0820e4b2(r0, r1, r2, r3);
    r1 = 0x083106E1u;
    r2 = r0;
    r0 = r4;
    r0 = ext_0820e4ae(r0, r1, r2, r3);
    if (r0 != 0) goto L0820d85c;
L0820d84a:
    r0 = r5 + 0x00000013u;
    r0 = ext_08305484(r0, r1, r2, r3);
    r1 = (uint32_t)(uintptr_t)(_frame + 928) + 0x0000001Cu;
    *(volatile uint8_t *)((_frame + 956)) = (uint8_t)r0;
    r0 = 0xF812001Cu;
    goto L0820d248;
L0820d85c:
    r0 = 0x083106E8u;
    r0 = ext_0820e4b2(r0, r1, r2, r3);
    r1 = 0x083106E8u;
    r2 = r0;
    r0 = r4;
    r0 = ext_0820e4ae(r0, r1, r2, r3);
    if (r0 != 0) goto L0820d874;
L0820d86e:
    r0 = ext_08283290(r0, r1, r2, r3);
    goto L0820d396;
L0820d874:
    r0 = 0x083106F0u;
    r0 = ext_0820e4b2(r0, r1, r2, r3);
    r1 = 0x083106F0u;
    r2 = r0;
    r0 = r4;
    r0 = ext_0820e4ae(r0, r1, r2, r3);
    if (r0 != 0) goto L0820d890;
L0820d886:
    *(volatile uint8_t *)((_frame + 956)) = (uint8_t)r0;
L0820d88a:
    r0 = 0xF815000Cu;
    r1 = (uint32_t)(uintptr_t)(_frame + 928) + 0x0000001Cu;
    goto L0820d248;
L0820d890:
    r0 = 0x083106FCu;
    r0 = ext_0820e4b2(r0, r1, r2, r3);
    r1 = 0x083106FCu;
    r2 = r0;
    r0 = r4;
    r0 = ext_0820e4ae(r0, r1, r2, r3);
    if (r0 != 0) goto L0820d8aa;
L0820d8a2:
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)((_frame + 956)) = (uint8_t)r3;
    goto L0820d88a;
L0820d8aa:
    r0 = 0x0831070Cu;
    r0 = ext_0820e4b2(r0, r1, r2, r3);
    r1 = 0x0831070Cu;
    r2 = r0;
    r0 = r4;
    r0 = ext_0820e4ae(r0, r1, r2, r3);
    if (r0 != 0) goto L0820d8c6;
L0820d8bc:
    *(volatile uint8_t *)((_frame + 956)) = (uint8_t)r0;
L0820d8c0:
    r0 = 0xF815000Au;
    r1 = (uint32_t)(uintptr_t)(_frame + 928) + 0x0000001Cu;
    goto L0820d248;
L0820d8c6:
    r0 = 0x0831071Eu;
    r0 = ext_0820e4b2(r0, r1, r2, r3);
    r1 = 0x0831071Eu;
    r2 = r0;
    r0 = r4;
    r0 = ext_0820e4ae(r0, r1, r2, r3);
    if (r0 != 0) goto L0820d8e0;
L0820d8d8:
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)((_frame + 956)) = (uint8_t)r3;
    goto L0820d8c0;
L0820d8e0:
    r0 = 0x08310734u;
    r0 = ext_0820e4b2(r0, r1, r2, r3);
    r1 = 0x08310734u;
    r2 = r0;
    r0 = r4;
    r0 = ext_0820e4ae(r0, r1, r2, r3);
    if (r0 != 0) goto L0820d924;
L0820d8f2:
    r3 = 0x0000001Cu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)((_frame + 950)) = (uint16_t)r3;
    r3 = 0x0830A622u;
    *(volatile uint32_t *)((_frame + 944)) = (uint32_t)r0;
    r2 = (uint32_t)(uintptr_t)(_frame + 928) + 0x0000001Cu;
    *(volatile uint16_t *)((_frame + 948)) = (uint16_t)r0;
    r7 = r3 + 0x00000018u;
    r5 = r2;
L0820d908:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 4));
    r4 = r2;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)r4 + 0) = r0;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)r4 + 4) = r1;
    r4 += 8;
    { uint64_t _s = (uint64_t)(r3) + (0x00000008u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000008u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    { int64_t _d = (int64_t)(r3) - (r7);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r7)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = r4;
    if (!fZ) goto L0820d908;
L0820d918:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4)) = (uint32_t)r0;
    r1 = (uint32_t)(uintptr_t)(_frame + 928) + 0x00000010u;
    r0 = 0xF8150010u;
    *(volatile uint32_t *)((_frame + 952)) = (uint32_t)r5;
    goto L0820d248;
L0820d924:
    r0 = 0x08310739u;
    r0 = ext_0820e4b2(r0, r1, r2, r3);
    r1 = 0x08310739u;
    r2 = r0;
    r0 = r4;
    r0 = ext_0820e4ae(r0, r1, r2, r3);
    if (r0 != 0) goto L0820d93c;
L0820d936:
    r0 = 0xF815000Eu;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0820d248;
L0820d93c:
    r0 = 0x0831073Du;
    r0 = ext_0820e4b2(r0, r1, r2, r3);
    r1 = 0x0831073Du;
    r2 = r0;
    r0 = r4;
    r0 = ext_0820e4ae(r0, r1, r2, r3);
    r1 = r0;
    if (r0 != 0) goto L0820d96c;
L0820d950:
    r4 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 17));
    { int64_t _d = (int64_t)(r4) - (0x00000030u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000030u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    *(volatile uint32_t *)((_frame + 956)) = r0;
    *(volatile uint32_t *)((uint8_t *)((_frame + 956)) + 4) = r0;
    r4 = r4 & 0xFFu;
    r2 = 0x00000008u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 928) + 0x0000001Cu;
    r0 = ext_0820e48e(r0, r1, r2, r3);
    r0 = 0xF815000Fu;
    *(volatile uint8_t *)((_frame + 960)) = (uint8_t)r4;
    r1 = (uint32_t)(uintptr_t)(_frame + 928) + 0x0000001Cu;
    goto L0820d248;
L0820d96c:
    r0 = 0x08310743u;
    r0 = ext_0820e4b2(r0, r1, r2, r3);
    r1 = 0x08310743u;
    r2 = r0;
    r0 = r4;
    r0 = ext_0820e4ae(r0, r1, r2, r3);
    if (r0 != 0) goto L0820d998;
L0820d97e:
    r3 = 0x00000005u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)((_frame + 961)) = (uint16_t)r0;
    *(volatile uint8_t *)((_frame + 963)) = (uint8_t)r0;
    *(volatile uint32_t *)((_frame + 956)) = (uint32_t)r0;
    *(volatile uint8_t *)((_frame + 960)) = (uint8_t)r0;
    *(volatile uint32_t *)((_frame + 964)) = (uint32_t)r0;
    *(volatile uint32_t *)((_frame + 968)) = (uint32_t)r3;
    r0 = 0xF8150011u;
    r1 = (uint32_t)(uintptr_t)(_frame + 928) + 0x0000001Cu;
    goto L0820d248;
L0820d998:
    r0 = 0x0831074Cu;
    r0 = ext_0820e4b2(r0, r1, r2, r3);
    r1 = 0x0831074Cu;
    r2 = r0;
    r0 = r4;
    r0 = ext_0820e4ae(r0, r1, r2, r3);
    r1 = r0;
    if (r0 != 0) goto L0820d9b2;
L0820d9ac:
    r0 = ext_08211064(r0, r1, r2, r3);
    goto L0820d396;
L0820d9b2:
    r0 = 0x08310753u;
    r0 = ext_0820e4b2(r0, r1, r2, r3);
    r1 = 0x08310753u;
    r2 = r0;
    r0 = r4;
    r0 = ext_0820e4ae(r0, r1, r2, r3);
    r1 = r0;
    if (r0 != 0) goto L0820d9ca;
L0820d9c6:
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0820d9ac;
L0820d9ca:
    r0 = 0x0831075Au;
    r0 = ext_0820e4b2(r0, r1, r2, r3);
    r1 = 0x0831075Au;
    r2 = r0;
    r0 = r4;
    r0 = ext_0820e4ae(r0, r1, r2, r3);
    if (r0 != 0) goto L0820d9e0;
L0820d9dc:
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0820d9ac;
L0820d9e0:
    r0 = 0x08310762u;
    r0 = ext_0820e4b2(r0, r1, r2, r3);
    r1 = 0x08310762u;
    r2 = r0;
    r0 = r4;
    r0 = ext_0820e4ae(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0820da80;
L0820d9f4:
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r1;
    goto L0820d9ac;
L0820da80:
    r0 = 0x0831076Au;
    r0 = ext_0820e4b2(r0, r1, r2, r3);
    r1 = 0x0831076Au;
    r2 = r0;
    r0 = r4;
    r0 = ext_0820e4ae(r0, r1, r2, r3);
    if (r0 != 0) goto L0820da96;
L0820da92:
    r3 = 0x14232CE8u;
    goto L0820d81a;
L0820da96:
    r0 = 0x08310771u;
    r0 = ext_0820e4b2(r0, r1, r2, r3);
    r1 = 0x08310771u;
    r2 = r0;
    r0 = r4;
    r0 = ext_0820e4ae(r0, r1, r2, r3);
    if (r0 != 0) goto L0820dae4;
L0820daa8:
    r0 = ext_08212e1c(r0, r1, r2, r3);
    *(volatile uint32_t *)((_frame + 940)) = (uint32_t)r0;
    r0 = 0x00000408u;
    r0 = ext_0820e492(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)((_frame + 940));
    r1 = 0x0607175Cu;
    r4 = r0;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x08339484u;
    r0 = ext_08309260(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r4) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000000u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0820d396;
L0820daca:
    r3 = *(volatile uint32_t *)((_frame + 940));
    r2 = 0x0831077Cu;
    r1 = 0x00000400u;
    r0 = r4;
    r0 = ext_083062e0(r0, r1, r2, r3);
    r0 = r4;
    r0 = ext_0820e4b2(r0, r1, r2, r3);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 1024)) = (uint16_t)r0;
    goto L0820d6c2;
L0820dae4:
    r0 = 0x0831078Du;
    r0 = ext_0820e4b2(r0, r1, r2, r3);
    r1 = 0x0831078Du;
    r2 = r0;
    r0 = r4;
    r0 = ext_0820e4ae(r0, r1, r2, r3);
    if (r0 != 0) goto L0820dafe;
L0820daf6:
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0820daf8:
    r0 = ext_0828b2e4(r0, r1, r2, r3);
    goto L0820d396;
L0820dafe:
    r0 = 0x08310793u;
    r0 = ext_0820e4b2(r0, r1, r2, r3);
    r1 = 0x08310793u;
    r2 = r0;
    r0 = r4;
    r0 = ext_0820e4ae(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0820daf8;
L0820db12:
    r0 = 0x0831079Au;
    r0 = ext_0820e4b2(r0, r1, r2, r3);
    r1 = 0x0831079Au;
    r2 = r0;
    r0 = r4;
    r0 = ext_0820e4ae(r0, r1, r2, r3);
    r1 = r0;
    if (r0 != 0) goto L0820db50;
L0820db26:
    r2 = 0x00000010u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 928) + 0x0000001Cu;
    r0 = ext_082665c0(r0, r1, r2, r3);
    r2 = 0x0831080Cu;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2));
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 4));
    *(volatile uint8_t *)((_frame + 948)) = (uint8_t)r2;
    r2 = 0x00000032u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = (uint32_t)(uintptr_t)(_frame + 928) + 0x00000010u;
    *(volatile uint32_t *)((_frame + 944)) = (uint32_t)r0;
    *(volatile uint8_t *)((_frame + 956)) = (uint8_t)r2;
    r0 = (uint32_t)(uintptr_t)(_frame + 928) + 0x0000001Cu;
    r2 = 0x00000005u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 964)) = (uint32_t)r2;
    *(volatile uint32_t *)((_frame + 972)) = (uint32_t)r3;
    r0 = ext_0820c974(r0, r1, r2, r3);
    goto L0820d396;
L0820db50:
    r0 = 0x083107A6u;
    r0 = ext_0820e4b2(r0, r1, r2, r3);
    r1 = 0x083107A6u;
    r2 = r0;
    r0 = r4;
    r0 = ext_0820e4ae(r0, r1, r2, r3);
    r7 = r0;
    if (r0 != 0) goto L0820dba2;
L0820db64:
    r0 = ext_0820cbe8(r0, r1, r2, r3);
    r0 = 0x083107B0u;
    r0 = ext_0820e4b2(r0, r1, r2, r3);
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + r0));
    { uint64_t _s = (uint64_t)(r4) + (r0);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    { int64_t _d = (int64_t)(r2) - (0x00000030u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000030u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    { uint64_t _s = (uint64_t)(r1) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r1) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    r3 = r2 & 0xFFu;
L0820db78:
    { int64_t _d = (int64_t)(r3) - (0x00000009u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000009u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L0820db8e;
L0820db7c:
    r3 = 0x14207318u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3)) = (uint32_t)r7;
    r3 = 0x14232CF4u;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3)) = (uint8_t)r2;
    r0 = ext_0820cc20(r0, r1, r2, r3);
    goto L0820d396;
L0820db8e:
    r0 = r7 + sh_lsl(r7, 2u);
    r3 = r3 + sh_lsl(r0, 1u);
    r7 = r3 & 0xFFFFu;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1));
    r1 += 1;
    { int64_t _d = (int64_t)(r3) - (0x00000030u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000030u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r3 = r3 & 0xFFu;
    goto L0820db78;
L0820dba2:
    r0 = 0x083107BBu;
    r0 = ext_0820e4b2(r0, r1, r2, r3);
    r1 = 0x083107BBu;
    r2 = r0;
    r0 = r4;
    r0 = ext_0820e4ae(r0, r1, r2, r3);
    if (r0 != 0) goto L0820dbc2;
L0820dbb4:
    r0 = ext_0828b074(r0, r1, r2, r3);
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0820dbba:
    r0 = ext_0828d230(r0, r1, r2, r3);
    goto L0820d396;
L0820dbc2:
    r0 = 0x083107C2u;
    r0 = ext_0820e4b2(r0, r1, r2, r3);
    r1 = 0x083107C2u;
    r2 = r0;
    r0 = r4;
    r0 = ext_0820e4ae(r0, r1, r2, r3);
    r7 = r0;
    if (r0 != 0) goto L0820dbe0;
L0820dbd6:
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0828b074(r0, r1, r2, r3);
    r0 = r7;
    goto L0820dbba;
L0820dbe0:
    r0 = 0x083107CAu;
    r0 = ext_0820e4b2(r0, r1, r2, r3);
    r1 = 0x083107CAu;
    r2 = r0;
    r0 = r4;
    r0 = ext_0820e4ae(r0, r1, r2, r3);
    if (r0 != 0) goto L0820dbfa;
L0820dbf2:
    r0 = ext_0821477c(r0, r1, r2, r3);
    goto L0820d396;
L0820dbfa:
    r0 = 0x083107D4u;
    r0 = ext_0820e4b2(r0, r1, r2, r3);
    r1 = 0x083107D4u;
    r2 = r0;
    r0 = r4;
    r0 = ext_0820e4ae(r0, r1, r2, r3);
    r1 = r0;
    if (r0 != 0) goto L0820dc22;
L0820dc0e:
    r2 = 0x0000000Au;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r5 + 0x0000001Du;
    r0 = ext_08306788(r0, r1, r2, r3);
    r1 = (uint32_t)(uintptr_t)(_frame + 928) + 0x0000001Cu;
    *(volatile uint32_t *)((_frame + 956)) = (uint32_t)r0;
    r0 = 0xF8140000u;
    goto L0820d248;
L0820dc22:
    r0 = 0x083107E6u;
    r0 = ext_0820e4b2(r0, r1, r2, r3);
    r1 = 0x083107E6u;
    r2 = r0;
    r0 = r4;
    r0 = ext_0820e4ae(r0, r1, r2, r3);
    r1 = r0;
    if (r0 != 0) goto L0820dc48;
L0820dc36:
    r2 = 0x0000000Au;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r5 + 0x00000019u;
    r0 = ext_08306788(r0, r1, r2, r3);
    r0 = ext_0828dcac(r0, r1, r2, r3);
    goto L0820d396;
L0820dc48:
    r0 = 0x083107F4u;
    r0 = ext_0820e4b2(r0, r1, r2, r3);
    r1 = 0x083107F4u;
    r2 = r0;
    r0 = r4;
    r0 = ext_0820e4ae(r0, r1, r2, r3);
    r7 = r0;
    if (r0 != 0) goto L0820dc74;
L0820dc5c:
    r1 = r0;
    r2 = 0x0000000Au;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r5 + 0x00000017u;
    r0 = ext_08306788(r0, r1, r2, r3);
    r1 = r0 & 0xFFu;
    r0 = r7;
    r0 = ext_0820e268(r0, r1, r2, r3);
    goto L0820d396;
L0820dc74:
    r0 = 0x08310800u;
    r0 = ext_0820e4b2(r0, r1, r2, r3);
    r1 = 0x08310800u;
    r2 = r0;
    r0 = r4;
    r0 = ext_0820e4ae(r0, r1, r2, r3);
    r1 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0820d396;
L0820dc8c:
    r2 = 0x0000000Au;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r5 + 0x00000017u;
    r0 = ext_08306788(r0, r1, r2, r3);
    r1 = (uint32_t)(uintptr_t)(_frame + 928) + 0x0000001Cu;
    *(volatile uint8_t *)((_frame + 956)) = (uint8_t)r0;
    r0 = 0xF8150009u;
    r0 = ext_0820cb74(r0, r1, r2, r3);
    r0 = 0xF812001Bu;
    r1 = (uint32_t)(uintptr_t)(_frame + 928) + 0x0000001Cu;
    goto L0820d248;
L0820dcaa:
    r3 = 0x00000080u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0820d3a2;
    return r0;
}

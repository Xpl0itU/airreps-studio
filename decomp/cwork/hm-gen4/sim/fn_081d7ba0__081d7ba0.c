/*
 * fn_081d7ba0 — S865 CM4 image, flash 0x081D7BA0, 1864 bytes.
 * GENERATED candidate (tools/gen_band.py, sim backend) from
 * the original:
 *   0x081d7ba0  movs r3, #0
 *   0x081d7ba2  str.w r3, [r4, #0xd0]
 *   0x081d7ba6  mov r0, r4
 *   0x081d7ba8  bl #0x81d77e8
 *   0x081d7bac  ldr r5, [pc, #0x2c0]
 *   0x081d7bae  ldr.w sb, [pc, #0x2d8]
 *   0x081d7bb2  subs r7, r4, #4
 *   0x081d7bb4  add.w r8, r4, #0x1c
 *   0x081d7bb8  cmp r8, r7
 *   0x081d7bba  bne.w #0x81d8034
 *   0x081d7bbe  ldr r5, [pc, #0x2b0]
 *   0x081d7bc0  ldr.w r2, [r4, #0xb0]
 *   0x081d7bc4  ldrb r3, [r5, #9]
 *   0x081d7bc6  strb.w r3, [r4, #0x68]
 *   0x081d7bca  ldrb r3, [r5, #0xb]
 *   0x081d7bcc  strb.w r3, [r4, #0x69]
 *   0x081d7bd0  ldrb r3, [r5, #0xd]
 *   0x081d7bd2  strb.w r3, [r4, #0x6a]
 *   0x081d7bd6  ldrb r3, [r5, #0xf]
 *   0x081d7bd8  strb.w r3, [r4, #0x6b]
 *   0x081d7bdc  ldrb r3, [r5, #0x11]
 *   0x081d7bde  strb.w r3, [r4, #0x6c]
 *   0x081d7be2  ldrb r3, [r5, #0x13]
 *   0x081d7be4  strb.w r3, [r4, #0x6d]
 *   0x081d7be8  ldrb r3, [r5, #5]
 *   0x081d7bea  ldrb.w ip, [r5, #6]
 *   0x081d7bee  ldrb r7, [r5, #7]
 *   0x081d7bf0  strb.w r3, [r4, #0x7b]
 *   0x081d7bf4  lsls r3, r3, #8
 *   0x081d7bf6  ldrb r0, [r5, #4]
 *   0x081d7bf8  ldrb r1, [r5, #3]
 *   0x081d7bfa  strb.w r0, [r4, #0x7c]
 *   0x081d7bfe  orr.w r3, r3, ip, lsl #4
 *   0x081d7c02  orrs r3, r7
 *   0x081d7c04  orr.w r3, r3, r0, lsl #12
 *   0x081d7c08  orr.w r3, r3, r1, lsl #16
 *   0x081d7c0c  orrs r3, r2
 *   0x081d7c0e  strb.w r7, [r4, #0x79]
 *   0x081d7c12  strb.w ip, [r4, #0x7a]
 *   0x081d7c16  strb.w r1, [r4, #0x7d]
 *   0x081d7c1a  str.w r3, [r4, #0xb0]
 *   0x081d7c1e  add.w r0, r4, #0x8a
 *   0x081d7c22  movs r2, #3
 *   0x081d7c24  cmp r6, #0
 *   0x081d7c26  beq.w #0x81d81ce
 *   0x081d7c2a  cmp r6, #6
 *   0x081d7c2c  beq.w #0x81d81ce
 *   0x081d7c30  ldrb r1, [r5, #0x15]
 *   0x081d7c32  bl #0x82665c0
 *   0x081d7c36  cmp r6, #0
 *   0x081d7c38  beq #0x81d7d28
 *   0x081d7c3a  ldrb.w r3, [r4, #0x68]
 *   0x081d7c3e  cmp r3, #2
 *   0x081d7c40  bne #0x81d7c56
 *   0x081d7c42  ldrb r3, [r5, #0xa]
 *   0x081d7c44  cmp r3, #1
 *   0x081d7c46  beq #0x81d7c52
 *   0x081d7c48  cmp r3, #2
 *   0x081d7c4a  beq #0x81d7c52
 *   0x081d7c4c  cmp r3, #0
 *   0x081d7c4e  bne.w #0x81d81d2
 *   0x081d7c52  strb.w r3, [r4, #0x70]
 *   0x081d7c56  ldrb.w r3, [r4, #0x69]
 *   0x081d7c5a  cmp r3, #2
 *   0x081d7c5c  bne #0x81d7c72
 *   0x081d7c5e  ldrb r3, [r5, #0xc]
 *   0x081d7c60  cmp r3, #1
 *   0x081d7c62  beq #0x81d7c6e
 *   0x081d7c64  cmp r3, #2
 *   0x081d7c66  beq #0x81d7c6e
 *   0x081d7c68  cmp r3, #0
 *   0x081d7c6a  bne.w #0x81d81d8
 *   0x081d7c6e  strb.w r3, [r4, #0x71]
 *   0x081d7c72  ldrb.w r3, [r4, #0x6a]
 *   0x081d7c76  cmp r3, #2
 *   0x081d7c78  bne #0x81d7c8e
 *   0x081d7c7a  ldrb r3, [r5, #0xe]
 *   0x081d7c7c  cmp r3, #1
 *   0x081d7c7e  beq #0x81d7c8a
 *   0x081d7c80  cmp r3, #2
 *   0x081d7c82  beq #0x81d7c8a
 *   0x081d7c84  cmp r3, #0
 *   0x081d7c86  bne.w #0x81d81de
 *   0x081d7c8a  strb.w r3, [r4, #0x72]
 *   0x081d7c8e  ldrb.w r3, [r4, #0x6b]
 *   0x081d7c92  cmp r3, #2
 *   0x081d7c94  bne #0x81d7caa
 *   0x081d7c96  ldrb r3, [r5, #0x10]
 *   0x081d7c98  cmp r3, #1
 *   0x081d7c9a  beq #0x81d7ca6
 *   0x081d7c9c  cmp r3, #2
 *   0x081d7c9e  beq #0x81d7ca6
 *   0x081d7ca0  cmp r3, #0
 *   0x081d7ca2  bne.w #0x81d81e4
 *   0x081d7ca6  strb.w r3, [r4, #0x73]
 *   0x081d7caa  ldrb.w r3, [r4, #0x6c]
 *   0x081d7cae  cmp r3, #2
 *   0x081d7cb0  bne #0x81d7cc6
 *   0x081d7cb2  ldrb r3, [r5, #0x12]
 *   0x081d7cb4  cmp r3, #1
 *   0x081d7cb6  beq #0x81d7cc2
 *   0x081d7cb8  cmp r3, #2
 *   0x081d7cba  beq #0x81d7cc2
 *   0x081d7cbc  cmp r3, #0
 *   0x081d7cbe  bne.w #0x81d81ea
 *   0x081d7cc2  strb.w r3, [r4, #0x74]
 *   0x081d7cc6  ldrb.w r3, [r4, #0x6d]
 *   0x081d7cca  cmp r3, #2
 *   0x081d7ccc  bne #0x81d7ce2
 *   0x081d7cce  ldrb r3, [r5, #0x14]
 *   0x081d7cd0  cmp r3, #1
 *   0x081d7cd2  beq #0x81d7cde
 *   0x081d7cd4  cmp r3, #2
 *   0x081d7cd6  beq #0x81d7cde
 *   0x081d7cd8  cmp r3, #0
 *   0x081d7cda  bne.w #0x81d81f0
 *   0x081d7cde  strb.w r3, [r4, #0x75]
 *   0x081d7ce2  ldrb r3, [r5, #0x17]
 *   0x081d7ce4  subs r2, r3, #2
 *   0x081d7ce6  rsbs r3, r2, #0
 *   0x081d7ce8  adcs r3, r2
 *   0x081d7cea  strb.w r3, [r4, #0x80]
 *   0x081d7cee  ldrb r3, [r5, #8]
 *   0x081d7cf0  movs r1, #0
 *   0x081d7cf2  subs r3, r3, r1
 *   0x081d7cf4  it ne
 *   0x081d7cf6  movs r3, #1
 *   0x081d7cf8  strb.w r3, [r4, #0x81]
 *   0x081d7cfc  ldrb r3, [r5, #0x1d]
 *   0x081d7cfe  strb.w r3, [r4, #0x82]
 *   0x081d7d02  strb.w r3, [r4, #0x83]
 *   0x081d7d06  ldrb r3, [r5, #0x1e]
 *   0x081d7d08  strb.w r3, [r4, #0x84]
 *   0x081d7d0c  strb.w r3, [r4, #0x85]
 *   0x081d7d10  ldrb r3, [r5, #0x1f]
 *   0x081d7d12  strb.w r1, [r4, #0x7f]
 *   0x081d7d16  strb.w r3, [r4, #0x86]
 *   0x081d7d1a  strb.w r3, [r4, #0x87]
 *   0x081d7d1e  movs r2, #3
 *   0x081d7d20  add.w r0, r4, #0xd8
 *   0x081d7d24  bl #0x82665c0
 *   0x081d7d28  ldr r5, [pc, #0x148]
 *   0x081d7d2a  ldrb r3, [r5]
 *   0x081d7d2c  cmp r3, #0
 *   0x081d7d2e  beq.w #0x81d82a4
 *   0x081d7d32  ldrb r0, [r5, #4]
 *   0x081d7d34  add.w r1, sp, #0x1f
 *   0x081d7d38  bl #0x81ce868
 *   0x081d7d3c  cmp r0, #0
 *   0x081d7d3e  bne.w #0x81d81f6
 *   0x081d7d42  ldrb.w r3, [sp, #0x1f]
 *   0x081d7d46  cmp r3, #1
 *   0x081d7d48  ite eq
 *   0x081d7d4a  ldrb r3, [r5, #2]
 *   0x081d7d4c  ldrb r3, [r5, #3]
 *   0x081d7d4e  lsrs r3, r3, #4
 *   0x081d7d50  subs r3, #1
 *   0x081d7d52  cmp r3, #4
 *   0x081d7d54  bhi.w #0x81d8200
 *   0x081d7d58  tbh [pc, r3, lsl #1]
 *   0x081d7d7a  ldr r0, [pc, #0x100]
 *   0x081d7d7c  bl #0x8309e10
 *   0x081d7d80  mov.w r0, #-1
 *   0x081d7d84  add sp, #0x24
 *   0x081d7d86  pop.w {r4, r5, r6, r7, r8, sb, pc}
 *   0x081d8034  ldr r3, [r7, #4]!
 *   0x081d8038  ands r2, r3, #0x31000
 *   0x081d803c  beq.w #0x81d81a4
 *   0x081d8040  mov.w r3, #0x3e80
 *   0x081d8044  str.w r3, [r4, #0xe0]
 *   0x081d8048  movs r3, #1
 *   0x081d804a  strb.w r3, [r4, #0xdb]
 *   0x081d804e  ldr r3, [r7, #0x48]
 *   0x081d8050  lsls r1, r3, #0x1f
 *   0x081d8052  bpl #0x81d80a2
 *   0x081d8054  ldrb.w r3, [r5, #0x36]
 *   0x081d8058  cbz r3, #0x81d805e
 *   0x081d805a  cmp r3, #1
 *   0x081d805c  bne #0x81d8062
 *   0x081d805e  strb.w r3, [r4, #0xa8]
 *   0x081d8062  ldrb.w r3, [r5, #0x2e]
 *   0x081d8066  strb.w r3, [r4, #0xa0]
 *   0x081d806a  ldrb.w r3, [r5, #0x32]
 *   0x081d806e  strb.w r3, [r4, #0xa4]
 *   0x081d8072  ldrb.w r3, [r5, #0x76]
 *   0x081d8076  cmp r3, #2
 *   0x081d8078  beq #0x81d8090
 *   0x081d807a  cmp r3, #3
 *   0x081d807c  beq #0x81d8094
 *   0x081d807e  cmp r3, #1
 *   0x081d8080  bne #0x81d809a
 *   0x081d8082  movw r3, #0xbb80
 *   0x081d8086  str.w r3, [r4, #0x90]
 *   0x081d808a  str.w r3, [r4, #0xdc]
 *   0x081d808e  b #0x81d7bb8
 *   0x081d8090  ldr r3, [pc, #0x10c]
 *   0x081d8092  b #0x81d8086
 *   0x081d8094  mov.w r3, #0x7d00
 *   0x081d8098  b #0x81d8086
 *   0x081d809a  movs r3, #0
 *   0x081d809c  str.w r3, [r4, #0x90]
 *   0x081d80a0  b #0x81d7bb8
 *   0x081d80a2  lsls r2, r3, #0x1e
 *   0x081d80a4  bpl #0x81d80f0
 *   0x081d80a6  ldrb.w r3, [r5, #0x37]
 *   0x081d80aa  cbz r3, #0x81d80b0
 *   0x081d80ac  cmp r3, #1
 *   0x081d80ae  bne #0x81d80b4
 *   0x081d80b0  strb.w r3, [r4, #0xa9]
 *   0x081d80b4  ldrb.w r3, [r5, #0x2f]
 *   0x081d80b8  strb.w r3, [r4, #0xa1]
 *   0x081d80bc  ldrb.w r3, [r5, #0x33]
 *   0x081d80c0  strb.w r3, [r4, #0xa5]
 *   0x081d80c4  ldrb.w r3, [r5, #0x77]
 *   0x081d80c8  cmp r3, #2
 *   0x081d80ca  beq #0x81d80de
 *   0x081d80cc  cmp r3, #3
 *   0x081d80ce  beq #0x81d80e2
 *   0x081d80d0  cmp r3, #1
 *   0x081d80d2  bne #0x81d80e8
 *   0x081d80d4  movw r3, #0xbb80
 *   0x081d80d8  str.w r3, [r4, #0x94]
 *   0x081d80dc  b #0x81d808a
 *   0x081d80de  ldr r3, [pc, #0xc0]
 *   0x081d80e0  b #0x81d80d8
 *   0x081d80e2  mov.w r3, #0x7d00
 *   0x081d80e6  b #0x81d80d8
 *   0x081d80e8  movs r3, #0
 *   0x081d80ea  str.w r3, [r4, #0x94]
 *   0x081d80ee  b #0x81d7bb8
 *   0x081d80f0  lsls r0, r3, #0x1d
 *   0x081d80f2  bpl #0x81d813e
 *   0x081d80f4  ldrb.w r3, [r5, #0x38]
 *   0x081d80f8  cbz r3, #0x81d80fe
 *   0x081d80fa  cmp r3, #1
 *   0x081d80fc  bne #0x81d8102
 *   0x081d80fe  strb.w r3, [r4, #0xaa]
 *   0x081d8102  ldrb.w r3, [r5, #0x30]
 *   0x081d8106  strb.w r3, [r4, #0xa2]
 *   0x081d810a  ldrb.w r3, [r5, #0x34]
 *   0x081d810e  strb.w r3, [r4, #0xa6]
 *   0x081d8112  ldrb.w r3, [r5, #0x78]
 *   0x081d8116  cmp r3, #2
 *   0x081d8118  beq #0x81d812c
 *   0x081d811a  cmp r3, #3
 *   0x081d811c  beq #0x81d8130
 *   0x081d811e  cmp r3, #1
 *   0x081d8120  bne #0x81d8136
 *   0x081d8122  movw r3, #0xbb80
 *   0x081d8126  str.w r3, [r4, #0x98]
 *   0x081d812a  b #0x81d808a
 *   0x081d812c  ldr r3, [pc, #0x70]
 *   0x081d812e  b #0x81d8126
 *   0x081d8130  mov.w r3, #0x7d00
 *   0x081d8134  b #0x81d8126
 *   0x081d8136  movs r3, #0
 *   0x081d8138  str.w r3, [r4, #0x98]
 *   0x081d813c  b #0x81d7bb8
 *   0x081d813e  lsls r1, r3, #0x1c
 *   0x081d8140  bpl.w #0x81d7bb8
 *   0x081d8144  ldrb.w r3, [r5, #0x39]
 *   0x081d8148  cbz r3, #0x81d814e
 *   0x081d814a  cmp r3, #1
 *   0x081d814c  bne #0x81d8152
 *   0x081d814e  strb.w r3, [r4, #0xab]
 *   0x081d8152  ldrb.w r3, [r5, #0x31]
 *   0x081d8156  strb.w r3, [r4, #0xa3]
 *   0x081d815a  ldrb.w r3, [r5, #0x35]
 *   0x081d815e  strb.w r3, [r4, #0xa7]
 *   0x081d8162  ldrb.w r3, [r5, #0x79]
 *   0x081d8166  cmp r3, #2
 *   0x081d8168  beq #0x81d817c
 *   0x081d816a  cmp r3, #3
 *   0x081d816c  beq #0x81d8180
 *   0x081d816e  cmp r3, #1
 *   0x081d8170  bne #0x81d8186
 *   0x081d8172  movw r3, #0xbb80
 *   0x081d8176  str.w r3, [r4, #0x9c]
 *   0x081d817a  b #0x81d808a
 *   0x081d817c  ldr r3, [pc, #0x20]
 *   0x081d817e  b #0x81d8176
 *   0x081d8180  mov.w r3, #0x7d00
 *   0x081d8184  b #0x81d8176
 *   0x081d8186  movs r3, #0
 *   0x081d8188  str.w r3, [r4, #0x9c]
 *   0x081d818c  b #0x81d7bb8
 *   0x081d81a4  cmp.w r3, #0x2000
 *   0x081d81a8  bne.w #0x81d7bb8
 *   0x081d81ac  ldrb.w r3, [r5, #0x3a]
 *   0x081d81b0  strb.w r3, [r4, #0x8d]
 *   0x081d81b4  ldrb.w r3, [r5, #0x3b]
 *   0x081d81b8  strb.w r3, [r4, #0x8e]
 *   0x081d81bc  ldrb.w r3, [r5, #0x3c]
 *   0x081d81c0  ldr r0, [pc, #0x124]
 *   0x081d81c2  strb.w r3, [r4, #0x8f]
 *   0x081d81c6  mov r1, sb
 *   0x081d81c8  bl #0x8309260
 *   0x081d81cc  b #0x81d7bb8
 *   0x081d81ce  ldrb r1, [r5, #0x16]
 *   0x081d81d0  b #0x81d7c32
 *   0x081d81d2  ldr r1, [pc, #0x118]
 *   0x081d81d4  movs r2, #0
 *   0x081d81d6  b #0x81d7d7a
 *   0x081d81d8  ldr r1, [pc, #0x114]
 *   0x081d81da  movs r2, #0
 *   0x081d81dc  b #0x81d7d7a
 *   0x081d81de  ldr r1, [pc, #0x114]
 *   0x081d81e0  movs r2, #0
 *   0x081d81e2  b #0x81d7d7a
 *   0x081d81e4  ldr r1, [pc, #0x110]
 *   0x081d81e6  movs r2, #0
 *   0x081d81e8  b #0x81d7d7a
 *   0x081d81ea  ldr r1, [pc, #0x110]
 *   0x081d81ec  movs r2, #0
 *   0x081d81ee  b #0x81d7d7a
 *   0x081d81f0  ldr r1, [pc, #0x10c]
 *   0x081d81f2  movs r2, #0
 *   0x081d81f4  b #0x81d7d7a
 *   0x081d81f6  ldr r1, [pc, #0x10c]
 *   0x081d81f8  ldr r0, [pc, #0xec]
 *   0x081d81fa  movs r2, #0
 *   0x081d81fc  bl #0x8309260
 *   0x081d8200  movs r3, #0
 *   0x081d8202  ldr r1, [pc, #0x104]
 *   0x081d8204  ldr r0, [pc, #0xe0]
 *   0x081d8206  str r3, [r4, #0x40]
 *   0x081d8208  movs r2, #1
 *   0x081d820a  mov r3, r6
 *   0x081d820c  bl #0x8309260
 *   0x081d8210  ldr r3, [r4, #0x14]
 *   0x081d8212  str r3, [sp, #0x10]
 *   0x081d8214  ldr r3, [r4, #0x10]
 *   0x081d8216  str r3, [sp, #0xc]
 *   0x081d8218  ldr r3, [r4, #0xc]
 *   0x081d821a  str r3, [sp, #8]
 *   0x081d821c  ldr r3, [r4, #8]
 *   0x081d821e  str r3, [sp, #4]
 *   0x081d8220  ldr r3, [r4, #4]
 *   0x081d8222  ldr r1, [pc, #0xe8]
 *   0x081d8224  ldr r0, [pc, #0xc0]
 *   0x081d8226  str r3, [sp]
 *   0x081d8228  movs r2, #6
 *   0x081d822a  ldr r3, [r4]
 *   0x081d822c  ldr r7, [pc, #0xe0]
 *   0x081d822e  ldr.w r8, [pc, #0xb8]
 *   0x081d8232  bl #0x8309260
 *   0x081d8236  ldr r3, [r4, #0x5c]
 *   0x081d8238  str r3, [sp, #0x10]
 *   0x081d823a  ldr r3, [r4, #0x58]
 *   0x081d823c  str r3, [sp, #0xc]
 *   0x081d823e  ldr r3, [r4, #0x54]
 *   0x081d8240  str r3, [sp, #8]
 *   0x081d8242  ldr r3, [r4, #0x50]
 *   0x081d8244  str r3, [sp, #4]
 *   0x081d8246  ldr r3, [r4, #0x4c]
 *   0x081d8248  ldr r1, [pc, #0xc8]
 *   0x081d824a  ldr r0, [pc, #0x9c]
 *   0x081d824c  str r3, [sp]
 *   0x081d824e  movs r2, #6
 *   0x081d8250  ldr r3, [r4, #0x48]
 *   0x081d8252  bl #0x8309260
 *   0x081d8256  ldrb.w r3, [r4, #0x81]
 *   0x081d825a  ldr r1, [pc, #0xbc]
 *   0x081d825c  ldr r0, [pc, #0x88]
 *   0x081d825e  movs r2, #1
 *   0x081d8260  bl #0x8309260
 *   0x081d8264  ldrb.w r3, [r4, #0x80]
 *   0x081d8268  str r3, [sp]
 *   0x081d826a  ldr r1, [pc, #0xb0]
 *   0x081d826c  ldrb.w r3, [r4, #0x7e]
 *   0x081d8270  ldr r0, [pc, #0x74]
 *   0x081d8272  movs r2, #2
 *   0x081d8274  bl #0x8309260
 *   0x081d8278  add.w r6, r4, #0x79
 *   0x081d827c  movs r5, #0
 *   0x081d827e  cmp r5, #5
 *   0x081d8280  bne #0x81d82bc
 *   0x081d8282  ldr r7, [pc, #0x9c]
 *   0x081d8284  ldr.w r8, [pc, #0x60]
 *   0x081d8288  add.w r6, r4, #0x68
 *   0x081d828c  movs r5, #0
 *   0x081d828e  cmp r5, #6
 *   0x081d8290  bne #0x81d82d2
 *   0x081d8292  ldr r0, [pc, #0x54]
 *   0x081d8294  ldr.w r3, [r4, #0xd0]
 *   0x081d8298  ldr r1, [pc, #0x88]
 *   0x081d829a  movs r2, #1
 *   0x081d829c  bl #0x8309260
 *   0x081d82a0  movs r0, #0
 *   0x081d82a2  b #0x81d7d84
 *   0x081d82a4  ldrb r3, [r5, #1]
 *   0x081d82a6  b #0x81d7d4e
 *   0x081d82a8  movs r3, #3
 *   0x081d82aa  b #0x81d8202
 *   0x081d82ac  movs r3, #4
 *   0x081d82ae  b #0x81d8202
 *   0x081d82b0  movs r3, #2
 *   0x081d82b2  b #0x81d8202
 *   0x081d82b4  movs r3, #5
 *   0x081d82b6  b #0x81d8202
 *   0x081d82b8  movs r3, #6
 *   0x081d82ba  b #0x81d8202
 *   0x081d82bc  ldrb r3, [r6], #1
 *   0x081d82c0  str r3, [sp]
 *   0x081d82c2  movs r2, #2
 *   0x081d82c4  mov r3, r5
 *   0x081d82c6  mov r1, r7
 *   0x081d82c8  mov r0, r8
 *   0x081d82ca  bl #0x8309260
 *   0x081d82ce  adds r5, #1
 *   0x081d82d0  b #0x81d827e
 *   0x081d82d2  ldrb r3, [r6], #1
 *   0x081d82d6  str r3, [sp]
 *   0x081d82d8  movs r2, #2
 *   0x081d82da  mov r3, r5
 *   0x081d82dc  mov r1, r7
 *   0x081d82de  mov r0, r8
 *   0x081d82e0  bl #0x8309260
 *   0x081d82e4  adds r5, #1
 *   0x081d82e6  b #0x81d828e
 * Proof decides: this file converts nothing until the ae2_probe
 * ladder records C-byte or C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081ce868(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081d77e8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082665c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309e10(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t fn_081d7ba0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L081d7ba0;
L081d7ba0:
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 208)) = (uint32_t)r3;
    r0 = r4;
    r0 = ext_081d77e8(r0, r1, r2, r3);
    r5 = 0x1420A09Cu;
    r9 = 0x0600A94Bu;
    { int64_t _d = (int64_t)(r4) - (0x00000004u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000004u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = _res;
    r8 = r4 + 0x0000001Cu;
L081d7bb8:
    { int64_t _d = (int64_t)(r8) - (r7);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (r7)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081d8034;
L081d7bbe:
    r5 = 0x1420A09Cu;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 176));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 9));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 104)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 11));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 105)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 13));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 106)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 15));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 107)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 17));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 108)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 19));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 109)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 5));
    r12 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 6));
    r7 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 7));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 123)) = (uint8_t)r3;
    r3 = sh_lsl(r3, 0x00000008u);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 3));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 124)) = (uint8_t)r0;
    r3 = (r3 | sh_lsl(r12, 4u));
    r3 = (r3 | r7);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = (r3 | sh_lsl(r0, 12u));
    r3 = (r3 | sh_lsl(r1, 16u));
    r3 = (r3 | r2);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 121)) = (uint8_t)r7;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 122)) = (uint8_t)r12;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 125)) = (uint8_t)r1;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 176)) = (uint32_t)r3;
    r0 = r4 + 0x0000008Au;
    r2 = 0x00000003u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { int64_t _d = (int64_t)(r6) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000000u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081d81ce;
L081d7c2a:
    { int64_t _d = (int64_t)(r6) - (0x00000006u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000006u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081d81ce;
L081d7c30:
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 21));
L081d7c32:
    r0 = ext_082665c0(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r6) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000000u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081d7d28;
L081d7c3a:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 104));
    { int64_t _d = (int64_t)(r3) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000002u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081d7c56;
L081d7c42:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 10));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081d7c52;
L081d7c48:
    { int64_t _d = (int64_t)(r3) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000002u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081d7c52;
L081d7c4c:
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081d81d2;
L081d7c52:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 112)) = (uint8_t)r3;
L081d7c56:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 105));
    { int64_t _d = (int64_t)(r3) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000002u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081d7c72;
L081d7c5e:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 12));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081d7c6e;
L081d7c64:
    { int64_t _d = (int64_t)(r3) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000002u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081d7c6e;
L081d7c68:
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081d81d8;
L081d7c6e:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 113)) = (uint8_t)r3;
L081d7c72:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 106));
    { int64_t _d = (int64_t)(r3) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000002u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081d7c8e;
L081d7c7a:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 14));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081d7c8a;
L081d7c80:
    { int64_t _d = (int64_t)(r3) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000002u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081d7c8a;
L081d7c84:
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081d81de;
L081d7c8a:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 114)) = (uint8_t)r3;
L081d7c8e:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 107));
    { int64_t _d = (int64_t)(r3) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000002u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081d7caa;
L081d7c96:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 16));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081d7ca6;
L081d7c9c:
    { int64_t _d = (int64_t)(r3) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000002u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081d7ca6;
L081d7ca0:
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081d81e4;
L081d7ca6:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 115)) = (uint8_t)r3;
L081d7caa:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 108));
    { int64_t _d = (int64_t)(r3) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000002u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081d7cc6;
L081d7cb2:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 18));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081d7cc2;
L081d7cb8:
    { int64_t _d = (int64_t)(r3) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000002u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081d7cc2;
L081d7cbc:
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081d81ea;
L081d7cc2:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 116)) = (uint8_t)r3;
L081d7cc6:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 109));
    { int64_t _d = (int64_t)(r3) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000002u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081d7ce2;
L081d7cce:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 20));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081d7cde;
L081d7cd4:
    { int64_t _d = (int64_t)(r3) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000002u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081d7cde;
L081d7cd8:
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081d81f0;
L081d7cde:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 117)) = (uint8_t)r3;
L081d7ce2:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 23));
    { int64_t _d = (int64_t)(r3) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000002u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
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
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 128)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 8));
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { int64_t _d = (int64_t)(r3) - (r1);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r1)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r3 = 0x00000001u;
    }
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 129)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 29));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 130)) = (uint8_t)r3;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 131)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 30));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 132)) = (uint8_t)r3;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 133)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 31));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 127)) = (uint8_t)r1;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 134)) = (uint8_t)r3;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 135)) = (uint8_t)r3;
    r2 = 0x00000003u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r4 + 0x000000D8u;
    r0 = ext_082665c0(r0, r1, r2, r3);
L081d7d28:
    r5 = 0x14209F7Au;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081d82a4;
L081d7d32:
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    r1 = (uint32_t)(uintptr_t)(_frame + 1024) + 0x0000001Fu;
    r0 = ext_081ce868(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081d81f6;
L081d7d42:
    r3 = *(volatile uint8_t *)((_frame + 1055));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 2));
    }
    if (!fZ) {
        r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 3));
    }
L081d7d4e:
    r3 = sh_lsr(r3, 0x00000004u);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    { int64_t _d = (int64_t)(r3) - (0x00000004u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000004u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L081d8200;
L081d7d58:
    switch (r3) {
    case 0: goto L081d82a8;
    case 1: goto L081d82ac;
    case 2: goto L081d82b0;
    case 3: goto L081d82b4;
    case 4: goto L081d82b8;
    default: return r0; }
L081d7d7a:
    r0 = 0x08339318u;
    r0 = ext_08309e10(r0, r1, r2, r3);
    r0 = 0xFFFFFFFFu;
L081d7d84:
    r4 = *(uint32_t *)(_frame + 1060);
    r5 = *(uint32_t *)(_frame + 1064);
    r6 = *(uint32_t *)(_frame + 1068);
    r7 = *(uint32_t *)(_frame + 1072);
    r8 = *(uint32_t *)(_frame + 1076);
    r9 = *(uint32_t *)(_frame + 1080);
    return r0;
L081d8034:
    _ea = (uintptr_t)(((uint8_t *)(uintptr_t)r7 + 4));
    r3 = *(volatile uint32_t *)(((uint8_t *)_ea));
    r7 = (uint32_t)_ea;
    r2 = (r3 & 0x00031000u);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081d81a4;
L081d8040:
    r3 = 0x00003E80u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 224)) = (uint32_t)r3;
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 219)) = (uint8_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 72));
    r1 = sh_lsl(r3, 0x0000001Fu);
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L081d80a2;
L081d8054:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 54));
    if (r3 == 0) goto L081d805e;
L081d805a:
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081d8062;
L081d805e:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 168)) = (uint8_t)r3;
L081d8062:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 46));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 160)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 50));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 164)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 118));
    { int64_t _d = (int64_t)(r3) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000002u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081d8090;
L081d807a:
    { int64_t _d = (int64_t)(r3) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000003u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081d8094;
L081d807e:
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081d809a;
L081d8082:
    r3 = 0xBB80u;
L081d8086:
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 144)) = (uint32_t)r3;
L081d808a:
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 220)) = (uint32_t)r3;
    goto L081d7bb8;
L081d8090:
    r3 = 0x00017700u;
    goto L081d8086;
L081d8094:
    r3 = 0x00007D00u;
    goto L081d8086;
L081d809a:
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 144)) = (uint32_t)r3;
    goto L081d7bb8;
L081d80a2:
    r2 = sh_lsl(r3, 0x0000001Eu);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L081d80f0;
L081d80a6:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 55));
    if (r3 == 0) goto L081d80b0;
L081d80ac:
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081d80b4;
L081d80b0:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 169)) = (uint8_t)r3;
L081d80b4:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 47));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 161)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 51));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 165)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 119));
    { int64_t _d = (int64_t)(r3) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000002u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081d80de;
L081d80cc:
    { int64_t _d = (int64_t)(r3) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000003u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081d80e2;
L081d80d0:
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081d80e8;
L081d80d4:
    r3 = 0xBB80u;
L081d80d8:
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 148)) = (uint32_t)r3;
    goto L081d808a;
L081d80de:
    r3 = 0x00017700u;
    goto L081d80d8;
L081d80e2:
    r3 = 0x00007D00u;
    goto L081d80d8;
L081d80e8:
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 148)) = (uint32_t)r3;
    goto L081d7bb8;
L081d80f0:
    r0 = sh_lsl(r3, 0x0000001Du);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L081d813e;
L081d80f4:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 56));
    if (r3 == 0) goto L081d80fe;
L081d80fa:
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081d8102;
L081d80fe:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 170)) = (uint8_t)r3;
L081d8102:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 48));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 162)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 52));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 166)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 120));
    { int64_t _d = (int64_t)(r3) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000002u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081d812c;
L081d811a:
    { int64_t _d = (int64_t)(r3) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000003u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081d8130;
L081d811e:
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081d8136;
L081d8122:
    r3 = 0xBB80u;
L081d8126:
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 152)) = (uint32_t)r3;
    goto L081d808a;
L081d812c:
    r3 = 0x00017700u;
    goto L081d8126;
L081d8130:
    r3 = 0x00007D00u;
    goto L081d8126;
L081d8136:
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 152)) = (uint32_t)r3;
    goto L081d7bb8;
L081d813e:
    r1 = sh_lsl(r3, 0x0000001Cu);
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L081d7bb8;
L081d8144:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 57));
    if (r3 == 0) goto L081d814e;
L081d814a:
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081d8152;
L081d814e:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 171)) = (uint8_t)r3;
L081d8152:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 49));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 163)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 53));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 167)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 121));
    { int64_t _d = (int64_t)(r3) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000002u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081d817c;
L081d816a:
    { int64_t _d = (int64_t)(r3) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000003u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081d8180;
L081d816e:
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081d8186;
L081d8172:
    r3 = 0xBB80u;
L081d8176:
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 156)) = (uint32_t)r3;
    goto L081d808a;
L081d817c:
    r3 = 0x00017700u;
    goto L081d8176;
L081d8180:
    r3 = 0x00007D00u;
    goto L081d8176;
L081d8186:
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 156)) = (uint32_t)r3;
    goto L081d7bb8;
L081d81a4:
    { int64_t _d = (int64_t)(r3) - (0x00002000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00002000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081d7bb8;
L081d81ac:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 58));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 141)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 59));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 142)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 60));
    r0 = 0x08339318u;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 143)) = (uint8_t)r3;
    r1 = r9;
    r0 = ext_08309260(r0, r1, r2, r3);
    goto L081d7bb8;
L081d81ce:
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 22));
    goto L081d7c32;
L081d81d2:
    r1 = 0x0600A98Eu;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L081d7d7a;
L081d81d8:
    r1 = 0x0600A9D3u;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L081d7d7a;
L081d81de:
    r1 = 0x0600AA18u;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L081d7d7a;
L081d81e4:
    r1 = 0x0600AA5Du;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L081d7d7a;
L081d81ea:
    r1 = 0x0600AAA2u;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L081d7d7a;
L081d81f0:
    r1 = 0x0600AAE7u;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L081d7d7a;
L081d81f6:
    r1 = 0x0600AB2Cu;
    r0 = 0x08339318u;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
L081d8200:
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L081d8202:
    r1 = 0x0600AB75u;
    r0 = 0x08339318u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 64)) = (uint32_t)r3;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r6;
    r0 = ext_08309260(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 20));
    *(volatile uint32_t *)((_frame + 1040)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 16));
    *(volatile uint32_t *)((_frame + 1036)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 12));
    *(volatile uint32_t *)((_frame + 1032)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 8));
    *(volatile uint32_t *)((_frame + 1028)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    r1 = 0x0600ABACu;
    r0 = 0x08339318u;
    *(volatile uint32_t *)((_frame + 1024)) = (uint32_t)r3;
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4));
    r7 = 0x0600AD6Fu;
    r8 = 0x08339318u;
    r0 = ext_08309260(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 92));
    *(volatile uint32_t *)((_frame + 1040)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 88));
    *(volatile uint32_t *)((_frame + 1036)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 84));
    *(volatile uint32_t *)((_frame + 1032)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 80));
    *(volatile uint32_t *)((_frame + 1028)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 76));
    r1 = 0x0600AC40u;
    r0 = 0x08339318u;
    *(volatile uint32_t *)((_frame + 1024)) = (uint32_t)r3;
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 72));
    r0 = ext_08309260(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 129));
    r1 = 0x0600ACE6u;
    r0 = 0x08339318u;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 128));
    *(volatile uint32_t *)((_frame + 1024)) = (uint32_t)r3;
    r1 = 0x0600AD22u;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 126));
    r0 = 0x08339318u;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r6 = r4 + 0x00000079u;
    r5 = 0x00000000u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L081d827e:
    { int64_t _d = (int64_t)(r5) - (0x00000005u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000005u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081d82bc;
L081d8282:
    r7 = 0x0600ADA8u;
    r8 = 0x08339318u;
    r6 = r4 + 0x00000068u;
    r5 = 0x00000000u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L081d828e:
    { int64_t _d = (int64_t)(r5) - (0x00000006u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000006u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081d82d2;
L081d8292:
    r0 = 0x08339318u;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 208));
    r1 = 0x0600ADE1u;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L081d7d84;
L081d82a4:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 1));
    goto L081d7d4e;
L081d82a8:
    r3 = 0x00000003u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L081d8202;
L081d82ac:
    r3 = 0x00000004u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L081d8202;
L081d82b0:
    r3 = 0x00000002u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L081d8202;
L081d82b4:
    r3 = 0x00000005u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L081d8202;
L081d82b8:
    r3 = 0x00000006u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L081d8202;
L081d82bc:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6));
    r6 += 1;
    *(volatile uint32_t *)((_frame + 1024)) = (uint32_t)r3;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r5;
    r1 = r7;
    r0 = r8;
    r0 = ext_08309260(r0, r1, r2, r3);
    { uint64_t _s = (uint64_t)(r5) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    goto L081d827e;
L081d82d2:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6));
    r6 += 1;
    *(volatile uint32_t *)((_frame + 1024)) = (uint32_t)r3;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r5;
    r1 = r7;
    r0 = r8;
    r0 = ext_08309260(r0, r1, r2, r3);
    { uint64_t _s = (uint64_t)(r5) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    goto L081d828e;
    return r0;
}

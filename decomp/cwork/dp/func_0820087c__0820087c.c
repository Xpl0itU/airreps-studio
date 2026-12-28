/*
 * func_0820087c — S865 CM4 image, flash 0x0820087C, 1188 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x0820087c  push.w {r4, r5, r6, r7, r8, lr}
 *   0x08200880  and r3, r0, #0xff000000
 *   0x08200884  cmp.w r3, #0x10000000
 *   0x08200888  sub sp, #0x30
 *   0x0820088a  mov r4, r0
 *   0x0820088c  mov r6, r1
 *   0x0820088e  mov r5, r2
 *   0x08200890  beq #0x82008a2
 *   0x08200892  cmp.w r3, #0x28000000
 *   0x08200896  beq.w #0x8200bfc
 *   0x0820089a  movs r0, #0
 *   0x0820089c  add sp, #0x30
 *   0x0820089e  pop.w {r4, r5, r6, r7, r8, pc}
 *   0x082008a2  mov r3, r0
 *   0x082008a4  str r1, [sp]
 *   0x082008a6  ldr r0, [pc, #0x2d0]
 *   0x082008a8  ldr r1, [pc, #0x2d0]
 *   0x082008aa  movs r2, #2
 *   0x082008ac  bl #0x8309260
 *   0x082008b0  ldr r3, [pc, #0x2cc]
 *   0x082008b2  ldr r3, [r3]
 *   0x082008b4  cbz r3, #0x82008be
 *   0x082008b6  ldr r2, [pc, #0x2cc]
 *   0x082008b8  ldr r3, [r2]
 *   0x082008ba  mov r8, r2
 *   0x082008bc  cbnz r3, #0x82008ca
 *   0x082008be  ldr r1, [pc, #0x2c8]
 *   0x082008c0  movs r2, #0
 *   0x082008c2  ldr r0, [pc, #0x2b4]
 *   0x082008c4  bl #0x8309260
 *   0x082008c8  b #0x820089a
 *   0x082008ca  ldr r2, [pc, #0x2c0]
 *   0x082008cc  cmp r4, r2
 *   0x082008ce  bhi #0x82008f8
 *   0x082008d0  subs r2, #2
 *   0x082008d2  cmp r4, r2
 *   0x082008d4  bhi.w #0x8200b6a
 *   0x082008d8  subs r2, #0xc
 *   0x082008da  cmp r4, r2
 *   0x082008dc  beq #0x8200912
 *   0x082008de  adds r2, #8
 *   0x082008e0  cmp r4, r2
 *   0x082008e2  bne #0x820089a
 *   0x082008e4  ldrb r2, [r3, #4]
 *   0x082008e6  lsls r1, r2, #0x1e
 *   0x082008e8  bpl #0x820089a
 *   0x082008ea  bic r2, r2, #2
 *   0x082008ee  ldrb r0, [r3, #3]
 *   0x082008f0  strb r2, [r3, #4]
 *   0x082008f2  bl #0x82773ec
 *   0x082008f6  b #0x820089a
 *   0x082008f8  ldr r3, [pc, #0x294]
 *   0x082008fa  cmp r4, r3
 *   0x082008fc  beq.w #0x8200b6a
 *   0x08200900  adds r3, #8
 *   0x08200902  cmp r4, r3
 *   0x08200904  bne #0x820089a
 *   0x08200906  cmp r5, #0
 *   0x08200908  bne.w #0x8200bd8
 *   0x0820090c  ldr r1, [pc, #0x284]
 *   0x0820090e  mov r2, r5
 *   0x08200910  b #0x82008c2
 *   0x08200912  cbnz r5, #0x820091a
 *   0x08200914  ldr r1, [pc, #0x280]
 *   0x08200916  mov r2, r5
 *   0x08200918  b #0x82008c2
 *   0x0820091a  ldr r1, [r5, #8]
 *   0x0820091c  movs r0, #1
 *   0x0820091e  bl #0x81fed7c
 *   0x08200922  mov r4, r0
 *   0x08200924  bl #0x8221b84
 *   0x08200928  ldr r3, [r5]
 *   0x0820092a  ldr r1, [pc, #0x270]
 *   0x0820092c  strd r6, r3, [sp, #4]
 *   0x08200930  ldrh r3, [r5, #4]
 *   0x08200932  str r3, [sp]
 *   0x08200934  movs r2, #4
 *   0x08200936  mov r7, r0
 *   0x08200938  mov r3, r4
 *   0x0820093a  ldr r0, [pc, #0x23c]
 *   0x0820093c  bl #0x8309260
 *   0x08200940  ldr r1, [pc, #0x25c]
 *   0x08200942  ldr r0, [r5, #8]
 *   0x08200944  movs r2, #6
 *   0x08200946  bl #0x820c214
 *   0x0820094a  cbnz r0, #0x8200952
 *   0x0820094c  ldr r0, [pc, #0x254]
 *   0x0820094e  bl #0x82011a4
 *   0x08200952  ldrsh.w r2, [r5, #4]
 *   0x08200956  ldrh r3, [r5, #4]
 *   0x08200958  cmp r2, #0
 *   0x0820095a  bge.w #0x8200a9e
 *   0x0820095e  cmp r6, #0
 *   0x08200960  beq #0x82009f2
 *   0x08200962  cmp r4, #0
 *   0x08200964  beq #0x820089a
 *   0x08200966  ldrb r3, [r4, #0x12]
 *   0x08200968  and r2, r3, #0xfd
 *   0x0820096c  cmp r2, #1
 *   0x0820096e  bne #0x8200982
 *   0x08200970  mov r1, r6
 *   0x08200972  mov r0, r4
 *   0x08200974  bl #0x81fff24
 *   0x08200978  cmp r6, #2
 *   0x0820097a  bne #0x820089a
 *   0x0820097c  ldr r1, [pc, #0x228]
 *   0x0820097e  movs r2, #0
 *   0x08200980  b #0x82008c2
 *   0x08200982  cmp r3, #4
 *   0x08200984  bhi #0x820089a
 *   0x08200986  ldr r0, [r5]
 *   0x08200988  movs r1, #6
 *   0x0820098a  bl #0x8275ff8
 *   0x0820098e  cmp r6, #0x2a
 *   0x08200990  bne #0x82009b8
 *   0x08200992  movs r2, #6
 *   0x08200994  add.w r1, r4, #0xc
 *   0x08200998  ldr r0, [pc, #0x210]
 *   0x0820099a  bl #0x8201174
 *   0x0820099e  ldr r3, [r4, #0x28]
 *   0x082009a0  ldr r2, [pc, #0x20c]
 *   0x082009a2  bic r3, r3, #0x100
 *   0x082009a6  str r3, [r2]
 *   0x082009a8  ldr r2, [pc, #0x208]
 *   0x082009aa  movs r3, #0
 *   0x082009ac  mov.w r1, #0x7d0
 *   0x082009b0  ldr r0, [pc, #0x204]
 *   0x082009b2  bl #0x82011d4
 *   0x082009b6  b #0x820089a
 *   0x082009b8  ldrh r3, [r5, #4]
 *   0x082009ba  cmp.w r3, #0x8000
 *   0x082009be  bne.w #0x820089a
 *   0x082009c2  cmp r6, #0x13
 *   0x082009c4  bne.w #0x820089a
 *   0x082009c8  ldr r1, [pc, #0x1f0]
 *   0x082009ca  ldr r0, [pc, #0x1ac]
 *   0x082009cc  movs r2, #0
 *   0x082009ce  bl #0x8309260
 *   0x082009d2  movs r2, #6
 *   0x082009d4  add.w r1, r4, #0xc
 *   0x082009d8  ldr r0, [pc, #0x1d0]
 *   0x082009da  bl #0x8201174
 *   0x082009de  ldr r3, [r4, #0x28]
 *   0x082009e0  ldr r2, [pc, #0x1cc]
 *   0x082009e2  bic r3, r3, #0x100
 *   0x082009e6  str r3, [r2]
 *   0x082009e8  mov.w r1, #0x258
 *   0x082009ec  ldr r2, [pc, #0x1c4]
 *   0x082009ee  movs r3, #0
 *   0x082009f0  b #0x82009b0
 *   0x082009f2  str r6, [sp, #0x1c]
 *   0x082009f4  strh.w r6, [sp, #0x20]
 *   0x082009f8  cbz r4, #0x8200a12
 *   0x082009fa  ldrb r3, [r4, #0x12]
 *   0x082009fc  cmp r3, #1
 *   0x082009fe  bne #0x8200a5c
 *   0x08200a00  ldr r1, [pc, #0x1bc]
 *   0x08200a02  ldr r0, [pc, #0x174]
 *   0x08200a04  mov r2, r6
 *   0x08200a06  bl #0x8309260
 *   0x08200a0a  ldr r0, [r5]
 *   0x08200a0c  bl #0x827601c
 *   0x08200a10  b #0x820089a
 *   0x08200a12  add r1, sp, #0x1c
 *   0x08200a14  movs r0, #1
 *   0x08200a16  bl #0x81fed7c
 *   0x08200a1a  mov r4, r0
 *   0x08200a1c  cbnz r0, #0x8200a5c
 *   0x08200a1e  bl #0x81feca4
 *   0x08200a22  mov r6, r0
 *   0x08200a24  cmp r0, #0
 *   0x08200a26  beq #0x8200a0a
 *   0x08200a28  ldr r1, [pc, #0x198]
 *   0x08200a2a  ldr r0, [pc, #0x14c]
 *   0x08200a2c  mov r2, r4
 *   0x08200a2e  bl #0x8309260
 *   0x08200a32  ldrb r3, [r6, #0x12]
 *   0x08200a34  cmp r3, #3
 *   0x08200a36  bne #0x8200a40
 *   0x08200a38  add.w r0, r6, #0xc
 *   0x08200a3c  bl #0x8275060
 *   0x08200a40  mov r1, r6
 *   0x08200a42  movs r0, #0
 *   0x08200a44  bl #0x81fec5c
 *   0x08200a48  movs r1, #0
 *   0x08200a4a  movs r2, #0x34
 *   0x08200a4c  mov r0, r6
 *   0x08200a4e  bl #0x820c1fc
 *   0x08200a52  mov r1, r5
 *   0x08200a54  mov r0, r6
 *   0x08200a56  bl #0x82006a4
 *   0x08200a5a  b #0x820089a
 *   0x08200a5c  ldrb r3, [r4, #0x12]
 *   0x08200a5e  cmp r3, #2
 *   0x08200a60  bne #0x8200a98
 *   0x08200a62  ldrb.w r3, [r4, #0x24]
 *   0x08200a66  ldr r0, [pc, #0x144]
 *   0x08200a68  bic r3, r3, #4
 *   0x08200a6c  add.w r1, r4, #0xc
 *   0x08200a70  strb.w r3, [r4, #0x24]
 *   0x08200a74  movs r2, #6
 *   0x08200a76  bl #0x820c1e6
 *   0x08200a7a  ldr r3, [r4, #0x28]
 *   0x08200a7c  ldr r2, [pc, #0x130]
 *   0x08200a7e  ldr r0, [pc, #0x138]
 *   0x08200a80  bic r3, r3, #0x100
 *   0x08200a84  str r3, [r2]
 *   0x08200a86  bl #0x82011a4
 *   0x08200a8a  ldr r2, [pc, #0x128]
 *   0x08200a8c  ldr r0, [pc, #0x128]
 *   0x08200a8e  movs r3, #0
 *   0x08200a90  mov.w r1, #0xfa0
 *   0x08200a94  bl #0x82011d4
 *   0x08200a98  mov r1, r5
 *   0x08200a9a  mov r0, r4
 *   0x08200a9c  b #0x8200a56
 *   0x08200a9e  cmp r3, #4
 *   0x08200aa0  bne #0x8200ab6
 *   0x08200aa2  ldr.w r2, [r8]
 *   0x08200aa6  ldrb r3, [r2, #2]
 *   0x08200aa8  subs r3, #1
 *   0x08200aaa  strb r3, [r2, #2]
 *   0x08200aac  mov r1, r6
 *   0x08200aae  mov r0, r4
 *   0x08200ab0  bl #0x81fff24
 *   0x08200ab4  b #0x820089a
 *   0x08200ab6  cmp r3, #2
 *   0x08200ab8  bne #0x8200b62
 *   0x08200aba  cmp r6, #0xb
 *   0x08200abc  bne #0x8200afa
 *   0x08200abe  cmp r4, #0
 *   0x08200ac0  beq.w #0x820089a
 *   0x08200ac4  movs r3, #2
 *   0x08200ac6  strb r3, [r4, #0x12]
 *   0x08200ac8  ldrb.w r3, [r4, #0x24]
 *   0x08200acc  ldr r0, [pc, #0xdc]
 *   0x08200ace  orr r3, r3, #6
 *   0x08200ad2  add.w r1, r4, #0xc
 *   0x08200ad6  strb.w r3, [r4, #0x24]
 *   0x08200ada  movs r2, #6
 *   0x08200adc  bl #0x820c1e6
 *   0x08200ae0  ldr r3, [r4, #0x28]
 *   0x08200ae2  ldr r2, [pc, #0xcc]
 *   0x08200ae4  ldr r0, [pc, #0xd0]
 *   0x08200ae6  bic r3, r3, #0x100
 *   0x08200aea  str r3, [r2]
 *   0x08200aec  bl #0x82011a4
 *   0x08200af0  ldr r2, [pc, #0xc0]
 *   0x08200af2  movs r3, #0
 *   0x08200af4  mov.w r1, #0xfa0
 *   0x08200af8  b #0x82009b0
 *   0x08200afa  cmp r6, #0xb0
 *   0x08200afc  bne #0x8200b1e
 *   0x08200afe  movs r2, #0
 *   0x08200b00  mov r1, r2
 *   0x08200b02  mov.w r0, #0x100
 *   0x08200b06  bl #0x81ff2dc
 *   0x08200b0a  cmp r0, #0
 *   0x08200b0c  bne #0x8200abe
 *   0x08200b0e  cmp r7, #0
 *   0x08200b10  beq #0x8200abe
 *   0x08200b12  cmp r7, #0x40
 *   0x08200b14  bne #0x8200b1e
 *   0x08200b16  bl #0x81fea20
 *   0x08200b1a  cmp r0, #0
 *   0x08200b1c  bne #0x8200abe
 *   0x08200b1e  ldr r7, [pc, #0xa8]
 *   0x08200b20  ldrb r3, [r7]
 *   0x08200b22  bic r3, r3, #8
 *   0x08200b26  strb r3, [r7]
 *   0x08200b28  bl #0x81fa5c8
 *   0x08200b2c  cmp r0, #1
 *   0x08200b2e  mov r5, r0
 *   0x08200b30  bne #0x8200b4a
 *   0x08200b32  mov r2, r0
 *   0x08200b34  ldrb r3, [r7]
 *   0x08200b36  ldr r1, [pc, #0x94]
 *   0x08200b38  ldr r0, [pc, #0x3c]
 *   0x08200b3a  bl #0x8309260
 *   0x08200b3e  ldr r2, [pc, #0x90]
 *   0x08200b40  ldr r0, [pc, #0x90]
 *   0x08200b42  movs r3, #0
 *   0x08200b44  mov r1, r5
 *   0x08200b46  bl #0x82011d4
 *   0x08200b4a  mov r1, r6
 *   0x08200b4c  mov r0, r4
 *   0x08200b4e  bl #0x81fff24
 *   0x08200b52  cmp r4, #0
 *   0x08200b54  bne.w #0x820089a
 *   0x08200b58  movs r1, #0xff
 *   0x08200b5a  mov r0, r1
 *   0x08200b5c  bl #0x81ff084
 *   0x08200b60  b #0x820089a
 *   0x08200b62  movs r0, #0
 *   0x08200b64  bl #0x8200390
 *   0x08200b68  b #0x820089a
 *   0x08200b6a  mov r2, r5
 *   0x08200b6c  mov r1, r6
 *   0x08200b6e  mov r0, r4
 *   0x08200b70  bl #0x81fee80
 *   0x08200b74  b #0x820089a
 *   0x08200bd8  mov r1, r5
 *   0x08200bda  movs r0, #0
 *   0x08200bdc  bl #0x81fed7c
 *   0x08200be0  mov r4, r0
 *   0x08200be2  cbnz r0, #0x8200bea
 *   0x08200be4  ldr r1, [pc, #0x138]
 *   0x08200be6  mov r2, r0
 *   0x08200be8  b #0x82008c2
 *   0x08200bea  adds r0, #0xc
 *   0x08200bec  bl #0x81fecdc
 *   0x08200bf0  cmp r0, #0
 *   0x08200bf2  bne.w #0x820089a
 *   0x08200bf6  ldrb r3, [r5, #4]
 *   0x08200bf8  strb r3, [r4, #0x14]
 *   0x08200bfa  b #0x820089a
 *   0x08200bfc  str r1, [sp]
 *   0x08200bfe  mov r3, r0
 *   0x08200c00  ldr r1, [pc, #0x120]
 *   0x08200c02  ldr r0, [pc, #0x124]
 *   0x08200c04  movs r2, #2
 *   0x08200c06  bl #0x8309260
 *   0x08200c0a  cmp.w r4, #0x28000000
 *   0x08200c0e  beq #0x8200cbe
 *   0x08200c10  ldr r3, [pc, #0x118]
 *   0x08200c12  cmp r4, r3
 *   0x08200c14  bne.w #0x820089a
 *   0x08200c18  ldr r2, [pc, #0x114]
 *   0x08200c1a  ldr r0, [r2]
 *   0x08200c1c  ldrh r2, [r2, #4]
 *   0x08200c1e  strh.w r2, [sp, #0x20]
 *   0x08200c22  ldr r2, [r5, #4]
 *   0x08200c24  str r2, [sp, #4]
 *   0x08200c26  ldrh r2, [r5]
 *   0x08200c28  str r0, [sp, #0x1c]
 *   0x08200c2a  movs r3, #0
 *   0x08200c2c  str r2, [sp]
 *   0x08200c2e  add r1, sp, #0x10
 *   0x08200c30  movw r2, #0x201
 *   0x08200c34  add r0, sp, #0x14
 *   0x08200c36  strd r3, r3, [sp, #0x14]
 *   0x08200c3a  strh.w r3, [sp, #0x10]
 *   0x08200c3e  strh.w r3, [sp, #0x12]
 *   0x08200c42  bl #0x8285194
 *   0x08200c46  ldrh.w r3, [sp, #0x10]
 *   0x08200c4a  ldr r2, [sp, #0x14]
 *   0x08200c4c  add.w r1, sp, #0x12
 *   0x08200c50  add r0, sp, #0x18
 *   0x08200c52  bl #0x8285384
 *   0x08200c56  ldrh.w r3, [sp, #0x12]
 *   0x08200c5a  cbz r3, #0x8200c6a
 *   0x08200c5c  ldr r2, [sp, #0x18]
 *   0x08200c5e  ldrb r1, [r2]
 *   0x08200c60  ldrb r3, [r2, #1]
 *   0x08200c62  orr.w r3, r3, r1, lsl #8
 *   0x08200c66  strh.w r3, [sp, #0x1e]
 *   0x08200c6a  ldr r3, [r5, #4]
 *   0x08200c6c  str r3, [sp, #4]
 *   0x08200c6e  ldrh r3, [r5]
 *   0x08200c70  str r3, [sp]
 *   0x08200c72  movw r2, #0x202
 *   0x08200c76  movs r3, #0
 *   0x08200c78  add r1, sp, #0x10
 *   0x08200c7a  add r0, sp, #0x14
 *   0x08200c7c  bl #0x8285194
 *   0x08200c80  ldrh.w r3, [sp, #0x10]
 *   0x08200c84  ldr r2, [sp, #0x14]
 *   0x08200c86  add.w r1, sp, #0x12
 *   0x08200c8a  add r0, sp, #0x18
 *   0x08200c8c  bl #0x8285384
 *   0x08200c90  ldrh.w r3, [sp, #0x12]
 *   0x08200c94  cbz r3, #0x8200ca4
 *   0x08200c96  ldr r2, [sp, #0x18]
 *   0x08200c98  ldrb r1, [r2]
 *   0x08200c9a  ldrb r3, [r2, #1]
 *   0x08200c9c  orr.w r3, r3, r1, lsl #8
 *   0x08200ca0  strh.w r3, [sp, #0x1c]
 *   0x08200ca4  ldrh.w r3, [sp, #0x1c]
 *   0x08200ca8  ldr r1, [pc, #0x88]
 *   0x08200caa  ldr r0, [pc, #0x7c]
 *   0x08200cac  str r3, [sp]
 *   0x08200cae  movs r2, #2
 *   0x08200cb0  ldrh.w r3, [sp, #0x1e]
 *   0x08200cb4  bl #0x8309260
 *   0x08200cb8  ldr r0, [r5, #8]
 *   0x08200cba  add r1, sp, #0x1c
 *   0x08200cbc  b #0x8200cea
 *   0x08200cbe  cmp r5, #0
 *   0x08200cc0  beq.w #0x820089a
 *   0x08200cc4  ldr r1, [r5, #8]
 *   0x08200cc6  movs r0, #1
 *   0x08200cc8  bl #0x81fed7c
 *   0x08200ccc  cmp r0, #0
 *   0x08200cce  beq.w #0x820089a
 *   0x08200cd2  ldrh r3, [r5]
 *   0x08200cd4  add.w r4, r0, #0xc
 *   0x08200cd8  cbnz r3, #0x8200cf0
 *   0x08200cda  ldr r3, [pc, #0x54]
 *   0x08200cdc  ldr r0, [r3]
 *   0x08200cde  ldrh r3, [r3, #4]
 *   0x08200ce0  str r0, [sp, #0x1c]
 *   0x08200ce2  strh.w r3, [sp, #0x20]
 *   0x08200ce6  add r1, sp, #0x1c
 *   0x08200ce8  mov r0, r4
 *   0x08200cea  bl #0x821f94c
 *   0x08200cee  b #0x820089a
 *   0x08200cf0  ldr r0, [r5, #4]
 *   0x08200cf2  bl #0x82853de
 *   0x08200cf6  ldr r3, [pc, #0x40]
 *   0x08200cf8  str r3, [sp, #0x28]
 *   0x08200cfa  strd r4, r0, [sp, #0x1c]
 *   0x08200cfe  movs r3, #0xa
 *   0x08200d00  add r0, sp, #0x1c
 *   0x08200d02  strh.w r3, [sp, #0x24]
 *   0x08200d06  str r4, [sp, #0x2c]
 *   0x08200d08  bl #0x82840ec
 *   0x08200d0c  add r0, sp, #0x1c
 *   0x08200d0e  bl #0x82840ec
 *   0x08200d12  ldr r1, [pc, #0x28]
 *   0x08200d14  mov r3, r0
 *   0x08200d16  movs r2, #1
 *   0x08200d18  ldr r0, [pc, #0xc]
 *   0x08200d1a  bl #0x8309260
 *   0x08200d1e  b #0x820089a
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fa5c8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fea20(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fec5c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081feca4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fecdc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fed7c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fee80(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081ff084(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081ff2dc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fff24(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08200390(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082006a4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08201174(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082011a4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082011d4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820c1e6(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820c1fc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820c214(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0821f94c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08221b84(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08275060(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08275ff8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0827601c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082773ec(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082840ec(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08285194(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08285384(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082853de(uint32_t, uint32_t, uint32_t, uint32_t);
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
uint32_t func_0820087c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0820087c;
L0820087c:
    *(uint32_t *)(_frame + 1000) = r4;
    *(uint32_t *)(_frame + 1004) = r5;
    *(uint32_t *)(_frame + 1008) = r6;
    *(uint32_t *)(_frame + 1012) = r7;
    *(uint32_t *)(_frame + 1016) = r8;
    *(uint32_t *)(_frame + 1020) = lr_;
    r3 = (r0 & 0xFF000000u);
    { int64_t _d = (int64_t)(r3) - (0x10000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x10000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = r0;
    r6 = r1;
    r5 = r2;
    if (fZ) goto L082008a2;
L08200892:
    { int64_t _d = (int64_t)(r3) - (0x28000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x28000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08200bfc;
L0820089a:
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = *(uint32_t *)(_frame + 1000);
    r5 = *(uint32_t *)(_frame + 1004);
    r6 = *(uint32_t *)(_frame + 1008);
    r7 = *(uint32_t *)(_frame + 1012);
    r8 = *(uint32_t *)(_frame + 1016);
    return r0;
L082008a2:
    r3 = r0;
    *(volatile uint32_t *)((_frame + 952)) = (uint32_t)r1;
    r0 = 0x08338C50u;
    r1 = 0x06060B56u;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r3 = 0x14231F4Cu;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    if (r3 == 0) goto L082008be;
L082008b6:
    r2 = 0x14231F50u;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2));
    r8 = r2;
    if (r3 != 0) goto L082008ca;
L082008be:
    r1 = 0x06060B98u;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082008c2:
    r0 = 0x08338C50u;
    r0 = ext_08309260(r0, r1, r2, r3);
    goto L0820089a;
L082008ca:
    r2 = 0x1000010Fu;
    { int64_t _d = (int64_t)(r4) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (r2)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L082008f8;
L082008d0:
    { int64_t _d = (int64_t)(r2) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000002u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    { int64_t _d = (int64_t)(r4) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (r2)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L08200b6a;
L082008d8:
    { int64_t _d = (int64_t)(r2) - (0x0000000Cu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x0000000Cu)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    { int64_t _d = (int64_t)(r4) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (r2)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08200912;
L082008de:
    { uint64_t _s = (uint64_t)(r2) + (0x00000008u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r2) ^ _res) & ((0x00000008u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    { int64_t _d = (int64_t)(r4) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (r2)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0820089a;
L082008e4:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 4));
    r1 = sh_lsl(r2, 0x0000001Eu);
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L0820089a;
L082008ea:
    r2 = (r2 & ~0x00000002u);
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 3));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 4)) = (uint8_t)r2;
    r0 = ext_082773ec(r0, r1, r2, r3);
    goto L0820089a;
L082008f8:
    r3 = 0x10000117u;
    { int64_t _d = (int64_t)(r4) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (r3)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08200b6a;
L08200900:
    { uint64_t _s = (uint64_t)(r3) + (0x00000008u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000008u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    { int64_t _d = (int64_t)(r4) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (r3)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0820089a;
L08200906:
    { int64_t _d = (int64_t)(r5) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000000u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08200bd8;
L0820090c:
    r1 = 0x06060E04u;
    r2 = r5;
    goto L082008c2;
L08200912:
    if (r5 != 0) goto L0820091a;
L08200914:
    r1 = 0x06060BD9u;
    r2 = r5;
    goto L082008c2;
L0820091a:
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 8));
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fed7c(r0, r1, r2, r3);
    r4 = r0;
    r0 = ext_08221b84(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5));
    r1 = 0x06060C0Bu;
    *(volatile uint32_t *)((_frame + 956)) = r6;
    *(volatile uint32_t *)((uint8_t *)((_frame + 956)) + 4) = r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    *(volatile uint32_t *)((_frame + 952)) = (uint32_t)r3;
    r2 = 0x00000004u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = r0;
    r3 = r4;
    r0 = 0x08338C50u;
    r0 = ext_08309260(r0, r1, r2, r3);
    r1 = 0x14231F45u;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 8));
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0820c214(r0, r1, r2, r3);
    if (r0 != 0) goto L08200952;
L0820094c:
    r0 = 0x88040005u;
    r0 = ext_082011a4(r0, r1, r2, r3);
L08200952:
    r2 = (uint32_t)(int32_t)(*(volatile int16_t *)(((uint8_t *)(uintptr_t)r5 + 4)));
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    { int64_t _d = (int64_t)(r2) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000000u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fN == fV)) goto L08200a9e;
L0820095e:
    { int64_t _d = (int64_t)(r6) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000000u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082009f2;
L08200962:
    { int64_t _d = (int64_t)(r4) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000000u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0820089a;
L08200966:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 18));
    r2 = (r3 & 0x000000FDu);
    { int64_t _d = (int64_t)(r2) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000001u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08200982;
L08200970:
    r1 = r6;
    r0 = r4;
    r0 = ext_081fff24(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r6) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000002u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0820089a;
L0820097c:
    r1 = 0x06060C75u;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082008c2;
L08200982:
    { int64_t _d = (int64_t)(r3) - (0x00000004u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000004u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L0820089a;
L08200986:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5));
    r1 = 0x00000006u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08275ff8(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r6) - (0x0000002Au);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x0000002Au)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082009b8;
L08200992:
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r4 + 0x0000000Cu;
    r0 = 0x14231F54u;
    r0 = ext_08201174(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 40));
    r2 = 0x14231F5Cu;
    r3 = (r3 & ~0x00000100u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2)) = (uint32_t)r3;
    r2 = 0x081FFAADu;
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x000007D0u;
L082009b0:
    r0 = 0x88040004u;
    r0 = ext_082011d4(r0, r1, r2, r3);
    goto L0820089a;
L082009b8:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    { int64_t _d = (int64_t)(r3) - (0x00008000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00008000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0820089a;
L082009c2:
    { int64_t _d = (int64_t)(r6) - (0x00000013u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000013u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0820089a;
L082009c8:
    r1 = 0x06060CB0u;
    r0 = 0x08338C50u;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r4 + 0x0000000Cu;
    r0 = 0x14231F54u;
    r0 = ext_08201174(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 40));
    r2 = 0x14231F5Cu;
    r3 = (r3 & ~0x00000100u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2)) = (uint32_t)r3;
    r1 = 0x00000258u;
    r2 = 0x081FFAADu;
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082009b0;
L082009f2:
    *(volatile uint32_t *)((_frame + 980)) = (uint32_t)r6;
    *(volatile uint16_t *)((_frame + 984)) = (uint16_t)r6;
    if (r4 == 0) goto L08200a12;
L082009fa:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 18));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08200a5c;
L08200a00:
    r1 = 0x06060D0Du;
    r0 = 0x08338C50u;
    r2 = r6;
    r0 = ext_08309260(r0, r1, r2, r3);
L08200a0a:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5));
    r0 = ext_0827601c(r0, r1, r2, r3);
    goto L0820089a;
L08200a12:
    r1 = (uint32_t)(uintptr_t)(_frame + 952) + 0x0000001Cu;
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fed7c(r0, r1, r2, r3);
    r4 = r0;
    if (r0 != 0) goto L08200a5c;
L08200a1e:
    r0 = ext_081feca4(r0, r1, r2, r3);
    r6 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08200a0a;
L08200a28:
    r1 = 0x06060D54u;
    r0 = 0x08338C50u;
    r2 = r4;
    r0 = ext_08309260(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 18));
    { int64_t _d = (int64_t)(r3) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000003u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08200a40;
L08200a38:
    r0 = r6 + 0x0000000Cu;
    r0 = ext_08275060(r0, r1, r2, r3);
L08200a40:
    r1 = r6;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fec5c(r0, r1, r2, r3);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x00000034u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r6;
    r0 = ext_0820c1fc(r0, r1, r2, r3);
    r1 = r5;
    r0 = r6;
L08200a56:
    r0 = ext_082006a4(r0, r1, r2, r3);
    goto L0820089a;
L08200a5c:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 18));
    { int64_t _d = (int64_t)(r3) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000002u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08200a98;
L08200a62:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 36));
    r0 = 0x14231F54u;
    r3 = (r3 & ~0x00000004u);
    r1 = r4 + 0x0000000Cu;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 36)) = (uint8_t)r3;
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0820c1e6(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 40));
    r2 = 0x14231F5Cu;
    r0 = 0x88040004u;
    r3 = (r3 & ~0x00000100u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2)) = (uint32_t)r3;
    r0 = ext_082011a4(r0, r1, r2, r3);
    r2 = 0x081FFAADu;
    r0 = 0x88040004u;
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000FA0u;
    r0 = ext_082011d4(r0, r1, r2, r3);
L08200a98:
    r1 = r5;
    r0 = r4;
    goto L08200a56;
L08200a9e:
    { int64_t _d = (int64_t)(r3) - (0x00000004u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000004u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08200ab6;
L08200aa2:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 2));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 2)) = (uint8_t)r3;
    r1 = r6;
    r0 = r4;
    r0 = ext_081fff24(r0, r1, r2, r3);
    goto L0820089a;
L08200ab6:
    { int64_t _d = (int64_t)(r3) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000002u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08200b62;
L08200aba:
    { int64_t _d = (int64_t)(r6) - (0x0000000Bu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x0000000Bu)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08200afa;
L08200abe:
    { int64_t _d = (int64_t)(r4) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000000u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0820089a;
L08200ac4:
    r3 = 0x00000002u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 18)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 36));
    r0 = 0x14231F54u;
    r3 = (r3 | 0x00000006u);
    r1 = r4 + 0x0000000Cu;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 36)) = (uint8_t)r3;
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0820c1e6(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 40));
    r2 = 0x14231F5Cu;
    r0 = 0x88040004u;
    r3 = (r3 & ~0x00000100u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2)) = (uint32_t)r3;
    r0 = ext_082011a4(r0, r1, r2, r3);
    r2 = 0x081FFAADu;
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000FA0u;
    goto L082009b0;
L08200afa:
    { int64_t _d = (int64_t)(r6) - (0x000000B0u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x000000B0u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08200b1e;
L08200afe:
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r2;
    r0 = 0x00000100u;
    r0 = ext_081ff2dc(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08200abe;
L08200b0e:
    { int64_t _d = (int64_t)(r7) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000000u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08200abe;
L08200b12:
    { int64_t _d = (int64_t)(r7) - (0x00000040u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000040u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08200b1e;
L08200b16:
    r0 = ext_081fea20(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08200abe;
L08200b1e:
    r7 = 0x14232024u;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7));
    r3 = (r3 & ~0x00000008u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7)) = (uint8_t)r3;
    r0 = ext_081fa5c8(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000001u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = r0;
    if (!fZ) goto L08200b4a;
L08200b32:
    r2 = r0;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7));
    r1 = 0x06060D9Eu;
    r0 = 0x08338C50u;
    r0 = ext_08309260(r0, r1, r2, r3);
    r2 = 0x08202D39u;
    r0 = 0x8804000Bu;
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r5;
    r0 = ext_082011d4(r0, r1, r2, r3);
L08200b4a:
    r1 = r6;
    r0 = r4;
    r0 = ext_081fff24(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r4) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000000u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0820089a;
L08200b58:
    r1 = 0x000000FFu;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r1;
    r0 = ext_081ff084(r0, r1, r2, r3);
    goto L0820089a;
L08200b62:
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08200390(r0, r1, r2, r3);
    goto L0820089a;
L08200b6a:
    r2 = r5;
    r1 = r6;
    r0 = r4;
    r0 = ext_081fee80(r0, r1, r2, r3);
    goto L0820089a;
L08200bd8:
    r1 = r5;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fed7c(r0, r1, r2, r3);
    r4 = r0;
    if (r0 != 0) goto L08200bea;
L08200be4:
    r1 = 0x06060E3Bu;
    r2 = r0;
    goto L082008c2;
L08200bea:
    { uint64_t _s = (uint64_t)(r0) + (0x0000000Cu);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x0000000Cu) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r0 = ext_081fecdc(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0820089a;
L08200bf6:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 20)) = (uint8_t)r3;
    goto L0820089a;
L08200bfc:
    *(volatile uint32_t *)((_frame + 952)) = (uint32_t)r1;
    r3 = r0;
    r1 = 0x06060E75u;
    r0 = 0x08338C50u;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r4) - (0x28000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x28000000u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08200cbe;
L08200c10:
    r3 = 0x28000001u;
    { int64_t _d = (int64_t)(r4) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (r3)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0820089a;
L08200c18:
    r2 = 0x0830A5F4u;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2));
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2 + 4));
    *(volatile uint16_t *)((_frame + 984)) = (uint16_t)r2;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    *(volatile uint32_t *)((_frame + 956)) = (uint32_t)r2;
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5));
    *(volatile uint32_t *)((_frame + 980)) = (uint32_t)r0;
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 952)) = (uint32_t)r2;
    r1 = (uint32_t)(uintptr_t)(_frame + 952) + 0x00000010u;
    r2 = 0x0201u;
    r0 = (uint32_t)(uintptr_t)(_frame + 952) + 0x00000014u;
    *(volatile uint32_t *)((_frame + 972)) = r3;
    *(volatile uint32_t *)((uint8_t *)((_frame + 972)) + 4) = r3;
    *(volatile uint16_t *)((_frame + 968)) = (uint16_t)r3;
    *(volatile uint16_t *)((_frame + 970)) = (uint16_t)r3;
    r0 = ext_08285194(r0, r1, r2, r3);
    r3 = *(volatile uint16_t *)((_frame + 968));
    r2 = *(volatile uint32_t *)((_frame + 972));
    r1 = (uint32_t)(uintptr_t)(_frame + 952) + 0x00000012u;
    r0 = (uint32_t)(uintptr_t)(_frame + 952) + 0x00000018u;
    r0 = ext_08285384(r0, r1, r2, r3);
    r3 = *(volatile uint16_t *)((_frame + 970));
    if (r3 == 0) goto L08200c6a;
L08200c5c:
    r2 = *(volatile uint32_t *)((_frame + 976));
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 1));
    r3 = (r3 | sh_lsl(r1, 8u));
    *(volatile uint16_t *)((_frame + 982)) = (uint16_t)r3;
L08200c6a:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    *(volatile uint32_t *)((_frame + 956)) = (uint32_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5));
    *(volatile uint32_t *)((_frame + 952)) = (uint32_t)r3;
    r2 = 0x0202u;
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (uint32_t)(uintptr_t)(_frame + 952) + 0x00000010u;
    r0 = (uint32_t)(uintptr_t)(_frame + 952) + 0x00000014u;
    r0 = ext_08285194(r0, r1, r2, r3);
    r3 = *(volatile uint16_t *)((_frame + 968));
    r2 = *(volatile uint32_t *)((_frame + 972));
    r1 = (uint32_t)(uintptr_t)(_frame + 952) + 0x00000012u;
    r0 = (uint32_t)(uintptr_t)(_frame + 952) + 0x00000018u;
    r0 = ext_08285384(r0, r1, r2, r3);
    r3 = *(volatile uint16_t *)((_frame + 970));
    if (r3 == 0) goto L08200ca4;
L08200c96:
    r2 = *(volatile uint32_t *)((_frame + 976));
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 1));
    r3 = (r3 | sh_lsl(r1, 8u));
    *(volatile uint16_t *)((_frame + 980)) = (uint16_t)r3;
L08200ca4:
    r3 = *(volatile uint16_t *)((_frame + 980));
    r1 = 0x06060F00u;
    r0 = 0x08338C50u;
    *(volatile uint32_t *)((_frame + 952)) = (uint32_t)r3;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = *(volatile uint16_t *)((_frame + 982));
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 8));
    r1 = (uint32_t)(uintptr_t)(_frame + 952) + 0x0000001Cu;
    goto L08200cea;
L08200cbe:
    { int64_t _d = (int64_t)(r5) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000000u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0820089a;
L08200cc4:
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 8));
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fed7c(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0820089a;
L08200cd2:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5));
    r4 = r0 + 0x0000000Cu;
    if (r3 != 0) goto L08200cf0;
L08200cda:
    r3 = 0x0830A5F4u;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 4));
    *(volatile uint32_t *)((_frame + 980)) = (uint32_t)r0;
    *(volatile uint16_t *)((_frame + 984)) = (uint16_t)r3;
    r1 = (uint32_t)(uintptr_t)(_frame + 952) + 0x0000001Cu;
    r0 = r4;
L08200cea:
    r0 = ext_0821f94c(r0, r1, r2, r3);
    goto L0820089a;
L08200cf0:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    r0 = ext_082853de(r0, r1, r2, r3);
    r3 = 0x0830FB08u;
    *(volatile uint32_t *)((_frame + 992)) = (uint32_t)r3;
    *(volatile uint32_t *)((_frame + 980)) = r4;
    *(volatile uint32_t *)((uint8_t *)((_frame + 980)) + 4) = r0;
    r3 = 0x0000000Au;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 952) + 0x0000001Cu;
    *(volatile uint16_t *)((_frame + 988)) = (uint16_t)r3;
    *(volatile uint32_t *)((_frame + 996)) = (uint32_t)r4;
    r0 = ext_082840ec(r0, r1, r2, r3);
    r0 = (uint32_t)(uintptr_t)(_frame + 952) + 0x0000001Cu;
    r0 = ext_082840ec(r0, r1, r2, r3);
    r1 = 0x06060EB7u;
    r3 = r0;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x08338C50u;
    r0 = ext_08309260(r0, r1, r2, r3);
    goto L0820089a;
    return r0;
}

/*
 * boot_0800bb28 — boot region, flash 0x0800BB28, entry of shared-body
 * unit span [0x0800BB28, 0x0800C008).
 * GENERATED candidate (Task HO, gen_band.py sim backend with the
 * descent floor at the unit base) from the original:
 *   0x0800bb28  push.w {r4, r5, r6, r7, r8, lr}
 *   0x0800bb2c  ldr r7, [pc, #0x2f4]
 *   0x0800bb2e  movs r2, #0xe
 *   0x0800bb30  mla r2, r2, r0, r7
 *   0x0800bb34  mov r6, r0
 *   0x0800bb36  ldrb r3, [r2, r1]
 *   0x0800bb38  lsrs r3, r3, #6
 *   0x0800bb3a  cmp r3, #2
 *   0x0800bb3c  mov r4, r1
 *   0x0800bb3e  mov r8, r7
 *   0x0800bb40  bne #0x800bb44
 *   0x0800bb42  b #0x800bb42
 *   0x0800bb44  cmp r3, #0
 *   0x0800bb46  beq.w #0x800bff6
 *   0x0800bb4a  ldrb r3, [r2, #8]
 *   0x0800bb4c  uxtb r5, r1
 *   0x0800bb4e  cbnz r3, #0x800bb62
 *   0x0800bb50  bl #0x800a644
 *   0x0800bb54  ldrb r7, [r2, r0]
 *   0x0800bb56  mov r0, r7
 *   0x0800bb58  bl #0x800acf8
 *   0x0800bb5c  mov r0, r7
 *   0x0800bb5e  bl #0x800a7e0
 *   0x0800bb62  movs r7, #0xe
 *   0x0800bb64  mla r7, r7, r6, r8
 *   0x0800bb68  ldrb.w r8, [r7, r4]
 *   0x0800bb6c  mov r0, r8
 *   0x0800bb6e  bl #0x800acf8
 *   0x0800bb72  mov r0, r8
 *   0x0800bb74  bl #0x800a7e0
 *   0x0800bb78  ldrb r3, [r7, #0xc]
 *   0x0800bb7a  cmp r3, #1
 *   0x0800bb7c  bne #0x800bb92
 *   0x0800bb7e  ldrh r2, [r7, #0xa]
 *   0x0800bb80  sub.w r3, r2, #0xd2
 *   0x0800bb84  cmp r3, #4
 *   0x0800bb86  itttt ls
 *   0x0800bb88  ldr r3, [pc, #0x29c]
 *   0x0800bb8a  adds r3, r3, r2
 *   0x0800bb8c  movs r2, #0
 *   0x0800bb8e  strb.w r2, [r3, #0x37e]
 *   0x0800bb92  cmp r6, #0x15
 *   0x0800bb94  bhi.w #0x800bfe4
 *   0x0800bb98  tbh [pc, r6, lsl #1]
 *   0x0800bbc8  ldr r3, [pc, #0x260]
 *   0x0800bbca  ldr.w r2, [r3, #0x230]
 *   0x0800bbce  and r2, r2, #7
 *   0x0800bbd2  cmp r5, r2
 *   0x0800bbd4  beq #0x800bc1a
 *   0x0800bbd6  ldr.w r2, [r3, #0x270]
 *   0x0800bbda  orr r2, r2, #1
 *   0x0800bbde  str.w r2, [r3, #0x270]
 *   0x0800bbe2  ldr.w r2, [r3, #0x230]
 *   0x0800bbe6  bfi r2, r4, #0, #3
 *   0x0800bbea  str.w r2, [r3, #0x230]
 *   0x0800bbee  ldr.w r2, [r3, #0x250]
 *   0x0800bbf2  orr r2, r2, #1
 *   0x0800bbf6  str.w r2, [r3, #0x250]
 *   0x0800bbfa  mov r2, r3
 *   0x0800bbfc  ldr.w r1, [r3, #0x250]
 *   0x0800bc00  lsls r0, r1, #0x1f
 *   0x0800bc02  bmi #0x800bbfc
 *   0x0800bc04  ldr.w r3, [r2, #0x260]
 *   0x0800bc08  ands r3, r3, #1
 *   0x0800bc0c  bne #0x800bc04
 *   0x0800bc0e  ldr.w r1, [r2, #0x270]
 *   0x0800bc12  bfi r1, r3, #0, #1
 *   0x0800bc16  str.w r1, [r2, #0x270]
 *   0x0800bc1a  bl #0x800b910
 *   0x0800bc1e  movs r0, #0
 *   0x0800bc20  pop.w {r4, r5, r6, r7, r8, pc}
 *   0x0800bc24  ldr r3, [pc, #0x204]
 *   0x0800bc26  ldr.w r2, [r3, #0x230]
 *   0x0800bc2a  ubfx r2, r2, #8, #3
 *   0x0800bc2e  cmp r5, r2
 *   0x0800bc30  beq #0x800bc1a
 *   0x0800bc32  ldr.w r2, [r3, #0x270]
 *   0x0800bc36  orr r2, r2, #0x100
 *   0x0800bc3a  str.w r2, [r3, #0x270]
 *   0x0800bc3e  ldr.w r2, [r3, #0x230]
 *   0x0800bc42  bfi r2, r4, #8, #3
 *   0x0800bc46  str.w r2, [r3, #0x230]
 *   0x0800bc4a  ldr.w r2, [r3, #0x250]
 *   0x0800bc4e  orr r2, r2, #0x100
 *   0x0800bc52  str.w r2, [r3, #0x250]
 *   0x0800bc56  mov r2, r3
 *   0x0800bc58  ldr.w r1, [r3, #0x250]
 *   0x0800bc5c  lsls r1, r1, #0x17
 *   0x0800bc5e  bmi #0x800bc58
 *   0x0800bc60  ldr.w r3, [r2, #0x260]
 *   0x0800bc64  ubfx r1, r3, #8, #1
 *   0x0800bc68  lsls r3, r3, #0x17
 *   0x0800bc6a  bmi #0x800bc60
 *   0x0800bc6c  ldr.w r3, [r2, #0x270]
 *   0x0800bc70  bfi r3, r1, #8, #1
 *   0x0800bc74  str.w r3, [r2, #0x270]
 *   0x0800bc78  b #0x800bc1a
 *   0x0800bc7a  ldr r3, [pc, #0x1b0]
 *   0x0800bc7c  ldr.w r2, [r3, #0x230]
 *   0x0800bc80  ubfx r2, r2, #0x10, #3
 *   0x0800bc84  cmp r5, r2
 *   0x0800bc86  beq #0x800bc1a
 *   0x0800bc88  ldr.w r2, [r3, #0x270]
 *   0x0800bc8c  orr r2, r2, #0x10000
 *   0x0800bc90  str.w r2, [r3, #0x270]
 *   0x0800bc94  ldr.w r2, [r3, #0x230]
 *   0x0800bc98  bfi r2, r4, #0x10, #3
 *   0x0800bc9c  str.w r2, [r3, #0x230]
 *   0x0800bca0  ldr.w r2, [r3, #0x250]
 *   0x0800bca4  orr r2, r2, #0x10000
 *   0x0800bca8  str.w r2, [r3, #0x250]
 *   0x0800bcac  mov r2, r3
 *   0x0800bcae  ldr.w r1, [r3, #0x250]
 *   0x0800bcb2  lsls r7, r1, #0xf
 *   0x0800bcb4  bmi #0x800bcae
 *   0x0800bcb6  ldr.w r3, [r2, #0x260]
 *   0x0800bcba  lsls r6, r3, #0xf
 *   0x0800bcbc  ubfx r1, r3, #0x10, #1
 *   0x0800bcc0  bmi #0x800bcb6
 *   0x0800bcc2  ldr.w r3, [r2, #0x270]
 *   0x0800bcc6  bfi r3, r1, #0x10, #1
 *   0x0800bcca  b #0x800bc74
 *   0x0800bccc  ldr r3, [pc, #0x15c]
 *   0x0800bcce  ldr.w r2, [r3, #0x230]
 *   0x0800bcd2  ubfx r2, r2, #0x18, #3
 *   0x0800bcd6  cmp r5, r2
 *   0x0800bcd8  beq #0x800bc1a
 *   0x0800bcda  ldr.w r2, [r3, #0x270]
 *   0x0800bcde  orr r2, r2, #0x1000000
 *   0x0800bce2  str.w r2, [r3, #0x270]
 *   0x0800bce6  ldr.w r2, [r3, #0x230]
 *   0x0800bcea  bfi r2, r4, #0x18, #3
 *   0x0800bcee  str.w r2, [r3, #0x230]
 *   0x0800bcf2  ldr.w r2, [r3, #0x250]
 *   0x0800bcf6  orr r2, r2, #0x1000000
 *   0x0800bcfa  str.w r2, [r3, #0x250]
 *   0x0800bcfe  mov r2, r3
 *   0x0800bd00  ldr.w r1, [r3, #0x250]
 *   0x0800bd04  lsls r5, r1, #7
 *   0x0800bd06  bmi #0x800bd00
 *   0x0800bd08  ldr.w r3, [r2, #0x260]
 *   0x0800bd0c  lsls r4, r3, #7
 *   0x0800bd0e  ubfx r1, r3, #0x18, #1
 *   0x0800bd12  bmi #0x800bd08
 *   0x0800bd14  ldr.w r3, [r2, #0x270]
 *   0x0800bd18  bfi r3, r1, #0x18, #1
 *   0x0800bd1c  b #0x800bc74
 *   0x0800bd1e  ldr r3, [pc, #0x10c]
 *   0x0800bd20  ldr.w r2, [r3, #0x234]
 *   0x0800bd24  and r2, r2, #7
 *   0x0800bd28  cmp r5, r2
 *   0x0800bd2a  beq.w #0x800bc1a
 *   0x0800bd2e  ldr.w r2, [r3, #0x274]
 *   0x0800bd32  orr r2, r2, #1
 *   0x0800bd36  str.w r2, [r3, #0x274]
 *   0x0800bd3a  ldr.w r2, [r3, #0x234]
 *   0x0800bd3e  bfi r2, r4, #0, #3
 *   0x0800bd42  str.w r2, [r3, #0x234]
 *   0x0800bd46  ldr.w r2, [r3, #0x254]
 *   0x0800bd4a  orr r2, r2, #1
 *   0x0800bd4e  str.w r2, [r3, #0x254]
 *   0x0800bd52  mov r2, r3
 *   0x0800bd54  ldr.w r1, [r3, #0x254]
 *   0x0800bd58  lsls r0, r1, #0x1f
 *   0x0800bd5a  bmi #0x800bd54
 *   0x0800bd5c  ldr.w r3, [r2, #0x264]
 *   0x0800bd60  ands r3, r3, #1
 *   0x0800bd64  bne #0x800bd5c
 *   0x0800bd66  ldr.w r1, [r2, #0x274]
 *   0x0800bd6a  bfi r1, r3, #0, #1
 *   0x0800bd6e  str.w r1, [r2, #0x274]
 *   0x0800bd72  b #0x800bc1a
 *   0x0800bd74  ldr r3, [pc, #0xb4]
 *   0x0800bd76  ldr.w r2, [r3, #0x234]
 *   0x0800bd7a  ubfx r2, r2, #8, #2
 *   0x0800bd7e  cmp r5, r2
 *   0x0800bd80  beq.w #0x800bc1a
 *   0x0800bd84  ldr.w r2, [r3, #0x274]
 *   0x0800bd88  orr r2, r2, #0x100
 *   0x0800bd8c  str.w r2, [r3, #0x274]
 *   0x0800bd90  ldr.w r2, [r3, #0x234]
 *   0x0800bd94  bfi r2, r4, #8, #2
 *   0x0800bd98  str.w r2, [r3, #0x234]
 *   0x0800bd9c  ldr.w r2, [r3, #0x254]
 *   0x0800bda0  orr r2, r2, #0x100
 *   0x0800bda4  str.w r2, [r3, #0x254]
 *   0x0800bda8  mov r2, r3
 *   0x0800bdaa  ldr.w r1, [r3, #0x254]
 *   0x0800bdae  lsls r1, r1, #0x17
 *   0x0800bdb0  bmi #0x800bdaa
 *   0x0800bdb2  ldr.w r3, [r2, #0x264]
 *   0x0800bdb6  ubfx r1, r3, #8, #1
 *   0x0800bdba  lsls r3, r3, #0x17
 *   0x0800bdbc  bmi #0x800bdb2
 *   0x0800bdbe  ldr.w r3, [r2, #0x274]
 *   0x0800bdc2  bfi r3, r1, #8, #1
 *   0x0800bdc6  str.w r3, [r2, #0x274]
 *   0x0800bdca  b #0x800bc1a
 *   0x0800bdcc  ldr r3, [pc, #0x5c]
 *   0x0800bdce  ldr.w r2, [r3, #0x238]
 *   0x0800bdd2  and r2, r2, #7
 *   0x0800bdd6  cmp r5, r2
 *   0x0800bdd8  beq.w #0x800bc1a
 *   0x0800bddc  ldr.w r2, [r3, #0x278]
 *   0x0800bde0  orr r2, r2, #1
 *   0x0800bde4  str.w r2, [r3, #0x278]
 *   0x0800bde8  ldr.w r2, [r3, #0x238]
 *   0x0800bdec  bfi r2, r4, #0, #3
 *   0x0800bdf0  str.w r2, [r3, #0x238]
 *   0x0800bdf4  ldr.w r2, [r3, #0x258]
 *   0x0800bdf8  orr r2, r2, #1
 *   0x0800bdfc  str.w r2, [r3, #0x258]
 *   0x0800be00  mov r2, r3
 *   0x0800be02  ldr.w r1, [r3, #0x258]
 *   0x0800be06  lsls r7, r1, #0x1f
 *   0x0800be08  bmi #0x800be02
 *   0x0800be0a  ldr.w r3, [r2, #0x268]
 *   0x0800be0e  ands r3, r3, #1
 *   0x0800be12  bne #0x800be0a
 *   0x0800be14  ldr.w r1, [r2, #0x278]
 *   0x0800be18  bfi r1, r3, #0, #1
 *   0x0800be1c  str.w r1, [r2, #0x278]
 *   0x0800be20  b #0x800bc1a
 *   0x0800be30  ldr r3, [pc, #0x1c8]
 *   0x0800be32  ldr.w r2, [r3, #0x238]
 *   0x0800be36  ubfx r2, r2, #8, #3
 *   0x0800be3a  cmp r5, r2
 *   0x0800be3c  beq.w #0x800bc1a
 *   0x0800be40  ldr.w r2, [r3, #0x278]
 *   0x0800be44  orr r2, r2, #0x100
 *   0x0800be48  str.w r2, [r3, #0x278]
 *   0x0800be4c  ldr.w r2, [r3, #0x238]
 *   0x0800be50  bfi r2, r4, #8, #3
 *   0x0800be54  str.w r2, [r3, #0x238]
 *   0x0800be58  ldr.w r2, [r3, #0x258]
 *   0x0800be5c  orr r2, r2, #0x100
 *   0x0800be60  str.w r2, [r3, #0x258]
 *   0x0800be64  mov r2, r3
 *   0x0800be66  ldr.w r1, [r3, #0x258]
 *   0x0800be6a  lsls r6, r1, #0x17
 *   0x0800be6c  bmi #0x800be66
 *   0x0800be6e  ldr.w r3, [r2, #0x268]
 *   0x0800be72  lsls r5, r3, #0x17
 *   0x0800be74  ubfx r1, r3, #8, #1
 *   0x0800be78  bmi #0x800be6e
 *   0x0800be7a  ldr.w r3, [r2, #0x278]
 *   0x0800be7e  bfi r3, r1, #8, #1
 *   0x0800be82  str.w r3, [r2, #0x278]
 *   0x0800be86  b #0x800bc1a
 *   0x0800be88  ldr r3, [pc, #0x170]
 *   0x0800be8a  ldr.w r2, [r3, #0x238]
 *   0x0800be8e  ubfx r2, r2, #0x10, #3
 *   0x0800be92  cmp r5, r2
 *   0x0800be94  beq.w #0x800bc1a
 *   0x0800be98  ldr.w r2, [r3, #0x278]
 *   0x0800be9c  orr r2, r2, #0x10000
 *   0x0800bea0  str.w r2, [r3, #0x278]
 *   0x0800bea4  ldr.w r2, [r3, #0x238]
 *   0x0800bea8  bfi r2, r4, #0x10, #3
 *   0x0800beac  str.w r2, [r3, #0x238]
 *   0x0800beb0  ldr.w r2, [r3, #0x258]
 *   0x0800beb4  orr r2, r2, #0x10000
 *   0x0800beb8  str.w r2, [r3, #0x258]
 *   0x0800bebc  mov r2, r3
 *   0x0800bebe  ldr.w r1, [r3, #0x258]
 *   0x0800bec2  lsls r4, r1, #0xf
 *   0x0800bec4  bmi #0x800bebe
 *   0x0800bec6  ldr.w r3, [r2, #0x268]
 *   0x0800beca  lsls r0, r3, #0xf
 *   0x0800becc  ubfx r1, r3, #0x10, #1
 *   0x0800bed0  bmi #0x800bec6
 *   0x0800bed2  ldr.w r3, [r2, #0x278]
 *   0x0800bed6  bfi r3, r1, #0x10, #1
 *   0x0800beda  b #0x800be82
 *   0x0800bedc  ldr r3, [pc, #0x11c]
 *   0x0800bede  ldr.w r2, [r3, #0x238]
 *   0x0800bee2  ubfx r2, r2, #0x18, #3
 *   0x0800bee6  cmp r5, r2
 *   0x0800bee8  beq.w #0x800bc1a
 *   0x0800beec  ldr.w r2, [r3, #0x278]
 *   0x0800bef0  orr r2, r2, #0x1000000
 *   0x0800bef4  str.w r2, [r3, #0x278]
 *   0x0800bef8  ldr.w r2, [r3, #0x238]
 *   0x0800befc  bfi r2, r4, #0x18, #3
 *   0x0800bf00  str.w r2, [r3, #0x238]
 *   0x0800bf04  ldr.w r2, [r3, #0x258]
 *   0x0800bf08  orr r2, r2, #0x1000000
 *   0x0800bf0c  str.w r2, [r3, #0x258]
 *   0x0800bf10  mov r2, r3
 *   0x0800bf12  ldr.w r1, [r3, #0x258]
 *   0x0800bf16  lsls r1, r1, #7
 *   0x0800bf18  bmi #0x800bf12
 *   0x0800bf1a  ldr.w r3, [r2, #0x268]
 *   0x0800bf1e  ubfx r1, r3, #0x18, #1
 *   0x0800bf22  lsls r3, r3, #7
 *   0x0800bf24  bmi #0x800bf1a
 *   0x0800bf26  ldr.w r3, [r2, #0x278]
 *   0x0800bf2a  bfi r3, r1, #0x18, #1
 *   0x0800bf2e  b #0x800be82
 *   0x0800bf30  ldr r3, [pc, #0xc8]
 *   0x0800bf32  ldr.w r2, [r3, #0x240]
 *   0x0800bf36  bfi r2, r4, #0, #1
 *   0x0800bf3a  str.w r2, [r3, #0x240]
 *   0x0800bf3e  b #0x800bc1a
 *   0x0800bf40  ldr r3, [pc, #0xb8]
 *   0x0800bf42  ldr.w r2, [r3, #0x23c]
 *   0x0800bf46  bfi r2, r4, #8, #2
 *   0x0800bf4a  str.w r2, [r3, #0x23c]
 *   0x0800bf4e  b #0x800bc1a
 *   0x0800bf50  ldr r3, [pc, #0xa8]
 *   0x0800bf52  ldr.w r2, [r3, #0x23c]
 *   0x0800bf56  bfi r2, r4, #0x10, #2
 *   0x0800bf5a  b #0x800bf4a
 *   0x0800bf5c  ldr r3, [pc, #0x9c]
 *   0x0800bf5e  ldr.w r2, [r3, #0x240]
 *   0x0800bf62  bfi r2, r4, #8, #1
 *   0x0800bf66  b #0x800bf3a
 *   0x0800bf68  ldr r3, [pc, #0x94]
 *   0x0800bf6a  ldr.w r2, [r3, #0x204]
 *   0x0800bf6e  and r4, r4, #1
 *   0x0800bf72  bfi r2, r4, #0, #1
 *   0x0800bf76  str.w r2, [r3, #0x204]
 *   0x0800bf7a  ldr.w r2, [r3, #0x204]
 *   0x0800bf7e  bfi r2, r4, #8, #1
 *   0x0800bf82  str.w r2, [r3, #0x204]
 *   0x0800bf86  b #0x800bc1a
 *   0x0800bf88  ldr r3, [pc, #0x74]
 *   0x0800bf8a  ldr.w r2, [r3, #0x200]
 *   0x0800bf8e  bfi r2, r4, #0, #2
 *   0x0800bf92  str.w r2, [r3, #0x200]
 *   0x0800bf96  b #0x800bc1a
 *   0x0800bf98  ldr r3, [pc, #0x64]
 *   0x0800bf9a  ldr.w r2, [r3, #0x200]
 *   0x0800bf9e  bfi r2, r4, #8, #2
 *   0x0800bfa2  b #0x800bf92
 *   0x0800bfa4  ldr r3, [pc, #0x58]
 *   0x0800bfa6  ldr.w r2, [r3, #0x200]
 *   0x0800bfaa  bfi r2, r4, #0x10, #2
 *   0x0800bfae  b #0x800bf92
 *   0x0800bfb0  ldr r3, [pc, #0x48]
 *   0x0800bfb2  ldr.w r2, [r3, #0x304]
 *   0x0800bfb6  bfi r2, r4, #0, #2
 *   0x0800bfba  str.w r2, [r3, #0x304]
 *   0x0800bfbe  b #0x800bc1a
 *   0x0800bfc0  ldr r3, [pc, #0x38]
 *   0x0800bfc2  ldr.w r2, [r3, #0x304]
 *   0x0800bfc6  bfi r2, r4, #8, #2
 *   0x0800bfca  b #0x800bfba
 *   0x0800bfcc  ldr r3, [pc, #0x2c]
 *   0x0800bfce  ldr.w r2, [r3, #0x304]
 *   0x0800bfd2  bfi r2, r4, #0x10, #2
 *   0x0800bfd6  b #0x800bfba
 *   0x0800bfd8  ldr r3, [pc, #0x20]
 *   0x0800bfda  ldr.w r2, [r3, #0x304]
 *   0x0800bfde  bfi r2, r4, #0x18, #2
 *   0x0800bfe2  b #0x800bfba
 *   0x0800bfe4  sub.w r3, r6, #0x16
 *   0x0800bfe8  cmp r3, #8
 *   0x0800bfea  ittt ls
 *   0x0800bfec  ldr r0, [pc, #0x14]
 *   0x0800bfee  adds r6, r6, r0
 *   0x0800bff0  strb.w r5, [r6, #0x17e]
 *   0x0800bff4  b #0x800bc1a
 *   0x0800bff6  mvn r0, #1
 *   0x0800bffa  b #0x800bc20
 * Proof decides: this file converts nothing until
 * bootregion_probe.py records C-semantic for the entry.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0800a644(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0800a7e0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0800acf8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0800b910(uint32_t, uint32_t, uint32_t, uint32_t);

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
__attribute__((section(".text.func_0800bb28"), used))
uint32_t boot_0800bb28(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0800bb28;
L0800bb28:
    *(uint32_t *)(_frame + 1000) = r4;
    *(uint32_t *)(_frame + 1004) = r5;
    *(uint32_t *)(_frame + 1008) = r6;
    *(uint32_t *)(_frame + 1012) = r7;
    *(uint32_t *)(_frame + 1016) = r8;
    *(uint32_t *)(_frame + 1020) = lr_;
    r7 = 0x04006F00u;
    r2 = 0x0000000Eu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = r2 * r0 + r7;
    r6 = r0;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + r1));
    r3 = sh_lsr(r3, 0x00000006u);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    { int64_t _d = (int64_t)(r3) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000002u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = r1;
    r8 = r7;
    if (!fZ) goto L0800bb44;
L0800bb42:
    goto L0800bb42;
L0800bb44:
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0800bff6;
L0800bb4a:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 8));
    r5 = r1 & 0xFFu;
    if (r3 != 0) goto L0800bb62;
L0800bb50:
    r0 = ext_0800a644(r0, r1, r2, r3);
    r7 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + r0));
    r0 = r7;
    r0 = ext_0800acf8(r0, r1, r2, r3);
    r0 = r7;
    r0 = ext_0800a7e0(r0, r1, r2, r3);
L0800bb62:
    r7 = 0x0000000Eu;
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = r7 * r6 + r8;
    r8 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + r4));
    r0 = r8;
    r0 = ext_0800acf8(r0, r1, r2, r3);
    r0 = r8;
    r0 = ext_0800a7e0(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 12));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0800bb92;
L0800bb7e:
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r7 + 10));
    r3 = r2 - 0x000000D2u;
    { int64_t _d = (int64_t)(r3) - (0x00000004u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000004u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* itttt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((!fC || fZ)) {
        r3 = 0x04015000u;
    }
    if ((!fC || fZ)) {
        r3 = r3 + r2;
    }
    if ((!fC || fZ)) {
        r2 = 0x00000000u;
    }
    if ((!fC || fZ)) {
        *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 894)) = (uint8_t)r2;
    }
L0800bb92:
    { int64_t _d = (int64_t)(r6) - (0x00000015u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000015u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L0800bfe4;
L0800bb98:
    switch (r6) {
    case 0: goto L0800bbc8;
    case 1: goto L0800bc24;
    case 2: goto L0800bc7a;
    case 3: goto L0800bccc;
    case 4: goto L0800bd1e;
    case 5: goto L0800bd74;
    case 6: goto L0800bdcc;
    case 7: goto L0800be30;
    case 8: goto L0800be88;
    case 9: goto L0800bedc;
    case 10: goto L0800bf30;
    case 11: goto L0800bf40;
    case 12: goto L0800bf50;
    case 13: goto L0800bf5c;
    case 14: goto L0800bf68;
    case 15: goto L0800bf88;
    case 16: goto L0800bf98;
    case 17: goto L0800bfa4;
    case 18: goto L0800bfb0;
    case 19: goto L0800bfc0;
    case 20: goto L0800bfcc;
    case 21: goto L0800bfd8;
    default: return r0; }
L0800bbc8:
    r3 = 0xA2020000u;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 560));
    r2 = (r2 & 0x00000007u);
    { int64_t _d = (int64_t)(r5) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (r2)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0800bc1a;
L0800bbd6:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 624));
    r2 = (r2 | 0x00000001u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 624)) = (uint32_t)r2;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 560));
    r2 = (r2 & ~0x00000007u) | ((r4 << 0) & 0x00000007u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 560)) = (uint32_t)r2;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 592));
    r2 = (r2 | 0x00000001u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 592)) = (uint32_t)r2;
    r2 = r3;
L0800bbfc:
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 592));
    r0 = sh_lsl(r1, 0x0000001Fu);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (fN) goto L0800bbfc;
L0800bc04:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 608));
    r3 = (r3 & 0x00000001u);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0800bc04;
L0800bc0e:
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 624));
    r1 = (r1 & ~0x00000001u) | ((r3 << 0) & 0x00000001u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 624)) = (uint32_t)r1;
L0800bc1a:
    r0 = ext_0800b910(r0, r1, r2, r3);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0800bc20:
    r4 = *(uint32_t *)(_frame + 1000);
    r5 = *(uint32_t *)(_frame + 1004);
    r6 = *(uint32_t *)(_frame + 1008);
    r7 = *(uint32_t *)(_frame + 1012);
    r8 = *(uint32_t *)(_frame + 1016);
    return r0;
L0800bc24:
    r3 = 0xA2020000u;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 560));
    r2 = (r2 >> 8) & 0x00000007u;
    { int64_t _d = (int64_t)(r5) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (r2)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0800bc1a;
L0800bc32:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 624));
    r2 = (r2 | 0x00000100u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 624)) = (uint32_t)r2;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 560));
    r2 = (r2 & ~0x00000700u) | ((r4 << 8) & 0x00000700u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 560)) = (uint32_t)r2;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 592));
    r2 = (r2 | 0x00000100u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 592)) = (uint32_t)r2;
    r2 = r3;
L0800bc58:
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 592));
    r1 = sh_lsl(r1, 0x00000017u);
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (fN) goto L0800bc58;
L0800bc60:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 608));
    r1 = (r3 >> 8) & 0x00000001u;
    r3 = sh_lsl(r3, 0x00000017u);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (fN) goto L0800bc60;
L0800bc6c:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 624));
    r3 = (r3 & ~0x00000100u) | ((r1 << 8) & 0x00000100u);
L0800bc74:
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 624)) = (uint32_t)r3;
    goto L0800bc1a;
L0800bc7a:
    r3 = 0xA2020000u;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 560));
    r2 = (r2 >> 16) & 0x00000007u;
    { int64_t _d = (int64_t)(r5) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (r2)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0800bc1a;
L0800bc88:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 624));
    r2 = (r2 | 0x00010000u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 624)) = (uint32_t)r2;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 560));
    r2 = (r2 & ~0x00070000u) | ((r4 << 16) & 0x00070000u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 560)) = (uint32_t)r2;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 592));
    r2 = (r2 | 0x00010000u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 592)) = (uint32_t)r2;
    r2 = r3;
L0800bcae:
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 592));
    r7 = sh_lsl(r1, 0x0000000Fu);
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (fN) goto L0800bcae;
L0800bcb6:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 608));
    r6 = sh_lsl(r3, 0x0000000Fu);
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r1 = (r3 >> 16) & 0x00000001u;
    if (fN) goto L0800bcb6;
L0800bcc2:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 624));
    r3 = (r3 & ~0x00010000u) | ((r1 << 16) & 0x00010000u);
    goto L0800bc74;
L0800bccc:
    r3 = 0xA2020000u;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 560));
    r2 = (r2 >> 24) & 0x00000007u;
    { int64_t _d = (int64_t)(r5) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (r2)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0800bc1a;
L0800bcda:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 624));
    r2 = (r2 | 0x01000000u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 624)) = (uint32_t)r2;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 560));
    r2 = (r2 & ~0x07000000u) | ((r4 << 24) & 0x07000000u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 560)) = (uint32_t)r2;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 592));
    r2 = (r2 | 0x01000000u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 592)) = (uint32_t)r2;
    r2 = r3;
L0800bd00:
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 592));
    r5 = sh_lsl(r1, 0x00000007u);
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (fN) goto L0800bd00;
L0800bd08:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 608));
    r4 = sh_lsl(r3, 0x00000007u);
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r1 = (r3 >> 24) & 0x00000001u;
    if (fN) goto L0800bd08;
L0800bd14:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 624));
    r3 = (r3 & ~0x01000000u) | ((r1 << 24) & 0x01000000u);
    goto L0800bc74;
L0800bd1e:
    r3 = 0xA2020000u;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 564));
    r2 = (r2 & 0x00000007u);
    { int64_t _d = (int64_t)(r5) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (r2)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0800bc1a;
L0800bd2e:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 628));
    r2 = (r2 | 0x00000001u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 628)) = (uint32_t)r2;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 564));
    r2 = (r2 & ~0x00000007u) | ((r4 << 0) & 0x00000007u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 564)) = (uint32_t)r2;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 596));
    r2 = (r2 | 0x00000001u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 596)) = (uint32_t)r2;
    r2 = r3;
L0800bd54:
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 596));
    r0 = sh_lsl(r1, 0x0000001Fu);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (fN) goto L0800bd54;
L0800bd5c:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 612));
    r3 = (r3 & 0x00000001u);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0800bd5c;
L0800bd66:
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 628));
    r1 = (r1 & ~0x00000001u) | ((r3 << 0) & 0x00000001u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 628)) = (uint32_t)r1;
    goto L0800bc1a;
L0800bd74:
    r3 = 0xA2020000u;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 564));
    r2 = (r2 >> 8) & 0x00000003u;
    { int64_t _d = (int64_t)(r5) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (r2)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0800bc1a;
L0800bd84:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 628));
    r2 = (r2 | 0x00000100u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 628)) = (uint32_t)r2;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 564));
    r2 = (r2 & ~0x00000300u) | ((r4 << 8) & 0x00000300u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 564)) = (uint32_t)r2;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 596));
    r2 = (r2 | 0x00000100u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 596)) = (uint32_t)r2;
    r2 = r3;
L0800bdaa:
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 596));
    r1 = sh_lsl(r1, 0x00000017u);
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (fN) goto L0800bdaa;
L0800bdb2:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 612));
    r1 = (r3 >> 8) & 0x00000001u;
    r3 = sh_lsl(r3, 0x00000017u);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (fN) goto L0800bdb2;
L0800bdbe:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 628));
    r3 = (r3 & ~0x00000100u) | ((r1 << 8) & 0x00000100u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 628)) = (uint32_t)r3;
    goto L0800bc1a;
L0800bdcc:
    r3 = 0xA2020000u;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 568));
    r2 = (r2 & 0x00000007u);
    { int64_t _d = (int64_t)(r5) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (r2)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0800bc1a;
L0800bddc:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 632));
    r2 = (r2 | 0x00000001u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 632)) = (uint32_t)r2;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 568));
    r2 = (r2 & ~0x00000007u) | ((r4 << 0) & 0x00000007u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 568)) = (uint32_t)r2;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 600));
    r2 = (r2 | 0x00000001u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 600)) = (uint32_t)r2;
    r2 = r3;
L0800be02:
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 600));
    r7 = sh_lsl(r1, 0x0000001Fu);
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (fN) goto L0800be02;
L0800be0a:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 616));
    r3 = (r3 & 0x00000001u);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0800be0a;
L0800be14:
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 632));
    r1 = (r1 & ~0x00000001u) | ((r3 << 0) & 0x00000001u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 632)) = (uint32_t)r1;
    goto L0800bc1a;
L0800be30:
    r3 = 0xA2020000u;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 568));
    r2 = (r2 >> 8) & 0x00000007u;
    { int64_t _d = (int64_t)(r5) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (r2)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0800bc1a;
L0800be40:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 632));
    r2 = (r2 | 0x00000100u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 632)) = (uint32_t)r2;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 568));
    r2 = (r2 & ~0x00000700u) | ((r4 << 8) & 0x00000700u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 568)) = (uint32_t)r2;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 600));
    r2 = (r2 | 0x00000100u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 600)) = (uint32_t)r2;
    r2 = r3;
L0800be66:
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 600));
    r6 = sh_lsl(r1, 0x00000017u);
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (fN) goto L0800be66;
L0800be6e:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 616));
    r5 = sh_lsl(r3, 0x00000017u);
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r1 = (r3 >> 8) & 0x00000001u;
    if (fN) goto L0800be6e;
L0800be7a:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 632));
    r3 = (r3 & ~0x00000100u) | ((r1 << 8) & 0x00000100u);
L0800be82:
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 632)) = (uint32_t)r3;
    goto L0800bc1a;
L0800be88:
    r3 = 0xA2020000u;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 568));
    r2 = (r2 >> 16) & 0x00000007u;
    { int64_t _d = (int64_t)(r5) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (r2)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0800bc1a;
L0800be98:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 632));
    r2 = (r2 | 0x00010000u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 632)) = (uint32_t)r2;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 568));
    r2 = (r2 & ~0x00070000u) | ((r4 << 16) & 0x00070000u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 568)) = (uint32_t)r2;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 600));
    r2 = (r2 | 0x00010000u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 600)) = (uint32_t)r2;
    r2 = r3;
L0800bebe:
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 600));
    r4 = sh_lsl(r1, 0x0000000Fu);
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (fN) goto L0800bebe;
L0800bec6:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 616));
    r0 = sh_lsl(r3, 0x0000000Fu);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r1 = (r3 >> 16) & 0x00000001u;
    if (fN) goto L0800bec6;
L0800bed2:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 632));
    r3 = (r3 & ~0x00010000u) | ((r1 << 16) & 0x00010000u);
    goto L0800be82;
L0800bedc:
    r3 = 0xA2020000u;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 568));
    r2 = (r2 >> 24) & 0x00000007u;
    { int64_t _d = (int64_t)(r5) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (r2)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0800bc1a;
L0800beec:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 632));
    r2 = (r2 | 0x01000000u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 632)) = (uint32_t)r2;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 568));
    r2 = (r2 & ~0x07000000u) | ((r4 << 24) & 0x07000000u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 568)) = (uint32_t)r2;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 600));
    r2 = (r2 | 0x01000000u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 600)) = (uint32_t)r2;
    r2 = r3;
L0800bf12:
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 600));
    r1 = sh_lsl(r1, 0x00000007u);
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (fN) goto L0800bf12;
L0800bf1a:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 616));
    r1 = (r3 >> 24) & 0x00000001u;
    r3 = sh_lsl(r3, 0x00000007u);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (fN) goto L0800bf1a;
L0800bf26:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 632));
    r3 = (r3 & ~0x01000000u) | ((r1 << 24) & 0x01000000u);
    goto L0800be82;
L0800bf30:
    r3 = 0xA2020000u;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 576));
    r2 = (r2 & ~0x00000001u) | ((r4 << 0) & 0x00000001u);
L0800bf3a:
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 576)) = (uint32_t)r2;
    goto L0800bc1a;
L0800bf40:
    r3 = 0xA2020000u;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 572));
    r2 = (r2 & ~0x00000300u) | ((r4 << 8) & 0x00000300u);
L0800bf4a:
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 572)) = (uint32_t)r2;
    goto L0800bc1a;
L0800bf50:
    r3 = 0xA2020000u;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 572));
    r2 = (r2 & ~0x00030000u) | ((r4 << 16) & 0x00030000u);
    goto L0800bf4a;
L0800bf5c:
    r3 = 0xA2020000u;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 576));
    r2 = (r2 & ~0x00000100u) | ((r4 << 8) & 0x00000100u);
    goto L0800bf3a;
L0800bf68:
    r3 = 0xA2220000u;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 516));
    r4 = (r4 & 0x00000001u);
    r2 = (r2 & ~0x00000001u) | ((r4 << 0) & 0x00000001u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 516)) = (uint32_t)r2;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 516));
    r2 = (r2 & ~0x00000100u) | ((r4 << 8) & 0x00000100u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 516)) = (uint32_t)r2;
    goto L0800bc1a;
L0800bf88:
    r3 = 0xA2220000u;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 512));
    r2 = (r2 & ~0x00000003u) | ((r4 << 0) & 0x00000003u);
L0800bf92:
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 512)) = (uint32_t)r2;
    goto L0800bc1a;
L0800bf98:
    r3 = 0xA2220000u;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 512));
    r2 = (r2 & ~0x00000300u) | ((r4 << 8) & 0x00000300u);
    goto L0800bf92;
L0800bfa4:
    r3 = 0xA2220000u;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 512));
    r2 = (r2 & ~0x00030000u) | ((r4 << 16) & 0x00030000u);
    goto L0800bf92;
L0800bfb0:
    r3 = 0xA2020000u;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 772));
    r2 = (r2 & ~0x00000003u) | ((r4 << 0) & 0x00000003u);
L0800bfba:
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 772)) = (uint32_t)r2;
    goto L0800bc1a;
L0800bfc0:
    r3 = 0xA2020000u;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 772));
    r2 = (r2 & ~0x00000300u) | ((r4 << 8) & 0x00000300u);
    goto L0800bfba;
L0800bfcc:
    r3 = 0xA2020000u;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 772));
    r2 = (r2 & ~0x00030000u) | ((r4 << 16) & 0x00030000u);
    goto L0800bfba;
L0800bfd8:
    r3 = 0xA2020000u;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 772));
    r2 = (r2 & ~0x03000000u) | ((r4 << 24) & 0x03000000u);
    goto L0800bfba;
L0800bfe4:
    r3 = r6 - 0x00000016u;
    { int64_t _d = (int64_t)(r3) - (0x00000008u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000008u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ittt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((!fC || fZ)) {
        r0 = 0x04015000u;
    }
    if ((!fC || fZ)) {
        r6 = r6 + r0;
    }
    if ((!fC || fZ)) {
        *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 382)) = (uint8_t)r5;
    }
    goto L0800bc1a;
L0800bff6:
    r0 = ~0x00000001u;
    goto L0800bc20;
    return r0;
}

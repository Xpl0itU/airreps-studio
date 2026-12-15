/*
 * func_081d4efc — S865 CM4 image, flash 0x081D4EFC, 1462 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x081d4efc  push {lr}
 *   0x081d4efe  sub sp, #0xfc
 *   0x081d4f00  movs r2, #0xd
 *   0x081d4f02  add r1, sp, #0x88
 *   0x081d4f04  mov.w r0, #0x100
 *   0x081d4f08  bl #0x81d4da8
 *   0x081d4f0c  cmp r0, #1
 *   0x081d4f0e  bne #0x81d4f46
 *   0x081d4f10  ldrh.w r3, [sp, #0x93]
 *   0x081d4f14  str r3, [sp, #0x18]
 *   0x081d4f16  ldrh.w r3, [sp, #0x91]
 *   0x081d4f1a  str r3, [sp, #0x14]
 *   0x081d4f1c  ldrh.w r3, [sp, #0x8f]
 *   0x081d4f20  str r3, [sp, #0x10]
 *   0x081d4f22  ldrh.w r3, [sp, #0x8d]
 *   0x081d4f26  str r3, [sp, #0xc]
 *   0x081d4f28  ldrh.w r3, [sp, #0x8b]
 *   0x081d4f2c  str r3, [sp, #8]
 *   0x081d4f2e  ldrh.w r3, [sp, #0x89]
 *   0x081d4f32  str r3, [sp, #4]
 *   0x081d4f34  ldrb.w r3, [sp, #0x88]
 *   0x081d4f38  str r3, [sp]
 *   0x081d4f3a  ldr r1, [pc, #0x300]
 *   0x081d4f3c  ldr r0, [pc, #0x300]
 *   0x081d4f3e  movs r3, #0
 *   0x081d4f40  movs r2, #8
 *   0x081d4f42  bl #0x8309260
 *   0x081d4f46  movs r2, #0xd
 *   0x081d4f48  add r1, sp, #0x98
 *   0x081d4f4a  movw r0, #0x10d
 *   0x081d4f4e  bl #0x81d4da8
 *   0x081d4f52  cmp r0, #1
 *   0x081d4f54  bne #0x81d4fa0
 *   0x081d4f56  ldrb.w r3, [sp, #0x9e]
 *   0x081d4f5a  str r3, [sp, #0x10]
 *   0x081d4f5c  ldrh.w r3, [sp, #0x9c]
 *   0x081d4f60  str r3, [sp, #0xc]
 *   0x081d4f62  ldrb.w r3, [sp, #0x9b]
 *   0x081d4f66  str r3, [sp, #8]
 *   0x081d4f68  ldrh.w r3, [sp, #0x99]
 *   0x081d4f6c  str r3, [sp, #4]
 *   0x081d4f6e  ldrb.w r3, [sp, #0x98]
 *   0x081d4f72  ldr r1, [pc, #0x2d0]
 *   0x081d4f74  ldr r0, [pc, #0x2c8]
 *   0x081d4f76  str r3, [sp]
 *   0x081d4f78  movs r2, #6
 *   0x081d4f7a  movs r3, #0xd
 *   0x081d4f7c  bl #0x8309260
 *   0x081d4f80  ldrb.w r3, [sp, #0xa4]
 *   0x081d4f84  str r3, [sp, #8]
 *   0x081d4f86  ldrh.w r3, [sp, #0xa2]
 *   0x081d4f8a  str r3, [sp, #4]
 *   0x081d4f8c  ldrb.w r3, [sp, #0xa1]
 *   0x081d4f90  str r3, [sp]
 *   0x081d4f92  ldr r1, [pc, #0x2b4]
 *   0x081d4f94  ldrh.w r3, [sp, #0x9f]
 *   0x081d4f98  ldr r0, [pc, #0x2a4]
 *   0x081d4f9a  movs r2, #4
 *   0x081d4f9c  bl #0x8309260
 *   0x081d4fa0  movs r2, #3
 *   0x081d4fa2  add r1, sp, #0x30
 *   0x081d4fa4  mov.w r0, #0x11a
 *   0x081d4fa8  bl #0x81d4da8
 *   0x081d4fac  cmp r0, #1
 *   0x081d4fae  bne #0x81d4fce
 *   0x081d4fb0  ldrb.w r3, [sp, #0x32]
 *   0x081d4fb4  str r3, [sp, #8]
 *   0x081d4fb6  ldrb.w r3, [sp, #0x31]
 *   0x081d4fba  str r3, [sp, #4]
 *   0x081d4fbc  ldrb.w r3, [sp, #0x30]
 *   0x081d4fc0  str r3, [sp]
 *   0x081d4fc2  ldr r1, [pc, #0x288]
 *   0x081d4fc4  ldr r0, [pc, #0x278]
 *   0x081d4fc6  movs r3, #0x1a
 *   0x081d4fc8  movs r2, #4
 *   0x081d4fca  bl #0x8309260
 *   0x081d4fce  movs r2, #5
 *   0x081d4fd0  add r1, sp, #0x48
 *   0x081d4fd2  movw r0, #0x11d
 *   0x081d4fd6  bl #0x81d4da8
 *   0x081d4fda  cmp r0, #1
 *   0x081d4fdc  bne #0x81d5008
 *   0x081d4fde  ldrb.w r3, [sp, #0x4c]
 *   0x081d4fe2  str r3, [sp, #0x10]
 *   0x081d4fe4  ldrb.w r3, [sp, #0x4b]
 *   0x081d4fe8  str r3, [sp, #0xc]
 *   0x081d4fea  ldrb.w r3, [sp, #0x4a]
 *   0x081d4fee  str r3, [sp, #8]
 *   0x081d4ff0  ldrb.w r3, [sp, #0x49]
 *   0x081d4ff4  str r3, [sp, #4]
 *   0x081d4ff6  ldrb.w r3, [sp, #0x48]
 *   0x081d4ffa  str r3, [sp]
 *   0x081d4ffc  ldr r1, [pc, #0x250]
 *   0x081d4ffe  ldr r0, [pc, #0x240]
 *   0x081d5000  movs r3, #0x1d
 *   0x081d5002  movs r2, #6
 *   0x081d5004  bl #0x8309260
 *   0x081d5008  movs r2, #0xd
 *   0x081d500a  add r1, sp, #0xa8
 *   0x081d500c  mov.w r0, #0x122
 *   0x081d5010  bl #0x81d4da8
 *   0x081d5014  cmp r0, #1
 *   0x081d5016  bne #0x81d5062
 *   0x081d5018  ldrb.w r3, [sp, #0xae]
 *   0x081d501c  str r3, [sp, #0x10]
 *   0x081d501e  ldrh.w r3, [sp, #0xac]
 *   0x081d5022  str r3, [sp, #0xc]
 *   0x081d5024  ldrb.w r3, [sp, #0xab]
 *   0x081d5028  str r3, [sp, #8]
 *   0x081d502a  ldrh.w r3, [sp, #0xa9]
 *   0x081d502e  str r3, [sp, #4]
 *   0x081d5030  ldrb.w r3, [sp, #0xa8]
 *   0x081d5034  ldr r1, [pc, #0x21c]
 *   0x081d5036  ldr r0, [pc, #0x208]
 *   0x081d5038  str r3, [sp]
 *   0x081d503a  movs r2, #6
 *   0x081d503c  movs r3, #0x22
 *   0x081d503e  bl #0x8309260
 *   0x081d5042  ldrb.w r3, [sp, #0xb4]
 *   0x081d5046  str r3, [sp, #8]
 *   0x081d5048  ldrh.w r3, [sp, #0xb2]
 *   0x081d504c  str r3, [sp, #4]
 *   0x081d504e  ldrb.w r3, [sp, #0xb1]
 *   0x081d5052  str r3, [sp]
 *   0x081d5054  ldr r1, [pc, #0x200]
 *   0x081d5056  ldrh.w r3, [sp, #0xaf]
 *   0x081d505a  ldr r0, [pc, #0x1e4]
 *   0x081d505c  movs r2, #4
 *   0x081d505e  bl #0x8309260
 *   0x081d5062  movs r2, #7
 *   0x081d5064  add r1, sp, #0x50
 *   0x081d5066  movw r0, #0x131
 *   0x081d506a  bl #0x81d4da8
 *   0x081d506e  cmp r0, #1
 *   0x081d5070  bne #0x81d509c
 *   0x081d5072  ldrb.w r3, [sp, #0x56]
 *   0x081d5076  str r3, [sp, #0x10]
 *   0x081d5078  ldrh.w r3, [sp, #0x54]
 *   0x081d507c  str r3, [sp, #0xc]
 *   0x081d507e  ldrb.w r3, [sp, #0x53]
 *   0x081d5082  str r3, [sp, #8]
 *   0x081d5084  ldrh.w r3, [sp, #0x51]
 *   0x081d5088  str r3, [sp, #4]
 *   0x081d508a  ldrb.w r3, [sp, #0x50]
 *   0x081d508e  str r3, [sp]
 *   0x081d5090  ldr r1, [pc, #0x1c8]
 *   0x081d5092  ldr r0, [pc, #0x1ac]
 *   0x081d5094  movs r3, #0x31
 *   0x081d5096  movs r2, #6
 *   0x081d5098  bl #0x8309260
 *   0x081d509c  movs r2, #7
 *   0x081d509e  add r1, sp, #0x58
 *   0x081d50a0  mov.w r0, #0x138
 *   0x081d50a4  bl #0x81d4da8
 *   0x081d50a8  cmp r0, #1
 *   0x081d50aa  bne #0x81d50d6
 *   0x081d50ac  ldrb.w r3, [sp, #0x5e]
 *   0x081d50b0  str r3, [sp, #0x10]
 *   0x081d50b2  ldrh.w r3, [sp, #0x5c]
 *   0x081d50b6  str r3, [sp, #0xc]
 *   0x081d50b8  ldrb.w r3, [sp, #0x5b]
 *   0x081d50bc  str r3, [sp, #8]
 *   0x081d50be  ldrh.w r3, [sp, #0x59]
 *   0x081d50c2  str r3, [sp, #4]
 *   0x081d50c4  ldrb.w r3, [sp, #0x58]
 *   0x081d50c8  str r3, [sp]
 *   0x081d50ca  ldr r1, [pc, #0x194]
 *   0x081d50cc  ldr r0, [pc, #0x170]
 *   0x081d50ce  movs r3, #0x38
 *   0x081d50d0  movs r2, #6
 *   0x081d50d2  bl #0x8309260
 *   0x081d50d6  movs r2, #7
 *   0x081d50d8  add r1, sp, #0x60
 *   0x081d50da  movw r0, #0x13f
 *   0x081d50de  bl #0x81d4da8
 *   0x081d50e2  cmp r0, #1
 *   0x081d50e4  bne #0x81d5110
 *   0x081d50e6  ldrb.w r3, [sp, #0x66]
 *   0x081d50ea  str r3, [sp, #0x10]
 *   0x081d50ec  ldrh.w r3, [sp, #0x64]
 *   0x081d50f0  str r3, [sp, #0xc]
 *   0x081d50f2  ldrb.w r3, [sp, #0x63]
 *   0x081d50f6  str r3, [sp, #8]
 *   0x081d50f8  ldrh.w r3, [sp, #0x61]
 *   0x081d50fc  str r3, [sp, #4]
 *   0x081d50fe  ldrb.w r3, [sp, #0x60]
 *   0x081d5102  str r3, [sp]
 *   0x081d5104  ldr r1, [pc, #0x15c]
 *   0x081d5106  ldr r0, [pc, #0x138]
 *   0x081d5108  movs r3, #0x3f
 *   0x081d510a  movs r2, #6
 *   0x081d510c  bl #0x8309260
 *   0x081d5110  movs r2, #7
 *   0x081d5112  add r1, sp, #0x68
 *   0x081d5114  mov.w r0, #0x146
 *   0x081d5118  bl #0x81d4da8
 *   0x081d511c  cmp r0, #1
 *   0x081d511e  bne #0x81d514a
 *   0x081d5120  ldrb.w r3, [sp, #0x6e]
 *   0x081d5124  str r3, [sp, #0x10]
 *   0x081d5126  ldrh.w r3, [sp, #0x6c]
 *   0x081d512a  str r3, [sp, #0xc]
 *   0x081d512c  ldrb.w r3, [sp, #0x6b]
 *   0x081d5130  str r3, [sp, #8]
 *   0x081d5132  ldrh.w r3, [sp, #0x69]
 *   0x081d5136  str r3, [sp, #4]
 *   0x081d5138  ldrb.w r3, [sp, #0x68]
 *   0x081d513c  str r3, [sp]
 *   0x081d513e  ldr r1, [pc, #0x128]
 *   0x081d5140  ldr r0, [pc, #0xfc]
 *   0x081d5142  movs r3, #0x46
 *   0x081d5144  movs r2, #6
 *   0x081d5146  bl #0x8309260
 *   0x081d514a  movs r2, #7
 *   0x081d514c  add r1, sp, #0x70
 *   0x081d514e  mov.w r0, #0x154
 *   0x081d5152  bl #0x81d4da8
 *   0x081d5156  cmp r0, #1
 *   0x081d5158  bne #0x81d517e
 *   0x081d515a  ldrh.w r3, [sp, #0x75]
 *   0x081d515e  str r3, [sp, #0xc]
 *   0x081d5160  ldrh.w r3, [sp, #0x73]
 *   0x081d5164  str r3, [sp, #8]
 *   0x081d5166  ldrh.w r3, [sp, #0x71]
 *   0x081d516a  str r3, [sp, #4]
 *   0x081d516c  ldrb.w r3, [sp, #0x70]
 *   0x081d5170  str r3, [sp]
 *   0x081d5172  ldr r1, [pc, #0xf8]
 *   0x081d5174  ldr r0, [pc, #0xc8]
 *   0x081d5176  movs r3, #0x54
 *   0x081d5178  movs r2, #5
 *   0x081d517a  bl #0x8309260
 *   0x081d517e  movs r2, #7
 *   0x081d5180  add r1, sp, #0x78
 *   0x081d5182  movw r0, #0x15b
 *   0x081d5186  bl #0x81d4da8
 *   0x081d518a  cmp r0, #1
 *   0x081d518c  bne #0x81d51b8
 *   0x081d518e  ldrb.w r3, [sp, #0x7e]
 *   0x081d5192  str r3, [sp, #0x10]
 *   0x081d5194  ldrh.w r3, [sp, #0x7c]
 *   0x081d5198  str r3, [sp, #0xc]
 *   0x081d519a  ldrb.w r3, [sp, #0x7b]
 *   0x081d519e  str r3, [sp, #8]
 *   0x081d51a0  ldrh.w r3, [sp, #0x79]
 *   0x081d51a4  str r3, [sp, #4]
 *   0x081d51a6  ldrb.w r3, [sp, #0x78]
 *   0x081d51aa  str r3, [sp]
 *   0x081d51ac  ldr r1, [pc, #0xc0]
 *   0x081d51ae  ldr r0, [pc, #0x90]
 *   0x081d51b0  movs r3, #0x5b
 *   0x081d51b2  movs r2, #6
 *   0x081d51b4  bl #0x8309260
 *   0x081d51b8  movs r2, #3
 *   0x081d51ba  add r1, sp, #0x34
 *   0x081d51bc  mov.w r0, #0x162
 *   0x081d51c0  bl #0x81d4da8
 *   0x081d51c4  cmp r0, #1
 *   0x081d51c6  bne #0x81d51e6
 *   0x081d51c8  ldrb.w r3, [sp, #0x36]
 *   0x081d51cc  str r3, [sp, #8]
 *   0x081d51ce  ldrb.w r3, [sp, #0x35]
 *   0x081d51d2  str r3, [sp, #4]
 *   0x081d51d4  ldrb.w r3, [sp, #0x34]
 *   0x081d51d8  str r3, [sp]
 *   0x081d51da  ldr r1, [pc, #0x98]
 *   0x081d51dc  ldr r0, [pc, #0x60]
 *   0x081d51de  movs r3, #0x62
 *   0x081d51e0  movs r2, #4
 *   0x081d51e2  bl #0x8309260
 *   0x081d51e6  movs r2, #0xd
 *   0x081d51e8  add r1, sp, #0xb8
 *   0x081d51ea  movw r0, #0x165
 *   0x081d51ee  bl #0x81d4da8
 *   0x081d51f2  cmp r0, #1
 *   0x081d51f4  bne #0x81d527c
 *   0x081d51f6  ldrb.w r3, [sp, #0xc4]
 *   0x081d51fa  str r3, [sp, #0x20]
 *   0x081d51fc  ldrh.w r3, [sp, #0xc2]
 *   0x081d5200  str r3, [sp, #0x1c]
 *   0x081d5202  ldrb.w r3, [sp, #0xc1]
 *   0x081d5206  str r3, [sp, #0x18]
 *   0x081d5208  ldrh.w r3, [sp, #0xbf]
 *   0x081d520c  str r3, [sp, #0x14]
 *   0x081d520e  ldrb.w r3, [sp, #0xbe]
 *   0x081d5212  str r3, [sp, #0x10]
 *   0x081d5214  ldrh.w r3, [sp, #0xbc]
 *   0x081d5218  str r3, [sp, #0xc]
 *   0x081d521a  ldrb.w r3, [sp, #0xbb]
 *   0x081d521e  str r3, [sp, #8]
 *   0x081d5220  ldrh.w r3, [sp, #0xb9]
 *   0x081d5224  str r3, [sp, #4]
 *   0x081d5226  ldrb.w r3, [sp, #0xb8]
 *   0x081d522a  str r3, [sp]
 *   0x081d522c  ldr r1, [pc, #0x48]
 *   0x081d522e  ldr r0, [pc, #0x10]
 *   0x081d5230  movs r3, #0x65
 *   0x081d5232  movs r2, #0xa
 *   0x081d5234  bl #0x8309260
 *   0x081d5238  b #0x81d527c
 *   0x081d527c  movs r2, #0xd
 *   0x081d527e  add r1, sp, #0xc8
 *   0x081d5280  movw r0, #0x173
 *   0x081d5284  bl #0x81d4da8
 *   0x081d5288  cmp r0, #1
 *   0x081d528a  bne #0x81d52ce
 *   0x081d528c  ldrb.w r3, [sp, #0xd4]
 *   0x081d5290  str r3, [sp, #0x20]
 *   0x081d5292  ldrh.w r3, [sp, #0xd2]
 *   0x081d5296  str r3, [sp, #0x1c]
 *   0x081d5298  ldrb.w r3, [sp, #0xd1]
 *   0x081d529c  str r3, [sp, #0x18]
 *   0x081d529e  ldrh.w r3, [sp, #0xcf]
 *   0x081d52a2  str r3, [sp, #0x14]
 *   0x081d52a4  ldrb.w r3, [sp, #0xce]
 *   0x081d52a8  str r3, [sp, #0x10]
 *   0x081d52aa  ldrh.w r3, [sp, #0xcc]
 *   0x081d52ae  str r3, [sp, #0xc]
 *   0x081d52b0  ldrb.w r3, [sp, #0xcb]
 *   0x081d52b4  str r3, [sp, #8]
 *   0x081d52b6  ldrh.w r3, [sp, #0xc9]
 *   0x081d52ba  str r3, [sp, #4]
 *   0x081d52bc  ldrb.w r3, [sp, #0xc8]
 *   0x081d52c0  str r3, [sp]
 *   0x081d52c2  ldr r1, [pc, #0x1f0]
 *   0x081d52c4  ldr r0, [pc, #0x1f0]
 *   0x081d52c6  movs r3, #0x73
 *   0x081d52c8  movs r2, #0xa
 *   0x081d52ca  bl #0x8309260
 *   0x081d52ce  movs r2, #7
 *   0x081d52d0  add r1, sp, #0x80
 *   0x081d52d2  movw r0, #0x181
 *   0x081d52d6  bl #0x81d4da8
 *   0x081d52da  cmp r0, #1
 *   0x081d52dc  bne #0x81d5302
 *   0x081d52de  ldrh.w r3, [sp, #0x85]
 *   0x081d52e2  str r3, [sp, #0xc]
 *   0x081d52e4  ldrh.w r3, [sp, #0x83]
 *   0x081d52e8  str r3, [sp, #8]
 *   0x081d52ea  ldrh.w r3, [sp, #0x81]
 *   0x081d52ee  str r3, [sp, #4]
 *   0x081d52f0  ldrb.w r3, [sp, #0x80]
 *   0x081d52f4  str r3, [sp]
 *   0x081d52f6  ldr r1, [pc, #0x1c4]
 *   0x081d52f8  ldr r0, [pc, #0x1bc]
 *   0x081d52fa  movs r3, #0x81
 *   0x081d52fc  movs r2, #5
 *   0x081d52fe  bl #0x8309260
 *   0x081d5302  movs r2, #4
 *   0x081d5304  add r1, sp, #0x40
 *   0x081d5306  mov.w r0, #0x188
 *   0x081d530a  bl #0x81d4da8
 *   0x081d530e  cmp r0, #1
 *   0x081d5310  bne #0x81d5330
 *   0x081d5312  ldrb.w r3, [sp, #0x43]
 *   0x081d5316  str r3, [sp, #8]
 *   0x081d5318  ldrh.w r3, [sp, #0x41]
 *   0x081d531c  str r3, [sp, #4]
 *   0x081d531e  ldrb.w r3, [sp, #0x40]
 *   0x081d5322  str r3, [sp]
 *   0x081d5324  ldr r1, [pc, #0x198]
 *   0x081d5326  ldr r0, [pc, #0x190]
 *   0x081d5328  movs r3, #0x88
 *   0x081d532a  movs r2, #4
 *   0x081d532c  bl #0x8309260
 *   0x081d5330  movs r2, #4
 *   0x081d5332  add r1, sp, #0x44
 *   0x081d5334  mov.w r0, #0x18c
 *   0x081d5338  bl #0x81d4da8
 *   0x081d533c  cmp r0, #1
 *   0x081d533e  bne #0x81d5364
 *   0x081d5340  ldrb.w r3, [sp, #0x47]
 *   0x081d5344  str r3, [sp, #0xc]
 *   0x081d5346  ldrb.w r3, [sp, #0x46]
 *   0x081d534a  str r3, [sp, #8]
 *   0x081d534c  ldrb.w r3, [sp, #0x45]
 *   0x081d5350  str r3, [sp, #4]
 *   0x081d5352  ldrb.w r3, [sp, #0x44]
 *   0x081d5356  str r3, [sp]
 *   0x081d5358  ldr r1, [pc, #0x168]
 *   0x081d535a  ldr r0, [pc, #0x15c]
 *   0x081d535c  movs r3, #0x8c
 *   0x081d535e  movs r2, #5
 *   0x081d5360  bl #0x8309260
 *   0x081d5364  movs r2, #3
 *   0x081d5366  add r1, sp, #0x38
 *   0x081d5368  mov.w r0, #0x190
 *   0x081d536c  bl #0x81d4da8
 *   0x081d5370  cmp r0, #1
 *   0x081d5372  bne #0x81d5392
 *   0x081d5374  ldrb.w r3, [sp, #0x3a]
 *   0x081d5378  str r3, [sp, #8]
 *   0x081d537a  ldrb.w r3, [sp, #0x39]
 *   0x081d537e  str r3, [sp, #4]
 *   0x081d5380  ldrb.w r3, [sp, #0x38]
 *   0x081d5384  str r3, [sp]
 *   0x081d5386  ldr r1, [pc, #0x140]
 *   0x081d5388  ldr r0, [pc, #0x12c]
 *   0x081d538a  movs r3, #0x90
 *   0x081d538c  movs r2, #4
 *   0x081d538e  bl #0x8309260
 *   0x081d5392  movs r2, #0xd
 *   0x081d5394  add r1, sp, #0xd8
 *   0x081d5396  movw r0, #0x193
 *   0x081d539a  bl #0x81d4da8
 *   0x081d539e  cmp r0, #1
 *   0x081d53a0  bne #0x81d53ec
 *   0x081d53a2  ldrb.w r3, [sp, #0xde]
 *   0x081d53a6  str r3, [sp, #0x10]
 *   0x081d53a8  ldrh.w r3, [sp, #0xdc]
 *   0x081d53ac  str r3, [sp, #0xc]
 *   0x081d53ae  ldrb.w r3, [sp, #0xdb]
 *   0x081d53b2  str r3, [sp, #8]
 *   0x081d53b4  ldrh.w r3, [sp, #0xd9]
 *   0x081d53b8  str r3, [sp, #4]
 *   0x081d53ba  ldrb.w r3, [sp, #0xd8]
 *   0x081d53be  ldr r1, [pc, #0x10c]
 *   0x081d53c0  ldr r0, [pc, #0xf4]
 *   0x081d53c2  str r3, [sp]
 *   0x081d53c4  movs r2, #6
 *   0x081d53c6  movs r3, #0x93
 *   0x081d53c8  bl #0x8309260
 *   0x081d53cc  ldrb.w r3, [sp, #0xe4]
 *   0x081d53d0  str r3, [sp, #8]
 *   0x081d53d2  ldrh.w r3, [sp, #0xe2]
 *   0x081d53d6  str r3, [sp, #4]
 *   0x081d53d8  ldrb.w r3, [sp, #0xe1]
 *   0x081d53dc  str r3, [sp]
 *   0x081d53de  ldr r1, [pc, #0xf0]
 *   0x081d53e0  ldrh.w r3, [sp, #0xdf]
 *   0x081d53e4  ldr r0, [pc, #0xd0]
 *   0x081d53e6  movs r2, #4
 *   0x081d53e8  bl #0x8309260
 *   0x081d53ec  movs r2, #3
 *   0x081d53ee  add r1, sp, #0x3c
 *   0x081d53f0  mov.w r0, #0x1a0
 *   0x081d53f4  bl #0x81d4da8
 *   0x081d53f8  cmp r0, #1
 *   0x081d53fa  bne #0x81d541a
 *   0x081d53fc  ldrb.w r3, [sp, #0x3e]
 *   0x081d5400  str r3, [sp, #8]
 *   0x081d5402  ldrb.w r3, [sp, #0x3d]
 *   0x081d5406  str r3, [sp, #4]
 *   0x081d5408  ldrb.w r3, [sp, #0x3c]
 *   0x081d540c  str r3, [sp]
 *   0x081d540e  ldr r1, [pc, #0xc4]
 *   0x081d5410  ldr r0, [pc, #0xa4]
 *   0x081d5412  movs r3, #0xa0
 *   0x081d5414  movs r2, #4
 *   0x081d5416  bl #0x8309260
 *   0x081d541a  movs r2, #1
 *   0x081d541c  add.w r1, sp, #0x2b
 *   0x081d5420  movw r0, #0x1a3
 *   0x081d5424  bl #0x81d4da8
 *   0x081d5428  cmp r0, #1
 *   0x081d542a  bne #0x81d543e
 *   0x081d542c  ldrb.w r3, [sp, #0x2b]
 *   0x081d5430  str r3, [sp]
 *   0x081d5432  ldr r1, [pc, #0xa4]
 *   0x081d5434  ldr r0, [pc, #0x80]
 *   0x081d5436  movs r3, #0xa3
 *   0x081d5438  movs r2, #2
 *   0x081d543a  bl #0x8309260
 *   0x081d543e  movs r2, #2
 *   0x081d5440  add r1, sp, #0x2c
 *   0x081d5442  mov.w r0, #0x1a4
 *   0x081d5446  bl #0x81d4da8
 *   0x081d544a  cmp r0, #1
 *   0x081d544c  bne #0x81d5466
 *   0x081d544e  ldrb.w r3, [sp, #0x2d]
 *   0x081d5452  str r3, [sp, #4]
 *   0x081d5454  ldrb.w r3, [sp, #0x2c]
 *   0x081d5458  str r3, [sp]
 *   0x081d545a  ldr r1, [pc, #0x80]
 *   0x081d545c  ldr r0, [pc, #0x58]
 *   0x081d545e  movs r3, #0xa4
 *   0x081d5460  movs r2, #3
 *   0x081d5462  bl #0x8309260
 *   0x081d5466  movs r2, #0xd
 *   0x081d5468  add r1, sp, #0xe8
 *   0x081d546a  mov.w r0, #0x1a6
 *   0x081d546e  bl #0x81d4da8
 *   0x081d5472  cmp r0, #1
 *   0x081d5474  bne #0x81d54ac
 *   0x081d5476  ldrh.w r3, [sp, #0xf3]
 *   0x081d547a  str r3, [sp, #0x18]
 *   0x081d547c  ldrh.w r3, [sp, #0xf1]
 *   0x081d5480  str r3, [sp, #0x14]
 *   0x081d5482  ldrh.w r3, [sp, #0xef]
 *   0x081d5486  str r3, [sp, #0x10]
 *   0x081d5488  ldrh.w r3, [sp, #0xed]
 *   0x081d548c  str r3, [sp, #0xc]
 *   0x081d548e  ldrh.w r3, [sp, #0xeb]
 *   0x081d5492  str r3, [sp, #8]
 *   0x081d5494  ldrh.w r3, [sp, #0xe9]
 *   0x081d5498  str r3, [sp, #4]
 *   0x081d549a  ldrb.w r3, [sp, #0xe8]
 *   0x081d549e  str r3, [sp]
 *   0x081d54a0  ldr r1, [pc, #0x3c]
 *   0x081d54a2  ldr r0, [pc, #0x14]
 *   0x081d54a4  movs r3, #0xa6
 *   0x081d54a6  movs r2, #8
 *   0x081d54a8  bl #0x8309260
 *   0x081d54ac  add sp, #0xfc
 *   0x081d54ae  ldr pc, [sp], #4
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081d4da8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_081d4efc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L081d4efc;
L081d4efc:
    *(uint32_t *)(_frame + 1020) = lr_;
    r2 = 0x0000000Du;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (uint32_t)(uintptr_t)(_frame + 768) + 0x00000088u;
    r0 = 0x00000100u;
    r0 = ext_081d4da8(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000001u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081d4f46;
L081d4f10:
    r3 = *(volatile uint16_t *)((_frame + 915));
    *(volatile uint32_t *)((_frame + 792)) = (uint32_t)r3;
    r3 = *(volatile uint16_t *)((_frame + 913));
    *(volatile uint32_t *)((_frame + 788)) = (uint32_t)r3;
    r3 = *(volatile uint16_t *)((_frame + 911));
    *(volatile uint32_t *)((_frame + 784)) = (uint32_t)r3;
    r3 = *(volatile uint16_t *)((_frame + 909));
    *(volatile uint32_t *)((_frame + 780)) = (uint32_t)r3;
    r3 = *(volatile uint16_t *)((_frame + 907));
    *(volatile uint32_t *)((_frame + 776)) = (uint32_t)r3;
    r3 = *(volatile uint16_t *)((_frame + 905));
    *(volatile uint32_t *)((_frame + 772)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)((_frame + 904));
    *(volatile uint32_t *)((_frame + 768)) = (uint32_t)r3;
    r1 = 0x06008798u;
    r0 = 0x08339318u;
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x00000008u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
L081d4f46:
    r2 = 0x0000000Du;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (uint32_t)(uintptr_t)(_frame + 768) + 0x00000098u;
    r0 = 0x010Du;
    r0 = ext_081d4da8(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000001u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081d4fa0;
L081d4f56:
    r3 = *(volatile uint8_t *)((_frame + 926));
    *(volatile uint32_t *)((_frame + 784)) = (uint32_t)r3;
    r3 = *(volatile uint16_t *)((_frame + 924));
    *(volatile uint32_t *)((_frame + 780)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)((_frame + 923));
    *(volatile uint32_t *)((_frame + 776)) = (uint32_t)r3;
    r3 = *(volatile uint16_t *)((_frame + 921));
    *(volatile uint32_t *)((_frame + 772)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)((_frame + 920));
    r1 = 0x06008826u;
    r0 = 0x08339318u;
    *(volatile uint32_t *)((_frame + 768)) = (uint32_t)r3;
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = 0x0000000Du;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)((_frame + 932));
    *(volatile uint32_t *)((_frame + 776)) = (uint32_t)r3;
    r3 = *(volatile uint16_t *)((_frame + 930));
    *(volatile uint32_t *)((_frame + 772)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)((_frame + 929));
    *(volatile uint32_t *)((_frame + 768)) = (uint32_t)r3;
    r1 = 0x060088AEu;
    r3 = *(volatile uint16_t *)((_frame + 927));
    r0 = 0x08339318u;
    r2 = 0x00000004u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
L081d4fa0:
    r2 = 0x00000003u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (uint32_t)(uintptr_t)(_frame + 768) + 0x00000030u;
    r0 = 0x0000011Au;
    r0 = ext_081d4da8(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000001u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081d4fce;
L081d4fb0:
    r3 = *(volatile uint8_t *)((_frame + 818));
    *(volatile uint32_t *)((_frame + 776)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)((_frame + 817));
    *(volatile uint32_t *)((_frame + 772)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)((_frame + 816));
    *(volatile uint32_t *)((_frame + 768)) = (uint32_t)r3;
    r1 = 0x0600892Fu;
    r0 = 0x08339318u;
    r3 = 0x0000001Au;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x00000004u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
L081d4fce:
    r2 = 0x00000005u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (uint32_t)(uintptr_t)(_frame + 768) + 0x00000048u;
    r0 = 0x011Du;
    r0 = ext_081d4da8(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000001u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081d5008;
L081d4fde:
    r3 = *(volatile uint8_t *)((_frame + 844));
    *(volatile uint32_t *)((_frame + 784)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)((_frame + 843));
    *(volatile uint32_t *)((_frame + 780)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)((_frame + 842));
    *(volatile uint32_t *)((_frame + 776)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)((_frame + 841));
    *(volatile uint32_t *)((_frame + 772)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)((_frame + 840));
    *(volatile uint32_t *)((_frame + 768)) = (uint32_t)r3;
    r1 = 0x0600899Au;
    r0 = 0x08339318u;
    r3 = 0x0000001Du;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
L081d5008:
    r2 = 0x0000000Du;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (uint32_t)(uintptr_t)(_frame + 768) + 0x000000A8u;
    r0 = 0x00000122u;
    r0 = ext_081d4da8(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000001u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081d5062;
L081d5018:
    r3 = *(volatile uint8_t *)((_frame + 942));
    *(volatile uint32_t *)((_frame + 784)) = (uint32_t)r3;
    r3 = *(volatile uint16_t *)((_frame + 940));
    *(volatile uint32_t *)((_frame + 780)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)((_frame + 939));
    *(volatile uint32_t *)((_frame + 776)) = (uint32_t)r3;
    r3 = *(volatile uint16_t *)((_frame + 937));
    *(volatile uint32_t *)((_frame + 772)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)((_frame + 936));
    r1 = 0x06008A22u;
    r0 = 0x08339318u;
    *(volatile uint32_t *)((_frame + 768)) = (uint32_t)r3;
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = 0x00000022u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)((_frame + 948));
    *(volatile uint32_t *)((_frame + 776)) = (uint32_t)r3;
    r3 = *(volatile uint16_t *)((_frame + 946));
    *(volatile uint32_t *)((_frame + 772)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)((_frame + 945));
    *(volatile uint32_t *)((_frame + 768)) = (uint32_t)r3;
    r1 = 0x06008AC0u;
    r3 = *(volatile uint16_t *)((_frame + 943));
    r0 = 0x08339318u;
    r2 = 0x00000004u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
L081d5062:
    r2 = 0x00000007u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (uint32_t)(uintptr_t)(_frame + 768) + 0x00000050u;
    r0 = 0x0131u;
    r0 = ext_081d4da8(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000001u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081d509c;
L081d5072:
    r3 = *(volatile uint8_t *)((_frame + 854));
    *(volatile uint32_t *)((_frame + 784)) = (uint32_t)r3;
    r3 = *(volatile uint16_t *)((_frame + 852));
    *(volatile uint32_t *)((_frame + 780)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)((_frame + 851));
    *(volatile uint32_t *)((_frame + 776)) = (uint32_t)r3;
    r3 = *(volatile uint16_t *)((_frame + 849));
    *(volatile uint32_t *)((_frame + 772)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)((_frame + 848));
    *(volatile uint32_t *)((_frame + 768)) = (uint32_t)r3;
    r1 = 0x06008B53u;
    r0 = 0x08339318u;
    r3 = 0x00000031u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
L081d509c:
    r2 = 0x00000007u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (uint32_t)(uintptr_t)(_frame + 768) + 0x00000058u;
    r0 = 0x00000138u;
    r0 = ext_081d4da8(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000001u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081d50d6;
L081d50ac:
    r3 = *(volatile uint8_t *)((_frame + 862));
    *(volatile uint32_t *)((_frame + 784)) = (uint32_t)r3;
    r3 = *(volatile uint16_t *)((_frame + 860));
    *(volatile uint32_t *)((_frame + 780)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)((_frame + 859));
    *(volatile uint32_t *)((_frame + 776)) = (uint32_t)r3;
    r3 = *(volatile uint16_t *)((_frame + 857));
    *(volatile uint32_t *)((_frame + 772)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)((_frame + 856));
    *(volatile uint32_t *)((_frame + 768)) = (uint32_t)r3;
    r1 = 0x06008BC8u;
    r0 = 0x08339318u;
    r3 = 0x00000038u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
L081d50d6:
    r2 = 0x00000007u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (uint32_t)(uintptr_t)(_frame + 768) + 0x00000060u;
    r0 = 0x013Fu;
    r0 = ext_081d4da8(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000001u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081d5110;
L081d50e6:
    r3 = *(volatile uint8_t *)((_frame + 870));
    *(volatile uint32_t *)((_frame + 784)) = (uint32_t)r3;
    r3 = *(volatile uint16_t *)((_frame + 868));
    *(volatile uint32_t *)((_frame + 780)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)((_frame + 867));
    *(volatile uint32_t *)((_frame + 776)) = (uint32_t)r3;
    r3 = *(volatile uint16_t *)((_frame + 865));
    *(volatile uint32_t *)((_frame + 772)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)((_frame + 864));
    *(volatile uint32_t *)((_frame + 768)) = (uint32_t)r3;
    r1 = 0x06008C40u;
    r0 = 0x08339318u;
    r3 = 0x0000003Fu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
L081d5110:
    r2 = 0x00000007u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (uint32_t)(uintptr_t)(_frame + 768) + 0x00000068u;
    r0 = 0x00000146u;
    r0 = ext_081d4da8(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000001u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081d514a;
L081d5120:
    r3 = *(volatile uint8_t *)((_frame + 878));
    *(volatile uint32_t *)((_frame + 784)) = (uint32_t)r3;
    r3 = *(volatile uint16_t *)((_frame + 876));
    *(volatile uint32_t *)((_frame + 780)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)((_frame + 875));
    *(volatile uint32_t *)((_frame + 776)) = (uint32_t)r3;
    r3 = *(volatile uint16_t *)((_frame + 873));
    *(volatile uint32_t *)((_frame + 772)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)((_frame + 872));
    *(volatile uint32_t *)((_frame + 768)) = (uint32_t)r3;
    r1 = 0x06008CB8u;
    r0 = 0x08339318u;
    r3 = 0x00000046u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
L081d514a:
    r2 = 0x00000007u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (uint32_t)(uintptr_t)(_frame + 768) + 0x00000070u;
    r0 = 0x00000154u;
    r0 = ext_081d4da8(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000001u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081d517e;
L081d515a:
    r3 = *(volatile uint16_t *)((_frame + 885));
    *(volatile uint32_t *)((_frame + 780)) = (uint32_t)r3;
    r3 = *(volatile uint16_t *)((_frame + 883));
    *(volatile uint32_t *)((_frame + 776)) = (uint32_t)r3;
    r3 = *(volatile uint16_t *)((_frame + 881));
    *(volatile uint32_t *)((_frame + 772)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)((_frame + 880));
    *(volatile uint32_t *)((_frame + 768)) = (uint32_t)r3;
    r1 = 0x06008D2Bu;
    r0 = 0x08339318u;
    r3 = 0x00000054u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x00000005u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
L081d517e:
    r2 = 0x00000007u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (uint32_t)(uintptr_t)(_frame + 768) + 0x00000078u;
    r0 = 0x015Bu;
    r0 = ext_081d4da8(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000001u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081d51b8;
L081d518e:
    r3 = *(volatile uint8_t *)((_frame + 894));
    *(volatile uint32_t *)((_frame + 784)) = (uint32_t)r3;
    r3 = *(volatile uint16_t *)((_frame + 892));
    *(volatile uint32_t *)((_frame + 780)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)((_frame + 891));
    *(volatile uint32_t *)((_frame + 776)) = (uint32_t)r3;
    r3 = *(volatile uint16_t *)((_frame + 889));
    *(volatile uint32_t *)((_frame + 772)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)((_frame + 888));
    *(volatile uint32_t *)((_frame + 768)) = (uint32_t)r3;
    r1 = 0x06008DA0u;
    r0 = 0x08339318u;
    r3 = 0x0000005Bu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
L081d51b8:
    r2 = 0x00000003u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (uint32_t)(uintptr_t)(_frame + 768) + 0x00000034u;
    r0 = 0x00000162u;
    r0 = ext_081d4da8(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000001u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081d51e6;
L081d51c8:
    r3 = *(volatile uint8_t *)((_frame + 822));
    *(volatile uint32_t *)((_frame + 776)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)((_frame + 821));
    *(volatile uint32_t *)((_frame + 772)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)((_frame + 820));
    *(volatile uint32_t *)((_frame + 768)) = (uint32_t)r3;
    r1 = 0x06008E17u;
    r0 = 0x08339318u;
    r3 = 0x00000062u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x00000004u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
L081d51e6:
    r2 = 0x0000000Du;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (uint32_t)(uintptr_t)(_frame + 768) + 0x000000B8u;
    r0 = 0x0165u;
    r0 = ext_081d4da8(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000001u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081d527c;
L081d51f6:
    r3 = *(volatile uint8_t *)((_frame + 964));
    *(volatile uint32_t *)((_frame + 800)) = (uint32_t)r3;
    r3 = *(volatile uint16_t *)((_frame + 962));
    *(volatile uint32_t *)((_frame + 796)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)((_frame + 961));
    *(volatile uint32_t *)((_frame + 792)) = (uint32_t)r3;
    r3 = *(volatile uint16_t *)((_frame + 959));
    *(volatile uint32_t *)((_frame + 788)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)((_frame + 958));
    *(volatile uint32_t *)((_frame + 784)) = (uint32_t)r3;
    r3 = *(volatile uint16_t *)((_frame + 956));
    *(volatile uint32_t *)((_frame + 780)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)((_frame + 955));
    *(volatile uint32_t *)((_frame + 776)) = (uint32_t)r3;
    r3 = *(volatile uint16_t *)((_frame + 953));
    *(volatile uint32_t *)((_frame + 772)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)((_frame + 952));
    *(volatile uint32_t *)((_frame + 768)) = (uint32_t)r3;
    r1 = 0x06008E90u;
    r0 = 0x08339318u;
    r3 = 0x00000065u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x0000000Au;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    goto L081d527c;
L081d527c:
    r2 = 0x0000000Du;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (uint32_t)(uintptr_t)(_frame + 768) + 0x000000C8u;
    r0 = 0x0173u;
    r0 = ext_081d4da8(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000001u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081d52ce;
L081d528c:
    r3 = *(volatile uint8_t *)((_frame + 980));
    *(volatile uint32_t *)((_frame + 800)) = (uint32_t)r3;
    r3 = *(volatile uint16_t *)((_frame + 978));
    *(volatile uint32_t *)((_frame + 796)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)((_frame + 977));
    *(volatile uint32_t *)((_frame + 792)) = (uint32_t)r3;
    r3 = *(volatile uint16_t *)((_frame + 975));
    *(volatile uint32_t *)((_frame + 788)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)((_frame + 974));
    *(volatile uint32_t *)((_frame + 784)) = (uint32_t)r3;
    r3 = *(volatile uint16_t *)((_frame + 972));
    *(volatile uint32_t *)((_frame + 780)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)((_frame + 971));
    *(volatile uint32_t *)((_frame + 776)) = (uint32_t)r3;
    r3 = *(volatile uint16_t *)((_frame + 969));
    *(volatile uint32_t *)((_frame + 772)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)((_frame + 968));
    *(volatile uint32_t *)((_frame + 768)) = (uint32_t)r3;
    r1 = 0x06008F21u;
    r0 = 0x08339318u;
    r3 = 0x00000073u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x0000000Au;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
L081d52ce:
    r2 = 0x00000007u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (uint32_t)(uintptr_t)(_frame + 768) + 0x00000080u;
    r0 = 0x0181u;
    r0 = ext_081d4da8(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000001u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081d5302;
L081d52de:
    r3 = *(volatile uint16_t *)((_frame + 901));
    *(volatile uint32_t *)((_frame + 780)) = (uint32_t)r3;
    r3 = *(volatile uint16_t *)((_frame + 899));
    *(volatile uint32_t *)((_frame + 776)) = (uint32_t)r3;
    r3 = *(volatile uint16_t *)((_frame + 897));
    *(volatile uint32_t *)((_frame + 772)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)((_frame + 896));
    *(volatile uint32_t *)((_frame + 768)) = (uint32_t)r3;
    r1 = 0x06008FB3u;
    r0 = 0x08339318u;
    r3 = 0x00000081u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x00000005u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
L081d5302:
    r2 = 0x00000004u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (uint32_t)(uintptr_t)(_frame + 768) + 0x00000040u;
    r0 = 0x00000188u;
    r0 = ext_081d4da8(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000001u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081d5330;
L081d5312:
    r3 = *(volatile uint8_t *)((_frame + 835));
    *(volatile uint32_t *)((_frame + 776)) = (uint32_t)r3;
    r3 = *(volatile uint16_t *)((_frame + 833));
    *(volatile uint32_t *)((_frame + 772)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)((_frame + 832));
    *(volatile uint32_t *)((_frame + 768)) = (uint32_t)r3;
    r1 = 0x0600902Eu;
    r0 = 0x08339318u;
    r3 = 0x00000088u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x00000004u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
L081d5330:
    r2 = 0x00000004u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (uint32_t)(uintptr_t)(_frame + 768) + 0x00000044u;
    r0 = 0x0000018Cu;
    r0 = ext_081d4da8(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000001u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081d5364;
L081d5340:
    r3 = *(volatile uint8_t *)((_frame + 839));
    *(volatile uint32_t *)((_frame + 780)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)((_frame + 838));
    *(volatile uint32_t *)((_frame + 776)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)((_frame + 837));
    *(volatile uint32_t *)((_frame + 772)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)((_frame + 836));
    *(volatile uint32_t *)((_frame + 768)) = (uint32_t)r3;
    r1 = 0x0600908Eu;
    r0 = 0x08339318u;
    r3 = 0x0000008Cu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x00000005u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
L081d5364:
    r2 = 0x00000003u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (uint32_t)(uintptr_t)(_frame + 768) + 0x00000038u;
    r0 = 0x00000190u;
    r0 = ext_081d4da8(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000001u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081d5392;
L081d5374:
    r3 = *(volatile uint8_t *)((_frame + 826));
    *(volatile uint32_t *)((_frame + 776)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)((_frame + 825));
    *(volatile uint32_t *)((_frame + 772)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)((_frame + 824));
    *(volatile uint32_t *)((_frame + 768)) = (uint32_t)r3;
    r1 = 0x06009107u;
    r0 = 0x08339318u;
    r3 = 0x00000090u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x00000004u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
L081d5392:
    r2 = 0x0000000Du;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (uint32_t)(uintptr_t)(_frame + 768) + 0x000000D8u;
    r0 = 0x0193u;
    r0 = ext_081d4da8(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000001u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081d53ec;
L081d53a2:
    r3 = *(volatile uint8_t *)((_frame + 990));
    *(volatile uint32_t *)((_frame + 784)) = (uint32_t)r3;
    r3 = *(volatile uint16_t *)((_frame + 988));
    *(volatile uint32_t *)((_frame + 780)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)((_frame + 987));
    *(volatile uint32_t *)((_frame + 776)) = (uint32_t)r3;
    r3 = *(volatile uint16_t *)((_frame + 985));
    *(volatile uint32_t *)((_frame + 772)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)((_frame + 984));
    r1 = 0x06009177u;
    r0 = 0x08339318u;
    *(volatile uint32_t *)((_frame + 768)) = (uint32_t)r3;
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = 0x00000093u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)((_frame + 996));
    *(volatile uint32_t *)((_frame + 776)) = (uint32_t)r3;
    r3 = *(volatile uint16_t *)((_frame + 994));
    *(volatile uint32_t *)((_frame + 772)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)((_frame + 993));
    *(volatile uint32_t *)((_frame + 768)) = (uint32_t)r3;
    r1 = 0x06009214u;
    r3 = *(volatile uint16_t *)((_frame + 991));
    r0 = 0x08339318u;
    r2 = 0x00000004u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
L081d53ec:
    r2 = 0x00000003u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (uint32_t)(uintptr_t)(_frame + 768) + 0x0000003Cu;
    r0 = 0x000001A0u;
    r0 = ext_081d4da8(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000001u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081d541a;
L081d53fc:
    r3 = *(volatile uint8_t *)((_frame + 830));
    *(volatile uint32_t *)((_frame + 776)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)((_frame + 829));
    *(volatile uint32_t *)((_frame + 772)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)((_frame + 828));
    *(volatile uint32_t *)((_frame + 768)) = (uint32_t)r3;
    r1 = 0x060092B3u;
    r0 = 0x08339318u;
    r3 = 0x000000A0u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x00000004u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
L081d541a:
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (uint32_t)(uintptr_t)(_frame + 768) + 0x0000002Bu;
    r0 = 0x01A3u;
    r0 = ext_081d4da8(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000001u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081d543e;
L081d542c:
    r3 = *(volatile uint8_t *)((_frame + 811));
    *(volatile uint32_t *)((_frame + 768)) = (uint32_t)r3;
    r1 = 0x0600931Du;
    r0 = 0x08339318u;
    r3 = 0x000000A3u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
L081d543e:
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (uint32_t)(uintptr_t)(_frame + 768) + 0x0000002Cu;
    r0 = 0x000001A4u;
    r0 = ext_081d4da8(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000001u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081d5466;
L081d544e:
    r3 = *(volatile uint8_t *)((_frame + 813));
    *(volatile uint32_t *)((_frame + 772)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)((_frame + 812));
    *(volatile uint32_t *)((_frame + 768)) = (uint32_t)r3;
    r1 = 0x0600936Du;
    r0 = 0x08339318u;
    r3 = 0x000000A4u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x00000003u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
L081d5466:
    r2 = 0x0000000Du;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (uint32_t)(uintptr_t)(_frame + 768) + 0x000000E8u;
    r0 = 0x000001A6u;
    r0 = ext_081d4da8(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000001u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081d54ac;
L081d5476:
    r3 = *(volatile uint16_t *)((_frame + 1011));
    *(volatile uint32_t *)((_frame + 792)) = (uint32_t)r3;
    r3 = *(volatile uint16_t *)((_frame + 1009));
    *(volatile uint32_t *)((_frame + 788)) = (uint32_t)r3;
    r3 = *(volatile uint16_t *)((_frame + 1007));
    *(volatile uint32_t *)((_frame + 784)) = (uint32_t)r3;
    r3 = *(volatile uint16_t *)((_frame + 1005));
    *(volatile uint32_t *)((_frame + 780)) = (uint32_t)r3;
    r3 = *(volatile uint16_t *)((_frame + 1003));
    *(volatile uint32_t *)((_frame + 776)) = (uint32_t)r3;
    r3 = *(volatile uint16_t *)((_frame + 1001));
    *(volatile uint32_t *)((_frame + 772)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)((_frame + 1000));
    *(volatile uint32_t *)((_frame + 768)) = (uint32_t)r3;
    r1 = 0x060093CEu;
    r0 = 0x08339318u;
    r3 = 0x000000A6u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x00000008u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
L081d54ac:
    return r0; /* ldr pc, [sp..] */
    return r0;
}

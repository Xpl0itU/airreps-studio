/*
 * func_0823b1f4 — S865 CM4 image, flash 0x0823B1F4, 1752 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x0823b1f4  push.w {r4, r5, r6, r7, r8, sb, sl, fp, lr}
 *   0x0823b1f8  sub sp, #0x84
 *   0x0823b1fa  ldr r3, [r1, #4]
 *   0x0823b1fc  str r3, [sp, #4]
 *   0x0823b1fe  str r3, [sp, #0x34]
 *   0x0823b200  ldr r3, [r1, #8]
 *   0x0823b202  str r3, [sp, #8]
 *   0x0823b204  str r3, [sp, #0x38]
 *   0x0823b206  ldr r3, [r1, #0xc]
 *   0x0823b208  str r3, [sp, #0xc]
 *   0x0823b20a  str r3, [sp, #0x3c]
 *   0x0823b20c  ldr r3, [r1, #0x10]
 *   0x0823b20e  str r3, [sp, #0x10]
 *   0x0823b210  str r3, [sp, #0x40]
 *   0x0823b212  ldr r3, [r1, #0x18]
 *   0x0823b214  str r3, [sp, #0x14]
 *   0x0823b216  str r3, [sp, #0x48]
 *   0x0823b218  ldr r3, [r1, #0x20]
 *   0x0823b21a  str r3, [sp, #0x18]
 *   0x0823b21c  str r3, [sp, #0x50]
 *   0x0823b21e  ldr r3, [r1, #0x24]
 *   0x0823b220  str r3, [sp, #0x1c]
 *   0x0823b222  str r3, [sp, #0x54]
 *   0x0823b224  ldr r3, [r1, #0x28]
 *   0x0823b226  ldr.w sb, [r1]
 *   0x0823b22a  ldr.w ip, [r1, #0x14]
 *   0x0823b22e  ldr.w r8, [r1, #0x1c]
 *   0x0823b232  str r3, [sp, #0x20]
 *   0x0823b234  str r3, [sp, #0x58]
 *   0x0823b236  ldr r3, [r1, #0x2c]
 *   0x0823b238  str.w sb, [sp, #0x30]
 *   0x0823b23c  str.w ip, [sp, #0x44]
 *   0x0823b240  str.w r8, [sp, #0x4c]
 *   0x0823b244  str r3, [sp, #0x24]
 *   0x0823b246  str r3, [sp, #0x5c]
 *   0x0823b248  ldr r3, [r1, #0x34]
 *   0x0823b24a  str r3, [sp, #0x28]
 *   0x0823b24c  str r3, [sp, #0x64]
 *   0x0823b24e  ldr r3, [r1, #0x3c]
 *   0x0823b250  str r3, [sp, #0x2c]
 *   0x0823b252  str r3, [sp, #0x6c]
 *   0x0823b254  ldrd r3, r2, [r0, #0x10]
 *   0x0823b258  eor.w fp, r3, r2
 *   0x0823b25c  ldr r3, [r0, #0xc]
 *   0x0823b25e  ldr.w lr, [r1, #0x38]
 *   0x0823b262  ldr r7, [r1, #0x30]
 *   0x0823b264  ldr r1, [r0, #0x10]
 *   0x0823b266  ldr r4, [sp, #0x10]
 *   0x0823b268  ldr r6, [sp, #0x14]
 *   0x0823b26a  str r7, [sp, #0x60]
 *   0x0823b26c  and.w fp, fp, r3
 *   0x0823b270  eor.w fp, fp, r2
 *   0x0823b274  ldr r3, [pc, #0x37c]
 *   0x0823b276  ldr r2, [r0, #8]
 *   0x0823b278  str.w lr, [sp, #0x68]
 *   0x0823b27c  add r3, r2
 *   0x0823b27e  add r3, sb
 *   0x0823b280  ldr r2, [r0, #0x10]
 *   0x0823b282  add fp, r3
 *   0x0823b284  ldr r3, [r0, #0xc]
 *   0x0823b286  add.w fp, r3, fp, ror #25
 *   0x0823b28a  eor.w sl, r3, r2
 *   0x0823b28e  and.w sl, sl, fp
 *   0x0823b292  eor.w sl, sl, r2
 *   0x0823b296  ldr r3, [pc, #0x360]
 *   0x0823b298  ldr r2, [r0, #0x14]
 *   0x0823b29a  add r3, r2
 *   0x0823b29c  ldr r2, [sp, #4]
 *   0x0823b29e  add r3, r2
 *   0x0823b2a0  add sl, r3
 *   0x0823b2a2  ldr r3, [r0, #0xc]
 *   0x0823b2a4  ldr r2, [r0, #0xc]
 *   0x0823b2a6  add.w sl, fp, sl, ror #20
 *   0x0823b2aa  eor.w r3, r3, fp
 *   0x0823b2ae  and.w r3, r3, sl
 *   0x0823b2b2  eors r3, r2
 *   0x0823b2b4  ldr r2, [pc, #0x344]
 *   0x0823b2b6  add r2, r1
 *   0x0823b2b8  ldr r1, [sp, #8]
 *   0x0823b2ba  add r2, r1
 *   0x0823b2bc  add r3, r2
 *   0x0823b2be  ldr r1, [r0, #0xc]
 *   0x0823b2c0  ldr r2, [pc, #0x33c]
 *   0x0823b2c2  add.w r3, sl, r3, ror #15
 *   0x0823b2c6  eor.w r5, fp, sl
 *   0x0823b2ca  add r2, r1
 *   0x0823b2cc  ldr r1, [sp, #0xc]
 *   0x0823b2ce  ands r5, r3
 *   0x0823b2d0  add r2, r1
 *   0x0823b2d2  eor.w r5, r5, fp
 *   0x0823b2d6  add r5, r2
 *   0x0823b2d8  ldr r2, [pc, #0x328]
 *   0x0823b2da  add.w r5, r3, r5, ror #10
 *   0x0823b2de  eor.w r1, sl, r3
 *   0x0823b2e2  add r2, r4
 *   0x0823b2e4  ands r1, r5
 *   0x0823b2e6  add fp, r2
 *   0x0823b2e8  eor.w r1, r1, sl
 *   0x0823b2ec  add r1, fp
 *   0x0823b2ee  ldr r4, [pc, #0x318]
 *   0x0823b2f0  add.w r1, r5, r1, ror #25
 *   0x0823b2f4  eor.w r2, r3, r5
 *   0x0823b2f8  add r4, ip
 *   0x0823b2fa  ands r2, r1
 *   0x0823b2fc  add sl, r4
 *   0x0823b2fe  eors r2, r3
 *   0x0823b300  add r2, sl
 *   0x0823b302  ldr.w sl, [pc, #0x360]
 *   0x0823b306  add.w r2, r1, r2, ror #20
 *   0x0823b30a  eor.w r4, r5, r1
 *   0x0823b30e  add sl, r6
 *   0x0823b310  ands r4, r2
 *   0x0823b312  add r3, sl
 *   0x0823b314  eors r4, r5
 *   0x0823b316  add r4, r3
 *   0x0823b318  ldr.w sl, [pc, #0x34c]
 *   0x0823b31c  ldr r6, [sp, #0x18]
 *   0x0823b31e  add.w r4, r2, r4, ror #15
 *   0x0823b322  eor.w r3, r1, r2
 *   0x0823b326  add sl, r8
 *   0x0823b328  ands r3, r4
 *   0x0823b32a  add r5, sl
 *   0x0823b32c  eors r3, r1
 *   0x0823b32e  add r3, r5
 *   0x0823b330  ldr r5, [pc, #0x2d8]
 *   0x0823b332  add.w r3, r4, r3, ror #10
 *   0x0823b336  eor.w fp, r2, r4
 *   0x0823b33a  add r5, r6
 *   0x0823b33c  and.w fp, fp, r3
 *   0x0823b340  add r1, r5
 *   0x0823b342  eor.w fp, fp, r2
 *   0x0823b346  ldr r5, [sp, #0x1c]
 *   0x0823b348  ldr r6, [sp, #0x28]
 *   0x0823b34a  add fp, r1
 *   0x0823b34c  ldr r1, [pc, #0x2c0]
 *   0x0823b34e  add.w fp, r3, fp, ror #25
 *   0x0823b352  eor.w sl, r4, r3
 *   0x0823b356  add r1, r5
 *   0x0823b358  and.w sl, sl, fp
 *   0x0823b35c  add r2, r1
 *   0x0823b35e  eor.w sl, sl, r4
 *   0x0823b362  ldr r1, [sp, #0x20]
 *   0x0823b364  add sl, r2
 *   0x0823b366  add.w sl, fp, sl, ror #20
 *   0x0823b36a  eor.w r2, r3, fp
 *   0x0823b36e  sub.w r1, r1, #0xa400
 *   0x0823b372  and.w r2, r2, sl
 *   0x0823b376  subs r1, #0x4f
 *   0x0823b378  add r4, r1
 *   0x0823b37a  eors r2, r3
 *   0x0823b37c  add r2, r4
 *   0x0823b37e  ldr r1, [pc, #0x294]
 *   0x0823b380  ldr r4, [sp, #0x24]
 *   0x0823b382  add.w r2, sl, r2, ror #15
 *   0x0823b386  eor.w r5, fp, sl
 *   0x0823b38a  add r1, r4
 *   0x0823b38c  ands r5, r2
 *   0x0823b38e  add r3, r1
 *   0x0823b390  eor.w r5, r5, fp
 *   0x0823b394  add r5, r3
 *   0x0823b396  ldr r3, [pc, #0x280]
 *   0x0823b398  ldr r4, [pc, #0x280]
 *   0x0823b39a  add.w r5, r2, r5, ror #10
 *   0x0823b39e  eor.w r1, sl, r2
 *   0x0823b3a2  add r3, r7
 *   0x0823b3a4  ands r1, r5
 *   0x0823b3a6  add fp, r3
 *   0x0823b3a8  eor.w r1, r1, sl
 *   0x0823b3ac  add r1, fp
 *   0x0823b3ae  add.w r1, r5, r1, ror #25
 *   0x0823b3b2  eor.w r3, r2, r5
 *   0x0823b3b6  add r4, r6
 *   0x0823b3b8  ands r3, r1
 *   0x0823b3ba  add sl, r4
 *   0x0823b3bc  eors r3, r2
 *   0x0823b3be  add r3, sl
 *   0x0823b3c0  ldr.w sl, [pc, #0x2a8]
 *   0x0823b3c4  ldr r6, [sp, #0x2c]
 *   0x0823b3c6  add.w r3, r1, r3, ror #20
 *   0x0823b3ca  eor.w r4, r5, r1
 *   0x0823b3ce  add sl, lr
 *   0x0823b3d0  ands r4, r3
 *   0x0823b3d2  add r2, sl
 *   0x0823b3d4  eors r4, r5
 *   0x0823b3d6  add r4, r2
 *   0x0823b3d8  ldr.w sl, [pc, #0x294]
 *   0x0823b3dc  add.w r4, r3, r4, ror #15
 *   0x0823b3e0  eor.w r2, r1, r3
 *   0x0823b3e4  add sl, r6
 *   0x0823b3e6  ands r2, r4
 *   0x0823b3e8  add r5, sl
 *   0x0823b3ea  eors r2, r1
 *   0x0823b3ec  add r2, r5
 *   0x0823b3ee  add.w r2, r4, r2, ror #10
 *   0x0823b3f2  ldr r6, [sp, #4]
 *   0x0823b3f4  ldr r5, [pc, #0x228]
 *   0x0823b3f6  eor.w fp, r4, r2
 *   0x0823b3fa  add r5, r6
 *   0x0823b3fc  and.w fp, fp, r3
 *   0x0823b400  add r1, r5
 *   0x0823b402  eor.w fp, fp, r4
 *   0x0823b406  add fp, r1
 *   0x0823b408  add.w fp, r2, fp, ror #27
 *   0x0823b40c  ldr r5, [sp, #0x14]
 *   0x0823b40e  ldr r1, [pc, #0x214]
 *   0x0823b410  ldr r6, [sp, #0x20]
 *   0x0823b412  eor.w sl, r2, fp
 *   0x0823b416  add r1, r5
 *   0x0823b418  and.w sl, sl, r4
 *   0x0823b41c  add r3, r1
 *   0x0823b41e  eor.w sl, sl, r2
 *   0x0823b422  add sl, r3
 *   0x0823b424  add.w sl, fp, sl, ror #23
 *   0x0823b428  ldr r5, [sp, #0x24]
 *   0x0823b42a  ldr r1, [pc, #0x1fc]
 *   0x0823b42c  eor.w r3, fp, sl
 *   0x0823b430  add r1, r5
 *   0x0823b432  ands r3, r2
 *   0x0823b434  add r4, r1
 *   0x0823b436  eor.w r3, r3, fp
 *   0x0823b43a  add r3, r4
 *   0x0823b43c  add.w r3, sl, r3, ror #18
 *   0x0823b440  ldr r1, [pc, #0x1e8]
 *   0x0823b442  ldr r4, [pc, #0x1ec]
 *   0x0823b444  eor.w r5, sl, r3
 *   0x0823b448  add r1, sb
 *   0x0823b44a  and.w r5, r5, fp
 *   0x0823b44e  add r2, r1
 *   0x0823b450  eor.w r5, r5, sl
 *   0x0823b454  add r5, r2
 *   0x0823b456  add.w r5, r3, r5, ror #12
 *   0x0823b45a  ldr r1, [pc, #0x1d8]
 *   0x0823b45c  eor.w r2, r3, r5
 *   0x0823b460  add r1, ip
 *   0x0823b462  and.w r2, r2, sl
 *   0x0823b466  add fp, r1
 *   0x0823b468  eors r2, r3
 *   0x0823b46a  add r2, fp
 *   0x0823b46c  add.w r2, r5, r2, ror #27
 *   0x0823b470  eor.w r1, r5, r2
 *   0x0823b474  add r4, r6
 *   0x0823b476  ands r1, r3
 *   0x0823b478  add sl, r4
 *   0x0823b47a  eors r1, r5
 *   0x0823b47c  add r1, sl
 *   0x0823b47e  add.w r1, r2, r1, ror #23
 *   0x0823b482  ldr r6, [sp, #0x2c]
 *   0x0823b484  ldr.w sl, [pc, #0x1ec]
 *   0x0823b488  eor.w r4, r2, r1
 *   0x0823b48c  add sl, r6
 *   0x0823b48e  ands r4, r5
 *   0x0823b490  add r3, sl
 *   0x0823b492  eors r4, r2
 *   0x0823b494  add r4, r3
 *   0x0823b496  add.w r4, r1, r4, ror #18
 *   0x0823b49a  ldr r6, [sp, #0x10]
 *   0x0823b49c  ldr.w sl, [pc, #0x1d8]
 *   0x0823b4a0  eor.w r3, r1, r4
 *   0x0823b4a4  add sl, r6
 *   0x0823b4a6  ands r3, r2
 *   0x0823b4a8  add r5, sl
 *   0x0823b4aa  eors r3, r1
 *   0x0823b4ac  add r3, r5
 *   0x0823b4ae  add.w r3, r4, r3, ror #12
 *   0x0823b4b2  ldr r6, [sp, #0x1c]
 *   0x0823b4b4  ldr r5, [pc, #0x180]
 *   0x0823b4b6  eor.w fp, r4, r3
 *   0x0823b4ba  add r5, r6
 *   0x0823b4bc  and.w fp, fp, r1
 *   0x0823b4c0  add r2, r5
 *   0x0823b4c2  eor.w fp, fp, r4
 *   0x0823b4c6  add fp, r2
 *   0x0823b4c8  add.w fp, r3, fp, ror #27
 *   0x0823b4cc  ldr r2, [pc, #0x16c]
 *   0x0823b4ce  ldr r6, [sp, #8]
 *   0x0823b4d0  eor.w sl, r3, fp
 *   0x0823b4d4  add r2, lr
 *   0x0823b4d6  and.w sl, sl, r4
 *   0x0823b4da  add r1, r2
 *   0x0823b4dc  eor.w sl, sl, r3
 *   0x0823b4e0  add sl, r1
 *   0x0823b4e2  add.w sl, fp, sl, ror #23
 *   0x0823b4e6  ldr r1, [sp, #0xc]
 *   0x0823b4e8  ldr r2, [pc, #0x154]
 *   0x0823b4ea  eor.w r5, fp, sl
 *   0x0823b4ee  add r2, r1
 *   0x0823b4f0  ands r5, r3
 *   0x0823b4f2  add r4, r2
 *   0x0823b4f4  eor.w r5, r5, fp
 *   0x0823b4f8  add r5, r4
 *   0x0823b4fa  add.w r5, sl, r5, ror #18
 *   0x0823b4fe  ldr r4, [sp, #0x18]
 *   0x0823b500  ldr r1, [pc, #0x140]
 *   0x0823b502  eor.w r2, sl, r5
 *   0x0823b506  add r1, r4
 *   0x0823b508  and.w r2, r2, fp
 *   0x0823b50c  add r3, r1
 *   0x0823b50e  eor.w r2, r2, sl
 *   0x0823b512  add r2, r3
 *   0x0823b514  add.w r2, r5, r2, ror #12
 *   0x0823b518  ldr r4, [sp, #0x28]
 *   0x0823b51a  ldr r1, [pc, #0x12c]
 *   0x0823b51c  eor.w r3, r5, r2
 *   0x0823b520  add r1, r4
 *   0x0823b522  and.w r3, r3, sl
 *   0x0823b526  add fp, r1
 *   0x0823b528  eors r3, r5
 *   0x0823b52a  add r3, fp
 *   0x0823b52c  add.w r3, r2, r3, ror #27
 *   0x0823b530  ldr r4, [pc, #0x118]
 *   0x0823b532  eor.w r1, r2, r3
 *   0x0823b536  add r4, r6
 *   0x0823b538  ands r1, r5
 *   0x0823b53a  add sl, r4
 *   0x0823b53c  eors r1, r2
 *   0x0823b53e  add r1, sl
 *   0x0823b540  add.w r1, r3, r1, ror #23
 *   0x0823b544  ldr.w sl, [pc, #0x134]
 *   0x0823b548  ldr r6, [sp, #0x18]
 *   0x0823b54a  eor.w r4, r3, r1
 *   0x0823b54e  add sl, r8
 *   0x0823b550  ands r4, r2
 *   0x0823b552  add r5, sl
 *   0x0823b554  eors r4, r3
 *   0x0823b556  add r4, r5
 *   0x0823b558  add.w r4, r1, r4, ror #18
 *   0x0823b55c  ldr.w sl, [pc, #0x120]
 *   0x0823b560  eor.w fp, r1, r4
 *   0x0823b564  and.w r5, r3, fp
 *   0x0823b568  add sl, r7
 *   0x0823b56a  add r2, sl
 *   0x0823b56c  eors r5, r1
 *   0x0823b56e  add r5, r2
 *   0x0823b570  sub.w r2, ip, #0x5c000
 *   0x0823b574  add.w r5, r4, r5, ror #12
 *   0x0823b578  subw r2, r2, #0x6be
 *   0x0823b57c  eor.w fp, fp, r5
 *   0x0823b580  add r3, r2
 *   0x0823b582  ldr.w sl, [pc, #0x100]
 *   0x0823b586  add r3, fp
 *   0x0823b588  add.w r3, r5, r3, ror #28
 *   0x0823b58c  eor.w r2, r4, r5
 *   0x0823b590  add sl, r6
 *   0x0823b592  eors r2, r3
 *   0x0823b594  add r1, sl
 *   0x0823b596  ldr r6, [sp, #0x24]
 *   0x0823b598  add r1, r2
 *   0x0823b59a  ldr r2, [pc, #0xb4]
 *   0x0823b59c  add.w r1, r3, r1, ror #21
 *   0x0823b5a0  eor.w fp, r5, r3
 *   0x0823b5a4  add r2, r6
 *   0x0823b5a6  eor.w fp, fp, r1
 *   0x0823b5aa  add r4, r2
 *   0x0823b5ac  ldr r2, [pc, #0xa4]
 *   0x0823b5ae  ldr r6, [sp, #4]
 *   0x0823b5b0  add r4, fp
 *   0x0823b5b2  add.w r4, r1, r4, ror #16
 *   0x0823b5b6  add r2, lr
 *   0x0823b5b8  eor.w sl, r3, r1
 *   0x0823b5bc  add r5, r2
 *   0x0823b5be  eor.w sl, sl, r4
 *   0x0823b5c2  add sl, r5
 *   0x0823b5c4  ldr r5, [pc, #0x90]
 *   0x0823b5c6  add.w sl, r4, sl, ror #9
 *   0x0823b5ca  eor.w r2, r1, r4
 *   0x0823b5ce  add r5, r6
 *   0x0823b5d0  eor.w r2, r2, sl
 *   0x0823b5d4  ldr r6, [sp, #0x10]
 *   0x0823b5d6  add r3, r5
 *   0x0823b5d8  ldr r5, [pc, #0x80]
 *   0x0823b5da  add r3, r2
 *   0x0823b5dc  add.w r3, sl, r3, ror #28
 *   0x0823b5e0  eor.w r2, r4, sl
 *   0x0823b5e4  add r5, r6
 *   0x0823b5e6  eors r2, r3
 *   0x0823b5e8  add r1, r5
 *   0x0823b5ea  add r1, r2
 *   0x0823b5ec  ldr r2, [pc, #0x70]
 *   0x0823b5ee  ldr r5, [sp, #0x20]
 *   0x0823b5f0  ldr r6, [sp, #0x28]
 *   0x0823b5f2  b #0x823b688
 *   0x0823b688  add.w r1, r3, r1, ror #21
 *   0x0823b68c  eor.w fp, sl, r3
 *   0x0823b690  add r2, r8
 *   0x0823b692  add r4, r2
 *   0x0823b694  eor.w fp, fp, r1
 *   0x0823b698  add fp, r4
 *   0x0823b69a  ldr r4, [pc, #0x230]
 *   0x0823b69c  add.w fp, r1, fp, ror #16
 *   0x0823b6a0  eor.w r2, r3, r1
 *   0x0823b6a4  add r4, r5
 *   0x0823b6a6  add sl, r4
 *   0x0823b6a8  eor.w r2, r2, fp
 *   0x0823b6ac  ldr r5, [pc, #0x220]
 *   0x0823b6ae  add r2, sl
 *   0x0823b6b0  add.w r2, fp, r2, ror #9
 *   0x0823b6b4  eor.w r4, r1, fp
 *   0x0823b6b8  add r5, r6
 *   0x0823b6ba  eors r4, r2
 *   0x0823b6bc  add r3, r5
 *   0x0823b6be  add r3, r4
 *   0x0823b6c0  ldr r4, [pc, #0x210]
 *   0x0823b6c2  ldr r6, [sp, #0x2c]
 *   0x0823b6c4  add.w r3, r2, r3, ror #28
 *   0x0823b6c8  eor.w sl, fp, r2
 *   0x0823b6cc  add r4, sb
 *   0x0823b6ce  add r1, r4
 *   0x0823b6d0  eor.w sl, sl, r3
 *   0x0823b6d4  ldr r4, [sp, #0xc]
 *   0x0823b6d6  add sl, r1
 *   0x0823b6d8  ldr r1, [pc, #0x1fc]
 *   0x0823b6da  add.w sl, r3, sl, ror #21
 *   0x0823b6de  eor.w r5, r2, r3
 *   0x0823b6e2  add r1, r4
 *   0x0823b6e4  add fp, r1
 *   0x0823b6e6  ldr r4, [sp, #0x14]
 *   0x0823b6e8  ldr r1, [pc, #0x1f0]
 *   0x0823b6ea  eor.w r5, r5, sl
 *   0x0823b6ee  add r5, fp
 *   0x0823b6f0  add.w r5, sl, r5, ror #16
 *   0x0823b6f4  eor.w fp, r3, sl
 *   0x0823b6f8  add r1, r4
 *   0x0823b6fa  add r2, r1
 *   0x0823b6fc  eor.w fp, fp, r5
 *   0x0823b700  ldr r1, [sp, #0x1c]
 *   0x0823b702  add fp, r2
 *   0x0823b704  ldr r2, [pc, #0x1d8]
 *   0x0823b706  add.w fp, r5, fp, ror #9
 *   0x0823b70a  eor.w r4, sl, r5
 *   0x0823b70e  add r2, r1
 *   0x0823b710  add r3, r2
 *   0x0823b712  eor.w r4, r4, fp
 *   0x0823b716  add r4, r3
 *   0x0823b718  ldr r3, [pc, #0x1c8]
 *   0x0823b71a  ldr r2, [pc, #0x1cc]
 *   0x0823b71c  add.w r4, fp, r4, ror #28
 *   0x0823b720  eor.w r1, r5, fp
 *   0x0823b724  add r3, r7
 *   0x0823b726  add sl, r3
 *   0x0823b728  eors r1, r4
 *   0x0823b72a  add r1, sl
 *   0x0823b72c  add.w r1, r4, r1, ror #21
 *   0x0823b730  eor.w r3, fp, r4
 *   0x0823b734  add r2, r6
 *   0x0823b736  eors r3, r1
 *   0x0823b738  add r5, r2
 *   0x0823b73a  ldr r6, [sp, #8]
 *   0x0823b73c  ldr.w sl, [pc, #0x1e8]
 *   0x0823b740  add r5, r3
 *   0x0823b742  ldr r3, [pc, #0x1a8]
 *   0x0823b744  add.w r5, r1, r5, ror #16
 *   0x0823b748  eor.w r2, r4, r1
 *   0x0823b74c  add r3, r6
 *   0x0823b74e  add fp, r3
 *   0x0823b750  eors r2, r5
 *   0x0823b752  add r2, fp
 *   0x0823b754  add.w r2, r5, r2, ror #9
 *   0x0823b758  orn r3, r2, r1
 *   0x0823b75c  add sl, sb
 *   0x0823b75e  add r4, sl
 *   0x0823b760  eors r3, r5
 *   0x0823b762  add r3, r4
 *   0x0823b764  ldr r4, [pc, #0x188]
 *   0x0823b766  add.w r3, r2, r3, ror #26
 *   0x0823b76a  orn sb, r3, r5
 *   0x0823b76e  add r4, r8
 *   0x0823b770  add r1, r4
 *   0x0823b772  eor.w sb, sb, r2
 *   0x0823b776  add sb, r1
 *   0x0823b778  ldr r1, [pc, #0x178]
 *   0x0823b77a  add.w sb, r3, sb, ror #22
 *   0x0823b77e  add r1, lr
 *   0x0823b780  orn r8, sb, r2
 *   0x0823b784  add r5, r1
 *   0x0823b786  eor.w r8, r8, r3
 *   0x0823b78a  add r8, r5
 *   0x0823b78c  ldr r1, [pc, #0x168]
 *   0x0823b78e  add.w r8, sb, r8, ror #17
 *   0x0823b792  orn r4, r8, r3
 *   0x0823b796  add r1, ip
 *   0x0823b798  add r2, r1
 *   0x0823b79a  eor.w r4, r4, sb
 *   0x0823b79e  add r4, r2
 *   0x0823b7a0  ldr r2, [pc, #0x158]
 *   0x0823b7a2  add.w r4, r8, r4, ror #11
 *   0x0823b7a6  orn r5, r4, sb
 *   0x0823b7aa  add r2, r7
 *   0x0823b7ac  add r3, r2
 *   0x0823b7ae  eor.w r5, r5, r8
 *   0x0823b7b2  ldr r2, [sp, #0xc]
 *   0x0823b7b4  add r5, r3
 *   0x0823b7b6  ldr r3, [pc, #0x148]
 *   0x0823b7b8  add.w r5, r4, r5, ror #26
 *   0x0823b7bc  orn r7, r5, r8
 *   0x0823b7c0  add r3, r2
 *   0x0823b7c2  add sb, r3
 *   0x0823b7c4  ldr r2, [sp, #0x20]
 *   0x0823b7c6  eors r7, r4
 *   0x0823b7c8  add r7, sb
 *   0x0823b7ca  add.w r7, r5, r7, ror #22
 *   0x0823b7ce  sub.w r1, r2, #0x100000
 *   0x0823b7d2  orn r3, r7, r4
 *   0x0823b7d6  subw r1, r1, #0xb83
 *   0x0823b7da  add r8, r1
 *   0x0823b7dc  eors r3, r5
 *   0x0823b7de  ldr r2, [sp, #4]
 *   0x0823b7e0  ldr r1, [pc, #0x120]
 *   0x0823b7e2  add r3, r8
 *   0x0823b7e4  add.w r3, r7, r3, ror #17
 *   0x0823b7e8  orn r6, r3, r5
 *   0x0823b7ec  add r1, r2
 *   0x0823b7ee  add r4, r1
 *   0x0823b7f0  eors r6, r7
 *   0x0823b7f2  ldr r1, [sp, #0x18]
 *   0x0823b7f4  ldr r2, [pc, #0x110]
 *   0x0823b7f6  add r6, r4
 *   0x0823b7f8  add.w r6, r3, r6, ror #11
 *   0x0823b7fc  orn ip, r6, r7
 *   0x0823b800  add r2, r1
 *   0x0823b802  add r5, r2
 *   0x0823b804  eor.w ip, ip, r3
 *   0x0823b808  ldr r4, [sp, #0x2c]
 *   0x0823b80a  ldr r2, [pc, #0x100]
 *   0x0823b80c  add ip, r5
 *   0x0823b80e  add.w ip, r6, ip, ror #26
 *   0x0823b812  orn r1, ip, r3
 *   0x0823b816  add r2, r4
 *   0x0823b818  add r7, r2
 *   0x0823b81a  eors r1, r6
 *   0x0823b81c  ldr r5, [sp, #0x14]
 *   0x0823b81e  ldr r2, [pc, #0xf0]
 *   0x0823b820  add r1, r7
 *   0x0823b822  add.w r1, ip, r1, ror #22
 *   0x0823b826  orn r4, r1, r6
 *   0x0823b82a  add r2, r5
 *   0x0823b82c  add r3, r2
 *   0x0823b82e  eor.w r4, r4, ip
 *   0x0823b832  ldr r2, [sp, #0x28]
 *   0x0823b834  add r4, r3
 *   0x0823b836  ldr r3, [pc, #0xdc]
 *   0x0823b838  add.w r4, r1, r4, ror #17
 *   0x0823b83c  orn r5, r4, ip
 *   0x0823b840  add r3, r2
 *   0x0823b842  add r6, r3
 *   0x0823b844  eors r5, r1
 *   0x0823b846  ldr r3, [sp, #0x10]
 *   0x0823b848  ldr r2, [pc, #0xcc]
 *   0x0823b84a  add r5, r6
 *   0x0823b84c  add.w r5, r4, r5, ror #11
 *   0x0823b850  orn r7, r5, r1
 *   0x0823b854  add r2, r3
 *   0x0823b856  add ip, r2
 *   0x0823b858  eors r7, r4
 *   0x0823b85a  add r7, ip
 *   0x0823b85c  add.w r7, r5, r7, ror #26
 *   0x0823b860  str r7, [sp, #0x70]
 *   0x0823b862  ldr r2, [pc, #0xb8]
 *   0x0823b864  ldr r6, [sp, #0x24]
 *   0x0823b866  orn r3, r7, r4
 *   0x0823b86a  add r2, r6
 *   0x0823b86c  eors r3, r5
 *   0x0823b86e  add r1, r2
 *   0x0823b870  add r1, r3
 *   0x0823b872  ldr r2, [pc, #0xac]
 *   0x0823b874  ldr r3, [sp, #8]
 *   0x0823b876  add.w r1, r7, r1, ror #22
 *   0x0823b87a  orn r6, r1, r5
 *   0x0823b87e  add r2, r3
 *   0x0823b880  eors r6, r7
 *   0x0823b882  add r4, r2
 *   0x0823b884  add r4, r6
 *   0x0823b886  ldr r3, [pc, #0x9c]
 *   0x0823b888  ldr r6, [sp, #0x1c]
 *   0x0823b88a  str r1, [sp, #0x7c]
 *   0x0823b88c  add.w r4, r1, r4, ror #17
 *   0x0823b890  add r3, r6
 *   0x0823b892  orn r2, r4, r7
 *   0x0823b896  add r5, r3
 *   0x0823b898  ldr r3, [r0, #8]
 *   0x0823b89a  str r4, [sp, #0x78]
 *   0x0823b89c  eors r2, r1
 *   0x0823b89e  add r5, r2
 *   0x0823b8a0  add r7, r3
 *   0x0823b8a2  ldr r3, [r0, #0xc]
 *   0x0823b8a4  str r7, [r0, #8]
 *   0x0823b8a6  add.w r5, r4, r5, ror #11
 *   0x0823b8aa  str r5, [sp, #0x74]
 *   0x0823b8ac  add r5, r3
 *   0x0823b8ae  ldr r3, [r0, #0x10]
 *   0x0823b8b0  str r5, [r0, #0xc]
 *   0x0823b8b2  add r4, r3
 *   0x0823b8b4  ldr r3, [r0, #0x14]
 *   0x0823b8b6  str r4, [r0, #0x10]
 *   0x0823b8b8  add r1, r3
 *   0x0823b8ba  str r1, [r0, #0x14]
 *   0x0823b8bc  add r0, sp, #0x30
 *   0x0823b8be  movs r1, #0x50
 *   0x0823b8c0  bl #0x823bda0
 *   0x0823b8c4  movs r0, #0
 *   0x0823b8c6  add sp, #0x84
 *   0x0823b8c8  pop.w {r4, r5, r6, r7, r8, sb, sl, fp, pc}
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0823bda0(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t func_0823b1f4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0823b1f4;
L0823b1f4:
    *(uint32_t *)(_frame + 988) = r4;
    *(uint32_t *)(_frame + 992) = r5;
    *(uint32_t *)(_frame + 996) = r6;
    *(uint32_t *)(_frame + 1000) = r7;
    *(uint32_t *)(_frame + 1004) = r8;
    *(uint32_t *)(_frame + 1008) = r9;
    *(uint32_t *)(_frame + 1012) = r10;
    *(uint32_t *)(_frame + 1016) = r11;
    *(uint32_t *)(_frame + 1020) = lr_;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 4));
    *(volatile uint32_t *)((_frame + 860)) = (uint32_t)r3;
    *(volatile uint32_t *)((_frame + 908)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 8));
    *(volatile uint32_t *)((_frame + 864)) = (uint32_t)r3;
    *(volatile uint32_t *)((_frame + 912)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 12));
    *(volatile uint32_t *)((_frame + 868)) = (uint32_t)r3;
    *(volatile uint32_t *)((_frame + 916)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 16));
    *(volatile uint32_t *)((_frame + 872)) = (uint32_t)r3;
    *(volatile uint32_t *)((_frame + 920)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 24));
    *(volatile uint32_t *)((_frame + 876)) = (uint32_t)r3;
    *(volatile uint32_t *)((_frame + 928)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 32));
    *(volatile uint32_t *)((_frame + 880)) = (uint32_t)r3;
    *(volatile uint32_t *)((_frame + 936)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 36));
    *(volatile uint32_t *)((_frame + 884)) = (uint32_t)r3;
    *(volatile uint32_t *)((_frame + 940)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 40));
    r9 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1));
    r12 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 20));
    r8 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 28));
    *(volatile uint32_t *)((_frame + 888)) = (uint32_t)r3;
    *(volatile uint32_t *)((_frame + 944)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 44));
    *(volatile uint32_t *)((_frame + 904)) = (uint32_t)r9;
    *(volatile uint32_t *)((_frame + 924)) = (uint32_t)r12;
    *(volatile uint32_t *)((_frame + 932)) = (uint32_t)r8;
    *(volatile uint32_t *)((_frame + 892)) = (uint32_t)r3;
    *(volatile uint32_t *)((_frame + 948)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 52));
    *(volatile uint32_t *)((_frame + 896)) = (uint32_t)r3;
    *(volatile uint32_t *)((_frame + 956)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 60));
    *(volatile uint32_t *)((_frame + 900)) = (uint32_t)r3;
    *(volatile uint32_t *)((_frame + 964)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 16));
    r2 = *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r0 + 16)) + 4);
    r11 = (r3 ^ r2);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 12));
    lr_ = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 56));
    r7 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 48));
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 16));
    r4 = *(volatile uint32_t *)((_frame + 872));
    r6 = *(volatile uint32_t *)((_frame + 876));
    *(volatile uint32_t *)((_frame + 952)) = (uint32_t)r7;
    r11 = (r11 & r3);
    r11 = (r11 ^ r2);
    r3 = 0xD76AA478u;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 8));
    *(volatile uint32_t *)((_frame + 960)) = (uint32_t)lr_;
    r3 = r3 + r2;
    r3 = r3 + r9;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 16));
    r11 = r11 + r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 12));
    r11 = r3 + sh_ror(r11, 25u);
    r10 = (r3 ^ r2);
    r10 = (r10 & r11);
    r10 = (r10 ^ r2);
    r3 = 0xE8C7B756u;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 20));
    r3 = r3 + r2;
    r2 = *(volatile uint32_t *)((_frame + 860));
    r3 = r3 + r2;
    r10 = r10 + r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 12));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 12));
    r10 = r11 + sh_ror(r10, 20u);
    r3 = (r3 ^ r11);
    r3 = (r3 & r10);
    r3 = (r3 ^ r2);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x242070DBu;
    r2 = r2 + r1;
    r1 = *(volatile uint32_t *)((_frame + 864));
    r2 = r2 + r1;
    r3 = r3 + r2;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 12));
    r2 = 0xC1BDCEEEu;
    r3 = r10 + sh_ror(r3, 15u);
    r5 = (r11 ^ r10);
    r2 = r2 + r1;
    r1 = *(volatile uint32_t *)((_frame + 868));
    r5 = (r5 & r3);
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = r2 + r1;
    r5 = (r5 ^ r11);
    r5 = r5 + r2;
    r2 = 0xF57C0FAFu;
    r5 = r3 + sh_ror(r5, 10u);
    r1 = (r10 ^ r3);
    r2 = r2 + r4;
    r1 = (r1 & r5);
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r11 = r11 + r2;
    r1 = (r1 ^ r10);
    r1 = r1 + r11;
    r4 = 0x4787C62Au;
    r1 = r5 + sh_ror(r1, 25u);
    r2 = (r3 ^ r5);
    r4 = r4 + r12;
    r2 = (r2 & r1);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r10 = r10 + r4;
    r2 = (r2 ^ r3);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = r2 + r10;
    r10 = 0xA8304613u;
    r2 = r1 + sh_ror(r2, 20u);
    r4 = (r5 ^ r1);
    r10 = r10 + r6;
    r4 = (r4 & r2);
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r3 + r10;
    r4 = (r4 ^ r5);
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = r4 + r3;
    r10 = 0xFD469501u;
    r6 = *(volatile uint32_t *)((_frame + 880));
    r4 = r2 + sh_ror(r4, 15u);
    r3 = (r1 ^ r2);
    r10 = r10 + r8;
    r3 = (r3 & r4);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = r5 + r10;
    r3 = (r3 ^ r1);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r3 + r5;
    r5 = 0x698098D8u;
    r3 = r4 + sh_ror(r3, 10u);
    r11 = (r2 ^ r4);
    r5 = r5 + r6;
    r11 = (r11 & r3);
    r1 = r1 + r5;
    r11 = (r11 ^ r2);
    r5 = *(volatile uint32_t *)((_frame + 884));
    r6 = *(volatile uint32_t *)((_frame + 896));
    r11 = r11 + r1;
    r1 = 0x8B44F7AFu;
    r11 = r3 + sh_ror(r11, 25u);
    r10 = (r4 ^ r3);
    r1 = r1 + r5;
    r10 = (r10 & r11);
    r2 = r2 + r1;
    r10 = (r10 ^ r4);
    r1 = *(volatile uint32_t *)((_frame + 888));
    r10 = r10 + r2;
    r10 = r11 + sh_ror(r10, 20u);
    r2 = (r3 ^ r11);
    r1 = r1 - 0x0000A400u;
    r2 = (r2 & r10);
    { int64_t _d = (int64_t)(r1) - (0x0000004Fu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x0000004Fu)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    r4 = r4 + r1;
    r2 = (r2 ^ r3);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = r2 + r4;
    r1 = 0x895CD7BEu;
    r4 = *(volatile uint32_t *)((_frame + 892));
    r2 = r10 + sh_ror(r2, 15u);
    r5 = (r11 ^ r10);
    r1 = r1 + r4;
    r5 = (r5 & r2);
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r3 + r1;
    r5 = (r5 ^ r11);
    r5 = r5 + r3;
    r3 = 0x6B901122u;
    r4 = 0xFD987193u;
    r5 = r2 + sh_ror(r5, 10u);
    r1 = (r10 ^ r2);
    r3 = r3 + r7;
    r1 = (r1 & r5);
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r11 = r11 + r3;
    r1 = (r1 ^ r10);
    r1 = r1 + r11;
    r1 = r5 + sh_ror(r1, 25u);
    r3 = (r2 ^ r5);
    r4 = r4 + r6;
    r3 = (r3 & r1);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r10 = r10 + r4;
    r3 = (r3 ^ r2);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r3 + r10;
    r10 = 0xA679438Eu;
    r6 = *(volatile uint32_t *)((_frame + 900));
    r3 = r1 + sh_ror(r3, 20u);
    r4 = (r5 ^ r1);
    r10 = r10 + lr_;
    r4 = (r4 & r3);
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = r2 + r10;
    r4 = (r4 ^ r5);
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = r4 + r2;
    r10 = 0x49B40821u;
    r4 = r3 + sh_ror(r4, 15u);
    r2 = (r1 ^ r3);
    r10 = r10 + r6;
    r2 = (r2 & r4);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = r5 + r10;
    r2 = (r2 ^ r1);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = r2 + r5;
    r2 = r4 + sh_ror(r2, 10u);
    r6 = *(volatile uint32_t *)((_frame + 860));
    r5 = 0xF61E2562u;
    r11 = (r4 ^ r2);
    r5 = r5 + r6;
    r11 = (r11 & r3);
    r1 = r1 + r5;
    r11 = (r11 ^ r4);
    r11 = r11 + r1;
    r11 = r2 + sh_ror(r11, 27u);
    r5 = *(volatile uint32_t *)((_frame + 876));
    r1 = 0xC040B340u;
    r6 = *(volatile uint32_t *)((_frame + 888));
    r10 = (r2 ^ r11);
    r1 = r1 + r5;
    r10 = (r10 & r4);
    r3 = r3 + r1;
    r10 = (r10 ^ r2);
    r10 = r10 + r3;
    r10 = r11 + sh_ror(r10, 23u);
    r5 = *(volatile uint32_t *)((_frame + 892));
    r1 = 0x265E5A51u;
    r3 = (r11 ^ r10);
    r1 = r1 + r5;
    r3 = (r3 & r2);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = r4 + r1;
    r3 = (r3 ^ r11);
    r3 = r3 + r4;
    r3 = r10 + sh_ror(r3, 18u);
    r1 = 0xE9B6C7AAu;
    r4 = 0x02441453u;
    r5 = (r10 ^ r3);
    r1 = r1 + r9;
    r5 = (r5 & r11);
    r2 = r2 + r1;
    r5 = (r5 ^ r10);
    r5 = r5 + r2;
    r5 = r3 + sh_ror(r5, 12u);
    r1 = 0xD62F105Du;
    r2 = (r3 ^ r5);
    r1 = r1 + r12;
    r2 = (r2 & r10);
    r11 = r11 + r1;
    r2 = (r2 ^ r3);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = r2 + r11;
    r2 = r5 + sh_ror(r2, 27u);
    r1 = (r5 ^ r2);
    r4 = r4 + r6;
    r1 = (r1 & r3);
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r10 = r10 + r4;
    r1 = (r1 ^ r5);
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r1 + r10;
    r1 = r2 + sh_ror(r1, 23u);
    r6 = *(volatile uint32_t *)((_frame + 900));
    r10 = 0xD8A1E681u;
    r4 = (r2 ^ r1);
    r10 = r10 + r6;
    r4 = (r4 & r5);
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r3 + r10;
    r4 = (r4 ^ r2);
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = r4 + r3;
    r4 = r1 + sh_ror(r4, 18u);
    r6 = *(volatile uint32_t *)((_frame + 872));
    r10 = 0xE7D3FBC8u;
    r3 = (r1 ^ r4);
    r10 = r10 + r6;
    r3 = (r3 & r2);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = r5 + r10;
    r3 = (r3 ^ r1);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r3 + r5;
    r3 = r4 + sh_ror(r3, 12u);
    r6 = *(volatile uint32_t *)((_frame + 884));
    r5 = 0x21E1CDE6u;
    r11 = (r4 ^ r3);
    r5 = r5 + r6;
    r11 = (r11 & r1);
    r2 = r2 + r5;
    r11 = (r11 ^ r4);
    r11 = r11 + r2;
    r11 = r3 + sh_ror(r11, 27u);
    r2 = 0xC33707D6u;
    r6 = *(volatile uint32_t *)((_frame + 864));
    r10 = (r3 ^ r11);
    r2 = r2 + lr_;
    r10 = (r10 & r4);
    r1 = r1 + r2;
    r10 = (r10 ^ r3);
    r10 = r10 + r1;
    r10 = r11 + sh_ror(r10, 23u);
    r1 = *(volatile uint32_t *)((_frame + 868));
    r2 = 0xF4D50D87u;
    r5 = (r11 ^ r10);
    r2 = r2 + r1;
    r5 = (r5 & r3);
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = r4 + r2;
    r5 = (r5 ^ r11);
    r5 = r5 + r4;
    r5 = r10 + sh_ror(r5, 18u);
    r4 = *(volatile uint32_t *)((_frame + 880));
    r1 = 0x455A14EDu;
    r2 = (r10 ^ r5);
    r1 = r1 + r4;
    r2 = (r2 & r11);
    r3 = r3 + r1;
    r2 = (r2 ^ r10);
    r2 = r2 + r3;
    r2 = r5 + sh_ror(r2, 12u);
    r4 = *(volatile uint32_t *)((_frame + 896));
    r1 = 0xA9E3E905u;
    r3 = (r5 ^ r2);
    r1 = r1 + r4;
    r3 = (r3 & r10);
    r11 = r11 + r1;
    r3 = (r3 ^ r5);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r3 + r11;
    r3 = r2 + sh_ror(r3, 27u);
    r4 = 0xFCEFA3F8u;
    r1 = (r2 ^ r3);
    r4 = r4 + r6;
    r1 = (r1 & r5);
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r10 = r10 + r4;
    r1 = (r1 ^ r2);
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r1 + r10;
    r1 = r3 + sh_ror(r1, 23u);
    r10 = 0x676F02D9u;
    r6 = *(volatile uint32_t *)((_frame + 880));
    r4 = (r3 ^ r1);
    r10 = r10 + r8;
    r4 = (r4 & r2);
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = r5 + r10;
    r4 = (r4 ^ r3);
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = r4 + r5;
    r4 = r1 + sh_ror(r4, 18u);
    r10 = 0x8D2A4C8Au;
    r11 = (r1 ^ r4);
    r5 = (r3 & r11);
    r10 = r10 + r7;
    r2 = r2 + r10;
    r5 = (r5 ^ r1);
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = r5 + r2;
    r2 = r12 - 0x0005C000u;
    r5 = r4 + sh_ror(r5, 12u);
    r2 = r2 - 0x000006BEu;
    r11 = (r11 ^ r5);
    r3 = r3 + r2;
    r10 = 0x8771F681u;
    r3 = r3 + r11;
    r3 = r5 + sh_ror(r3, 28u);
    r2 = (r4 ^ r5);
    r10 = r10 + r6;
    r2 = (r2 ^ r3);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r1 + r10;
    r6 = *(volatile uint32_t *)((_frame + 892));
    r1 = r1 + r2;
    r2 = 0x6D9D6122u;
    r1 = r3 + sh_ror(r1, 21u);
    r11 = (r5 ^ r3);
    r2 = r2 + r6;
    r11 = (r11 ^ r1);
    r4 = r4 + r2;
    r2 = 0xFDE5380Cu;
    r6 = *(volatile uint32_t *)((_frame + 860));
    r4 = r4 + r11;
    r4 = r1 + sh_ror(r4, 16u);
    r2 = r2 + lr_;
    r10 = (r3 ^ r1);
    r5 = r5 + r2;
    r10 = (r10 ^ r4);
    r10 = r10 + r5;
    r5 = 0xA4BEEA44u;
    r10 = r4 + sh_ror(r10, 9u);
    r2 = (r1 ^ r4);
    r5 = r5 + r6;
    r2 = (r2 ^ r10);
    r6 = *(volatile uint32_t *)((_frame + 872));
    r3 = r3 + r5;
    r5 = 0x4BDECFA9u;
    r3 = r3 + r2;
    r3 = r10 + sh_ror(r3, 28u);
    r2 = (r4 ^ r10);
    r5 = r5 + r6;
    r2 = (r2 ^ r3);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r1 + r5;
    r1 = r1 + r2;
    r2 = 0xF6BB4B60u;
    r5 = *(volatile uint32_t *)((_frame + 888));
    r6 = *(volatile uint32_t *)((_frame + 896));
    goto L0823b688;
L0823b688:
    r1 = r3 + sh_ror(r1, 21u);
    r11 = (r10 ^ r3);
    r2 = r2 + r8;
    r4 = r4 + r2;
    r11 = (r11 ^ r1);
    r11 = r11 + r4;
    r4 = 0xBEBFBC70u;
    r11 = r1 + sh_ror(r11, 16u);
    r2 = (r3 ^ r1);
    r4 = r4 + r5;
    r10 = r10 + r4;
    r2 = (r2 ^ r11);
    r5 = 0x289B7EC6u;
    r2 = r2 + r10;
    r2 = r11 + sh_ror(r2, 9u);
    r4 = (r1 ^ r11);
    r5 = r5 + r6;
    r4 = (r4 ^ r2);
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r3 + r5;
    r3 = r3 + r4;
    r4 = 0xEAA127FAu;
    r6 = *(volatile uint32_t *)((_frame + 900));
    r3 = r2 + sh_ror(r3, 28u);
    r10 = (r11 ^ r2);
    r4 = r4 + r9;
    r1 = r1 + r4;
    r10 = (r10 ^ r3);
    r4 = *(volatile uint32_t *)((_frame + 868));
    r10 = r10 + r1;
    r1 = 0xD4EF3085u;
    r10 = r3 + sh_ror(r10, 21u);
    r5 = (r2 ^ r3);
    r1 = r1 + r4;
    r11 = r11 + r1;
    r4 = *(volatile uint32_t *)((_frame + 876));
    r1 = 0x04881D05u;
    r5 = (r5 ^ r10);
    r5 = r5 + r11;
    r5 = r10 + sh_ror(r5, 16u);
    r11 = (r3 ^ r10);
    r1 = r1 + r4;
    r2 = r2 + r1;
    r11 = (r11 ^ r5);
    r1 = *(volatile uint32_t *)((_frame + 884));
    r11 = r11 + r2;
    r2 = 0xD9D4D039u;
    r11 = r5 + sh_ror(r11, 9u);
    r4 = (r10 ^ r5);
    r2 = r2 + r1;
    r3 = r3 + r2;
    r4 = (r4 ^ r11);
    r4 = r4 + r3;
    r3 = 0xE6DB99E5u;
    r2 = 0x1FA27CF8u;
    r4 = r11 + sh_ror(r4, 28u);
    r1 = (r5 ^ r11);
    r3 = r3 + r7;
    r10 = r10 + r3;
    r1 = (r1 ^ r4);
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r1 + r10;
    r1 = r4 + sh_ror(r1, 21u);
    r3 = (r11 ^ r4);
    r2 = r2 + r6;
    r3 = (r3 ^ r1);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = r5 + r2;
    r6 = *(volatile uint32_t *)((_frame + 864));
    r10 = 0xF4292244u;
    r5 = r5 + r3;
    r3 = 0xC4AC5665u;
    r5 = r1 + sh_ror(r5, 16u);
    r2 = (r4 ^ r1);
    r3 = r3 + r6;
    r11 = r11 + r3;
    r2 = (r2 ^ r5);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = r2 + r11;
    r2 = r5 + sh_ror(r2, 9u);
    r3 = (r2 | ~r1);
    r10 = r10 + r9;
    r4 = r4 + r10;
    r3 = (r3 ^ r5);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r3 + r4;
    r4 = 0x432AFF97u;
    r3 = r2 + sh_ror(r3, 26u);
    r9 = (r3 | ~r5);
    r4 = r4 + r8;
    r1 = r1 + r4;
    r9 = (r9 ^ r2);
    r9 = r9 + r1;
    r1 = 0xAB9423A7u;
    r9 = r3 + sh_ror(r9, 22u);
    r1 = r1 + lr_;
    r8 = (r9 | ~r2);
    r5 = r5 + r1;
    r8 = (r8 ^ r3);
    r8 = r8 + r5;
    r1 = 0xFC93A039u;
    r8 = r9 + sh_ror(r8, 17u);
    r4 = (r8 | ~r3);
    r1 = r1 + r12;
    r2 = r2 + r1;
    r4 = (r4 ^ r9);
    r4 = r4 + r2;
    r2 = 0x655B59C3u;
    r4 = r8 + sh_ror(r4, 11u);
    r5 = (r4 | ~r9);
    r2 = r2 + r7;
    r3 = r3 + r2;
    r5 = (r5 ^ r8);
    r2 = *(volatile uint32_t *)((_frame + 868));
    r5 = r5 + r3;
    r3 = 0x8F0CCC92u;
    r5 = r4 + sh_ror(r5, 26u);
    r7 = (r5 | ~r8);
    r3 = r3 + r2;
    r9 = r9 + r3;
    r2 = *(volatile uint32_t *)((_frame + 888));
    r7 = (r7 ^ r4);
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = r7 + r9;
    r7 = r5 + sh_ror(r7, 22u);
    r1 = r2 - 0x00100000u;
    r3 = (r7 | ~r4);
    r1 = r1 - 0x00000B83u;
    r8 = r8 + r1;
    r3 = (r3 ^ r5);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = *(volatile uint32_t *)((_frame + 860));
    r1 = 0x85845DD1u;
    r3 = r3 + r8;
    r3 = r7 + sh_ror(r3, 17u);
    r6 = (r3 | ~r5);
    r1 = r1 + r2;
    r4 = r4 + r1;
    r6 = (r6 ^ r7);
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = *(volatile uint32_t *)((_frame + 880));
    r2 = 0x6FA87E4Fu;
    r6 = r6 + r4;
    r6 = r3 + sh_ror(r6, 11u);
    r12 = (r6 | ~r7);
    r2 = r2 + r1;
    r5 = r5 + r2;
    r12 = (r12 ^ r3);
    r4 = *(volatile uint32_t *)((_frame + 900));
    r2 = 0xFE2CE6E0u;
    r12 = r12 + r5;
    r12 = r6 + sh_ror(r12, 26u);
    r1 = (r12 | ~r3);
    r2 = r2 + r4;
    r7 = r7 + r2;
    r1 = (r1 ^ r6);
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = *(volatile uint32_t *)((_frame + 876));
    r2 = 0xA3014314u;
    r1 = r1 + r7;
    r1 = r12 + sh_ror(r1, 22u);
    r4 = (r1 | ~r6);
    r2 = r2 + r5;
    r3 = r3 + r2;
    r4 = (r4 ^ r12);
    r2 = *(volatile uint32_t *)((_frame + 896));
    r4 = r4 + r3;
    r3 = 0x4E0811A1u;
    r4 = r1 + sh_ror(r4, 17u);
    r5 = (r4 | ~r12);
    r3 = r3 + r2;
    r6 = r6 + r3;
    r5 = (r5 ^ r1);
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = *(volatile uint32_t *)((_frame + 872));
    r2 = 0xF7537E82u;
    r5 = r5 + r6;
    r5 = r4 + sh_ror(r5, 11u);
    r7 = (r5 | ~r1);
    r2 = r2 + r3;
    r12 = r12 + r2;
    r7 = (r7 ^ r4);
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = r7 + r12;
    r7 = r5 + sh_ror(r7, 26u);
    *(volatile uint32_t *)((_frame + 968)) = (uint32_t)r7;
    r2 = 0xBD3AF235u;
    r6 = *(volatile uint32_t *)((_frame + 892));
    r3 = (r7 | ~r4);
    r2 = r2 + r6;
    r3 = (r3 ^ r5);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r1 + r2;
    r1 = r1 + r3;
    r2 = 0x2AD7D2BBu;
    r3 = *(volatile uint32_t *)((_frame + 864));
    r1 = r7 + sh_ror(r1, 22u);
    r6 = (r1 | ~r5);
    r2 = r2 + r3;
    r6 = (r6 ^ r7);
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = r4 + r2;
    r4 = r4 + r6;
    r3 = 0xEB86D391u;
    r6 = *(volatile uint32_t *)((_frame + 884));
    *(volatile uint32_t *)((_frame + 980)) = (uint32_t)r1;
    r4 = r1 + sh_ror(r4, 17u);
    r3 = r3 + r6;
    r2 = (r4 | ~r7);
    r5 = r5 + r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 8));
    *(volatile uint32_t *)((_frame + 976)) = (uint32_t)r4;
    r2 = (r2 ^ r1);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = r5 + r2;
    r7 = r7 + r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 12));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 8)) = (uint32_t)r7;
    r5 = r4 + sh_ror(r5, 11u);
    *(volatile uint32_t *)((_frame + 972)) = (uint32_t)r5;
    r5 = r5 + r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 16));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 12)) = (uint32_t)r5;
    r4 = r4 + r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 20));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 16)) = (uint32_t)r4;
    r1 = r1 + r3;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 20)) = (uint32_t)r1;
    r0 = (uint32_t)(uintptr_t)(_frame + 856) + 0x00000030u;
    r1 = 0x00000050u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0823bda0(r0, r1, r2, r3);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = *(uint32_t *)(_frame + 988);
    r5 = *(uint32_t *)(_frame + 992);
    r6 = *(uint32_t *)(_frame + 996);
    r7 = *(uint32_t *)(_frame + 1000);
    r8 = *(uint32_t *)(_frame + 1004);
    r9 = *(uint32_t *)(_frame + 1008);
    r10 = *(uint32_t *)(_frame + 1012);
    r11 = *(uint32_t *)(_frame + 1016);
    return r0;
    return r0;
}

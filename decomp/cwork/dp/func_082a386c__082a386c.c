/*
 * func_082a386c — S865 CM4 image, flash 0x082A386C, 654 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x082a386c  push.w {r4, r5, r6, r7, r8, sb, sl, fp, lr}
 *   0x082a3870  mov sl, r0
 *   0x082a3872  ldrh r6, [r0]
 *   0x082a3874  sub sp, #0x14
 *   0x082a3876  movw r0, #0x405
 *   0x082a387a  bl #0x82abde0
 *   0x082a387e  mov r7, r0
 *   0x082a3880  cmp r0, #0
 *   0x082a3882  beq #0x82a3968
 *   0x082a3884  ldrh.w r8, [r0]
 *   0x082a3888  ldr r1, [pc, #0x270]
 *   0x082a388a  ldr r5, [pc, #0x274]
 *   0x082a388c  add r6, sl
 *   0x082a388e  add.w sb, r6, #3
 *   0x082a3892  add r8, r0
 *   0x082a3894  movs r2, #6
 *   0x082a3896  mov r0, sb
 *   0x082a3898  bl #0x83056a8
 *   0x082a389c  mov r4, r0
 *   0x082a389e  cmp r0, #0
 *   0x082a38a0  bne #0x82a396c
 *   0x082a38a2  mov r2, r0
 *   0x082a38a4  ldr r1, [pc, #0x25c]
 *   0x082a38a6  bl #0x81fd370
 *   0x082a38aa  movs r2, #6
 *   0x082a38ac  mov r1, sb
 *   0x082a38ae  ldr r0, [pc, #0x258]
 *   0x082a38b0  bl #0x8309de0
 *   0x082a38b4  ldr r1, [pc, #0x250]
 *   0x082a38b6  ldr r0, [pc, #0x254]
 *   0x082a38b8  bl #0x8309470
 *   0x082a38bc  ldr.w fp, [r5, #0x38]
 *   0x082a38c0  cmp.w fp, #0
 *   0x082a38c4  beq #0x82a38ce
 *   0x082a38c6  movs r3, #0xc
 *   0x082a38c8  strb.w r3, [r8, #2]
 *   0x082a38cc  b #0x82a3954
 *   0x082a38ce  ldrb r3, [r6, #0xf]
 *   0x082a38d0  and r3, r3, #0xf0
 *   0x082a38d4  cmp r3, #0x40
 *   0x082a38d6  beq #0x82a38e0
 *   0x082a38d8  movs r3, #0x12
 *   0x082a38da  strb.w r3, [r8, #2]
 *   0x082a38de  b #0x82a3a34
 *   0x082a38e0  movs r1, #3
 *   0x082a38e2  movs r0, #0xb
 *   0x082a38e4  bl #0x82abd14
 *   0x082a38e8  mov r4, r0
 *   0x082a38ea  cmp r0, #0
 *   0x082a38ec  beq #0x82a3962
 *   0x082a38ee  bl #0x82d05f8
 *   0x082a38f2  mov r8, r0
 *   0x082a38f4  cbz r0, #0x82a395c
 *   0x082a38f6  ldrh r3, [r4]
 *   0x082a38f8  str r0, [r5, #0x38]
 *   0x082a38fa  ldrb r2, [r6, #0xf]
 *   0x082a38fc  strb r2, [r0, #5]
 *   0x082a38fe  adds r6, r0, #6
 *   0x082a3900  add r3, r4
 *   0x082a3902  movs r2, #6
 *   0x082a3904  mov r1, sb
 *   0x082a3906  mov r0, r6
 *   0x082a3908  str r3, [sp, #0xc]
 *   0x082a390a  bl #0x8309de0
 *   0x082a390e  mov r1, fp
 *   0x082a3910  mov r0, r8
 *   0x082a3912  bl #0x82d17e0
 *   0x082a3916  ldr r3, [sp, #0xc]
 *   0x082a3918  str.w r0, [r8, #0x2a8]
 *   0x082a391c  cbnz r0, #0x82a392a
 *   0x082a391e  ldr r1, [pc, #0x1f0]
 *   0x082a3920  ldr r0, [pc, #0x1f0]
 *   0x082a3922  movs r2, #0xee
 *   0x082a3924  bl #0x8267dd4
 *   0x082a3928  ldr r3, [sp, #0xc]
 *   0x082a392a  ldr.w r2, [r8, #0x2a8]
 *   0x082a392e  movs r1, #0x81
 *   0x082a3930  strh r1, [r2]
 *   0x082a3932  ldr.w r2, [r8, #0x2a8]
 *   0x082a3936  str r2, [r5, #0x40]
 *   0x082a3938  movs r2, #0
 *   0x082a393a  strb r2, [r3, #2]
 *   0x082a393c  ldr.w r0, [r8, #0x2a8]
 *   0x082a3940  ldrh r0, [r0]
 *   0x082a3942  strh.w r0, [r3, #3]
 *   0x082a3946  strb r1, [r3, #0xb]
 *   0x082a3948  strb r2, [r3, #0xc]
 *   0x082a394a  mov r1, r6
 *   0x082a394c  movs r2, #6
 *   0x082a394e  adds r0, r3, #5
 *   0x082a3950  bl #0x8309de0
 *   0x082a3954  mov r0, sl
 *   0x082a3956  bl #0x8309150
 *   0x082a395a  b #0x82a3ad0
 *   0x082a395c  mov r0, r4
 *   0x082a395e  bl #0x8309150
 *   0x082a3962  mov r0, r7
 *   0x082a3964  bl #0x8309150
 *   0x082a3968  movs r0, #1
 *   0x082a396a  b #0x82a3ae0
 *   0x082a396c  ldr r3, [r5, #0x38]
 *   0x082a396e  cbz r3, #0x82a3988
 *   0x082a3970  ldrb r2, [r6, #0xf]
 *   0x082a3972  ldrb r3, [r3, #5]
 *   0x082a3974  ldr r1, [pc, #0x1a0]
 *   0x082a3976  and r2, r2, #0xf0
 *   0x082a397a  str r2, [sp]
 *   0x082a397c  and r3, r3, #0xf0
 *   0x082a3980  movs r2, #2
 *   0x082a3982  movs r0, #1
 *   0x082a3984  bl #0x81fd344
 *   0x082a3988  ldr r3, [r5, #0x38]
 *   0x082a398a  cbz r3, #0x82a39a4
 *   0x082a398c  ldrb r3, [r3, #5]
 *   0x082a398e  and r3, r3, #0xf0
 *   0x082a3992  cmp r3, #0x30
 *   0x082a3994  bne #0x82a39a4
 *   0x082a3996  movs r2, #0
 *   0x082a3998  ldr r1, [pc, #0x180]
 *   0x082a399a  mov r0, r2
 *   0x082a399c  bl #0x81fd370
 *   0x082a39a0  movs r3, #0xc
 *   0x082a39a2  b #0x82a38da
 *   0x082a39a4  mov r0, sb
 *   0x082a39a6  bl #0x82d0c94
 *   0x082a39aa  cmp r0, #0
 *   0x082a39ac  bne.w #0x82a3af6
 *   0x082a39b0  bl #0x82d05f8
 *   0x082a39b4  mov r4, r0
 *   0x082a39b6  cmp r0, #0
 *   0x082a39b8  beq.w #0x82a3af2
 *   0x082a39bc  ldrb r2, [r6, #0xf]
 *   0x082a39be  and r3, r2, #0xd0
 *   0x082a39c2  cmp r3, #0x10
 *   0x082a39c4  bne #0x82a3a46
 *   0x082a39c6  movs r2, #6
 *   0x082a39c8  mov r1, sb
 *   0x082a39ca  ldr r0, [pc, #0x13c]
 *   0x082a39cc  bl #0x8309de0
 *   0x082a39d0  ldrb r3, [r6, #0xf]
 *   0x082a39d2  ldr r1, [pc, #0x134]
 *   0x082a39d4  ldr r0, [pc, #0x134]
 *   0x082a39d6  tst.w r3, #0xc
 *   0x082a39da  itt ne
 *   0x082a39dc  bic r3, r3, #1
 *   0x082a39e0  strb r3, [r6, #0xf]
 *   0x082a39e2  bl #0x8309470
 *   0x082a39e6  ldrb r1, [r6, #0xf]
 *   0x082a39e8  mov r0, sb
 *   0x082a39ea  bl #0x829b9e4
 *   0x082a39ee  cbz r0, #0x82a3a38
 *   0x082a39f0  movs r2, #0
 *   0x082a39f2  mov r0, r2
 *   0x082a39f4  ldr r1, [pc, #0x128]
 *   0x082a39f6  bl #0x81fd370
 *   0x082a39fa  movs r1, #0
 *   0x082a39fc  mov r0, r4
 *   0x082a39fe  str r4, [r5, #0x38]
 *   0x082a3a00  bl #0x82d17e0
 *   0x082a3a04  ldr r3, [r5, #0x38]
 *   0x082a3a06  str.w r0, [r4, #0x2a8]
 *   0x082a3a0a  ldr.w r3, [r3, #0x2a8]
 *   0x082a3a0e  cbnz r3, #0x82a3a1c
 *   0x082a3a10  ldr r1, [pc, #0xfc]
 *   0x082a3a12  ldr r0, [pc, #0x100]
 *   0x082a3a14  mov.w r2, #0x12c
 *   0x082a3a18  bl #0x8267dd4
 *   0x082a3a1c  ldr r0, [r5, #0x38]
 *   0x082a3a1e  ldr.w r3, [r4, #0x2a8]
 *   0x082a3a22  str r3, [r5, #0x40]
 *   0x082a3a24  movs r2, #6
 *   0x082a3a26  add r0, r2
 *   0x082a3a28  mov r1, sb
 *   0x082a3a2a  bl #0x8309de0
 *   0x082a3a2e  ldr r3, [r5, #0x38]
 *   0x082a3a30  ldrb r2, [r6, #0xf]
 *   0x082a3a32  strb r2, [r3, #5]
 *   0x082a3a34  movs r4, #0
 *   0x082a3a36  b #0x82a3954
 *   0x082a3a38  mov r0, r7
 *   0x082a3a3a  bl #0x8309150
 *   0x082a3a3e  mov r0, r4
 *   0x082a3a40  bl #0x82d07a0
 *   0x082a3a44  b #0x82a3968
 *   0x082a3a46  ldrb.w r3, [r5, #0xf9]
 *   0x082a3a4a  ldr.w fp, [r5, #0xc]
 *   0x082a3a4e  cbnz r3, #0x82a3a56
 *   0x082a3a50  cmp.w fp, #0
 *   0x082a3a54  beq #0x82a3a72
 *   0x082a3a56  movs r0, #0
 *   0x082a3a58  ldr r1, [pc, #0xc8]
 *   0x082a3a5a  str.w fp, [sp]
 *   0x082a3a5e  movs r2, #2
 *   0x082a3a60  bl #0x81fd344
 *   0x082a3a64  movs r3, #0x3a
 *   0x082a3a66  strb.w r3, [r8, #2]
 *   0x082a3a6a  mov r0, r4
 *   0x082a3a6c  bl #0x82d07a0
 *   0x082a3a70  b #0x82a3a34
 *   0x082a3a72  and r2, r2, #0xf0
 *   0x082a3a76  cmp r2, #0x40
 *   0x082a3a78  bne #0x82a3ae6
 *   0x082a3a7a  ldr r2, [r5, #0x38]
 *   0x082a3a7c  cbnz r2, #0x82a3a86
 *   0x082a3a7e  ldr r1, [pc, #0xa8]
 *   0x082a3a80  mov r0, r2
 *   0x082a3a82  bl #0x81fd344
 *   0x082a3a86  movs r2, #6
 *   0x082a3a88  adds r0, r4, r2
 *   0x082a3a8a  mov r1, sb
 *   0x082a3a8c  bl #0x8309de0
 *   0x082a3a90  ldrh.w r3, [r6, #9]
 *   0x082a3a94  orr r3, r3, #8
 *   0x082a3a98  eor r3, r3, #0x3300
 *   0x082a3a9c  eor r3, r3, #6
 *   0x082a3aa0  strh r3, [r4, #0x16]
 *   0x082a3aa2  ldrb r3, [r6, #0xf]
 *   0x082a3aa4  strb.w r3, [r4, #0xbd]
 *   0x082a3aa8  movs r3, #1
 *   0x082a3aaa  strb.w r3, [r4, #0x250]
 *   0x082a3aae  add.w r1, r4, #0x324
 *   0x082a3ab2  movs r0, #0x17
 *   0x082a3ab4  bl #0x82cc0ba
 *   0x082a3ab8  movs r2, #0
 *   0x082a3aba  mov r0, r2
 *   0x082a3abc  ldr r1, [pc, #0x6c]
 *   0x082a3abe  bl #0x81fd344
 *   0x082a3ac2  mov r0, r4
 *   0x082a3ac4  mov r2, sl
 *   0x082a3ac6  movs r1, #0x17
 *   0x082a3ac8  bl #0x82d0d90
 *   0x082a3acc  str r4, [r5, #0xc]
 *   0x082a3ace  movs r4, #0
 *   0x082a3ad0  mov r0, r7
 *   0x082a3ad2  bl #0x82abc2c
 *   0x082a3ad6  mov r0, r4
 *   0x082a3ad8  cbz r4, #0x82a3ae0
 *   0x082a3ada  bl #0x82abc2c
 *   0x082a3ade  movs r0, #0
 *   0x082a3ae0  add sp, #0x14
 *   0x082a3ae2  pop.w {r4, r5, r6, r7, r8, sb, sl, fp, pc}
 *   0x082a3ae6  cmp r2, #0
 *   0x082a3ae8  beq #0x82a3a86
 *   0x082a3aea  movs r3, #0x12
 *   0x082a3aec  strb.w r3, [r8, #2]
 *   0x082a3af0  b #0x82a3a6c
 *   0x082a3af2  movs r3, #9
 *   0x082a3af4  b #0x82a38c8
 *   0x082a3af6  movs r3, #0xb
 *   0x082a3af8  b #0x82a38da
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fd344(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fd370(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08267dd4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0829b9e4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082abc2c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082abd14(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082abde0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082cc0ba(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d05f8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d07a0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d0c94(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d0d90(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d17e0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083056a8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309150(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309470(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309de0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_082a386c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082a386c;
L082a386c:
    *(uint32_t *)(_frame + 988) = r4;
    *(uint32_t *)(_frame + 992) = r5;
    *(uint32_t *)(_frame + 996) = r6;
    *(uint32_t *)(_frame + 1000) = r7;
    *(uint32_t *)(_frame + 1004) = r8;
    *(uint32_t *)(_frame + 1008) = r9;
    *(uint32_t *)(_frame + 1012) = r10;
    *(uint32_t *)(_frame + 1016) = r11;
    *(uint32_t *)(_frame + 1020) = lr_;
    r10 = r0;
    r6 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0));
    r0 = 0x0405u;
    r0 = ext_082abde0(r0, r1, r2, r3);
    r7 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082a3968;
L082a3884:
    r8 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0));
    r1 = 0x14242F14u;
    r5 = 0x14242DCCu;
    r6 = r6 + r10;
    r9 = r6 + 0x00000003u;
    r8 = r8 + r0;
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r9;
    r0 = ext_083056a8(r0, r1, r2, r3);
    r4 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082a396c;
L082a38a2:
    r2 = r0;
    r1 = 0x0605D081u;
    r0 = ext_081fd370(r0, r1, r2, r3);
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r9;
    r0 = 0x14242F09u;
    r0 = ext_08309de0(r0, r1, r2, r3);
    r1 = 0x14242F09u;
    r0 = 0x14242F0Fu;
    r0 = ext_08309470(r0, r1, r2, r3);
    r11 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 56));
    { int64_t _d = (int64_t)(r11) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r11) ^ (0x00000000u)) & ((r11) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082a38ce;
L082a38c6:
    r3 = 0x0000000Cu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082a38c8:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + 2)) = (uint8_t)r3;
    goto L082a3954;
L082a38ce:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 15));
    r3 = (r3 & 0x000000F0u);
    { int64_t _d = (int64_t)(r3) - (0x00000040u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000040u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082a38e0;
L082a38d8:
    r3 = 0x00000012u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082a38da:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + 2)) = (uint8_t)r3;
    goto L082a3a34;
L082a38e0:
    r1 = 0x00000003u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x0000000Bu;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082abd14(r0, r1, r2, r3);
    r4 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082a3962;
L082a38ee:
    r0 = ext_082d05f8(r0, r1, r2, r3);
    r8 = r0;
    if (r0 == 0) goto L082a395c;
L082a38f6:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 56)) = (uint32_t)r0;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 15));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 5)) = (uint8_t)r2;
    { uint64_t _s = (uint64_t)(r0) + (0x00000006u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000006u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
    r3 = r3 + r4;
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r9;
    r0 = r6;
    *(volatile uint32_t *)((_frame + 980)) = (uint32_t)r3;
    r0 = ext_08309de0(r0, r1, r2, r3);
    r1 = r11;
    r0 = r8;
    r0 = ext_082d17e0(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)((_frame + 980));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8 + 680)) = (uint32_t)r0;
    if (r0 != 0) goto L082a392a;
L082a391e:
    r1 = 0x0832F094u;
    r0 = 0x0832E881u;
    r2 = 0x000000EEu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08267dd4(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)((_frame + 980));
L082a392a:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8 + 680));
    r1 = 0x00000081u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2)) = (uint16_t)r1;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8 + 680));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 64)) = (uint32_t)r2;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 2)) = (uint8_t)r2;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8 + 680));
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 3)) = (uint16_t)r0;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 11)) = (uint8_t)r1;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 12)) = (uint8_t)r2;
    r1 = r6;
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { uint64_t _s = (uint64_t)(r3) + (0x00000005u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000005u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r0 = ext_08309de0(r0, r1, r2, r3);
L082a3954:
    r0 = r10;
    r0 = ext_08309150(r0, r1, r2, r3);
    goto L082a3ad0;
L082a395c:
    r0 = r4;
    r0 = ext_08309150(r0, r1, r2, r3);
L082a3962:
    r0 = r7;
    r0 = ext_08309150(r0, r1, r2, r3);
L082a3968:
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082a3ae0;
L082a396c:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 56));
    if (r3 == 0) goto L082a3988;
L082a3970:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 15));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 5));
    r1 = 0x060C5466u;
    r2 = (r2 & 0x000000F0u);
    *(volatile uint32_t *)((_frame + 968)) = (uint32_t)r2;
    r3 = (r3 & 0x000000F0u);
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fd344(r0, r1, r2, r3);
L082a3988:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 56));
    if (r3 == 0) goto L082a39a4;
L082a398c:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 5));
    r3 = (r3 & 0x000000F0u);
    { int64_t _d = (int64_t)(r3) - (0x00000030u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000030u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082a39a4;
L082a3996:
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x0605D03Fu;
    r0 = r2;
    r0 = ext_081fd370(r0, r1, r2, r3);
    r3 = 0x0000000Cu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082a38da;
L082a39a4:
    r0 = r9;
    r0 = ext_082d0c94(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082a3af6;
L082a39b0:
    r0 = ext_082d05f8(r0, r1, r2, r3);
    r4 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082a3af2;
L082a39bc:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 15));
    r3 = (r2 & 0x000000D0u);
    { int64_t _d = (int64_t)(r3) - (0x00000010u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000010u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082a3a46;
L082a39c6:
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r9;
    r0 = 0x14242F09u;
    r0 = ext_08309de0(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 15));
    r1 = 0x14242F09u;
    r0 = 0x14242F0Fu;
    _res = (r3 & 0x0000000Cu);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* itt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r3 = (r3 & ~0x00000001u);
    }
    if (!fZ) {
        *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 15)) = (uint8_t)r3;
    }
    r0 = ext_08309470(r0, r1, r2, r3);
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 15));
    r0 = r9;
    r0 = ext_0829b9e4(r0, r1, r2, r3);
    if (r0 == 0) goto L082a3a38;
L082a39f0:
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r2;
    r1 = 0x0605D002u;
    r0 = ext_081fd370(r0, r1, r2, r3);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r4;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 56)) = (uint32_t)r4;
    r0 = ext_082d17e0(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 56));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 680)) = (uint32_t)r0;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 680));
    if (r3 != 0) goto L082a3a1c;
L082a3a10:
    r1 = 0x0832F094u;
    r0 = 0x0832E881u;
    r2 = 0x0000012Cu;
    r0 = ext_08267dd4(r0, r1, r2, r3);
L082a3a1c:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 56));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 680));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 64)) = (uint32_t)r3;
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r0 + r2;
    r1 = r9;
    r0 = ext_08309de0(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 56));
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 15));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 5)) = (uint8_t)r2;
L082a3a34:
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082a3954;
L082a3a38:
    r0 = r7;
    r0 = ext_08309150(r0, r1, r2, r3);
    r0 = r4;
    r0 = ext_082d07a0(r0, r1, r2, r3);
    goto L082a3968;
L082a3a46:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 249));
    r11 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 12));
    if (r3 != 0) goto L082a3a56;
L082a3a50:
    { int64_t _d = (int64_t)(r11) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r11) ^ (0x00000000u)) & ((r11) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082a3a72;
L082a3a56:
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x060C54A2u;
    *(volatile uint32_t *)((_frame + 968)) = (uint32_t)r11;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fd344(r0, r1, r2, r3);
    r3 = 0x0000003Au;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + 2)) = (uint8_t)r3;
    r0 = r4;
L082a3a6c:
    r0 = ext_082d07a0(r0, r1, r2, r3);
    goto L082a3a34;
L082a3a72:
    r2 = (r2 & 0x000000F0u);
    { int64_t _d = (int64_t)(r2) - (0x00000040u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000040u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082a3ae6;
L082a3a7a:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 56));
    if (r2 != 0) goto L082a3a86;
L082a3a7e:
    r1 = 0x0605BAC2u;
    r0 = r2;
    r0 = ext_081fd344(r0, r1, r2, r3);
L082a3a86:
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { uint64_t _s = (uint64_t)(r4) + (r2);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r1 = r9;
    r0 = ext_08309de0(r0, r1, r2, r3);
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6 + 9));
    r3 = (r3 | 0x00000008u);
    r3 = (r3 ^ 0x00003300u);
    r3 = (r3 ^ 0x00000006u);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 22)) = (uint16_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 15));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 189)) = (uint8_t)r3;
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 592)) = (uint8_t)r3;
    r1 = r4 + 0x00000324u;
    r0 = 0x00000017u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082cc0ba(r0, r1, r2, r3);
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r2;
    r1 = 0x0605CF78u;
    r0 = ext_081fd344(r0, r1, r2, r3);
    r0 = r4;
    r2 = r10;
    r1 = 0x00000017u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082d0d90(r0, r1, r2, r3);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 12)) = (uint32_t)r4;
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082a3ad0:
    r0 = r7;
    r0 = ext_082abc2c(r0, r1, r2, r3);
    r0 = r4;
    if (r4 == 0) goto L082a3ae0;
L082a3ada:
    r0 = ext_082abc2c(r0, r1, r2, r3);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082a3ae0:
    r4 = *(uint32_t *)(_frame + 988);
    r5 = *(uint32_t *)(_frame + 992);
    r6 = *(uint32_t *)(_frame + 996);
    r7 = *(uint32_t *)(_frame + 1000);
    r8 = *(uint32_t *)(_frame + 1004);
    r9 = *(uint32_t *)(_frame + 1008);
    r10 = *(uint32_t *)(_frame + 1012);
    r11 = *(uint32_t *)(_frame + 1016);
    return r0;
L082a3ae6:
    { int64_t _d = (int64_t)(r2) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000000u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082a3a86;
L082a3aea:
    r3 = 0x00000012u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + 2)) = (uint8_t)r3;
    goto L082a3a6c;
L082a3af2:
    r3 = 0x00000009u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082a38c8;
L082a3af6:
    r3 = 0x0000000Bu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082a38da;
    return r0;
}

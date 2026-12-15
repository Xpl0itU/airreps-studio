/*
 * func_082c6f90 — S865 CM4 image, flash 0x082C6F90, 554 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x082c6f90  push.w {r0, r1, r2, r4, r5, r6, r7, r8, sb, sl, fp, lr}
 *   0x082c6f94  ldr r6, [pc, #0x224]
 *   0x082c6f96  ldr.w sb, [pc, #0x234]
 *   0x082c6f9a  ldr r5, [r6]
 *   0x082c6f9c  mov r4, r0
 *   0x082c6f9e  add.w r8, r5, #4
 *   0x082c6fa2  movs r7, #1
 *   0x082c6fa4  mov.w sl, #0
 *   0x082c6fa8  ldrb r0, [r5, #4]
 *   0x082c6faa  mov r1, r4
 *   0x082c6fac  bl #0x82d2d38
 *   0x082c6fb0  cmp r0, #0
 *   0x082c6fb2  beq.w #0x82c71b6
 *   0x082c6fb6  ldrb r3, [r4]
 *   0x082c6fb8  movs r2, #1
 *   0x082c6fba  mov r1, sb
 *   0x082c6fbc  movs r0, #0
 *   0x082c6fbe  bl #0x81fd344
 *   0x082c6fc2  ldrb r3, [r4]
 *   0x082c6fc4  cmp r3, #4
 *   0x082c6fc6  bhi.w #0x82c71a8
 *   0x082c6fca  tbb [pc, r3]
 *   0x082c6fd4  ldrb r2, [r4, #1]
 *   0x082c6fd6  ldrb r3, [r5, #5]
 *   0x082c6fd8  cmp r2, r3
 *   0x082c6fda  bne #0x82c6fe8
 *   0x082c6fdc  movs r0, #0x11
 *   0x082c6fde  bl #0x82cf654
 *   0x082c6fe2  strb r7, [r4]
 *   0x082c6fe4  strh r0, [r4, #8]
 *   0x082c6fe6  b #0x82c6fa8
 *   0x082c6fe8  movs r0, #2
 *   0x082c6fea  bl #0x82cf654
 *   0x082c6fee  mov fp, r0
 *   0x082c6ff0  movs r0, #3
 *   0x082c6ff2  bl #0x82cf654
 *   0x082c6ff6  cmp fp, r0
 *   0x082c6ff8  ite hi
 *   0x082c6ffa  movs r0, #2
 *   0x082c6ffc  movs r0, #3
 *   0x082c6ffe  bl #0x82cf654
 *   0x082c7002  strh r0, [r4, #8]
 *   0x082c7004  movs r3, #3
 *   0x082c7006  strb r3, [r4]
 *   0x082c7008  b #0x82c6fa8
 *   0x082c700a  ldr r3, [r4, #0xc]
 *   0x082c700c  ldrb r0, [r5, #4]
 *   0x082c700e  movs r2, #0x11
 *   0x082c7010  movs r1, #0
 *   0x082c7012  bl #0x82cf614
 *   0x082c7016  mov r0, r4
 *   0x082c7018  ldrb r5, [r4, #1]
 *   0x082c701a  bl #0x82d2e18
 *   0x082c701e  mov r2, r8
 *   0x082c7020  mov r1, r0
 *   0x082c7022  mov r0, r5
 *   0x082c7024  bl #0x82c407a
 *   0x082c7028  movs r3, #2
 *   0x082c702a  strb r3, [r4]
 *   0x082c702c  b #0x82c7082
 *   0x082c702e  ldr r0, [r6]
 *   0x082c7030  ldrb r1, [r4, #1]
 *   0x082c7032  movs r2, #0x41
 *   0x082c7034  add.w r0, r0, #0x334
 *   0x082c7038  bl #0x82d2854
 *   0x082c703c  cbz r0, #0x82c7072
 *   0x082c703e  bl #0x8309150
 *   0x082c7042  strb.w sl, [r5, #0xcc]
 *   0x082c7046  movs r0, #2
 *   0x082c7048  bl #0x82cf654
 *   0x082c704c  mov fp, r0
 *   0x082c704e  movs r0, #3
 *   0x082c7050  bl #0x82cf654
 *   0x082c7054  cmp fp, r0
 *   0x082c7056  ite hi
 *   0x082c7058  movs r0, #2
 *   0x082c705a  movs r0, #3
 *   0x082c705c  bl #0x82cf654
 *   0x082c7060  strh r0, [r4, #8]
 *   0x082c7062  ldrb r2, [r4, #1]
 *   0x082c7064  ldrb r3, [r5, #5]
 *   0x082c7066  cmp r2, r3
 *   0x082c7068  beq #0x82c7004
 *   0x082c706a  movs r0, #2
 *   0x082c706c  add sp, #0xc
 *   0x082c706e  pop.w {r4, r5, r6, r7, r8, sb, sl, fp, pc}
 *   0x082c7072  ldr r0, [r6]
 *   0x082c7074  ldrb r1, [r4, #1]
 *   0x082c7076  movs r2, #0x41
 *   0x082c7078  add.w r0, r0, #0x334
 *   0x082c707c  bl #0x82d2868
 *   0x082c7080  cbnz r0, #0x82c7086
 *   0x082c7082  movs r0, #0
 *   0x082c7084  b #0x82c706c
 *   0x082c7086  movs r3, #1
 *   0x082c7088  strb.w r3, [r5, #0xcc]
 *   0x082c708c  bl #0x8309150
 *   0x082c7090  b #0x82c706a
 *   0x082c7092  ldrb r1, [r4, #1]
 *   0x082c7094  ldr r0, [r6]
 *   0x082c7096  movs r2, #1
 *   0x082c7098  orr r1, r1, #0x82
 *   0x082c709c  add.w r0, r0, #0x334
 *   0x082c70a0  bl #0x82d287c
 *   0x082c70a4  mov r7, r0
 *   0x082c70a6  cmp r0, #0
 *   0x082c70a8  beq #0x82c713e
 *   0x082c70aa  ldrb.w r1, [r5, #0xcd]
 *   0x082c70ae  ldrh.w sb, [r0]
 *   0x082c70b2  cbnz r1, #0x82c710a
 *   0x082c70b4  ldrb.w r6, [r5, #0x1d2]
 *   0x082c70b8  ubfx r6, r6, #3, #1
 *   0x082c70bc  ldr r0, [pc, #0x100]
 *   0x082c70be  mov r2, r6
 *   0x082c70c0  bl #0x81e4e00
 *   0x082c70c4  cbz r6, #0x82c710e
 *   0x082c70c6  add.w r0, r7, sb
 *   0x082c70ca  mov r1, r8
 *   0x082c70cc  adds r0, #1
 *   0x082c70ce  bl #0x82c3db8
 *   0x082c70d2  cbz r0, #0x82c710e
 *   0x082c70d4  movs r2, #2
 *   0x082c70d6  movs r1, #1
 *   0x082c70d8  ldr r3, [r4, #0xc]
 *   0x082c70da  ldrb r0, [r5, #4]
 *   0x082c70dc  bl #0x82cf614
 *   0x082c70e0  ldrb r3, [r4, #1]
 *   0x082c70e2  strb.w r3, [sp, #4]
 *   0x082c70e6  mov r0, r4
 *   0x082c70e8  movs r3, #0x41
 *   0x082c70ea  strb.w r3, [sp, #5]
 *   0x082c70ee  bl #0x82d2e18
 *   0x082c70f2  mov r1, r0
 *   0x082c70f4  add r0, sp, #4
 *   0x082c70f6  bl #0x82bb5fc
 *   0x082c70fa  movs r3, #0
 *   0x082c70fc  strb.w r3, [r5, #0xcc]
 *   0x082c7100  mov r0, r7
 *   0x082c7102  bl #0x8309150
 *   0x082c7106  movs r3, #4
 *   0x082c7108  b #0x82c702a
 *   0x082c710a  movs r6, #1
 *   0x082c710c  b #0x82c70bc
 *   0x082c710e  movs r2, #3
 *   0x082c7110  movs r1, #1
 *   0x082c7112  ldr r3, [r4, #0xc]
 *   0x082c7114  ldrb r0, [r5, #4]
 *   0x082c7116  bl #0x82cf614
 *   0x082c711a  ldrb r3, [r4, #1]
 *   0x082c711c  strb.w r3, [sp, #4]
 *   0x082c7120  movs r3, #0x41
 *   0x082c7122  strb.w r3, [sp, #5]
 *   0x082c7126  mov r0, r4
 *   0x082c7128  movs r3, #5
 *   0x082c712a  strb.w r3, [sp, #6]
 *   0x082c712e  bl #0x82d2e18
 *   0x082c7132  mov r1, r0
 *   0x082c7134  add r0, sp, #4
 *   0x082c7136  bl #0x82bb61c
 *   0x082c713a  movs r3, #1
 *   0x082c713c  b #0x82c70fc
 *   0x082c713e  ldrb r1, [r4, #1]
 *   0x082c7140  ldrb r3, [r5, #5]
 *   0x082c7142  cmp r3, r1
 *   0x082c7144  beq #0x82c7082
 *   0x082c7146  ldr r0, [r6]
 *   0x082c7148  movs r3, #1
 *   0x082c714a  movs r2, #0x1b
 *   0x082c714c  orr r1, r1, #0xfe
 *   0x082c7150  add.w r0, r0, #0x334
 *   0x082c7154  bl #0x82d261e
 *   0x082c7158  cmp r0, #0
 *   0x082c715a  beq #0x82c7082
 *   0x082c715c  bl #0x8309150
 *   0x082c7160  mov r0, r4
 *   0x082c7162  bl #0x82d2e18
 *   0x082c7166  bl #0x8309150
 *   0x082c716a  movs r3, #1
 *   0x082c716c  strb.w r3, [r5, #0xcc]
 *   0x082c7170  b #0x82c706a
 *   0x082c7172  ldr r0, [r6]
 *   0x082c7174  ldrb r1, [r4, #1]
 *   0x082c7176  movs r2, #0x41
 *   0x082c7178  add.w r0, r0, #0x334
 *   0x082c717c  bl #0x82d285e
 *   0x082c7180  cbz r0, #0x82c7192
 *   0x082c7182  bl #0x8309150
 *   0x082c7186  ldrb r2, [r4, #1]
 *   0x082c7188  ldrb r3, [r5, #5]
 *   0x082c718a  cmp r2, r3
 *   0x082c718c  bne.w #0x82c6fdc
 *   0x082c7190  b #0x82c706a
 *   0x082c7192  ldr r0, [r6]
 *   0x082c7194  ldrb r1, [r4, #1]
 *   0x082c7196  movs r2, #0x41
 *   0x082c7198  add.w r0, r0, #0x334
 *   0x082c719c  bl #0x82d2872
 *   0x082c71a0  cmp r0, #0
 *   0x082c71a2  beq.w #0x82c7082
 *   0x082c71a6  b #0x82c708c
 *   0x082c71a8  ldr r1, [pc, #0x18]
 *   0x082c71aa  ldr r0, [pc, #0x1c]
 *   0x082c71ac  movw r2, #0x1d02
 *   0x082c71b0  bl #0x8267dd4
 *   0x082c71b4  b #0x82c7082
 *   0x082c71b6  movs r0, #1
 *   0x082c71b8  b #0x82c706c
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081e4e00(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fd344(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08267dd4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082bb5fc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082bb61c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082c3db8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082c407a(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082cf614(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082cf654(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d261e(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d2854(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d285e(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d2868(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d2872(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d287c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d2d38(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d2e18(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309150(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_082c6f90(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082c6f90;
L082c6f90:
    *(uint32_t *)(_frame + 976) = r0;
    *(uint32_t *)(_frame + 980) = r1;
    *(uint32_t *)(_frame + 984) = r2;
    *(uint32_t *)(_frame + 988) = r4;
    *(uint32_t *)(_frame + 992) = r5;
    *(uint32_t *)(_frame + 996) = r6;
    *(uint32_t *)(_frame + 1000) = r7;
    *(uint32_t *)(_frame + 1004) = r8;
    *(uint32_t *)(_frame + 1008) = r9;
    *(uint32_t *)(_frame + 1012) = r10;
    *(uint32_t *)(_frame + 1016) = r11;
    *(uint32_t *)(_frame + 1020) = lr_;
    r6 = 0x14242DCCu;
    r9 = 0x060C88BAu;
    r5 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    r4 = r0;
    r8 = r5 + 0x00000004u;
    r7 = 0x00000001u;
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r10 = 0x00000000u;
L082c6fa8:
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    r1 = r4;
    r0 = ext_082d2d38(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082c71b6;
L082c6fb6:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4));
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r9;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fd344(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4));
    { int64_t _d = (int64_t)(r3) - (0x00000004u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000004u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L082c71a8;
L082c6fca:
    switch (r3) {
    case 0: goto L082c6fd4;
    case 1: goto L082c700a;
    case 2: goto L082c702e;
    case 3: goto L082c7092;
    case 4: goto L082c7172;
    default: return r0; }
L082c6fd4:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 5));
    { int64_t _d = (int64_t)(r2) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r3)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082c6fe8;
L082c6fdc:
    r0 = 0x00000011u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082cf654(r0, r1, r2, r3);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4)) = (uint8_t)r7;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 8)) = (uint16_t)r0;
    goto L082c6fa8;
L082c6fe8:
    r0 = 0x00000002u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082cf654(r0, r1, r2, r3);
    r11 = r0;
    r0 = 0x00000003u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082cf654(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r11) - (r0);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r11) ^ (r0)) & ((r11) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((fC && !fZ)) {
        r0 = 0x00000002u;
    }
    if ((!fC || fZ)) {
        r0 = 0x00000003u;
    }
    r0 = ext_082cf654(r0, r1, r2, r3);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 8)) = (uint16_t)r0;
L082c7004:
    r3 = 0x00000003u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4)) = (uint8_t)r3;
    goto L082c6fa8;
L082c700a:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 12));
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    r2 = 0x00000011u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082cf614(r0, r1, r2, r3);
    r0 = r4;
    r5 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1));
    r0 = ext_082d2e18(r0, r1, r2, r3);
    r2 = r8;
    r1 = r0;
    r0 = r5;
    r0 = ext_082c407a(r0, r1, r2, r3);
    r3 = 0x00000002u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082c702a:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4)) = (uint8_t)r3;
    goto L082c7082;
L082c702e:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1));
    r2 = 0x00000041u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r0 + 0x00000334u;
    r0 = ext_082d2854(r0, r1, r2, r3);
    if (r0 == 0) goto L082c7072;
L082c703e:
    r0 = ext_08309150(r0, r1, r2, r3);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 204)) = (uint8_t)r10;
    r0 = 0x00000002u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082cf654(r0, r1, r2, r3);
    r11 = r0;
    r0 = 0x00000003u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082cf654(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r11) - (r0);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r11) ^ (r0)) & ((r11) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((fC && !fZ)) {
        r0 = 0x00000002u;
    }
    if ((!fC || fZ)) {
        r0 = 0x00000003u;
    }
    r0 = ext_082cf654(r0, r1, r2, r3);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 8)) = (uint16_t)r0;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 5));
    { int64_t _d = (int64_t)(r2) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r3)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082c7004;
L082c706a:
    r0 = 0x00000002u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082c706c:
    r4 = *(uint32_t *)(_frame + 988);
    r5 = *(uint32_t *)(_frame + 992);
    r6 = *(uint32_t *)(_frame + 996);
    r7 = *(uint32_t *)(_frame + 1000);
    r8 = *(uint32_t *)(_frame + 1004);
    r9 = *(uint32_t *)(_frame + 1008);
    r10 = *(uint32_t *)(_frame + 1012);
    r11 = *(uint32_t *)(_frame + 1016);
    return r0;
L082c7072:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1));
    r2 = 0x00000041u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r0 + 0x00000334u;
    r0 = ext_082d2868(r0, r1, r2, r3);
    if (r0 != 0) goto L082c7086;
L082c7082:
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082c706c;
L082c7086:
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 204)) = (uint8_t)r3;
L082c708c:
    r0 = ext_08309150(r0, r1, r2, r3);
    goto L082c706a;
L082c7092:
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1));
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (r1 | 0x00000082u);
    r0 = r0 + 0x00000334u;
    r0 = ext_082d287c(r0, r1, r2, r3);
    r7 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082c713e;
L082c70aa:
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 205));
    r9 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0));
    if (r1 != 0) goto L082c710a;
L082c70b4:
    r6 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 466));
    r6 = (r6 >> 3) & 0x00000001u;
L082c70bc:
    r0 = 0x0832FFA1u;
    r2 = r6;
    r0 = ext_081e4e00(r0, r1, r2, r3);
    if (r6 == 0) goto L082c710e;
L082c70c6:
    r0 = r7 + r9;
    r1 = r8;
    { uint64_t _s = (uint64_t)(r0) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r0 = ext_082c3db8(r0, r1, r2, r3);
    if (r0 == 0) goto L082c710e;
L082c70d4:
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 12));
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    r0 = ext_082cf614(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1));
    *(volatile uint8_t *)((_frame + 980)) = (uint8_t)r3;
    r0 = r4;
    r3 = 0x00000041u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)((_frame + 981)) = (uint8_t)r3;
    r0 = ext_082d2e18(r0, r1, r2, r3);
    r1 = r0;
    r0 = (uint32_t)(uintptr_t)(_frame + 976) + 0x00000004u;
    r0 = ext_082bb5fc(r0, r1, r2, r3);
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082c70fc:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 204)) = (uint8_t)r3;
    r0 = r7;
    r0 = ext_08309150(r0, r1, r2, r3);
    r3 = 0x00000004u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082c702a;
L082c710a:
    r6 = 0x00000001u;
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082c70bc;
L082c710e:
    r2 = 0x00000003u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 12));
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    r0 = ext_082cf614(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1));
    *(volatile uint8_t *)((_frame + 980)) = (uint8_t)r3;
    r3 = 0x00000041u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)((_frame + 981)) = (uint8_t)r3;
    r0 = r4;
    r3 = 0x00000005u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)((_frame + 982)) = (uint8_t)r3;
    r0 = ext_082d2e18(r0, r1, r2, r3);
    r1 = r0;
    r0 = (uint32_t)(uintptr_t)(_frame + 976) + 0x00000004u;
    r0 = ext_082bb61c(r0, r1, r2, r3);
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082c70fc;
L082c713e:
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 5));
    { int64_t _d = (int64_t)(r3) - (r1);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r1)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082c7082;
L082c7146:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x0000001Bu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (r1 | 0x000000FEu);
    r0 = r0 + 0x00000334u;
    r0 = ext_082d261e(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082c7082;
L082c715c:
    r0 = ext_08309150(r0, r1, r2, r3);
    r0 = r4;
    r0 = ext_082d2e18(r0, r1, r2, r3);
    r0 = ext_08309150(r0, r1, r2, r3);
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 204)) = (uint8_t)r3;
    goto L082c706a;
L082c7172:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1));
    r2 = 0x00000041u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r0 + 0x00000334u;
    r0 = ext_082d285e(r0, r1, r2, r3);
    if (r0 == 0) goto L082c7192;
L082c7182:
    r0 = ext_08309150(r0, r1, r2, r3);
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 5));
    { int64_t _d = (int64_t)(r2) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r3)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082c6fdc;
L082c7190:
    goto L082c706a;
L082c7192:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1));
    r2 = 0x00000041u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r0 + 0x00000334u;
    r0 = ext_082d2872(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082c7082;
L082c71a6:
    goto L082c708c;
L082c71a8:
    r1 = 0x0832FF87u;
    r0 = 0x0832E881u;
    r2 = 0x1D02u;
    r0 = ext_08267dd4(r0, r1, r2, r3);
    goto L082c7082;
L082c71b6:
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082c706c;
    return r0;
}

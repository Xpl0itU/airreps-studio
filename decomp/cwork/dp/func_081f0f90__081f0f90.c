/*
 * func_081f0f90 — S865 CM4 image, flash 0x081F0F90, 628 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x081f0f90  push.w {r4, r5, r6, r7, r8, sb, lr}
 *   0x081f0f94  mov sb, r3
 *   0x081f0f96  ldr r3, [pc, #0x26c]
 *   0x081f0f98  sub sp, #0x24
 *   0x081f0f9a  ldr r7, [r3]
 *   0x081f0f9c  mov r4, r1
 *   0x081f0f9e  mov r6, r2
 *   0x081f0fa0  mov r8, r0
 *   0x081f0fa2  bl #0x81f0158
 *   0x081f0fa6  strd r6, sb, [sp, #4]
 *   0x081f0faa  mov r5, r0
 *   0x081f0fac  ldr r1, [pc, #0x258]
 *   0x081f0fae  ldr r0, [pc, #0x25c]
 *   0x081f0fb0  str r4, [sp]
 *   0x081f0fb2  mov r3, r8
 *   0x081f0fb4  movs r2, #4
 *   0x081f0fb6  bl #0x8309260
 *   0x081f0fba  cmp r7, #0
 *   0x081f0fbc  beq.w #0x81f1200
 *   0x081f0fc0  ldr r3, [pc, #0x24c]
 *   0x081f0fc2  ldr r3, [r3]
 *   0x081f0fc4  cmp r3, r8
 *   0x081f0fc6  bne.w #0x81f1200
 *   0x081f0fca  subs r3, r4, #1
 *   0x081f0fcc  cmp r3, #0x13
 *   0x081f0fce  bhi #0x81f0ff0
 *   0x081f0fd0  tbb [pc, r3]
 *   0x081f0fe8  bl #0x81f0f8a
 *   0x081f0fec  cmp r0, #1
 *   0x081f0fee  beq #0x81f0ff4
 *   0x081f0ff0  movs r0, #0
 *   0x081f0ff2  b #0x81f11d4
 *   0x081f0ff4  bl #0x81effd4
 *   0x081f0ff8  mov r6, r0
 *   0x081f0ffa  bl #0x81f0142
 *   0x081f0ffe  cmp r0, #0
 *   0x081f1000  beq #0x81f0ff0
 *   0x081f1002  cmp r5, #1
 *   0x081f1004  bne #0x81f101e
 *   0x081f1006  cmp r4, #0xd
 *   0x081f1008  bne #0x81f0ff0
 *   0x081f100a  movs r4, #0
 *   0x081f100c  cmp r6, #5
 *   0x081f100e  strb r4, [r7, #0xb]
 *   0x081f1010  mov r2, r4
 *   0x081f1012  bne #0x81f104a
 *   0x081f1014  ldr r1, [pc, #0x1fc]
 *   0x081f1016  ldr r0, [pc, #0x1f4]
 *   0x081f1018  bl #0x8309260
 *   0x081f101c  b #0x81f0ff0
 *   0x081f101e  cmp r5, #2
 *   0x081f1020  bne #0x81f1026
 *   0x081f1022  cmp r4, #0xa
 *   0x081f1024  b #0x81f1008
 *   0x081f1026  cmp r5, #7
 *   0x081f1028  bne #0x81f102e
 *   0x081f102a  cmp r4, #0x10
 *   0x081f102c  b #0x81f1008
 *   0x081f102e  cmp r5, #8
 *   0x081f1030  bne #0x81f1036
 *   0x081f1032  cmp r4, #9
 *   0x081f1034  b #0x81f1008
 *   0x081f1036  cmp r5, #9
 *   0x081f1038  beq #0x81f1032
 *   0x081f103a  cmp r5, #3
 *   0x081f103c  bne #0x81f1042
 *   0x081f103e  cmp r4, #0xb
 *   0x081f1040  b #0x81f1008
 *   0x081f1042  cmp r5, #4
 *   0x081f1044  bne #0x81f0ff0
 *   0x081f1046  cmp r4, #0xc
 *   0x081f1048  b #0x81f1008
 *   0x081f104a  ldr r1, [pc, #0x1cc]
 *   0x081f104c  ldr r0, [pc, #0x1bc]
 *   0x081f104e  bl #0x8309260
 *   0x081f1052  movs r1, #0xf0
 *   0x081f1054  movs r0, #2
 *   0x081f1056  bl #0x81f0d24
 *   0x081f105a  b #0x81f0ff0
 *   0x081f105c  bl #0x81f0142
 *   0x081f1060  cmp r0, #0
 *   0x081f1062  beq #0x81f0ff0
 *   0x081f1064  cmp r5, #1
 *   0x081f1066  bne #0x81f1072
 *   0x081f1068  cmp r4, #5
 *   0x081f106a  bne #0x81f0ff0
 *   0x081f106c  movs r3, #1
 *   0x081f106e  strb r3, [r7, #0xb]
 *   0x081f1070  b #0x81f0ff0
 *   0x081f1072  cmp r5, #2
 *   0x081f1074  bne #0x81f107a
 *   0x081f1076  cmp r4, #2
 *   0x081f1078  b #0x81f106a
 *   0x081f107a  cmp r5, #7
 *   0x081f107c  bne #0x81f1082
 *   0x081f107e  cmp r4, #8
 *   0x081f1080  b #0x81f106a
 *   0x081f1082  cmp r5, #8
 *   0x081f1084  bne #0x81f108a
 *   0x081f1086  cmp r4, #1
 *   0x081f1088  b #0x81f106a
 *   0x081f108a  cmp r5, #9
 *   0x081f108c  beq #0x81f1086
 *   0x081f108e  cmp r5, #3
 *   0x081f1090  bne #0x81f1096
 *   0x081f1092  cmp r4, #3
 *   0x081f1094  b #0x81f106a
 *   0x081f1096  cmp r5, #4
 *   0x081f1098  bne #0x81f0ff0
 *   0x081f109a  cmp r4, #4
 *   0x081f109c  b #0x81f106a
 *   0x081f109e  movs r0, #1
 *   0x081f10a0  bl #0x81f75c4
 *   0x081f10a4  str r0, [sp, #0x14]
 *   0x081f10a6  bl #0x81fa5c8
 *   0x081f10aa  ldr r3, [sp, #0x14]
 *   0x081f10ac  str r0, [sp]
 *   0x081f10ae  ldr r1, [pc, #0x16c]
 *   0x081f10b0  ldr r0, [pc, #0x158]
 *   0x081f10b2  movs r2, #2
 *   0x081f10b4  bl #0x8309260
 *   0x081f10b8  b #0x81f0ff0
 *   0x081f10ba  bl #0x81effd4
 *   0x081f10be  ldr r1, [pc, #0x160]
 *   0x081f10c0  strd r0, r5, [sp]
 *   0x081f10c4  mov r3, r7
 *   0x081f10c6  movs r2, #3
 *   0x081f10c8  mov r4, r0
 *   0x081f10ca  ldr r0, [pc, #0x140]
 *   0x081f10cc  bl #0x8309260
 *   0x081f10d0  movs r1, #0
 *   0x081f10d2  movs r0, #1
 *   0x081f10d4  bl #0x81f723c
 *   0x081f10d8  bl #0x81f0142
 *   0x081f10dc  cbz r0, #0x81f10f8
 *   0x081f10de  cmp r4, #4
 *   0x081f10e0  bne #0x81f1112
 *   0x081f10e2  bl #0x81f75dc
 *   0x081f10e6  cbz r0, #0x81f1100
 *   0x081f10e8  bl #0x81efecc
 *   0x081f10ec  movs r1, #0
 *   0x081f10ee  bl #0x81f4d60
 *   0x081f10f2  movs r0, #0
 *   0x081f10f4  bl #0x81efeec
 *   0x081f10f8  movs r0, #7
 *   0x081f10fa  bl #0x81fa67c
 *   0x081f10fe  b #0x81f0ff0
 *   0x081f1100  ldr r1, [pc, #0x120]
 *   0x081f1102  ldr r0, [pc, #0x108]
 *   0x081f1104  mov r3, r4
 *   0x081f1106  movs r2, #1
 *   0x081f1108  bl #0x830a300
 *   0x081f110c  bl #0x81f00a0
 *   0x081f1110  b #0x81f10f8
 *   0x081f1112  cmp r4, #5
 *   0x081f1114  bne #0x81f1122
 *   0x081f1116  ldr r1, [pc, #0x110]
 *   0x081f1118  ldr r0, [pc, #0xf0]
 *   0x081f111a  movs r2, #0
 *   0x081f111c  bl #0x8309e10
 *   0x081f1120  b #0x81f10f8
 *   0x081f1122  ldr r1, [pc, #0x108]
 *   0x081f1124  ldr r0, [pc, #0xe4]
 *   0x081f1126  mov r3, r4
 *   0x081f1128  movs r2, #1
 *   0x081f112a  bl #0x830a300
 *   0x081f112e  b #0x81f10f8
 *   0x081f1130  bl #0x81f0142
 *   0x081f1134  cmp r0, #0
 *   0x081f1136  beq.w #0x81f0ff0
 *   0x081f113a  movs r0, #1
 *   0x081f113c  bl #0x81f75c4
 *   0x081f1140  mov r5, r0
 *   0x081f1142  bl #0x81effd4
 *   0x081f1146  cmp r0, #4
 *   0x081f1148  bne #0x81f11da
 *   0x081f114a  bl #0x81f00a0
 *   0x081f114e  bl #0x81eff34
 *   0x081f1152  mov r4, r0
 *   0x081f1154  cbz r0, #0x81f116c
 *   0x081f1156  cmp r5, #1
 *   0x081f1158  ite eq
 *   0x081f115a  movw r1, #0x7530
 *   0x081f115e  movw r1, #0x9858
 *   0x081f1162  bl #0x81f4d3c
 *   0x081f1166  mov r0, r4
 *   0x081f1168  bl #0x81f4cfc
 *   0x081f116c  cbz r6, #0x81f1172
 *   0x081f116e  ldrb r3, [r6]
 *   0x081f1170  cbz r3, #0x81f1180
 *   0x081f1172  ldr r1, [pc, #0xbc]
 *   0x081f1174  ldr r0, [pc, #0x94]
 *   0x081f1176  mov r3, r5
 *   0x081f1178  movs r2, #1
 *   0x081f117a  bl #0x8309260
 *   0x081f117e  strb r5, [r7, #0x11]
 *   0x081f1180  cmp r5, #1
 *   0x081f1182  bne.w #0x81f0ff0
 *   0x081f1186  bl #0x81efecc
 *   0x081f118a  mov r4, r0
 *   0x081f118c  strb.w r0, [sp, #0x1f]
 *   0x081f1190  cbnz r0, #0x81f11ae
 *   0x081f1192  mov r3, r0
 *   0x081f1194  ldr r2, [pc, #0x9c]
 *   0x081f1196  movw r1, #0x6d60
 *   0x081f119a  add.w r0, sp, #0x1f
 *   0x081f119e  bl #0x81f4c8c
 *   0x081f11a2  cbnz r0, #0x81f11c2
 *   0x081f11a4  ldrb.w r0, [sp, #0x1f]
 *   0x081f11a8  bl #0x81efeec
 *   0x081f11ac  b #0x81f0ff0
 *   0x081f11ae  ldr r1, [pc, #0x88]
 *   0x081f11b0  ldr r0, [pc, #0x58]
 *   0x081f11b2  movs r2, #0
 *   0x081f11b4  bl #0x830a300
 *   0x081f11b8  ldrb.w r0, [sp, #0x1f]
 *   0x081f11bc  bl #0x81f4cfc
 *   0x081f11c0  b #0x81f0ff0
 *   0x081f11c2  ldr r1, [pc, #0x78]
 *   0x081f11c4  ldr r0, [pc, #0x44]
 *   0x081f11c6  mov r2, r4
 *   0x081f11c8  bl #0x830a300
 *   0x081f11cc  mov r1, r5
 *   0x081f11ce  movs r0, #2
 *   0x081f11d0  bl #0x81f0d24
 *   0x081f11d4  add sp, #0x24
 *   0x081f11d6  pop.w {r4, r5, r6, r7, r8, sb, pc}
 *   0x081f11da  cbz r6, #0x81f11e0
 *   0x081f11dc  ldrb r4, [r6]
 *   0x081f11de  cbz r4, #0x81f11f4
 *   0x081f11e0  cmp r5, #1
 *   0x081f11e2  bne #0x81f11e8
 *   0x081f11e4  movs r1, #0xf4
 *   0x081f11e6  b #0x81f1054
 *   0x081f11e8  cmp r5, #2
 *   0x081f11ea  bne.w #0x81f0ff0
 *   0x081f11ee  movs r1, #0xf4
 *   0x081f11f0  movs r0, #3
 *   0x081f11f2  b #0x81f1056
 *   0x081f11f4  ldr r1, [pc, #0x48]
 *   0x081f11f6  ldr r0, [pc, #0x14]
 *   0x081f11f8  mov r2, r4
 *   0x081f11fa  bl #0x830a300
 *   0x081f11fe  b #0x81f0ff0
 *   0x081f1200  movs r0, #3
 *   0x081f1202  b #0x81f11d4
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081efecc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081efeec(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081eff34(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081effd4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081f00a0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081f0142(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081f0158(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081f0d24(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081f0f8a(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081f4c8c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081f4cfc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081f4d3c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081f4d60(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081f723c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081f75c4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081f75dc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fa5c8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fa67c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309e10(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0830a300(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_081f0f90(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L081f0f90;
L081f0f90:
    *(uint32_t *)(_frame + 996) = r4;
    *(uint32_t *)(_frame + 1000) = r5;
    *(uint32_t *)(_frame + 1004) = r6;
    *(uint32_t *)(_frame + 1008) = r7;
    *(uint32_t *)(_frame + 1012) = r8;
    *(uint32_t *)(_frame + 1016) = r9;
    *(uint32_t *)(_frame + 1020) = lr_;
    r9 = r3;
    r3 = 0x14230E48u;
    r7 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    r4 = r1;
    r6 = r2;
    r8 = r0;
    r0 = ext_081f0158(r0, r1, r2, r3);
    *(volatile uint32_t *)((_frame + 964)) = r6;
    *(volatile uint32_t *)((uint8_t *)((_frame + 964)) + 4) = r9;
    r5 = r0;
    r1 = 0x0602287Fu;
    r0 = 0x083393DCu;
    *(volatile uint32_t *)((_frame + 960)) = (uint32_t)r4;
    r3 = r8;
    r2 = 0x00000004u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r7) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000000u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081f1200;
L081f0fc0:
    r3 = 0x14230E4Cu;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    { int64_t _d = (int64_t)(r3) - (r8);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r8)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081f1200;
L081f0fca:
    { int64_t _d = (int64_t)(r4) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000001u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    { int64_t _d = (int64_t)(r3) - (0x00000013u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000013u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L081f0ff0;
L081f0fd0:
    switch (r3) {
    case 0: goto L081f105c;
    case 1: goto L081f105c;
    case 2: goto L081f105c;
    case 3: goto L081f105c;
    case 4: goto L081f105c;
    case 5: goto L081f0ff0;
    case 6: goto L081f0ff0;
    case 7: goto L081f105c;
    case 8: goto L081f0fe8;
    case 9: goto L081f0fe8;
    case 10: goto L081f0fe8;
    case 11: goto L081f0fe8;
    case 12: goto L081f0fe8;
    case 13: goto L081f0ff0;
    case 14: goto L081f0ff0;
    case 15: goto L081f0fe8;
    case 16: goto L081f0ff0;
    case 17: goto L081f109e;
    case 18: goto L081f10ba;
    case 19: goto L081f1130;
    default: return r0; }
L081f0fe8:
    r0 = ext_081f0f8a(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000001u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081f0ff4;
L081f0ff0:
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L081f11d4;
L081f0ff4:
    r0 = ext_081effd4(r0, r1, r2, r3);
    r6 = r0;
    r0 = ext_081f0142(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081f0ff0;
L081f1002:
    { int64_t _d = (int64_t)(r5) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000001u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081f101e;
L081f1006:
    { int64_t _d = (int64_t)(r4) - (0x0000000Du);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x0000000Du)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
L081f1008:
    if (!fZ) goto L081f0ff0;
L081f100a:
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { int64_t _d = (int64_t)(r6) - (0x00000005u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000005u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 11)) = (uint8_t)r4;
    r2 = r4;
    if (!fZ) goto L081f104a;
L081f1014:
    r1 = 0x060228CAu;
    r0 = 0x083393DCu;
    r0 = ext_08309260(r0, r1, r2, r3);
    goto L081f0ff0;
L081f101e:
    { int64_t _d = (int64_t)(r5) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000002u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081f1026;
L081f1022:
    { int64_t _d = (int64_t)(r4) - (0x0000000Au);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x0000000Au)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L081f1008;
L081f1026:
    { int64_t _d = (int64_t)(r5) - (0x00000007u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000007u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081f102e;
L081f102a:
    { int64_t _d = (int64_t)(r4) - (0x00000010u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000010u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L081f1008;
L081f102e:
    { int64_t _d = (int64_t)(r5) - (0x00000008u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000008u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081f1036;
L081f1032:
    { int64_t _d = (int64_t)(r4) - (0x00000009u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000009u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L081f1008;
L081f1036:
    { int64_t _d = (int64_t)(r5) - (0x00000009u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000009u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081f1032;
L081f103a:
    { int64_t _d = (int64_t)(r5) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000003u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081f1042;
L081f103e:
    { int64_t _d = (int64_t)(r4) - (0x0000000Bu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x0000000Bu)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L081f1008;
L081f1042:
    { int64_t _d = (int64_t)(r5) - (0x00000004u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000004u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081f0ff0;
L081f1046:
    { int64_t _d = (int64_t)(r4) - (0x0000000Cu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x0000000Cu)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L081f1008;
L081f104a:
    r1 = 0x06022904u;
    r0 = 0x083393DCu;
    r0 = ext_08309260(r0, r1, r2, r3);
    r1 = 0x000000F0u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L081f1054:
    r0 = 0x00000002u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L081f1056:
    r0 = ext_081f0d24(r0, r1, r2, r3);
    goto L081f0ff0;
L081f105c:
    r0 = ext_081f0142(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081f0ff0;
L081f1064:
    { int64_t _d = (int64_t)(r5) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000001u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081f1072;
L081f1068:
    { int64_t _d = (int64_t)(r4) - (0x00000005u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000005u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
L081f106a:
    if (!fZ) goto L081f0ff0;
L081f106c:
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 11)) = (uint8_t)r3;
    goto L081f0ff0;
L081f1072:
    { int64_t _d = (int64_t)(r5) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000002u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081f107a;
L081f1076:
    { int64_t _d = (int64_t)(r4) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000002u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L081f106a;
L081f107a:
    { int64_t _d = (int64_t)(r5) - (0x00000007u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000007u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081f1082;
L081f107e:
    { int64_t _d = (int64_t)(r4) - (0x00000008u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000008u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L081f106a;
L081f1082:
    { int64_t _d = (int64_t)(r5) - (0x00000008u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000008u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081f108a;
L081f1086:
    { int64_t _d = (int64_t)(r4) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000001u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L081f106a;
L081f108a:
    { int64_t _d = (int64_t)(r5) - (0x00000009u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000009u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081f1086;
L081f108e:
    { int64_t _d = (int64_t)(r5) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000003u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081f1096;
L081f1092:
    { int64_t _d = (int64_t)(r4) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000003u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L081f106a;
L081f1096:
    { int64_t _d = (int64_t)(r5) - (0x00000004u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000004u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081f0ff0;
L081f109a:
    { int64_t _d = (int64_t)(r4) - (0x00000004u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000004u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L081f106a;
L081f109e:
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081f75c4(r0, r1, r2, r3);
    *(volatile uint32_t *)((_frame + 980)) = (uint32_t)r0;
    r0 = ext_081fa5c8(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)((_frame + 980));
    *(volatile uint32_t *)((_frame + 960)) = (uint32_t)r0;
    r1 = 0x06022942u;
    r0 = 0x083393DCu;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    goto L081f0ff0;
L081f10ba:
    r0 = ext_081effd4(r0, r1, r2, r3);
    r1 = 0x06022970u;
    *(volatile uint32_t *)((_frame + 960)) = r0;
    *(volatile uint32_t *)((uint8_t *)((_frame + 960)) + 4) = r5;
    r3 = r7;
    r2 = 0x00000003u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = r0;
    r0 = 0x083393DCu;
    r0 = ext_08309260(r0, r1, r2, r3);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081f723c(r0, r1, r2, r3);
    r0 = ext_081f0142(r0, r1, r2, r3);
    if (r0 == 0) goto L081f10f8;
L081f10de:
    { int64_t _d = (int64_t)(r4) - (0x00000004u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000004u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081f1112;
L081f10e2:
    r0 = ext_081f75dc(r0, r1, r2, r3);
    if (r0 == 0) goto L081f1100;
L081f10e8:
    r0 = ext_081efecc(r0, r1, r2, r3);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081f4d60(r0, r1, r2, r3);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081efeec(r0, r1, r2, r3);
L081f10f8:
    r0 = 0x00000007u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fa67c(r0, r1, r2, r3);
    goto L081f0ff0;
L081f1100:
    r1 = 0x060229B1u;
    r0 = 0x083393DCu;
    r3 = r4;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0830a300(r0, r1, r2, r3);
    r0 = ext_081f00a0(r0, r1, r2, r3);
    goto L081f10f8;
L081f1112:
    { int64_t _d = (int64_t)(r4) - (0x00000005u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000005u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081f1122;
L081f1116:
    r1 = 0x060229F6u;
    r0 = 0x083393DCu;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309e10(r0, r1, r2, r3);
    goto L081f10f8;
L081f1122:
    r1 = 0x06022A2Fu;
    r0 = 0x083393DCu;
    r3 = r4;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0830a300(r0, r1, r2, r3);
    goto L081f10f8;
L081f1130:
    r0 = ext_081f0142(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081f0ff0;
L081f113a:
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081f75c4(r0, r1, r2, r3);
    r5 = r0;
    r0 = ext_081effd4(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000004u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000004u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081f11da;
L081f114a:
    r0 = ext_081f00a0(r0, r1, r2, r3);
    r0 = ext_081eff34(r0, r1, r2, r3);
    r4 = r0;
    if (r0 == 0) goto L081f116c;
L081f1156:
    { int64_t _d = (int64_t)(r5) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000001u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r1 = 0x7530u;
    }
    if (!fZ) {
        r1 = 0x9858u;
    }
    r0 = ext_081f4d3c(r0, r1, r2, r3);
    r0 = r4;
    r0 = ext_081f4cfc(r0, r1, r2, r3);
L081f116c:
    if (r6 == 0) goto L081f1172;
L081f116e:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6));
    if (r3 == 0) goto L081f1180;
L081f1172:
    r1 = 0x06022A74u;
    r0 = 0x083393DCu;
    r3 = r5;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 17)) = (uint8_t)r5;
L081f1180:
    { int64_t _d = (int64_t)(r5) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000001u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081f0ff0;
L081f1186:
    r0 = ext_081efecc(r0, r1, r2, r3);
    r4 = r0;
    *(volatile uint8_t *)((_frame + 991)) = (uint8_t)r0;
    if (r0 != 0) goto L081f11ae;
L081f1192:
    r3 = r0;
    r2 = 0x081F0DB9u;
    r1 = 0x6D60u;
    r0 = (uint32_t)(uintptr_t)(_frame + 960) + 0x0000001Fu;
    r0 = ext_081f4c8c(r0, r1, r2, r3);
    if (r0 != 0) goto L081f11c2;
L081f11a4:
    r0 = *(volatile uint8_t *)((_frame + 991));
    r0 = ext_081efeec(r0, r1, r2, r3);
    goto L081f0ff0;
L081f11ae:
    r1 = 0x06022AC6u;
    r0 = 0x083393DCu;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0830a300(r0, r1, r2, r3);
    r0 = *(volatile uint8_t *)((_frame + 991));
    r0 = ext_081f4cfc(r0, r1, r2, r3);
    goto L081f0ff0;
L081f11c2:
    r1 = 0x06022B09u;
    r0 = 0x083393DCu;
    r2 = r4;
    r0 = ext_0830a300(r0, r1, r2, r3);
    r1 = r5;
    r0 = 0x00000002u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081f0d24(r0, r1, r2, r3);
L081f11d4:
    r4 = *(uint32_t *)(_frame + 996);
    r5 = *(uint32_t *)(_frame + 1000);
    r6 = *(uint32_t *)(_frame + 1004);
    r7 = *(uint32_t *)(_frame + 1008);
    r8 = *(uint32_t *)(_frame + 1012);
    r9 = *(uint32_t *)(_frame + 1016);
    return r0;
L081f11da:
    if (r6 == 0) goto L081f11e0;
L081f11dc:
    r4 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6));
    if (r4 == 0) goto L081f11f4;
L081f11e0:
    { int64_t _d = (int64_t)(r5) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000001u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081f11e8;
L081f11e4:
    r1 = 0x000000F4u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L081f1054;
L081f11e8:
    { int64_t _d = (int64_t)(r5) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000002u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081f0ff0;
L081f11ee:
    r1 = 0x000000F4u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000003u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L081f1056;
L081f11f4:
    r1 = 0x06022B4Cu;
    r0 = 0x083393DCu;
    r2 = r4;
    r0 = ext_0830a300(r0, r1, r2, r3);
    goto L081f0ff0;
L081f1200:
    r0 = 0x00000003u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L081f11d4;
    return r0;
}

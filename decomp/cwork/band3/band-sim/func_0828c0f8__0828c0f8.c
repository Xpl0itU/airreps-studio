/*
 * func_0828c0f8 — S865 CM4 image, flash 0x0828C0F8, 324 bytes.
 * GENERATED candidate (tools/gen_band.py, sim backend:
 * register-file simulation) from the original:
 *   0x0828c0f8  push {r4, r5, r6, r7, lr}
 *   0x0828c0fa  mov r6, r0
 *   0x0828c0fc  sub sp, #0x2c
 *   0x0828c0fe  mov r5, r2
 *   0x0828c100  mov r7, r1
 *   0x0828c102  cbnz r1, #0x828c112
 *   0x0828c104  ldr r2, [pc, #0x134]
 *   0x0828c106  movs r3, #0x78
 *   0x0828c108  add.w r1, r2, #0x52
 *   0x0828c10c  mov r0, r7
 *   0x0828c10e  bl #0x81fc7fc
 *   0x0828c112  ldr r1, [pc, #0x12c]
 *   0x0828c114  ldr r0, [pc, #0x12c]
 *   0x0828c116  mov r3, r6
 *   0x0828c118  movs r2, #1
 *   0x0828c11a  bl #0x81fc2e4
 *   0x0828c11e  cmp r6, #0x40
 *   0x0828c120  bne #0x828c15c
 *   0x0828c122  ldr r1, [pc, #0x124]
 *   0x0828c124  mov r0, r7
 *   0x0828c126  bl #0x8285900
 *   0x0828c12a  mov r4, r0
 *   0x0828c12c  cbnz r0, #0x828c13a
 *   0x0828c12e  ldr r2, [pc, #0x11c]
 *   0x0828c130  movs r3, #0x7c
 *   0x0828c132  add.w r1, r2, #0x52
 *   0x0828c136  bl #0x81fc7fc
 *   0x0828c13a  ldr r1, [pc, #0x114]
 *   0x0828c13c  ldr r0, [pc, #0x104]
 *   0x0828c13e  mov r3, r4
 *   0x0828c140  movs r2, #1
 *   0x0828c142  bl #0x81fc2e4
 *   0x0828c146  movs r3, #0
 *   0x0828c148  strb.w r3, [r4, #0x58]
 *   0x0828c14c  str r4, [sp, #0x18]
 *   0x0828c14e  add r1, sp, #0x18
 *   0x0828c150  movs r0, #0x40
 *   0x0828c152  bl #0x8287984
 *   0x0828c156  mov r0, r4
 *   0x0828c158  add sp, #0x2c
 *   0x0828c15a  pop {r4, r5, r6, r7, pc}
 *   0x0828c15c  cmp r6, #0x10
 *   0x0828c15e  beq #0x828c164
 *   0x0828c160  cmp r6, #0x20
 *   0x0828c162  bne #0x828c21e
 *   0x0828c164  bl #0x828bc80
 *   0x0828c168  mov r4, r0
 *   0x0828c16a  cmp r0, #0
 *   0x0828c16c  beq #0x828c212
 *   0x0828c16e  cbnz r5, #0x828c17e
 *   0x0828c170  ldr r2, [pc, #0xe0]
 *   0x0828c172  movs r3, #0x87
 *   0x0828c174  add.w r1, r2, #0x52
 *   0x0828c178  mov r0, r5
 *   0x0828c17a  bl #0x81fc7fc
 *   0x0828c17e  ldrh.w r3, [r5, #7]
 *   0x0828c182  strh.w r3, [r4, #0x54]
 *   0x0828c186  ldrb r3, [r5, #0xc]
 *   0x0828c188  strb.w r3, [r4, #0x59]
 *   0x0828c18c  ldrh.w r3, [r5, #9]
 *   0x0828c190  strh.w r3, [r4, #0x56]
 *   0x0828c194  ldrb r3, [r5, #0xd]
 *   0x0828c196  strb.w r3, [r4, #0x5a]
 *   0x0828c19a  ldrb r3, [r5, #0xb]
 *   0x0828c19c  strb.w r3, [r4, #0x58]
 *   0x0828c1a0  movs r2, #9
 *   0x0828c1a2  add.w r1, r5, #0xe
 *   0x0828c1a6  add.w r0, r4, #0x5b
 *   0x0828c1aa  bl #0x8283798
 *   0x0828c1ae  ldrb r2, [r5, #0x17]
 *   0x0828c1b0  ldrh.w r3, [r4, #0x54]
 *   0x0828c1b4  strb.w r2, [r4, #0x64]
 *   0x0828c1b8  str r2, [sp, #0x10]
 *   0x0828c1ba  ldrb.w r2, [r4, #0x58]
 *   0x0828c1be  str r2, [sp, #0xc]
 *   0x0828c1c0  ldrb.w r2, [r4, #0x5a]
 *   0x0828c1c4  str r2, [sp, #8]
 *   0x0828c1c6  ldrh.w r2, [r4, #0x56]
 *   0x0828c1ca  str r2, [sp, #4]
 *   0x0828c1cc  ldrb.w r2, [r4, #0x59]
 *   0x0828c1d0  ldr r1, [pc, #0x84]
 *   0x0828c1d2  ldr r0, [pc, #0x70]
 *   0x0828c1d4  str r2, [sp]
 *   0x0828c1d6  movs r2, #6
 *   0x0828c1d8  bl #0x81fc2e4
 *   0x0828c1dc  add.w r0, r4, #0x46
 *   0x0828c1e0  bl #0x81fd824
 *   0x0828c1e4  mov r0, r7
 *   0x0828c1e6  bl #0x82752d4
 *   0x0828c1ea  bl #0x8276b14
 *   0x0828c1ee  cbz r0, #0x828c1f4
 *   0x0828c1f0  strh.w r0, [r4, #0x50]
 *   0x0828c1f4  ldrh.w r3, [r4, #0x50]
 *   0x0828c1f8  ldr r1, [pc, #0x60]
 *   0x0828c1fa  ldr r0, [pc, #0x48]
 *   0x0828c1fc  movs r2, #1
 *   0x0828c1fe  bl #0x81fc2e4
 *   0x0828c202  ldr r3, [pc, #0x44]
 *   0x0828c204  str r7, [sp, #0x1c]
 *   0x0828c206  str r3, [sp, #0x20]
 *   0x0828c208  str r4, [sp, #0x18]
 *   0x0828c20a  str r5, [sp, #0x24]
 *   0x0828c20c  add r1, sp, #0x18
 *   0x0828c20e  mov r0, r6
 *   0x0828c210  b #0x828c152
 *   0x0828c212  mov r2, r0
 *   0x0828c214  ldr r1, [pc, #0x48]
 *   0x0828c216  ldr r0, [pc, #0x2c]
 *   0x0828c218  bl #0x81fc2e4
 *   0x0828c21c  b #0x828c156
 *   0x0828c21e  ldr r1, [pc, #0x44]
 *   0x0828c220  ldr r0, [pc, #0x20]
 *   0x0828c222  mov r3, r6
 *   0x0828c224  movs r2, #1
 *   0x0828c226  bl #0x81fc2e4
 *   0x0828c22a  ldr r2, [pc, #0x3c]
 *   0x0828c22c  movs r3, #0xa5
 *   0x0828c22e  add.w r1, r2, #0x52
 *   0x0828c232  movs r0, #0
 *   0x0828c234  bl #0x81fc7fc
 *   0x0828c238  movs r4, #0
 *   0x0828c23a  b #0x828c156
 * Proof decides: this file converts nothing until ae2_probe.py
 * records C-byte or C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc2e4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fc7fc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fd824(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082752d4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08276b14(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08283798(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08285900(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08287984(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0828bc80(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_0828c0f8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0828c0f8;
L0828c0f8:
    *(uint32_t *)(_frame + 1004) = r4;
    *(uint32_t *)(_frame + 1008) = r5;
    *(uint32_t *)(_frame + 1012) = r6;
    *(uint32_t *)(_frame + 1016) = r7;
    *(uint32_t *)(_frame + 1020) = lr_;
    r6 = r0;
    r5 = r2;
    r7 = r1;
    if (r1 != 0) goto L0828c112;
L0828c104:
    r2 = 0x060E21B7u;
    r3 = 0x00000078u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r2 + 0x00000052u;
    r0 = r7;
    r0 = ext_081fc7fc(r0, r1, r2, r3);
L0828c112:
    r1 = 0x060303ABu;
    r0 = 0x0832D44Fu;
    r3 = r6;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r6) - (0x00000040u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000040u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0828c15c;
L0828c122:
    r1 = 0x08289FF5u;
    r0 = r7;
    r0 = ext_08285900(r0, r1, r2, r3);
    r4 = r0;
    if (r0 != 0) goto L0828c13a;
L0828c12e:
    r2 = 0x060E2224u;
    r3 = 0x0000007Cu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r2 + 0x00000052u;
    r0 = ext_081fc7fc(r0, r1, r2, r3);
L0828c13a:
    r1 = 0x06030376u;
    r0 = 0x0832D44Fu;
    r3 = r4;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 88)) = (uint8_t)r3;
    *(volatile uint32_t *)((_frame + 984)) = (uint32_t)r4;
    r1 = (uint32_t)(uintptr_t)(_frame + 960) + 0x00000018u;
    r0 = 0x00000040u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0828c152:
    r0 = ext_08287984(r0, r1, r2, r3);
L0828c156:
    r0 = r4;
    r4 = *(uint32_t *)(_frame + 1004);
    r5 = *(uint32_t *)(_frame + 1008);
    r6 = *(uint32_t *)(_frame + 1012);
    r7 = *(uint32_t *)(_frame + 1016);
    return r0;
L0828c15c:
    { int64_t _d = (int64_t)(r6) - (0x00000010u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000010u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0828c164;
L0828c160:
    { int64_t _d = (int64_t)(r6) - (0x00000020u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000020u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0828c21e;
L0828c164:
    r0 = ext_0828bc80(r0, r1, r2, r3);
    r4 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0828c212;
L0828c16e:
    if (r5 != 0) goto L0828c17e;
L0828c170:
    r2 = 0x060E229Cu;
    r3 = 0x00000087u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r2 + 0x00000052u;
    r0 = r5;
    r0 = ext_081fc7fc(r0, r1, r2, r3);
L0828c17e:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 7));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 84)) = (uint16_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 12));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 89)) = (uint8_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 9));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 86)) = (uint16_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 13));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 90)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 11));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 88)) = (uint8_t)r3;
    r2 = 0x00000009u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r5 + 0x0000000Eu;
    r0 = r4 + 0x0000005Bu;
    r0 = ext_08283798(r0, r1, r2, r3);
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 23));
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 84));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 100)) = (uint8_t)r2;
    *(volatile uint32_t *)((_frame + 976)) = (uint32_t)r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 88));
    *(volatile uint32_t *)((_frame + 972)) = (uint32_t)r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 90));
    *(volatile uint32_t *)((_frame + 968)) = (uint32_t)r2;
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 86));
    *(volatile uint32_t *)((_frame + 964)) = (uint32_t)r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 89));
    r1 = 0x06030300u;
    r0 = 0x0832D44Fu;
    *(volatile uint32_t *)((_frame + 960)) = (uint32_t)r2;
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    r0 = r4 + 0x00000046u;
    r0 = ext_081fd824(r0, r1, r2, r3);
    r0 = r7;
    r0 = ext_082752d4(r0, r1, r2, r3);
    r0 = ext_08276b14(r0, r1, r2, r3);
    if (r0 == 0) goto L0828c1f4;
L0828c1f0:
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 80)) = (uint16_t)r0;
L0828c1f4:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 80));
    r1 = 0x060302CCu;
    r0 = 0x0832D44Fu;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    r3 = 0x08289FF5u;
    *(volatile uint32_t *)((_frame + 988)) = (uint32_t)r7;
    *(volatile uint32_t *)((_frame + 992)) = (uint32_t)r3;
    *(volatile uint32_t *)((_frame + 984)) = (uint32_t)r4;
    *(volatile uint32_t *)((_frame + 996)) = (uint32_t)r5;
    r1 = (uint32_t)(uintptr_t)(_frame + 960) + 0x00000018u;
    r0 = r6;
    goto L0828c152;
L0828c212:
    r2 = r0;
    r1 = 0x0603027Eu;
    r0 = 0x0832D44Fu;
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    goto L0828c156;
L0828c21e:
    r1 = 0x0603024Au;
    r0 = 0x0832D44Fu;
    r3 = r6;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    r2 = 0x060E2303u;
    r3 = 0x000000A5u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r2 + 0x00000052u;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc7fc(r0, r1, r2, r3);
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0828c156;
    return r0;
}

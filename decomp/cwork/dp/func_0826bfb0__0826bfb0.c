/*
 * func_0826bfb0 — S865 CM4 image, flash 0x0826BFB0, 660 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x0826bfb0  push.w {r0, r1, r2, r3, r4, r5, r6, r7, r8, sb, sl, lr}
 *   0x0826bfb4  mov r4, r0
 *   0x0826bfb6  mov sb, r1
 *   0x0826bfb8  mov r8, r2
 *   0x0826bfba  ldr r1, [pc, #0x288]
 *   0x0826bfbc  ldr r0, [pc, #0x288]
 *   0x0826bfbe  movs r2, #0
 *   0x0826bfc0  bl #0x81fc2e4
 *   0x0826bfc4  cbnz r4, #0x826bfd6
 *   0x0826bfc6  ldr r2, [pc, #0x284]
 *   0x0826bfc8  movw r3, #0x4fa
 *   0x0826bfcc  add.w r1, r2, #0x46
 *   0x0826bfd0  mov r0, r4
 *   0x0826bfd2  bl #0x81fc7fc
 *   0x0826bfd6  ldrh r0, [r4]
 *   0x0826bfd8  cbnz r0, #0x826bfe8
 *   0x0826bfda  ldr r2, [pc, #0x274]
 *   0x0826bfdc  movw r3, #0x4fb
 *   0x0826bfe0  add.w r1, r2, #0x46
 *   0x0826bfe4  bl #0x81fc7fc
 *   0x0826bfe8  ldr r3, [pc, #0x268]
 *   0x0826bfea  ldrh r6, [r4]
 *   0x0826bfec  ldr r3, [r3]
 *   0x0826bfee  cmp r3, #3
 *   0x0826bff0  bne #0x826c00e
 *   0x0826bff2  and r2, sb, #0xff000000
 *   0x0826bff6  cmp.w r2, #-0x12000000
 *   0x0826bffa  beq #0x826c01e
 *   0x0826bffc  str r3, [sp]
 *   0x0826bffe  ldr r1, [pc, #0x258]
 *   0x0826c000  ldr r0, [pc, #0x244]
 *   0x0826c002  mov r3, r6
 *   0x0826c004  movs r2, #2
 *   0x0826c006  bl #0x81fc33c
 *   0x0826c00a  ldr r0, [pc, #0x250]
 *   0x0826c00c  b #0x826c098
 *   0x0826c00e  cmp r3, #2
 *   0x0826c010  bne #0x826c01a
 *   0x0826c012  movw r2, #0xc03
 *   0x0826c016  cmp r6, r2
 *   0x0826c018  b #0x826bffa
 *   0x0826c01a  cmp r3, #0
 *   0x0826c01c  beq #0x826bffc
 *   0x0826c01e  ldrb r7, [r4, #2]
 *   0x0826c020  orr sl, r6, #0xc000000
 *   0x0826c024  cmp.w r8, #0
 *   0x0826c028  beq #0x826c0a8
 *   0x0826c02a  mov r0, sl
 *   0x0826c02c  bl #0x8282c98
 *   0x0826c030  cbz r0, #0x826c09e
 *   0x0826c032  ldr r2, [pc, #0x22c]
 *   0x0826c034  movs r3, #0
 *   0x0826c036  cmp r3, #0x16
 *   0x0826c038  beq #0x826c00a
 *   0x0826c03a  ldrh r1, [r2], #2
 *   0x0826c03e  cmp r6, r1
 *   0x0826c040  beq #0x826c046
 *   0x0826c042  adds r3, #1
 *   0x0826c044  b #0x826c036
 *   0x0826c046  ldr r2, [pc, #0x21c]
 *   0x0826c048  mov.w r3, #0x510
 *   0x0826c04c  add.w r1, r7, #0xf
 *   0x0826c050  movs r0, #0
 *   0x0826c052  bl #0x82822e4
 *   0x0826c056  mov r5, r0
 *   0x0826c058  cmp r0, #0
 *   0x0826c05a  beq.w #0x826c234
 *   0x0826c05e  ldrh r3, [r4]
 *   0x0826c060  ldr r1, [pc, #0x204]
 *   0x0826c062  ldr r0, [pc, #0x1e4]
 *   0x0826c064  movs r2, #1
 *   0x0826c066  bl #0x81fc2e4
 *   0x0826c06a  movs r2, #3
 *   0x0826c06c  mov r1, r4
 *   0x0826c06e  str.w sb, [r5, #4]
 *   0x0826c072  str.w r8, [r5, #8]
 *   0x0826c076  add.w r0, r5, #0xc
 *   0x0826c07a  bl #0x8283798
 *   0x0826c07e  ldr.w r1, [r4, #3]
 *   0x0826c082  mov r2, r7
 *   0x0826c084  add.w r0, r5, #0xf
 *   0x0826c088  bl #0x8283798
 *   0x0826c08c  ldr r0, [pc, #0x1dc]
 *   0x0826c08e  movs r2, #1
 *   0x0826c090  mov r1, r5
 *   0x0826c092  bl #0x8281ea4
 *   0x0826c096  ldr r0, [pc, #0x1d8]
 *   0x0826c098  add sp, #0x10
 *   0x0826c09a  pop.w {r4, r5, r6, r7, r8, sb, sl, pc}
 *   0x0826c09e  bl #0x8282a20
 *   0x0826c0a2  cmp r0, #0
 *   0x0826c0a4  beq.w #0x826c234
 *   0x0826c0a8  adds r1, r7, #4
 *   0x0826c0aa  movs r0, #0
 *   0x0826c0ac  bl #0x8281af0
 *   0x0826c0b0  mov r5, r0
 *   0x0826c0b2  cmp r0, #0
 *   0x0826c0b4  beq.w #0x826c234
 *   0x0826c0b8  movs r3, #1
 *   0x0826c0ba  strb r3, [r0], #1
 *   0x0826c0be  movs r2, #3
 *   0x0826c0c0  mov r1, r4
 *   0x0826c0c2  bl #0x8283798
 *   0x0826c0c6  mov r2, r7
 *   0x0826c0c8  ldr.w r1, [r4, #3]
 *   0x0826c0cc  adds r0, r5, #4
 *   0x0826c0ce  bl #0x8283798
 *   0x0826c0d2  bl #0x8296644
 *   0x0826c0d6  sub.w r7, r5, #0x13
 *   0x0826c0da  cbz r0, #0x826c0f4
 *   0x0826c0dc  mov r1, r5
 *   0x0826c0de  mov r0, r6
 *   0x0826c0e0  bl #0x826de28
 *   0x0826c0e4  cbnz r0, #0x826c0fc
 *   0x0826c0e6  ldr r2, [pc, #0x17c]
 *   0x0826c0e8  movw r3, #0x534
 *   0x0826c0ec  mov r1, r7
 *   0x0826c0ee  bl #0x82824b0
 *   0x0826c0f2  b #0x826c00a
 *   0x0826c0f4  bl #0x8296634
 *   0x0826c0f8  cmp r0, #0
 *   0x0826c0fa  bne #0x826c0dc
 *   0x0826c0fc  cmp.w r8, #0
 *   0x0826c100  beq #0x826c138
 *   0x0826c102  mov r3, r8
 *   0x0826c104  mov.w r2, #0x1f40
 *   0x0826c108  mov r1, sb
 *   0x0826c10a  mov r0, sl
 *   0x0826c10c  bl #0x8282cb4
 *   0x0826c110  ldr r3, [pc, #0x160]
 *   0x0826c112  cmp r0, r3
 *   0x0826c114  bne #0x826c126
 *   0x0826c116  ldr r2, [pc, #0x160]
 *   0x0826c118  movw r3, #0x53c
 *   0x0826c11c  add.w r1, r2, #0x46
 *   0x0826c120  movs r0, #0
 *   0x0826c122  bl #0x81fc7fc
 *   0x0826c126  mov r1, r5
 *   0x0826c128  mov r0, r6
 *   0x0826c12a  bl #0x826de28
 *   0x0826c12e  cbz r0, #0x826c138
 *   0x0826c130  movs r1, #1
 *   0x0826c132  mov r0, sl
 *   0x0826c134  bl #0x8282d90
 *   0x0826c138  bl #0x8297288
 *   0x0826c13c  cmp r0, #0
 *   0x0826c13e  beq #0x826c1e2
 *   0x0826c140  ldrh r2, [r4]
 *   0x0826c142  movw r3, #0xc3f
 *   0x0826c146  cmp r2, r3
 *   0x0826c148  bne #0x826c1c4
 *   0x0826c14a  ldr.w r8, [pc, #0x138]
 *   0x0826c14e  ldrh.w r3, [r8]
 *   0x0826c152  adds r3, #1
 *   0x0826c154  uxth r3, r3
 *   0x0826c156  cmp r3, #0x64
 *   0x0826c158  strh.w r3, [r8]
 *   0x0826c15c  bne #0x826c170
 *   0x0826c15e  ldrb r2, [r5, #3]
 *   0x0826c160  mov r1, r5
 *   0x0826c162  adds r2, #4
 *   0x0826c164  movs r0, #0
 *   0x0826c166  bl #0x81fc368
 *   0x0826c16a  movs r3, #0
 *   0x0826c16c  strh.w r3, [r8]
 *   0x0826c170  mov r0, r6
 *   0x0826c172  bl #0x8281a4c
 *   0x0826c176  cbz r0, #0x826c1d2
 *   0x0826c178  ldrh r0, [r4]
 *   0x0826c17a  bl #0x82819e8
 *   0x0826c17e  cbz r0, #0x826c1d2
 *   0x0826c180  movw r3, #0x406
 *   0x0826c184  cmp r6, r3
 *   0x0826c186  add.w r0, r0, #4
 *   0x0826c18a  bne #0x826c19a
 *   0x0826c18c  ldr.w r3, [r4, #3]
 *   0x0826c190  ldrb r2, [r3, #2]
 *   0x0826c192  cmp r2, #0xf4
 *   0x0826c194  itt eq
 *   0x0826c196  movs r2, #0x13
 *   0x0826c198  strb r2, [r3, #2]
 *   0x0826c19a  str r0, [sp, #0xc]
 *   0x0826c19c  bl #0x829688c
 *   0x0826c1a0  ldr r0, [sp, #0xc]
 *   0x0826c1a2  movs r2, #1
 *   0x0826c1a4  mov r1, r7
 *   0x0826c1a6  bl #0x8281ea4
 *   0x0826c1aa  bl #0x82968cc
 *   0x0826c1ae  bl #0x8297288
 *   0x0826c1b2  cmp r0, #0
 *   0x0826c1b4  beq #0x826c22e
 *   0x0826c1b6  bl #0x826bba8
 *   0x0826c1ba  cbz r0, #0x826c222
 *   0x0826c1bc  bl #0x826bad0
 *   0x0826c1c0  movs r0, #0
 *   0x0826c1c2  b #0x826c098
 *   0x0826c1c4  ldrb r2, [r5, #3]
 *   0x0826c1c6  mov r1, r5
 *   0x0826c1c8  adds r2, #4
 *   0x0826c1ca  movs r0, #0
 *   0x0826c1cc  bl #0x81fc368
 *   0x0826c1d0  b #0x826c170
 *   0x0826c1d2  bl #0x829688c
 *   0x0826c1d6  ldr r3, [pc, #0xa4]
 *   0x0826c1d8  ldr r0, [r3]
 *   0x0826c1da  movs r2, #1
 *   0x0826c1dc  mov r1, r7
 *   0x0826c1de  adds r0, #4
 *   0x0826c1e0  b #0x826c1a6
 *   0x0826c1e2  mov r0, r6
 *   0x0826c1e4  bl #0x8281a4c
 *   0x0826c1e8  cbz r0, #0x826c216
 *   0x0826c1ea  ldrh r0, [r4]
 *   0x0826c1ec  bl #0x82819e8
 *   0x0826c1f0  cbz r0, #0x826c216
 *   0x0826c1f2  movw r3, #0x406
 *   0x0826c1f6  cmp r6, r3
 *   0x0826c1f8  add.w r0, r0, #4
 *   0x0826c1fc  bne #0x826c20c
 *   0x0826c1fe  ldr.w r3, [r4, #3]
 *   0x0826c202  ldrb r2, [r3, #2]
 *   0x0826c204  cmp r2, #0xf4
 *   0x0826c206  itt eq
 *   0x0826c208  movs r2, #0x13
 *   0x0826c20a  strb r2, [r3, #2]
 *   0x0826c20c  movs r2, #1
 *   0x0826c20e  mov r1, r7
 *   0x0826c210  bl #0x8281ea4
 *   0x0826c214  b #0x826c1ae
 *   0x0826c216  ldr r3, [pc, #0x64]
 *   0x0826c218  ldr r0, [r3]
 *   0x0826c21a  movs r2, #1
 *   0x0826c21c  mov r1, r7
 *   0x0826c21e  adds r0, #4
 *   0x0826c220  b #0x826c210
 *   0x0826c222  ldr r3, [pc, #0x58]
 *   0x0826c224  movs r0, #2
 *   0x0826c226  ldr r1, [r3]
 *   0x0826c228  bl #0x8296a50
 *   0x0826c22c  b #0x826c1c0
 *   0x0826c22e  bl #0x8283370
 *   0x0826c232  b #0x826c1c0
 *   0x0826c234  ldr r0, [pc, #0x10]
 *   0x0826c236  ldr r1, [pc, #0x48]
 *   0x0826c238  mov r3, r6
 *   0x0826c23a  movs r2, #1
 *   0x0826c23c  bl #0x81fc310
 *   0x0826c240  ldr r0, [pc, #0x30]
 *   0x0826c242  b #0x826c098
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc2e4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fc310(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fc33c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fc368(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fc7fc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0826bad0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0826bba8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0826de28(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082819e8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08281a4c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08281af0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08281ea4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082822e4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082824b0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08282a20(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08282c98(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08282cb4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08282d90(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08283370(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08283798(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08296634(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08296644(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0829688c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082968cc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08296a50(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08297288(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_0826bfb0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0826bfb0;
L0826bfb0:
    *(uint32_t *)(_frame + 976) = r0;
    *(uint32_t *)(_frame + 980) = r1;
    *(uint32_t *)(_frame + 984) = r2;
    *(uint32_t *)(_frame + 988) = r3;
    *(uint32_t *)(_frame + 992) = r4;
    *(uint32_t *)(_frame + 996) = r5;
    *(uint32_t *)(_frame + 1000) = r6;
    *(uint32_t *)(_frame + 1004) = r7;
    *(uint32_t *)(_frame + 1008) = r8;
    *(uint32_t *)(_frame + 1012) = r9;
    *(uint32_t *)(_frame + 1016) = r10;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = r0;
    r9 = r1;
    r8 = r2;
    r1 = 0x060427FBu;
    r0 = 0x0830F7B1u;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    if (r4 != 0) goto L0826bfd6;
L0826bfc6:
    r2 = 0x060D404Eu;
    r3 = 0x04FAu;
    r1 = r2 + 0x00000046u;
    r0 = r4;
    r0 = ext_081fc7fc(r0, r1, r2, r3);
L0826bfd6:
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4));
    if (r0 != 0) goto L0826bfe8;
L0826bfda:
    r2 = 0x060D4098u;
    r3 = 0x04FBu;
    r1 = r2 + 0x00000046u;
    r0 = ext_081fc7fc(r0, r1, r2, r3);
L0826bfe8:
    r3 = 0x1424142Cu;
    r6 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    { int64_t _d = (int64_t)(r3) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000003u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0826c00e;
L0826bff2:
    r2 = (r9 & 0xFF000000u);
    { int64_t _d = (int64_t)(r2) - (0xEE000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0xEE000000u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0826bffa:
    if (fZ) goto L0826c01e;
L0826bffc:
    *(volatile uint32_t *)((_frame + 976)) = (uint32_t)r3;
    r1 = 0x060427B6u;
    r0 = 0x0830F7B1u;
    r3 = r6;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc33c(r0, r1, r2, r3);
L0826c00a:
    r0 = 0x03FFFFF1u;
    goto L0826c098;
L0826c00e:
    { int64_t _d = (int64_t)(r3) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000002u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0826c01a;
L0826c012:
    r2 = 0x0C03u;
    { int64_t _d = (int64_t)(r6) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (r2)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0826bffa;
L0826c01a:
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0826bffc;
L0826c01e:
    r7 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 2));
    r10 = (r6 | 0x0C000000u);
    { int64_t _d = (int64_t)(r8) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (0x00000000u)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0826c0a8;
L0826c02a:
    r0 = r10;
    r0 = ext_08282c98(r0, r1, r2, r3);
    if (r0 == 0) goto L0826c09e;
L0826c032:
    r2 = 0x0832C008u;
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0826c036:
    { int64_t _d = (int64_t)(r3) - (0x00000016u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000016u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0826c00a;
L0826c03a:
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2));
    r2 += 2;
    { int64_t _d = (int64_t)(r6) - (r1);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (r1)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0826c046;
L0826c042:
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    goto L0826c036;
L0826c046:
    r2 = 0x0832BD71u;
    r3 = 0x00000510u;
    r1 = r7 + 0x0000000Fu;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082822e4(r0, r1, r2, r3);
    r5 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0826c234;
L0826c05e:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4));
    r1 = 0x06040E2Eu;
    r0 = 0x0830F7B1u;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    r2 = 0x00000003u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r4;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 4)) = (uint32_t)r9;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 8)) = (uint32_t)r8;
    r0 = r5 + 0x0000000Cu;
    r0 = ext_08283798(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 3));
    r2 = r7;
    r0 = r5 + 0x0000000Fu;
    r0 = ext_08283798(r0, r1, r2, r3);
    r0 = 0x14241401u;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r5;
    r0 = ext_08281ea4(r0, r1, r2, r3);
    r0 = 0x03FFFFF9u;
L0826c098:
    r4 = *(uint32_t *)(_frame + 992);
    r5 = *(uint32_t *)(_frame + 996);
    r6 = *(uint32_t *)(_frame + 1000);
    r7 = *(uint32_t *)(_frame + 1004);
    r8 = *(uint32_t *)(_frame + 1008);
    r9 = *(uint32_t *)(_frame + 1012);
    r10 = *(uint32_t *)(_frame + 1016);
    return r0;
L0826c09e:
    r0 = ext_08282a20(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0826c234;
L0826c0a8:
    { uint64_t _s = (uint64_t)(r7) + (0x00000004u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r7) ^ _res) & ((0x00000004u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08281af0(r0, r1, r2, r3);
    r5 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0826c234;
L0826c0b8:
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0)) = (uint8_t)r3;
    r0 += 1;
    r2 = 0x00000003u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r4;
    r0 = ext_08283798(r0, r1, r2, r3);
    r2 = r7;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 3));
    { uint64_t _s = (uint64_t)(r5) + (0x00000004u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000004u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r0 = ext_08283798(r0, r1, r2, r3);
    r0 = ext_08296644(r0, r1, r2, r3);
    r7 = r5 - 0x00000013u;
    if (r0 == 0) goto L0826c0f4;
L0826c0dc:
    r1 = r5;
    r0 = r6;
    r0 = ext_0826de28(r0, r1, r2, r3);
    if (r0 != 0) goto L0826c0fc;
L0826c0e6:
    r2 = 0x0832BD71u;
    r3 = 0x0534u;
    r1 = r7;
    r0 = ext_082824b0(r0, r1, r2, r3);
    goto L0826c00a;
L0826c0f4:
    r0 = ext_08296634(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0826c0dc;
L0826c0fc:
    { int64_t _d = (int64_t)(r8) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (0x00000000u)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0826c138;
L0826c102:
    r3 = r8;
    r2 = 0x00001F40u;
    r1 = r9;
    r0 = r10;
    r0 = ext_08282cb4(r0, r1, r2, r3);
    r3 = 0x03FFFFF2u;
    { int64_t _d = (int64_t)(r0) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (r3)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0826c126;
L0826c116:
    r2 = 0x060D40ECu;
    r3 = 0x053Cu;
    r1 = r2 + 0x00000046u;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc7fc(r0, r1, r2, r3);
L0826c126:
    r1 = r5;
    r0 = r6;
    r0 = ext_0826de28(r0, r1, r2, r3);
    if (r0 == 0) goto L0826c138;
L0826c130:
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r10;
    r0 = ext_08282d90(r0, r1, r2, r3);
L0826c138:
    r0 = ext_08297288(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0826c1e2;
L0826c140:
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4));
    r3 = 0x0C3Fu;
    { int64_t _d = (int64_t)(r2) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r3)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0826c1c4;
L0826c14a:
    r8 = 0x142413FCu;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r8));
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r3 = r3 & 0xFFFFu;
    { int64_t _d = (int64_t)(r3) - (0x00000064u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000064u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r8)) = (uint16_t)r3;
    if (!fZ) goto L0826c170;
L0826c15e:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 3));
    r1 = r5;
    { uint64_t _s = (uint64_t)(r2) + (0x00000004u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r2) ^ _res) & ((0x00000004u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc368(r0, r1, r2, r3);
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r8)) = (uint16_t)r3;
L0826c170:
    r0 = r6;
    r0 = ext_08281a4c(r0, r1, r2, r3);
    if (r0 == 0) goto L0826c1d2;
L0826c178:
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4));
    r0 = ext_082819e8(r0, r1, r2, r3);
    if (r0 == 0) goto L0826c1d2;
L0826c180:
    r3 = 0x0406u;
    { int64_t _d = (int64_t)(r6) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (r3)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r0 + 0x00000004u;
    if (!fZ) goto L0826c19a;
L0826c18c:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 3));
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 2));
    { int64_t _d = (int64_t)(r2) - (0x000000F4u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x000000F4u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* itt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r2 = 0x00000013u;
    }
    if (fZ) {
        *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 2)) = (uint8_t)r2;
    }
L0826c19a:
    *(volatile uint32_t *)((_frame + 988)) = (uint32_t)r0;
    r0 = ext_0829688c(r0, r1, r2, r3);
    r0 = *(volatile uint32_t *)((_frame + 988));
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r7;
L0826c1a6:
    r0 = ext_08281ea4(r0, r1, r2, r3);
    r0 = ext_082968cc(r0, r1, r2, r3);
L0826c1ae:
    r0 = ext_08297288(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0826c22e;
L0826c1b6:
    r0 = ext_0826bba8(r0, r1, r2, r3);
    if (r0 == 0) goto L0826c222;
L0826c1bc:
    r0 = ext_0826bad0(r0, r1, r2, r3);
L0826c1c0:
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0826c098;
L0826c1c4:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 3));
    r1 = r5;
    { uint64_t _s = (uint64_t)(r2) + (0x00000004u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r2) ^ _res) & ((0x00000004u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc368(r0, r1, r2, r3);
    goto L0826c170;
L0826c1d2:
    r0 = ext_0829688c(r0, r1, r2, r3);
    r3 = 0x14241898u;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r7;
    { uint64_t _s = (uint64_t)(r0) + (0x00000004u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000004u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    goto L0826c1a6;
L0826c1e2:
    r0 = r6;
    r0 = ext_08281a4c(r0, r1, r2, r3);
    if (r0 == 0) goto L0826c216;
L0826c1ea:
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4));
    r0 = ext_082819e8(r0, r1, r2, r3);
    if (r0 == 0) goto L0826c216;
L0826c1f2:
    r3 = 0x0406u;
    { int64_t _d = (int64_t)(r6) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (r3)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r0 + 0x00000004u;
    if (!fZ) goto L0826c20c;
L0826c1fe:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 3));
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 2));
    { int64_t _d = (int64_t)(r2) - (0x000000F4u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x000000F4u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* itt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r2 = 0x00000013u;
    }
    if (fZ) {
        *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 2)) = (uint8_t)r2;
    }
L0826c20c:
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r7;
L0826c210:
    r0 = ext_08281ea4(r0, r1, r2, r3);
    goto L0826c1ae;
L0826c216:
    r3 = 0x14241898u;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r7;
    { uint64_t _s = (uint64_t)(r0) + (0x00000004u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000004u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    goto L0826c210;
L0826c222:
    r3 = 0x14241898u;
    r0 = 0x00000002u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    r0 = ext_08296a50(r0, r1, r2, r3);
    goto L0826c1c0;
L0826c22e:
    r0 = ext_08283370(r0, r1, r2, r3);
    goto L0826c1c0;
L0826c234:
    r0 = 0x0830F7B1u;
    r1 = 0x0604276Eu;
    r3 = r6;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc310(r0, r1, r2, r3);
    r0 = 0x03FFFFF2u;
    goto L0826c098;
    return r0;
}

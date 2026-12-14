/*
 * func_082ca248 — S865 CM4 image, flash 0x082CA248, 382 bytes.
 * GENERATED candidate (tools/gen_band.py, sim backend:
 * register-file simulation) from the original:
 *   0x082ca248  push {r0, r1, r2, r4, r5, r6, r7, lr}
 *   0x082ca24a  ldr r6, [pc, #0x17c]
 *   0x082ca24c  ldr r5, [r6]
 *   0x082ca24e  mov r4, r0
 *   0x082ca250  mov r1, r0
 *   0x082ca252  ldrb r0, [r5, #4]
 *   0x082ca254  bl #0x82d2d38
 *   0x082ca258  cbz r0, #0x82ca288
 *   0x082ca25a  ldrb r3, [r4]
 *   0x082ca25c  ldr r1, [pc, #0x16c]
 *   0x082ca25e  movs r2, #1
 *   0x082ca260  movs r0, #0
 *   0x082ca262  bl #0x81fd344
 *   0x082ca266  ldrb r3, [r4]
 *   0x082ca268  cmp r3, #4
 *   0x082ca26a  bhi.w #0x82ca3ba
 *   0x082ca26e  tbb [pc, r3]
 *   0x082ca278  ldrb r5, [r5, #5]
 *   0x082ca27a  cmp r5, #1
 *   0x082ca27c  bne #0x82ca2ae
 *   0x082ca27e  movs r0, #9
 *   0x082ca280  bl #0x82cf654
 *   0x082ca284  strb r5, [r4]
 *   0x082ca286  strh r0, [r4, #8]
 *   0x082ca288  movs r0, #1
 *   0x082ca28a  b #0x82ca36e
 *   0x082ca28c  ldrb r0, [r5, #4]
 *   0x082ca28e  ldr r3, [r4, #0xc]
 *   0x082ca290  movs r2, #9
 *   0x082ca292  movs r1, #0
 *   0x082ca294  bl #0x82cf614
 *   0x082ca298  ldrb r1, [r4, #1]
 *   0x082ca29a  ldr r5, [r6]
 *   0x082ca29c  str r1, [sp]
 *   0x082ca29e  mov r0, r4
 *   0x082ca2a0  bl #0x82d2e18
 *   0x082ca2a4  ldr r1, [sp]
 *   0x082ca2a6  mov r2, r0
 *   0x082ca2a8  mov r0, r5
 *   0x082ca2aa  bl #0x82ca1e8
 *   0x082ca2ae  movs r0, #5
 *   0x082ca2b0  bl #0x82cf654
 *   0x082ca2b4  movs r3, #2
 *   0x082ca2b6  strh r0, [r4, #8]
 *   0x082ca2b8  strb r3, [r4]
 *   0x082ca2ba  b #0x82ca288
 *   0x082ca2bc  ldr r3, [r4, #0xc]
 *   0x082ca2be  ldrb r0, [r5, #4]
 *   0x082ca2c0  movs r2, #5
 *   0x082ca2c2  movs r1, #0
 *   0x082ca2c4  bl #0x82cf614
 *   0x082ca2c8  ldr.w r1, [r5, #0x248]
 *   0x082ca2cc  ldrb r2, [r4, #1]
 *   0x082ca2ce  ldr r6, [r6]
 *   0x082ca2d0  str r1, [sp, #4]
 *   0x082ca2d2  mov r0, r4
 *   0x082ca2d4  str r2, [sp]
 *   0x082ca2d6  bl #0x82d2e18
 *   0x082ca2da  ldrd r2, r1, [sp]
 *   0x082ca2de  mov r3, r0
 *   0x082ca2e0  mov r0, r6
 *   0x082ca2e2  bl #0x82ca21c
 *   0x082ca2e6  movs r0, #8
 *   0x082ca2e8  bl #0x829b5d8
 *   0x082ca2ec  mov r5, r0
 *   0x082ca2ee  movs r0, #8
 *   0x082ca2f0  bl #0x82abd62
 *   0x082ca2f4  cmp r5, r0
 *   0x082ca2f6  mov.w r0, #8
 *   0x082ca2fa  bls #0x82ca30a
 *   0x082ca2fc  bl #0x829b5d8
 *   0x082ca300  strh r0, [r4, #8]
 *   0x082ca302  movs r3, #3
 *   0x082ca304  strb r3, [r4]
 *   0x082ca306  movs r0, #0
 *   0x082ca308  b #0x82ca36e
 *   0x082ca30a  bl #0x82abd62
 *   0x082ca30e  b #0x82ca300
 *   0x082ca310  ldr r0, [r6]
 *   0x082ca312  ldrb r1, [r4, #1]
 *   0x082ca314  movs r2, #0x13
 *   0x082ca316  add.w r0, r0, #0x334
 *   0x082ca31a  bl #0x82d2854
 *   0x082ca31e  mov r7, r0
 *   0x082ca320  cbz r0, #0x82ca34a
 *   0x082ca322  ldr r2, [r4, #0xc]
 *   0x082ca324  ldrb r0, [r5, #4]
 *   0x082ca326  movs r1, #1
 *   0x082ca328  bl #0x829b5ce
 *   0x082ca32c  mov r0, r4
 *   0x082ca32e  bl #0x82d2e18
 *   0x082ca332  ldr r1, [r6]
 *   0x082ca334  bl #0x829bd84
 *   0x082ca338  mov r0, r7
 *   0x082ca33a  bl #0x8309150
 *   0x082ca33e  movs r0, #8
 *   0x082ca340  bl #0x82abd62
 *   0x082ca344  movs r3, #4
 *   0x082ca346  strh r0, [r4, #8]
 *   0x082ca348  b #0x82ca304
 *   0x082ca34a  ldr r0, [r6]
 *   0x082ca34c  ldrb r1, [r4, #1]
 *   0x082ca34e  movs r2, #0x13
 *   0x082ca350  add.w r0, r0, #0x334
 *   0x082ca354  bl #0x82d2868
 *   0x082ca358  mov r3, r0
 *   0x082ca35a  cmp r0, #0
 *   0x082ca35c  beq #0x82ca306
 *   0x082ca35e  ldrh r2, [r0]
 *   0x082ca360  add r3, r2
 *   0x082ca362  ldrb r3, [r3, #2]
 *   0x082ca364  strb.w r3, [r5, #0x24f]
 *   0x082ca368  bl #0x8309150
 *   0x082ca36c  movs r0, #2
 *   0x082ca36e  add sp, #0xc
 *   0x082ca370  pop {r4, r5, r6, r7, pc}
 *   0x082ca372  ldr r0, [r6]
 *   0x082ca374  movs r2, #6
 *   0x082ca376  movs r1, #0xf
 *   0x082ca378  add.w r0, r0, #0x334
 *   0x082ca37c  bl #0x82d287c
 *   0x082ca380  mov r4, r0
 *   0x082ca382  cmp r0, #0
 *   0x082ca384  beq #0x82ca306
 *   0x082ca386  ldrh r3, [r0]
 *   0x082ca388  add r3, r0
 *   0x082ca38a  ldrb r3, [r3, #1]
 *   0x082ca38c  cbnz r3, #0x82ca396
 *   0x082ca38e  strb.w r3, [r5, #0x24f]
 *   0x082ca392  mov r0, r4
 *   0x082ca394  b #0x82ca368
 *   0x082ca396  cmp r3, #4
 *   0x082ca398  bne #0x82ca39e
 *   0x082ca39a  movs r3, #0x35
 *   0x082ca39c  b #0x82ca38e
 *   0x082ca39e  cmp r3, #5
 *   0x082ca3a0  bne #0x82ca3a6
 *   0x082ca3a2  movs r3, #0x28
 *   0x082ca3a4  b #0x82ca38e
 *   0x082ca3a6  cmp r3, #6
 *   0x082ca3a8  bne #0x82ca3ae
 *   0x082ca3aa  movs r3, #0x3a
 *   0x082ca3ac  b #0x82ca38e
 *   0x082ca3ae  ldr r1, [pc, #0x20]
 *   0x082ca3b0  ldr r0, [pc, #0x20]
 *   0x082ca3b2  movs r2, #0xef
 *   0x082ca3b4  bl #0x8267dd4
 *   0x082ca3b8  b #0x82ca392
 *   0x082ca3ba  ldr r1, [pc, #0x14]
 *   0x082ca3bc  ldr r0, [pc, #0x14]
 *   0x082ca3be  movs r2, #0xf9
 *   0x082ca3c0  bl #0x8267dd4
 *   0x082ca3c4  b #0x82ca306
 * Proof decides: this file converts nothing until ae2_probe.py
 * records C-byte or C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fd344(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08267dd4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0829b5ce(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0829b5d8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0829bd84(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082abd62(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082ca1e8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082ca21c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082cf614(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082cf654(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d2854(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d2868(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d287c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d2d38(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d2e18(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309150(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_082ca248(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082ca248;
L082ca248:
    *(uint32_t *)(_frame + 992) = r0;
    *(uint32_t *)(_frame + 996) = r1;
    *(uint32_t *)(_frame + 1000) = r2;
    *(uint32_t *)(_frame + 1004) = r4;
    *(uint32_t *)(_frame + 1008) = r5;
    *(uint32_t *)(_frame + 1012) = r6;
    *(uint32_t *)(_frame + 1016) = r7;
    *(uint32_t *)(_frame + 1020) = lr_;
    r6 = 0x14242DCCu;
    r5 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    r4 = r0;
    r1 = r0;
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    r0 = ext_082d2d38(r0, r1, r2, r3);
    if (r0 == 0) goto L082ca288;
L082ca25a:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4));
    r1 = 0x060C971Eu;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fd344(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4));
    { int64_t _d = (int64_t)(r3) - (0x00000004u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000004u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L082ca3ba;
L082ca26e:
    switch (r3) {
    case 0: goto L082ca278;
    case 1: goto L082ca28c;
    case 2: goto L082ca2bc;
    case 3: goto L082ca310;
    case 4: goto L082ca372;
    default: return r0; }
L082ca278:
    r5 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 5));
    { int64_t _d = (int64_t)(r5) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000001u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082ca2ae;
L082ca27e:
    r0 = 0x00000009u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082cf654(r0, r1, r2, r3);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4)) = (uint8_t)r5;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 8)) = (uint16_t)r0;
L082ca288:
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082ca36e;
L082ca28c:
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 12));
    r2 = 0x00000009u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082cf614(r0, r1, r2, r3);
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1));
    r5 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    *(volatile uint32_t *)((_frame + 992)) = (uint32_t)r1;
    r0 = r4;
    r0 = ext_082d2e18(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)((_frame + 992));
    r2 = r0;
    r0 = r5;
    r0 = ext_082ca1e8(r0, r1, r2, r3);
L082ca2ae:
    r0 = 0x00000005u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082cf654(r0, r1, r2, r3);
    r3 = 0x00000002u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 8)) = (uint16_t)r0;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4)) = (uint8_t)r3;
    goto L082ca288;
L082ca2bc:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 12));
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    r2 = 0x00000005u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082cf614(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 584));
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1));
    r6 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    *(volatile uint32_t *)((_frame + 996)) = (uint32_t)r1;
    r0 = r4;
    *(volatile uint32_t *)((_frame + 992)) = (uint32_t)r2;
    r0 = ext_082d2e18(r0, r1, r2, r3);
    r2 = *(volatile uint32_t *)((_frame + 992));
    r1 = *(volatile uint32_t *)((uint8_t *)((_frame + 992)) + 4);
    r3 = r0;
    r0 = r6;
    r0 = ext_082ca21c(r0, r1, r2, r3);
    r0 = 0x00000008u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0829b5d8(r0, r1, r2, r3);
    r5 = r0;
    r0 = 0x00000008u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082abd62(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r5) - (r0);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (r0)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000008u;
    if ((!fC || fZ)) goto L082ca30a;
L082ca2fc:
    r0 = ext_0829b5d8(r0, r1, r2, r3);
L082ca300:
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 8)) = (uint16_t)r0;
    r3 = 0x00000003u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082ca304:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4)) = (uint8_t)r3;
L082ca306:
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082ca36e;
L082ca30a:
    r0 = ext_082abd62(r0, r1, r2, r3);
    goto L082ca300;
L082ca310:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1));
    r2 = 0x00000013u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r0 + 0x00000334u;
    r0 = ext_082d2854(r0, r1, r2, r3);
    r7 = r0;
    if (r0 == 0) goto L082ca34a;
L082ca322:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 12));
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0829b5ce(r0, r1, r2, r3);
    r0 = r4;
    r0 = ext_082d2e18(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    r0 = ext_0829bd84(r0, r1, r2, r3);
    r0 = r7;
    r0 = ext_08309150(r0, r1, r2, r3);
    r0 = 0x00000008u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082abd62(r0, r1, r2, r3);
    r3 = 0x00000004u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 8)) = (uint16_t)r0;
    goto L082ca304;
L082ca34a:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1));
    r2 = 0x00000013u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r0 + 0x00000334u;
    r0 = ext_082d2868(r0, r1, r2, r3);
    r3 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082ca306;
L082ca35e:
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0));
    r3 = r3 + r2;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 2));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 591)) = (uint8_t)r3;
L082ca368:
    r0 = ext_08309150(r0, r1, r2, r3);
    r0 = 0x00000002u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082ca36e:
    r4 = *(uint32_t *)(_frame + 1004);
    r5 = *(uint32_t *)(_frame + 1008);
    r6 = *(uint32_t *)(_frame + 1012);
    r7 = *(uint32_t *)(_frame + 1016);
    return r0;
L082ca372:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x0000000Fu;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r0 + 0x00000334u;
    r0 = ext_082d287c(r0, r1, r2, r3);
    r4 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082ca306;
L082ca386:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0));
    r3 = r3 + r0;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 1));
    if (r3 != 0) goto L082ca396;
L082ca38e:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 591)) = (uint8_t)r3;
L082ca392:
    r0 = r4;
    goto L082ca368;
L082ca396:
    { int64_t _d = (int64_t)(r3) - (0x00000004u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000004u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082ca39e;
L082ca39a:
    r3 = 0x00000035u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082ca38e;
L082ca39e:
    { int64_t _d = (int64_t)(r3) - (0x00000005u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000005u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082ca3a6;
L082ca3a2:
    r3 = 0x00000028u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082ca38e;
L082ca3a6:
    { int64_t _d = (int64_t)(r3) - (0x00000006u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000006u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082ca3ae;
L082ca3aa:
    r3 = 0x0000003Au;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082ca38e;
L082ca3ae:
    r1 = 0x083304DDu;
    r0 = 0x0832E881u;
    r2 = 0x000000EFu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08267dd4(r0, r1, r2, r3);
    goto L082ca392;
L082ca3ba:
    r1 = 0x083304DDu;
    r0 = 0x0832E881u;
    r2 = 0x000000F9u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08267dd4(r0, r1, r2, r3);
    goto L082ca306;
    return r0;
}

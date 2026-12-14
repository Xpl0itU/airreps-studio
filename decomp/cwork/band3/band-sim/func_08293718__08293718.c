/*
 * func_08293718 — S865 CM4 image, flash 0x08293718, 290 bytes.
 * GENERATED candidate (tools/gen_band.py, sim backend:
 * register-file simulation) from the original:
 *   0x08293718  push.w {r4, r5, r6, r7, r8, sb, lr}
 *   0x0829371c  mov r5, r1
 *   0x0829371e  sub sp, #0x14
 *   0x08293720  mov r6, r0
 *   0x08293722  bl #0x82832d0
 *   0x08293726  ldrh r7, [r5, #2]
 *   0x08293728  ldr r1, [pc, #0x110]
 *   0x0829372a  ldr r0, [pc, #0x114]
 *   0x0829372c  movw r3, #0x110e
 *   0x08293730  strh.w r3, [sp, #0xe]
 *   0x08293734  ldrb r3, [r5, #4]
 *   0x08293736  add.w r8, r7, #0xa
 *   0x0829373a  strd r8, r3, [sp]
 *   0x0829373e  movs r2, #3
 *   0x08293740  mov r3, r7
 *   0x08293742  bl #0x81fc2e4
 *   0x08293746  cbnz r6, #0x8293756
 *   0x08293748  bl #0x82832ec
 *   0x0829374c  ldr r4, [pc, #0xf4]
 *   0x0829374e  mov r0, r4
 *   0x08293750  add sp, #0x14
 *   0x08293752  pop.w {r4, r5, r6, r7, r8, sb, pc}
 *   0x08293756  adds r7, #0xd
 *   0x08293758  mov r0, r7
 *   0x0829375a  bl #0x827bcec
 *   0x0829375e  mov r4, r0
 *   0x08293760  add.w sb, r0, #3
 *   0x08293764  bl #0x827bd10
 *   0x08293768  cbnz r0, #0x8293772
 *   0x0829376a  bl #0x82832ec
 *   0x0829376e  ldr r4, [pc, #0xd8]
 *   0x08293770  b #0x829374e
 *   0x08293772  mov r1, r5
 *   0x08293774  movs r2, #2
 *   0x08293776  ldrb r3, [r1], #2
 *   0x0829377a  strb r3, [r4, #3]
 *   0x0829377c  movs r3, #0x48
 *   0x0829377e  strb r3, [r4, #4]
 *   0x08293780  movs r3, #0
 *   0x08293782  strb r3, [r4, #5]
 *   0x08293784  strb r3, [r4, #6]
 *   0x08293786  movs r3, #0x19
 *   0x08293788  strb r3, [r4, #7]
 *   0x0829378a  movs r3, #0x58
 *   0x0829378c  strb r3, [r4, #8]
 *   0x0829378e  movs r3, #0x31
 *   0x08293790  strb r3, [r4, #9]
 *   0x08293792  add.w r0, r4, #0xb
 *   0x08293796  bl #0x8281b58
 *   0x0829379a  ldrb r3, [r5, #4]
 *   0x0829379c  strb r3, [r4, #0xd]
 *   0x0829379e  subs r3, #1
 *   0x082937a0  cmp r3, #0xc
 *   0x082937a2  bhi #0x82937cc
 *   0x082937a4  tbb [pc, r3]
 *   0x082937b6  ldrb r3, [r5]
 *   0x082937b8  cmp r3, #0xd
 *   0x082937ba  bne #0x82937cc
 *   0x082937bc  ldrb.w r3, [r6, #0x42]
 *   0x082937c0  ldrb.w r2, [r6, #0x43]
 *   0x082937c4  bfi r3, r2, #4, #4
 *   0x082937c8  strb.w r3, [r6, #0x42]
 *   0x082937cc  ldrh r2, [r5, #2]
 *   0x082937ce  add.w r1, r5, #8
 *   0x082937d2  subs r2, #1
 *   0x082937d4  add.w r0, r4, #0xe
 *   0x082937d8  bl #0x8309de0
 *   0x082937dc  b #0x82937ea
 *   0x082937de  movs r2, #8
 *   0x082937e0  adds r1, r5, r2
 *   0x082937e2  add.w r0, r4, #0xe
 *   0x082937e6  bl #0x8281b58
 *   0x082937ea  ldrb.w r3, [r6, #0x42]
 *   0x082937ee  mov r0, r4
 *   0x082937f0  and r3, r3, #0xf0
 *   0x082937f4  orr r3, r3, #2
 *   0x082937f8  strb r3, [r0], #1
 *   0x082937fc  add.w r1, sp, #0xe
 *   0x08293800  movs r2, #2
 *   0x08293802  bl #0x8281b58
 *   0x08293806  mov r2, r8
 *   0x08293808  mov r1, sb
 *   0x0829380a  mov r0, sb
 *   0x0829380c  bl #0x8309de0
 *   0x08293810  mov r2, r7
 *   0x08293812  mov r1, r4
 *   0x08293814  mov r0, r6
 *   0x08293816  bl #0x82914c4
 *   0x0829381a  mov r4, r0
 *   0x0829381c  bl #0x82832ec
 *   0x08293820  ldr r1, [pc, #0x28]
 *   0x08293822  ldr r0, [pc, #0x1c]
 *   0x08293824  mov r3, r4
 *   0x08293826  movs r2, #1
 *   0x08293828  bl #0x81fc2e4
 *   0x0829382c  b #0x829374e
 *   0x0829382e  movs r2, #4
 *   0x08293830  add.w r1, r5, #8
 *   0x08293834  b #0x82937e2
 *   0x08293836  movs r2, #2
 *   0x08293838  b #0x8293830
 * Proof decides: this file converts nothing until ae2_probe.py
 * records C-byte or C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc2e4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0827bcec(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0827bd10(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08281b58(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082832d0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082832ec(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082914c4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309de0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_08293718(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08293718;
L08293718:
    *(uint32_t *)(_frame + 996) = r4;
    *(uint32_t *)(_frame + 1000) = r5;
    *(uint32_t *)(_frame + 1004) = r6;
    *(uint32_t *)(_frame + 1008) = r7;
    *(uint32_t *)(_frame + 1012) = r8;
    *(uint32_t *)(_frame + 1016) = r9;
    *(uint32_t *)(_frame + 1020) = lr_;
    r5 = r1;
    r6 = r0;
    r0 = ext_082832d0(r0, r1, r2, r3);
    r7 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 2));
    r1 = 0x06032CA7u;
    r0 = 0x0830F7E3u;
    r3 = 0x110Eu;
    *(volatile uint16_t *)((_frame + 990)) = (uint16_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    r8 = r7 + 0x0000000Au;
    *(volatile uint32_t *)((_frame + 976)) = r8;
    *(volatile uint32_t *)((uint8_t *)((_frame + 976)) + 4) = r3;
    r2 = 0x00000003u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r7;
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    if (r6 != 0) goto L08293756;
L08293748:
    r0 = ext_082832ec(r0, r1, r2, r3);
    r4 = 0x38000001u;
L0829374e:
    r0 = r4;
    r4 = *(uint32_t *)(_frame + 996);
    r5 = *(uint32_t *)(_frame + 1000);
    r6 = *(uint32_t *)(_frame + 1004);
    r7 = *(uint32_t *)(_frame + 1008);
    r8 = *(uint32_t *)(_frame + 1012);
    r9 = *(uint32_t *)(_frame + 1016);
    return r0;
L08293756:
    { uint64_t _s = (uint64_t)(r7) + (0x0000000Du);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r7) ^ _res) & ((0x0000000Du) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = _res;
    r0 = r7;
    r0 = ext_0827bcec(r0, r1, r2, r3);
    r4 = r0;
    r9 = r0 + 0x00000003u;
    r0 = ext_0827bd10(r0, r1, r2, r3);
    if (r0 != 0) goto L08293772;
L0829376a:
    r0 = ext_082832ec(r0, r1, r2, r3);
    r4 = 0x03FFFFF2u;
    goto L0829374e;
L08293772:
    r1 = r5;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1));
    r1 += 2;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 3)) = (uint8_t)r3;
    r3 = 0x00000048u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 4)) = (uint8_t)r3;
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 5)) = (uint8_t)r3;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 6)) = (uint8_t)r3;
    r3 = 0x00000019u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 7)) = (uint8_t)r3;
    r3 = 0x00000058u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 8)) = (uint8_t)r3;
    r3 = 0x00000031u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 9)) = (uint8_t)r3;
    r0 = r4 + 0x0000000Bu;
    r0 = ext_08281b58(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 13)) = (uint8_t)r3;
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    { int64_t _d = (int64_t)(r3) - (0x0000000Cu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x0000000Cu)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L082937cc;
L082937a4:
    switch (r3) {
    case 0: goto L082937b6;
    case 1: goto L082937de;
    case 2: goto L082937cc;
    case 3: goto L082937cc;
    case 4: goto L0829382e;
    case 5: goto L082937cc;
    case 6: goto L082937cc;
    case 7: goto L082937cc;
    case 8: goto L082937ea;
    case 9: goto L082937cc;
    case 10: goto L082937cc;
    case 11: goto L08293836;
    case 12: goto L082937b6;
    default: return r0; }
L082937b6:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5));
    { int64_t _d = (int64_t)(r3) - (0x0000000Du);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x0000000Du)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082937cc;
L082937bc:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 66));
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 67));
    r3 = (r3 & ~0x000000F0u) | ((r2 << 4) & 0x000000F0u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 66)) = (uint8_t)r3;
L082937cc:
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 2));
    r1 = r5 + 0x00000008u;
    { int64_t _d = (int64_t)(r2) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000001u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    r0 = r4 + 0x0000000Eu;
    r0 = ext_08309de0(r0, r1, r2, r3);
    goto L082937ea;
L082937de:
    r2 = 0x00000008u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { uint64_t _s = (uint64_t)(r5) + (r2);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
L082937e2:
    r0 = r4 + 0x0000000Eu;
    r0 = ext_08281b58(r0, r1, r2, r3);
L082937ea:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 66));
    r0 = r4;
    r3 = (r3 & 0x000000F0u);
    r3 = (r3 | 0x00000002u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0)) = (uint8_t)r3;
    r0 += 1;
    r1 = (uint32_t)(uintptr_t)(_frame + 976) + 0x0000000Eu;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08281b58(r0, r1, r2, r3);
    r2 = r8;
    r1 = r9;
    r0 = r9;
    r0 = ext_08309de0(r0, r1, r2, r3);
    r2 = r7;
    r1 = r4;
    r0 = r6;
    r0 = ext_082914c4(r0, r1, r2, r3);
    r4 = r0;
    r0 = ext_082832ec(r0, r1, r2, r3);
    r1 = 0x06032C65u;
    r0 = 0x0830F7E3u;
    r3 = r4;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    goto L0829374e;
L0829382e:
    r2 = 0x00000004u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L08293830:
    r1 = r5 + 0x00000008u;
    goto L082937e2;
L08293836:
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08293830;
    return r0;
}

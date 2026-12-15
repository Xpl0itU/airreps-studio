/*
 * func_0826c668 — S865 CM4 image, flash 0x0826C668, 580 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x0826c668  push.w {r0, r1, r2, r3, r4, r5, r6, r7, r8, lr}
 *   0x0826c66c  mov r4, r1
 *   0x0826c66e  mov r8, r2
 *   0x0826c670  mov r7, r3
 *   0x0826c672  mov r5, r0
 *   0x0826c674  cbnz r0, #0x826c684
 *   0x0826c676  ldr r2, [pc, #0x234]
 *   0x0826c678  movw r3, #0x5aa
 *   0x0826c67c  add.w r1, r2, #0x46
 *   0x0826c680  bl #0x81fc7fc
 *   0x0826c684  cbnz r4, #0x826c696
 *   0x0826c686  ldr r2, [pc, #0x228]
 *   0x0826c688  movw r3, #0x5ab
 *   0x0826c68c  add.w r1, r2, #0x46
 *   0x0826c690  mov r0, r4
 *   0x0826c692  bl #0x81fc7fc
 *   0x0826c696  ldr r3, [pc, #0x21c]
 *   0x0826c698  ldr r3, [r3]
 *   0x0826c69a  cmp r3, #3
 *   0x0826c69c  bne #0x826c6be
 *   0x0826c69e  and r2, r8, #0xff000000
 *   0x0826c6a2  cmp.w r2, #-0x12000000
 *   0x0826c6a6  beq #0x826c6ce
 *   0x0826c6a8  str r3, [sp]
 *   0x0826c6aa  ldr r1, [pc, #0x20c]
 *   0x0826c6ac  ldr r0, [pc, #0x20c]
 *   0x0826c6ae  mov r3, r5
 *   0x0826c6b0  movs r2, #2
 *   0x0826c6b2  bl #0x81fc33c
 *   0x0826c6b6  ldr r0, [pc, #0x208]
 *   0x0826c6b8  add sp, #0x10
 *   0x0826c6ba  pop.w {r4, r5, r6, r7, r8, pc}
 *   0x0826c6be  cmp r3, #2
 *   0x0826c6c0  bne #0x826c6ca
 *   0x0826c6c2  movw r2, #0xc03
 *   0x0826c6c6  cmp r5, r2
 *   0x0826c6c8  b #0x826c6a6
 *   0x0826c6ca  cmp r3, #0
 *   0x0826c6cc  beq #0x826c6a8
 *   0x0826c6ce  bl #0x8296644
 *   0x0826c6d2  cmp r0, #0
 *   0x0826c6d4  beq #0x826c7ac
 *   0x0826c6d6  mov r1, r4
 *   0x0826c6d8  uxth r0, r5
 *   0x0826c6da  bl #0x826de28
 *   0x0826c6de  cmp r0, #0
 *   0x0826c6e0  beq #0x826c6b6
 *   0x0826c6e2  orr r6, r5, #0xc000000
 *   0x0826c6e6  cmp r7, #0
 *   0x0826c6e8  bne #0x826c7b6
 *   0x0826c6ea  movs r3, #1
 *   0x0826c6ec  strb r3, [r4]
 *   0x0826c6ee  cbz r7, #0x826c726
 *   0x0826c6f0  mov r3, r7
 *   0x0826c6f2  mov.w r2, #0x1f40
 *   0x0826c6f6  mov r1, r8
 *   0x0826c6f8  mov r0, r6
 *   0x0826c6fa  bl #0x8282cb4
 *   0x0826c6fe  ldr r3, [pc, #0x1c4]
 *   0x0826c700  cmp r0, r3
 *   0x0826c702  bne #0x826c714
 *   0x0826c704  ldr r2, [pc, #0x1c0]
 *   0x0826c706  movw r3, #0x5d6
 *   0x0826c70a  add.w r1, r2, #0x46
 *   0x0826c70e  movs r0, #0
 *   0x0826c710  bl #0x81fc7fc
 *   0x0826c714  mov r1, r4
 *   0x0826c716  uxth r0, r5
 *   0x0826c718  bl #0x826de28
 *   0x0826c71c  cbz r0, #0x826c726
 *   0x0826c71e  movs r1, #1
 *   0x0826c720  mov r0, r6
 *   0x0826c722  bl #0x8282d90
 *   0x0826c726  bl #0x8297288
 *   0x0826c72a  sub.w r6, r4, #0x13
 *   0x0826c72e  mov r7, r0
 *   0x0826c730  cmp r0, #0
 *   0x0826c732  beq.w #0x826c84c
 *   0x0826c736  ldrb r2, [r4, #3]
 *   0x0826c738  movs r0, #0
 *   0x0826c73a  adds r2, #4
 *   0x0826c73c  mov r1, r4
 *   0x0826c73e  bl #0x81fc368
 *   0x0826c742  mov r0, r5
 *   0x0826c744  bl #0x8281a4c
 *   0x0826c748  cmp r0, #0
 *   0x0826c74a  beq #0x826c83c
 *   0x0826c74c  ldrh.w r0, [r4, #1]
 *   0x0826c750  movs r1, #0
 *   0x0826c752  bl #0x8281984
 *   0x0826c756  cmp r0, #0
 *   0x0826c758  beq #0x826c83c
 *   0x0826c75a  movw r3, #0x406
 *   0x0826c75e  cmp r5, r3
 *   0x0826c760  add.w r0, r0, #0x10
 *   0x0826c764  bne #0x826c770
 *   0x0826c766  ldrb r3, [r4, #6]
 *   0x0826c768  cmp r3, #0xf4
 *   0x0826c76a  itt eq
 *   0x0826c76c  movs r3, #0x13
 *   0x0826c76e  strb r3, [r4, #6]
 *   0x0826c770  str r0, [sp, #0xc]
 *   0x0826c772  bl #0x829688c
 *   0x0826c776  ldr r0, [sp, #0xc]
 *   0x0826c778  movs r2, #1
 *   0x0826c77a  mov r1, r6
 *   0x0826c77c  bl #0x8281ea4
 *   0x0826c780  bl #0x82968cc
 *   0x0826c784  bl #0x8297288
 *   0x0826c788  cmp r0, #0
 *   0x0826c78a  beq.w #0x826c898
 *   0x0826c78e  bl #0x826bba8
 *   0x0826c792  cmp r0, #0
 *   0x0826c794  beq #0x826c88c
 *   0x0826c796  bl #0x826bad0
 *   0x0826c79a  movw r3, #0x42a
 *   0x0826c79e  cmp r5, r3
 *   0x0826c7a0  bhi #0x826c89e
 *   0x0826c7a2  cmp.w r5, #0x428
 *   0x0826c7a6  bhi #0x826c8a6
 *   0x0826c7a8  movs r0, #0
 *   0x0826c7aa  b #0x826c6b8
 *   0x0826c7ac  bl #0x8296634
 *   0x0826c7b0  cmp r0, #0
 *   0x0826c7b2  bne #0x826c6d6
 *   0x0826c7b4  b #0x826c6e2
 *   0x0826c7b6  mov r0, r6
 *   0x0826c7b8  bl #0x8282c98
 *   0x0826c7bc  cbz r0, #0x826c822
 *   0x0826c7be  ldr r2, [pc, #0x10c]
 *   0x0826c7c0  uxth r1, r5
 *   0x0826c7c2  movs r3, #0
 *   0x0826c7c4  cmp r3, #0x16
 *   0x0826c7c6  beq.w #0x826c6b6
 *   0x0826c7ca  ldrh r0, [r2], #2
 *   0x0826c7ce  cmp r1, r0
 *   0x0826c7d0  beq #0x826c7d6
 *   0x0826c7d2  adds r3, #1
 *   0x0826c7d4  b #0x826c7c4
 *   0x0826c7d6  ldrb r1, [r4, #3]
 *   0x0826c7d8  ldr r2, [pc, #0xf4]
 *   0x0826c7da  movw r3, #0x5bf
 *   0x0826c7de  adds r1, #0xf
 *   0x0826c7e0  movs r0, #0
 *   0x0826c7e2  bl #0x82822e4
 *   0x0826c7e6  mov r6, r0
 *   0x0826c7e8  cbz r0, #0x826c82c
 *   0x0826c7ea  mov r3, r5
 *   0x0826c7ec  ldr r1, [pc, #0xe4]
 *   0x0826c7ee  ldr r0, [pc, #0xcc]
 *   0x0826c7f0  movs r2, #1
 *   0x0826c7f2  bl #0x81fc2e4
 *   0x0826c7f6  movs r2, #3
 *   0x0826c7f8  adds r1, r4, #1
 *   0x0826c7fa  str.w r8, [r6, #4]
 *   0x0826c7fe  str r7, [r6, #8]
 *   0x0826c800  add.w r0, r6, #0xc
 *   0x0826c804  bl #0x8283798
 *   0x0826c808  ldrb r2, [r4, #3]
 *   0x0826c80a  adds r1, r4, #4
 *   0x0826c80c  add.w r0, r6, #0xf
 *   0x0826c810  bl #0x8283798
 *   0x0826c814  ldr r0, [pc, #0xc0]
 *   0x0826c816  movs r2, #1
 *   0x0826c818  mov r1, r6
 *   0x0826c81a  bl #0x8281ea4
 *   0x0826c81e  ldr r0, [pc, #0xbc]
 *   0x0826c820  b #0x826c6b8
 *   0x0826c822  bl #0x8282a20
 *   0x0826c826  cmp r0, #0
 *   0x0826c828  bne.w #0x826c6ea
 *   0x0826c82c  ldr r0, [pc, #0x8c]
 *   0x0826c82e  ldr r1, [pc, #0xb0]
 *   0x0826c830  mov r3, r5
 *   0x0826c832  movs r2, #1
 *   0x0826c834  bl #0x81fc310
 *   0x0826c838  ldr r0, [pc, #0x88]
 *   0x0826c83a  b #0x826c6b8
 *   0x0826c83c  bl #0x829688c
 *   0x0826c840  ldr r3, [pc, #0xa0]
 *   0x0826c842  ldr r0, [r3]
 *   0x0826c844  movs r2, #1
 *   0x0826c846  mov r1, r6
 *   0x0826c848  adds r0, #4
 *   0x0826c84a  b #0x826c77c
 *   0x0826c84c  mov r0, r5
 *   0x0826c84e  bl #0x8281a4c
 *   0x0826c852  cbz r0, #0x826c880
 *   0x0826c854  ldrh.w r0, [r4, #1]
 *   0x0826c858  mov r1, r7
 *   0x0826c85a  bl #0x8281984
 *   0x0826c85e  cbz r0, #0x826c880
 *   0x0826c860  movw r3, #0x406
 *   0x0826c864  cmp r5, r3
 *   0x0826c866  add.w r0, r0, #0x10
 *   0x0826c86a  bne #0x826c876
 *   0x0826c86c  ldrb r3, [r4, #6]
 *   0x0826c86e  cmp r3, #0xf4
 *   0x0826c870  itt eq
 *   0x0826c872  movs r3, #0x13
 *   0x0826c874  strb r3, [r4, #6]
 *   0x0826c876  movs r2, #1
 *   0x0826c878  mov r1, r6
 *   0x0826c87a  bl #0x8281ea4
 *   0x0826c87e  b #0x826c784
 *   0x0826c880  ldr r3, [pc, #0x60]
 *   0x0826c882  ldr r0, [r3]
 *   0x0826c884  movs r2, #1
 *   0x0826c886  mov r1, r6
 *   0x0826c888  adds r0, #4
 *   0x0826c88a  b #0x826c87a
 *   0x0826c88c  ldr r3, [pc, #0x54]
 *   0x0826c88e  movs r0, #2
 *   0x0826c890  ldr r1, [r3]
 *   0x0826c892  bl #0x8296a50
 *   0x0826c896  b #0x826c79a
 *   0x0826c898  bl #0x8283370
 *   0x0826c89c  b #0x826c79a
 *   0x0826c89e  movw r3, #0x43e
 *   0x0826c8a2  cmp r5, r3
 *   0x0826c8a4  bne #0x826c7a8
 *   0x0826c8a6  bl #0x826bdc8
 *   0x0826c8aa  b #0x826c7a8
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
uint32_t ext_0826bdc8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0826de28(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08281984(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08281a4c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08281ea4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082822e4(uint32_t, uint32_t, uint32_t, uint32_t);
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
uint32_t func_0826c668(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0826c668;
L0826c668:
    *(uint32_t *)(_frame + 984) = r0;
    *(uint32_t *)(_frame + 988) = r1;
    *(uint32_t *)(_frame + 992) = r2;
    *(uint32_t *)(_frame + 996) = r3;
    *(uint32_t *)(_frame + 1000) = r4;
    *(uint32_t *)(_frame + 1004) = r5;
    *(uint32_t *)(_frame + 1008) = r6;
    *(uint32_t *)(_frame + 1012) = r7;
    *(uint32_t *)(_frame + 1016) = r8;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = r1;
    r8 = r2;
    r7 = r3;
    r5 = r0;
    if (r0 != 0) goto L0826c684;
L0826c676:
    r2 = 0x060D440Eu;
    r3 = 0x05AAu;
    r1 = r2 + 0x00000046u;
    r0 = ext_081fc7fc(r0, r1, r2, r3);
L0826c684:
    if (r4 != 0) goto L0826c696;
L0826c686:
    r2 = 0x060D445Du;
    r3 = 0x05ABu;
    r1 = r2 + 0x00000046u;
    r0 = r4;
    r0 = ext_081fc7fc(r0, r1, r2, r3);
L0826c696:
    r3 = 0x1424142Cu;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    { int64_t _d = (int64_t)(r3) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000003u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0826c6be;
L0826c69e:
    r2 = (r8 & 0xFF000000u);
    { int64_t _d = (int64_t)(r2) - (0xEE000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0xEE000000u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0826c6a6:
    if (fZ) goto L0826c6ce;
L0826c6a8:
    *(volatile uint32_t *)((_frame + 984)) = (uint32_t)r3;
    r1 = 0x060426A4u;
    r0 = 0x0830F7B1u;
    r3 = r5;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc33c(r0, r1, r2, r3);
L0826c6b6:
    r0 = 0x03FFFFF1u;
L0826c6b8:
    r4 = *(uint32_t *)(_frame + 1000);
    r5 = *(uint32_t *)(_frame + 1004);
    r6 = *(uint32_t *)(_frame + 1008);
    r7 = *(uint32_t *)(_frame + 1012);
    r8 = *(uint32_t *)(_frame + 1016);
    return r0;
L0826c6be:
    { int64_t _d = (int64_t)(r3) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000002u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0826c6ca;
L0826c6c2:
    r2 = 0x0C03u;
    { int64_t _d = (int64_t)(r5) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (r2)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0826c6a6;
L0826c6ca:
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0826c6a8;
L0826c6ce:
    r0 = ext_08296644(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0826c7ac;
L0826c6d6:
    r1 = r4;
    r0 = r5 & 0xFFFFu;
    r0 = ext_0826de28(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0826c6b6;
L0826c6e2:
    r6 = (r5 | 0x0C000000u);
    { int64_t _d = (int64_t)(r7) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000000u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0826c7b6;
L0826c6ea:
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4)) = (uint8_t)r3;
    if (r7 == 0) goto L0826c726;
L0826c6f0:
    r3 = r7;
    r2 = 0x00001F40u;
    r1 = r8;
    r0 = r6;
    r0 = ext_08282cb4(r0, r1, r2, r3);
    r3 = 0x03FFFFF2u;
    { int64_t _d = (int64_t)(r0) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (r3)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0826c714;
L0826c704:
    r2 = 0x060D44C8u;
    r3 = 0x05D6u;
    r1 = r2 + 0x00000046u;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc7fc(r0, r1, r2, r3);
L0826c714:
    r1 = r4;
    r0 = r5 & 0xFFFFu;
    r0 = ext_0826de28(r0, r1, r2, r3);
    if (r0 == 0) goto L0826c726;
L0826c71e:
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r6;
    r0 = ext_08282d90(r0, r1, r2, r3);
L0826c726:
    r0 = ext_08297288(r0, r1, r2, r3);
    r6 = r4 - 0x00000013u;
    r7 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0826c84c;
L0826c736:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 3));
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { uint64_t _s = (uint64_t)(r2) + (0x00000004u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r2) ^ _res) & ((0x00000004u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    r1 = r4;
    r0 = ext_081fc368(r0, r1, r2, r3);
    r0 = r5;
    r0 = ext_08281a4c(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0826c83c;
L0826c74c:
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 1));
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08281984(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0826c83c;
L0826c75a:
    r3 = 0x0406u;
    { int64_t _d = (int64_t)(r5) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (r3)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r0 + 0x00000010u;
    if (!fZ) goto L0826c770;
L0826c766:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 6));
    { int64_t _d = (int64_t)(r3) - (0x000000F4u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x000000F4u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* itt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r3 = 0x00000013u;
    }
    if (fZ) {
        *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 6)) = (uint8_t)r3;
    }
L0826c770:
    *(volatile uint32_t *)((_frame + 996)) = (uint32_t)r0;
    r0 = ext_0829688c(r0, r1, r2, r3);
    r0 = *(volatile uint32_t *)((_frame + 996));
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r6;
L0826c77c:
    r0 = ext_08281ea4(r0, r1, r2, r3);
    r0 = ext_082968cc(r0, r1, r2, r3);
L0826c784:
    r0 = ext_08297288(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0826c898;
L0826c78e:
    r0 = ext_0826bba8(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0826c88c;
L0826c796:
    r0 = ext_0826bad0(r0, r1, r2, r3);
L0826c79a:
    r3 = 0x042Au;
    { int64_t _d = (int64_t)(r5) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (r3)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L0826c89e;
L0826c7a2:
    { int64_t _d = (int64_t)(r5) - (0x00000428u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000428u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L0826c8a6;
L0826c7a8:
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0826c6b8;
L0826c7ac:
    r0 = ext_08296634(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0826c6d6;
L0826c7b4:
    goto L0826c6e2;
L0826c7b6:
    r0 = r6;
    r0 = ext_08282c98(r0, r1, r2, r3);
    if (r0 == 0) goto L0826c822;
L0826c7be:
    r2 = 0x0832C008u;
    r1 = r5 & 0xFFFFu;
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0826c7c4:
    { int64_t _d = (int64_t)(r3) - (0x00000016u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000016u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0826c6b6;
L0826c7ca:
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2));
    r2 += 2;
    { int64_t _d = (int64_t)(r1) - (r0);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (r0)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0826c7d6;
L0826c7d2:
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    goto L0826c7c4;
L0826c7d6:
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 3));
    r2 = 0x0832BD81u;
    r3 = 0x05BFu;
    { uint64_t _s = (uint64_t)(r1) + (0x0000000Fu);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r1) ^ _res) & ((0x0000000Fu) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082822e4(r0, r1, r2, r3);
    r6 = r0;
    if (r0 == 0) goto L0826c82c;
L0826c7ea:
    r3 = r5;
    r1 = 0x06040E2Eu;
    r0 = 0x0830F7B1u;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    r2 = 0x00000003u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { uint64_t _s = (uint64_t)(r4) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 4)) = (uint32_t)r8;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 8)) = (uint32_t)r7;
    r0 = r6 + 0x0000000Cu;
    r0 = ext_08283798(r0, r1, r2, r3);
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 3));
    { uint64_t _s = (uint64_t)(r4) + (0x00000004u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000004u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    r0 = r6 + 0x0000000Fu;
    r0 = ext_08283798(r0, r1, r2, r3);
    r0 = 0x14241401u;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r6;
    r0 = ext_08281ea4(r0, r1, r2, r3);
    r0 = 0x03FFFFF9u;
    goto L0826c6b8;
L0826c822:
    r0 = ext_08282a20(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0826c6ea;
L0826c82c:
    r0 = 0x0830F7B1u;
    r1 = 0x0604265Cu;
    r3 = r5;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc310(r0, r1, r2, r3);
    r0 = 0x03FFFFF2u;
    goto L0826c6b8;
L0826c83c:
    r0 = ext_0829688c(r0, r1, r2, r3);
    r3 = 0x14241898u;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r6;
    { uint64_t _s = (uint64_t)(r0) + (0x00000004u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000004u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    goto L0826c77c;
L0826c84c:
    r0 = r5;
    r0 = ext_08281a4c(r0, r1, r2, r3);
    if (r0 == 0) goto L0826c880;
L0826c854:
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 1));
    r1 = r7;
    r0 = ext_08281984(r0, r1, r2, r3);
    if (r0 == 0) goto L0826c880;
L0826c860:
    r3 = 0x0406u;
    { int64_t _d = (int64_t)(r5) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (r3)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r0 + 0x00000010u;
    if (!fZ) goto L0826c876;
L0826c86c:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 6));
    { int64_t _d = (int64_t)(r3) - (0x000000F4u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x000000F4u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* itt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r3 = 0x00000013u;
    }
    if (fZ) {
        *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 6)) = (uint8_t)r3;
    }
L0826c876:
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r6;
L0826c87a:
    r0 = ext_08281ea4(r0, r1, r2, r3);
    goto L0826c784;
L0826c880:
    r3 = 0x14241898u;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r6;
    { uint64_t _s = (uint64_t)(r0) + (0x00000004u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000004u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    goto L0826c87a;
L0826c88c:
    r3 = 0x14241898u;
    r0 = 0x00000002u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    r0 = ext_08296a50(r0, r1, r2, r3);
    goto L0826c79a;
L0826c898:
    r0 = ext_08283370(r0, r1, r2, r3);
    goto L0826c79a;
L0826c89e:
    r3 = 0x043Eu;
    { int64_t _d = (int64_t)(r5) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (r3)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0826c7a8;
L0826c8a6:
    r0 = ext_0826bdc8(r0, r1, r2, r3);
    goto L0826c7a8;
    return r0;
}

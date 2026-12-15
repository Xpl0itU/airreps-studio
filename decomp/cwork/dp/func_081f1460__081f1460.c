/*
 * func_081f1460 — S865 CM4 image, flash 0x081F1460, 732 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x081f1460  push.w {r4, r5, r6, r7, r8, sb, sl, lr}
 *   0x081f1464  sub sp, #0x30
 *   0x081f1466  mov r4, r0
 *   0x081f1468  bl #0x81f0f8a
 *   0x081f146c  movs r3, #0
 *   0x081f146e  mov sb, r0
 *   0x081f1470  strb.w r3, [sp, #0x23]
 *   0x081f1474  cmp r4, #0
 *   0x081f1476  beq.w #0x81f1738
 *   0x081f147a  ldr r7, [r4, #4]
 *   0x081f147c  cmp r7, #0
 *   0x081f147e  beq.w #0x81f1738
 *   0x081f1482  ldr r5, [pc, #0x2b8]
 *   0x081f1484  ldr r2, [r5]
 *   0x081f1486  cmp r2, #0
 *   0x081f1488  beq.w #0x81f1738
 *   0x081f148c  subs r3, r0, #1
 *   0x081f148e  uxtb r3, r3
 *   0x081f1490  cmp r3, #1
 *   0x081f1492  bhi.w #0x81f1738
 *   0x081f1496  ldrb r1, [r2, #0xe]
 *   0x081f1498  ldrb r3, [r2, #0xc]
 *   0x081f149a  str r1, [sp, #4]
 *   0x081f149c  ldrb r2, [r2, #0xd]
 *   0x081f149e  ldr r1, [pc, #0x2a0]
 *   0x081f14a0  ldr r0, [pc, #0x2a0]
 *   0x081f14a2  str r2, [sp]
 *   0x081f14a4  movs r2, #3
 *   0x081f14a6  bl #0x8309260
 *   0x081f14aa  add.w r0, sp, #0x23
 *   0x081f14ae  bl #0x81f0178
 *   0x081f14b2  mov r4, r0
 *   0x081f14b4  cbnz r0, #0x81f14dc
 *   0x081f14b6  cmp.w sb, #2
 *   0x081f14ba  ldrb.w r8, [sp, #0x23]
 *   0x081f14be  ldrb.w sl, [r7, #1]
 *   0x081f14c2  ldrb r6, [r7, #2]
 *   0x081f14c4  ldr r5, [r5]
 *   0x081f14c6  bne #0x81f15ae
 *   0x081f14c8  bl #0x81effd4
 *   0x081f14cc  mov r7, r0
 *   0x081f14ce  cmp r5, #0
 *   0x081f14d0  beq.w #0x81f172c
 *   0x081f14d4  bl #0x81f0142
 *   0x081f14d8  cbnz r0, #0x81f14e4
 *   0x081f14da  movs r4, #0
 *   0x081f14dc  mov r0, r4
 *   0x081f14de  add sp, #0x30
 *   0x081f14e0  pop.w {r4, r5, r6, r7, r8, sb, sl, pc}
 *   0x081f14e4  mov r0, r4
 *   0x081f14e6  bl #0x81f0514
 *   0x081f14ea  cmp r0, #0
 *   0x081f14ec  beq.w #0x81f1730
 *   0x081f14f0  add.w r3, r6, #0xd
 *   0x081f14f4  uxtb r3, r3
 *   0x081f14f6  cmp r3, #1
 *   0x081f14f8  bhi #0x81f1508
 *   0x081f14fa  mov r3, r6
 *   0x081f14fc  mov r2, sl
 *   0x081f14fe  mov r1, r7
 *   0x081f1500  mov r0, r5
 *   0x081f1502  bl #0x81f0cf8
 *   0x081f1506  b #0x81f14da
 *   0x081f1508  and r3, r6, #0xfd
 *   0x081f150c  cmp r3, #0xf0
 *   0x081f150e  itt eq
 *   0x081f1510  movs r3, #0
 *   0x081f1512  strb r3, [r5, #0xb]
 *   0x081f1514  add.w r3, r6, #0xf
 *   0x081f1518  uxtb r3, r3
 *   0x081f151a  cmp r3, #1
 *   0x081f151c  itt ls
 *   0x081f151e  movs r2, #0
 *   0x081f1520  strb r2, [r5, #0xa]
 *   0x081f1522  cmp r7, #1
 *   0x081f1524  bne #0x81f152a
 *   0x081f1526  strb r7, [r5, #0xf]
 *   0x081f1528  b #0x81f14da
 *   0x081f152a  cmp r7, #3
 *   0x081f152c  bne #0x81f155a
 *   0x081f152e  cmp r3, #1
 *   0x081f1530  bhi #0x81f14da
 *   0x081f1532  ldrb r3, [r5, #0xc]
 *   0x081f1534  cmp r3, #5
 *   0x081f1536  bne #0x81f14da
 *   0x081f1538  movs r3, #0
 *   0x081f153a  strb.w r3, [sp, #0x2f]
 *   0x081f153e  ldrb r2, [r5, #0xd]
 *   0x081f1540  strb.w r2, [sp, #0x2d]
 *   0x081f1544  ldrb r2, [r5, #0xe]
 *   0x081f1546  strb.w r2, [sp, #0x2e]
 *   0x081f154a  add r0, sp, #0x28
 *   0x081f154c  str r3, [sp, #0x28]
 *   0x081f154e  strb.w r3, [sp, #0x2c]
 *   0x081f1552  bl #0x81f0b4c
 *   0x081f1556  mov r4, r0
 *   0x081f1558  b #0x81f14dc
 *   0x081f155a  movs r0, #3
 *   0x081f155c  strb.w sl, [r5, #0xd]
 *   0x081f1560  strb r6, [r5, #0xe]
 *   0x081f1562  bl #0x81f0080
 *   0x081f1566  ldrb r1, [r5, #0xe]
 *   0x081f1568  ldrb r0, [r5, #0xd]
 *   0x081f156a  bl #0x81f4618
 *   0x081f156e  ldrb r4, [r5, #0xa]
 *   0x081f1570  cbz r4, #0x81f15a0
 *   0x081f1572  ldrb r3, [r5, #0xd]
 *   0x081f1574  strb.w r3, [sp, #0x28]
 *   0x081f1578  ldrb r3, [r5, #0xe]
 *   0x081f157a  strb.w r3, [sp, #0x29]
 *   0x081f157e  bl #0x81ecfc4
 *   0x081f1582  movs r3, #1
 *   0x081f1584  movs r2, #2
 *   0x081f1586  strd r3, r3, [sp, #0x14]
 *   0x081f158a  strd r0, r2, [sp, #0xc]
 *   0x081f158e  strd r3, r8, [sp, #4]
 *   0x081f1592  str r3, [sp]
 *   0x081f1594  mov r1, r2
 *   0x081f1596  movs r3, #3
 *   0x081f1598  add r0, sp, #0x28
 *   0x081f159a  bl #0x81f7474
 *   0x081f159e  mov r4, r0
 *   0x081f15a0  ldrb r3, [r5, #0xa]
 *   0x081f15a2  cmp r3, #0
 *   0x081f15a4  beq #0x81f1538
 *   0x081f15a6  cmp r4, #0
 *   0x081f15a8  bne #0x81f1538
 *   0x081f15aa  movs r3, #1
 *   0x081f15ac  b #0x81f16b2
 *   0x081f15ae  ldrb.w sb, [r7]
 *   0x081f15b2  bl #0x81effd4
 *   0x081f15b6  strh.w r4, [sp, #0x24]
 *   0x081f15ba  mov r7, r0
 *   0x081f15bc  cmp r5, #0
 *   0x081f15be  beq.w #0x81f172c
 *   0x081f15c2  strb.w sb, [sp, #0x25]
 *   0x081f15c6  bl #0x81f0142
 *   0x081f15ca  cmp r0, #0
 *   0x081f15cc  beq #0x81f14da
 *   0x081f15ce  mov r0, r4
 *   0x081f15d0  bl #0x81f0514
 *   0x081f15d4  cmp r0, #0
 *   0x081f15d6  beq.w #0x81f1730
 *   0x081f15da  add.w r3, r6, #0xd
 *   0x081f15de  uxtb r3, r3
 *   0x081f15e0  cmp r3, #1
 *   0x081f15e2  bhi #0x81f160c
 *   0x081f15e4  cmp r7, #3
 *   0x081f15e6  beq #0x81f15fc
 *   0x081f15e8  movs r0, #3
 *   0x081f15ea  strb.w sl, [r5, #0xd]
 *   0x081f15ee  strb r6, [r5, #0xe]
 *   0x081f15f0  bl #0x81f0080
 *   0x081f15f4  ldrb r1, [r5, #0xe]
 *   0x081f15f6  ldrb r0, [r5, #0xd]
 *   0x081f15f8  bl #0x81f4618
 *   0x081f15fc  ldrb r2, [r5, #0xe]
 *   0x081f15fe  ldrb r1, [r5, #0xd]
 *   0x081f1600  movs r0, #1
 *   0x081f1602  bl #0x81f4646
 *   0x081f1606  bl #0x81f0558
 *   0x081f160a  b #0x81f14da
 *   0x081f160c  and r3, r6, #0xfd
 *   0x081f1610  cmp r3, #0xf0
 *   0x081f1612  itt eq
 *   0x081f1614  movs r2, #0
 *   0x081f1616  strb r2, [r5, #0xb]
 *   0x081f1618  cmp r6, #3
 *   0x081f161a  beq #0x81f1620
 *   0x081f161c  cmp r6, #0xf2
 *   0x081f161e  bne #0x81f1624
 *   0x081f1620  movs r2, #0
 *   0x081f1622  strb r2, [r5, #0xa]
 *   0x081f1624  cmp r7, #1
 *   0x081f1626  beq.w #0x81f1526
 *   0x081f162a  cmp r7, #3
 *   0x081f162c  bne #0x81f164c
 *   0x081f162e  cmp r3, #0xf0
 *   0x081f1630  bne.w #0x81f14da
 *   0x081f1634  ldrb r3, [r5, #0xc]
 *   0x081f1636  subs r3, #3
 *   0x081f1638  cmp r3, #1
 *   0x081f163a  bhi.w #0x81f14da
 *   0x081f163e  movs r3, #0
 *   0x081f1640  strb.w r3, [sp, #0x24]
 *   0x081f1644  add r0, sp, #0x24
 *   0x081f1646  bl #0x81f0830
 *   0x081f164a  b #0x81f1556
 *   0x081f164c  cmp.w sb, #1
 *   0x081f1650  bne #0x81f16b6
 *   0x081f1652  bl #0x81eff68
 *   0x081f1656  strb.w r0, [sp, #0x28]
 *   0x081f165a  movs r0, #3
 *   0x081f165c  strb.w sl, [r5, #0xd]
 *   0x081f1660  strb r6, [r5, #0xe]
 *   0x081f1662  bl #0x81f0080
 *   0x081f1666  ldrb r1, [r5, #0xe]
 *   0x081f1668  ldrb r0, [r5, #0xd]
 *   0x081f166a  bl #0x81f4618
 *   0x081f166e  ldrb r0, [r5, #0xb]
 *   0x081f1670  cbz r0, #0x81f167a
 *   0x081f1672  ldrb r0, [r5, #0xe]
 *   0x081f1674  mov r1, r8
 *   0x081f1676  bl #0x81efdd4
 *   0x081f167a  ldrb r3, [r5, #0xb]
 *   0x081f167c  cbz r3, #0x81f1680
 *   0x081f167e  cbz r0, #0x81f168c
 *   0x081f1680  movs r3, #0
 *   0x081f1682  strb.w r3, [sp, #0x24]
 *   0x081f1686  movs r3, #4
 *   0x081f1688  strb r3, [r5, #0xc]
 *   0x081f168a  b #0x81f1644
 *   0x081f168c  ldrb.w r3, [sp, #0x28]
 *   0x081f1690  cmp r3, #0
 *   0x081f1692  bne #0x81f1680
 *   0x081f1694  mov r3, r0
 *   0x081f1696  ldr r2, [pc, #0xb0]
 *   0x081f1698  movw r1, #0xbb8
 *   0x081f169c  add r0, sp, #0x28
 *   0x081f169e  bl #0x81f4c8c
 *   0x081f16a2  mov r4, r0
 *   0x081f16a4  cmp r0, #0
 *   0x081f16a6  bne #0x81f1680
 *   0x081f16a8  ldrb.w r0, [sp, #0x28]
 *   0x081f16ac  bl #0x81eff88
 *   0x081f16b0  movs r3, #3
 *   0x081f16b2  strb r3, [r5, #0xc]
 *   0x081f16b4  b #0x81f14dc
 *   0x081f16b6  cmp.w sb, #3
 *   0x081f16ba  bne #0x81f1734
 *   0x081f16bc  mov r0, sb
 *   0x081f16be  strb.w sl, [r5, #0xd]
 *   0x081f16c2  strb r6, [r5, #0xe]
 *   0x081f16c4  bl #0x81f0080
 *   0x081f16c8  ldrb r1, [r5, #0xe]
 *   0x081f16ca  ldrb r0, [r5, #0xd]
 *   0x081f16cc  bl #0x81f4618
 *   0x081f16d0  ldrb r4, [r5, #0xa]
 *   0x081f16d2  cbz r4, #0x81f1700
 *   0x081f16d4  ldrb r3, [r5, #0xd]
 *   0x081f16d6  strb.w r3, [sp, #0x28]
 *   0x081f16da  ldrb r3, [r5, #0xe]
 *   0x081f16dc  strb.w r3, [sp, #0x29]
 *   0x081f16e0  bl #0x81ecfc4
 *   0x081f16e4  movs r2, #1
 *   0x081f16e6  movs r1, #2
 *   0x081f16e8  strd r0, r1, [sp, #0xc]
 *   0x081f16ec  strd r2, r2, [sp, #0x14]
 *   0x081f16f0  strd r2, r8, [sp, #4]
 *   0x081f16f4  str r2, [sp]
 *   0x081f16f6  mov r3, sb
 *   0x081f16f8  add r0, sp, #0x28
 *   0x081f16fa  bl #0x81f7474
 *   0x081f16fe  mov r4, r0
 *   0x081f1700  ldrb r3, [r5, #0xa]
 *   0x081f1702  cbz r3, #0x81f170a
 *   0x081f1704  cmp r4, #0
 *   0x081f1706  beq.w #0x81f15aa
 *   0x081f170a  movs r3, #0
 *   0x081f170c  strb.w r8, [sp, #0x29]
 *   0x081f1710  strb.w r3, [sp, #0x28]
 *   0x081f1714  ldrb r3, [r5, #0xd]
 *   0x081f1716  strb.w r3, [sp, #0x2a]
 *   0x081f171a  ldrb r3, [r5, #0xe]
 *   0x081f171c  strb.w r3, [sp, #0x2b]
 *   0x081f1720  movs r3, #1
 *   0x081f1722  strb r3, [r5, #0xc]
 *   0x081f1724  add r0, sp, #0x28
 *   0x081f1726  bl #0x81f096c
 *   0x081f172a  b #0x81f1556
 *   0x081f172c  movs r4, #0xb
 *   0x081f172e  b #0x81f14dc
 *   0x081f1730  movs r4, #9
 *   0x081f1732  b #0x81f14dc
 *   0x081f1734  movs r4, #2
 *   0x081f1736  b #0x81f14dc
 *   0x081f1738  movs r4, #3
 *   0x081f173a  b #0x81f14dc
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081ecfc4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081efdd4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081eff68(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081eff88(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081effd4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081f0080(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081f0142(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081f0178(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081f0514(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081f0558(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081f0830(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081f096c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081f0b4c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081f0cf8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081f0f8a(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081f4618(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081f4646(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081f4c8c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081f7474(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_081f1460(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L081f1460;
L081f1460:
    *(uint32_t *)(_frame + 992) = r4;
    *(uint32_t *)(_frame + 996) = r5;
    *(uint32_t *)(_frame + 1000) = r6;
    *(uint32_t *)(_frame + 1004) = r7;
    *(uint32_t *)(_frame + 1008) = r8;
    *(uint32_t *)(_frame + 1012) = r9;
    *(uint32_t *)(_frame + 1016) = r10;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = r0;
    r0 = ext_081f0f8a(r0, r1, r2, r3);
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r9 = r0;
    *(volatile uint8_t *)((_frame + 979)) = (uint8_t)r3;
    { int64_t _d = (int64_t)(r4) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000000u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081f1738;
L081f147a:
    r7 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    { int64_t _d = (int64_t)(r7) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000000u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081f1738;
L081f1482:
    r5 = 0x14230E48u;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5));
    { int64_t _d = (int64_t)(r2) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000000u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081f1738;
L081f148c:
    { int64_t _d = (int64_t)(r0) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000001u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r3 = r3 & 0xFFu;
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L081f1738;
L081f1496:
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 14));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 12));
    *(volatile uint32_t *)((_frame + 948)) = (uint32_t)r1;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 13));
    r1 = 0x06022C99u;
    r0 = 0x083393DCu;
    *(volatile uint32_t *)((_frame + 944)) = (uint32_t)r2;
    r2 = 0x00000003u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = (uint32_t)(uintptr_t)(_frame + 944) + 0x00000023u;
    r0 = ext_081f0178(r0, r1, r2, r3);
    r4 = r0;
    if (r0 != 0) goto L081f14dc;
L081f14b6:
    { int64_t _d = (int64_t)(r9) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r9) ^ (0x00000002u)) & ((r9) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r8 = *(volatile uint8_t *)((_frame + 979));
    r10 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 1));
    r6 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 2));
    r5 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5));
    if (!fZ) goto L081f15ae;
L081f14c8:
    r0 = ext_081effd4(r0, r1, r2, r3);
    r7 = r0;
    { int64_t _d = (int64_t)(r5) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000000u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081f172c;
L081f14d4:
    r0 = ext_081f0142(r0, r1, r2, r3);
    if (r0 != 0) goto L081f14e4;
L081f14da:
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L081f14dc:
    r0 = r4;
    r4 = *(uint32_t *)(_frame + 992);
    r5 = *(uint32_t *)(_frame + 996);
    r6 = *(uint32_t *)(_frame + 1000);
    r7 = *(uint32_t *)(_frame + 1004);
    r8 = *(uint32_t *)(_frame + 1008);
    r9 = *(uint32_t *)(_frame + 1012);
    r10 = *(uint32_t *)(_frame + 1016);
    return r0;
L081f14e4:
    r0 = r4;
    r0 = ext_081f0514(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081f1730;
L081f14f0:
    r3 = r6 + 0x0000000Du;
    r3 = r3 & 0xFFu;
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L081f1508;
L081f14fa:
    r3 = r6;
    r2 = r10;
    r1 = r7;
    r0 = r5;
    r0 = ext_081f0cf8(r0, r1, r2, r3);
    goto L081f14da;
L081f1508:
    r3 = (r6 & 0x000000FDu);
    { int64_t _d = (int64_t)(r3) - (0x000000F0u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x000000F0u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* itt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r3 = 0x00000000u;
    }
    if (fZ) {
        *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 11)) = (uint8_t)r3;
    }
    r3 = r6 + 0x0000000Fu;
    r3 = r3 & 0xFFu;
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* itt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((!fC || fZ)) {
        r2 = 0x00000000u;
    }
    if ((!fC || fZ)) {
        *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 10)) = (uint8_t)r2;
    }
    { int64_t _d = (int64_t)(r7) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000001u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081f152a;
L081f1526:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 15)) = (uint8_t)r7;
    goto L081f14da;
L081f152a:
    { int64_t _d = (int64_t)(r7) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000003u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081f155a;
L081f152e:
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L081f14da;
L081f1532:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 12));
    { int64_t _d = (int64_t)(r3) - (0x00000005u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000005u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081f14da;
L081f1538:
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)((_frame + 991)) = (uint8_t)r3;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 13));
    *(volatile uint8_t *)((_frame + 989)) = (uint8_t)r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 14));
    *(volatile uint8_t *)((_frame + 990)) = (uint8_t)r2;
    r0 = (uint32_t)(uintptr_t)(_frame + 944) + 0x00000028u;
    *(volatile uint32_t *)((_frame + 984)) = (uint32_t)r3;
    *(volatile uint8_t *)((_frame + 988)) = (uint8_t)r3;
    r0 = ext_081f0b4c(r0, r1, r2, r3);
L081f1556:
    r4 = r0;
    goto L081f14dc;
L081f155a:
    r0 = 0x00000003u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 13)) = (uint8_t)r10;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 14)) = (uint8_t)r6;
    r0 = ext_081f0080(r0, r1, r2, r3);
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 14));
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 13));
    r0 = ext_081f4618(r0, r1, r2, r3);
    r4 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 10));
    if (r4 == 0) goto L081f15a0;
L081f1572:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 13));
    *(volatile uint8_t *)((_frame + 984)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 14));
    *(volatile uint8_t *)((_frame + 985)) = (uint8_t)r3;
    r0 = ext_081ecfc4(r0, r1, r2, r3);
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 964)) = r3;
    *(volatile uint32_t *)((uint8_t *)((_frame + 964)) + 4) = r3;
    *(volatile uint32_t *)((_frame + 956)) = r0;
    *(volatile uint32_t *)((uint8_t *)((_frame + 956)) + 4) = r2;
    *(volatile uint32_t *)((_frame + 948)) = r3;
    *(volatile uint32_t *)((uint8_t *)((_frame + 948)) + 4) = r8;
    *(volatile uint32_t *)((_frame + 944)) = (uint32_t)r3;
    r1 = r2;
    r3 = 0x00000003u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 944) + 0x00000028u;
    r0 = ext_081f7474(r0, r1, r2, r3);
    r4 = r0;
L081f15a0:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 10));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081f1538;
L081f15a6:
    { int64_t _d = (int64_t)(r4) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000000u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081f1538;
L081f15aa:
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L081f16b2;
L081f15ae:
    r9 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7));
    r0 = ext_081effd4(r0, r1, r2, r3);
    *(volatile uint16_t *)((_frame + 980)) = (uint16_t)r4;
    r7 = r0;
    { int64_t _d = (int64_t)(r5) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000000u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081f172c;
L081f15c2:
    *(volatile uint8_t *)((_frame + 981)) = (uint8_t)r9;
    r0 = ext_081f0142(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081f14da;
L081f15ce:
    r0 = r4;
    r0 = ext_081f0514(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081f1730;
L081f15da:
    r3 = r6 + 0x0000000Du;
    r3 = r3 & 0xFFu;
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L081f160c;
L081f15e4:
    { int64_t _d = (int64_t)(r7) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000003u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081f15fc;
L081f15e8:
    r0 = 0x00000003u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 13)) = (uint8_t)r10;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 14)) = (uint8_t)r6;
    r0 = ext_081f0080(r0, r1, r2, r3);
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 14));
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 13));
    r0 = ext_081f4618(r0, r1, r2, r3);
L081f15fc:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 14));
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 13));
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081f4646(r0, r1, r2, r3);
    r0 = ext_081f0558(r0, r1, r2, r3);
    goto L081f14da;
L081f160c:
    r3 = (r6 & 0x000000FDu);
    { int64_t _d = (int64_t)(r3) - (0x000000F0u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x000000F0u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* itt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r2 = 0x00000000u;
    }
    if (fZ) {
        *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 11)) = (uint8_t)r2;
    }
    { int64_t _d = (int64_t)(r6) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000003u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081f1620;
L081f161c:
    { int64_t _d = (int64_t)(r6) - (0x000000F2u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x000000F2u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081f1624;
L081f1620:
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 10)) = (uint8_t)r2;
L081f1624:
    { int64_t _d = (int64_t)(r7) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000001u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081f1526;
L081f162a:
    { int64_t _d = (int64_t)(r7) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000003u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081f164c;
L081f162e:
    { int64_t _d = (int64_t)(r3) - (0x000000F0u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x000000F0u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081f14da;
L081f1634:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 12));
    { int64_t _d = (int64_t)(r3) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000003u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L081f14da;
L081f163e:
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)((_frame + 980)) = (uint8_t)r3;
L081f1644:
    r0 = (uint32_t)(uintptr_t)(_frame + 944) + 0x00000024u;
    r0 = ext_081f0830(r0, r1, r2, r3);
    goto L081f1556;
L081f164c:
    { int64_t _d = (int64_t)(r9) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r9) ^ (0x00000001u)) & ((r9) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081f16b6;
L081f1652:
    r0 = ext_081eff68(r0, r1, r2, r3);
    *(volatile uint8_t *)((_frame + 984)) = (uint8_t)r0;
    r0 = 0x00000003u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 13)) = (uint8_t)r10;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 14)) = (uint8_t)r6;
    r0 = ext_081f0080(r0, r1, r2, r3);
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 14));
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 13));
    r0 = ext_081f4618(r0, r1, r2, r3);
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 11));
    if (r0 == 0) goto L081f167a;
L081f1672:
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 14));
    r1 = r8;
    r0 = ext_081efdd4(r0, r1, r2, r3);
L081f167a:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 11));
    if (r3 == 0) goto L081f1680;
L081f167e:
    if (r0 == 0) goto L081f168c;
L081f1680:
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)((_frame + 980)) = (uint8_t)r3;
    r3 = 0x00000004u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 12)) = (uint8_t)r3;
    goto L081f1644;
L081f168c:
    r3 = *(volatile uint8_t *)((_frame + 984));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081f1680;
L081f1694:
    r3 = r0;
    r2 = 0x081F1301u;
    r1 = 0x0BB8u;
    r0 = (uint32_t)(uintptr_t)(_frame + 944) + 0x00000028u;
    r0 = ext_081f4c8c(r0, r1, r2, r3);
    r4 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081f1680;
L081f16a8:
    r0 = *(volatile uint8_t *)((_frame + 984));
    r0 = ext_081eff88(r0, r1, r2, r3);
    r3 = 0x00000003u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L081f16b2:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 12)) = (uint8_t)r3;
    goto L081f14dc;
L081f16b6:
    { int64_t _d = (int64_t)(r9) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r9) ^ (0x00000003u)) & ((r9) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081f1734;
L081f16bc:
    r0 = r9;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 13)) = (uint8_t)r10;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 14)) = (uint8_t)r6;
    r0 = ext_081f0080(r0, r1, r2, r3);
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 14));
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 13));
    r0 = ext_081f4618(r0, r1, r2, r3);
    r4 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 10));
    if (r4 == 0) goto L081f1700;
L081f16d4:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 13));
    *(volatile uint8_t *)((_frame + 984)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 14));
    *(volatile uint8_t *)((_frame + 985)) = (uint8_t)r3;
    r0 = ext_081ecfc4(r0, r1, r2, r3);
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000002u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 956)) = r0;
    *(volatile uint32_t *)((uint8_t *)((_frame + 956)) + 4) = r1;
    *(volatile uint32_t *)((_frame + 964)) = r2;
    *(volatile uint32_t *)((uint8_t *)((_frame + 964)) + 4) = r2;
    *(volatile uint32_t *)((_frame + 948)) = r2;
    *(volatile uint32_t *)((uint8_t *)((_frame + 948)) + 4) = r8;
    *(volatile uint32_t *)((_frame + 944)) = (uint32_t)r2;
    r3 = r9;
    r0 = (uint32_t)(uintptr_t)(_frame + 944) + 0x00000028u;
    r0 = ext_081f7474(r0, r1, r2, r3);
    r4 = r0;
L081f1700:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 10));
    if (r3 == 0) goto L081f170a;
L081f1704:
    { int64_t _d = (int64_t)(r4) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000000u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081f15aa;
L081f170a:
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)((_frame + 985)) = (uint8_t)r8;
    *(volatile uint8_t *)((_frame + 984)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 13));
    *(volatile uint8_t *)((_frame + 986)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 14));
    *(volatile uint8_t *)((_frame + 987)) = (uint8_t)r3;
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 12)) = (uint8_t)r3;
    r0 = (uint32_t)(uintptr_t)(_frame + 944) + 0x00000028u;
    r0 = ext_081f096c(r0, r1, r2, r3);
    goto L081f1556;
L081f172c:
    r4 = 0x0000000Bu;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L081f14dc;
L081f1730:
    r4 = 0x00000009u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L081f14dc;
L081f1734:
    r4 = 0x00000002u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L081f14dc;
L081f1738:
    r4 = 0x00000003u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L081f14dc;
    return r0;
}

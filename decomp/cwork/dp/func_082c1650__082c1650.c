/*
 * func_082c1650 — S865 CM4 image, flash 0x082C1650, 666 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x082c1650  push.w {r0, r1, r4, r5, r6, r7, r8, sb, sl, lr}
 *   0x082c1654  ldr r5, [pc, #0x294]
 *   0x082c1656  ldr r3, [r5]
 *   0x082c1658  ldrb.w sb, [r3, #4]
 *   0x082c165c  ldr.w r6, [r3, #0x2ac]
 *   0x082c1660  mov r4, r0
 *   0x082c1662  mov.w sl, #1
 *   0x082c1666  mov r1, r4
 *   0x082c1668  mov r0, sb
 *   0x082c166a  bl #0x82d2d38
 *   0x082c166e  cmp r0, #0
 *   0x082c1670  beq.w #0x82c18e6
 *   0x082c1674  ldrb r3, [r4]
 *   0x082c1676  cmp r3, #5
 *   0x082c1678  bhi.w #0x82c18d8
 *   0x082c167c  tbh [pc, r3, lsl #1]
 *   0x082c168c  movs r0, #7
 *   0x082c168e  bl #0x82cf654
 *   0x082c1692  ldr r3, [r5]
 *   0x082c1694  strh r0, [r4, #8]
 *   0x082c1696  ldrb r1, [r3, #5]
 *   0x082c1698  mov r0, r6
 *   0x082c169a  bl #0x82c1030
 *   0x082c169e  strb.w sl, [r4]
 *   0x082c16a2  b #0x82c1666
 *   0x082c16a4  ldr r3, [r4, #0xc]
 *   0x082c16a6  movs r2, #7
 *   0x082c16a8  movs r1, #0
 *   0x082c16aa  mov r0, sb
 *   0x082c16ac  bl #0x82cf614
 *   0x082c16b0  mov r0, r4
 *   0x082c16b2  ldr r6, [r5]
 *   0x082c16b4  bl #0x82d2e18
 *   0x082c16b8  ldrb r2, [r4, #1]
 *   0x082c16ba  mov r1, r0
 *   0x082c16bc  mov r0, r6
 *   0x082c16be  bl #0x82c0cfe
 *   0x082c16c2  ldr r3, [r5]
 *   0x082c16c4  ldrb r3, [r3, #5]
 *   0x082c16c6  cbnz r3, #0x82c16ee
 *   0x082c16c8  movs r0, #0xc
 *   0x082c16ca  bl #0x829b5d8
 *   0x082c16ce  mov r5, r0
 *   0x082c16d0  movs r0, #0x11
 *   0x082c16d2  bl #0x82abd62
 *   0x082c16d6  cmp r5, r0
 *   0x082c16d8  bls #0x82c16e2
 *   0x082c16da  movs r0, #0xc
 *   0x082c16dc  bl #0x829b5d8
 *   0x082c16e0  b #0x82c16e8
 *   0x082c16e2  movs r0, #0x11
 *   0x082c16e4  bl #0x82abd62
 *   0x082c16e8  strh r0, [r4, #8]
 *   0x082c16ea  movs r3, #2
 *   0x082c16ec  b #0x82c1732
 *   0x082c16ee  movs r0, #2
 *   0x082c16f0  bl #0x82cf654
 *   0x082c16f4  mov r5, r0
 *   0x082c16f6  movs r0, #3
 *   0x082c16f8  bl #0x82cf654
 *   0x082c16fc  cmp r5, r0
 *   0x082c16fe  ite hi
 *   0x082c1700  movs r0, #2
 *   0x082c1702  movs r0, #3
 *   0x082c1704  bl #0x82cf654
 *   0x082c1708  mov r5, r0
 *   0x082c170a  movs r0, #0x11
 *   0x082c170c  bl #0x82abd62
 *   0x082c1710  cmp r0, r5
 *   0x082c1712  bge #0x82c1738
 *   0x082c1714  movs r0, #2
 *   0x082c1716  bl #0x82cf654
 *   0x082c171a  mov r5, r0
 *   0x082c171c  movs r0, #3
 *   0x082c171e  bl #0x82cf654
 *   0x082c1722  cmp r5, r0
 *   0x082c1724  ite hi
 *   0x082c1726  movs r0, #2
 *   0x082c1728  movs r0, #3
 *   0x082c172a  bl #0x82cf654
 *   0x082c172e  strh r0, [r4, #8]
 *   0x082c1730  movs r3, #3
 *   0x082c1732  strb r3, [r4]
 *   0x082c1734  movs r0, #0
 *   0x082c1736  b #0x82c17c0
 *   0x082c1738  movs r0, #0x11
 *   0x082c173a  bl #0x82abd62
 *   0x082c173e  b #0x82c172e
 *   0x082c1740  ldr r0, [r5]
 *   0x082c1742  ldrb r1, [r4, #1]
 *   0x082c1744  movs r2, #0x2b
 *   0x082c1746  add.w r0, r0, #0x334
 *   0x082c174a  bl #0x82d2854
 *   0x082c174e  mov r7, r0
 *   0x082c1750  cbnz r0, #0x82c1762
 *   0x082c1752  ldr r0, [r5]
 *   0x082c1754  ldrb r1, [r4, #1]
 *   0x082c1756  movs r2, #0x2b
 *   0x082c1758  add.w r0, r0, #0x334
 *   0x082c175c  bl #0x82d285e
 *   0x082c1760  mov r7, r0
 *   0x082c1762  ldr r5, [r5]
 *   0x082c1764  cbz r7, #0x82c178c
 *   0x082c1766  mov r0, r4
 *   0x082c1768  bl #0x82d2e18
 *   0x082c176c  mov r1, r0
 *   0x082c176e  mov r0, r5
 *   0x082c1770  bl #0x829be28
 *   0x082c1774  movs r3, #0xff
 *   0x082c1776  strb.w r3, [r6, #0x34]
 *   0x082c177a  mov r0, r7
 *   0x082c177c  bl #0x8309150
 *   0x082c1780  movs r0, #0x11
 *   0x082c1782  bl #0x82abd62
 *   0x082c1786  movs r3, #4
 *   0x082c1788  strh r0, [r4, #8]
 *   0x082c178a  b #0x82c1732
 *   0x082c178c  ldrb r1, [r4, #1]
 *   0x082c178e  movs r2, #0x2b
 *   0x082c1790  add.w r0, r5, #0x334
 *   0x082c1794  bl #0x82d2868
 *   0x082c1798  mov r5, r0
 *   0x082c179a  cmp r0, #0
 *   0x082c179c  beq #0x82c1734
 *   0x082c179e  ldrh.w r8, [r0]
 *   0x082c17a2  add r8, r0
 *   0x082c17a4  mov r0, r4
 *   0x082c17a6  bl #0x82d2e18
 *   0x082c17aa  ldrb.w r2, [r8, #2]
 *   0x082c17ae  mov r1, r0
 *   0x082c17b0  mov r3, r7
 *   0x082c17b2  mov r0, r6
 *   0x082c17b4  bl #0x82c0d44
 *   0x082c17b8  mov r0, r5
 *   0x082c17ba  bl #0x8309150
 *   0x082c17be  movs r0, #2
 *   0x082c17c0  add sp, #8
 *   0x082c17c2  pop.w {r4, r5, r6, r7, r8, sb, sl, pc}
 *   0x082c17c6  ldrb r1, [r4, #1]
 *   0x082c17c8  ldr r0, [r5]
 *   0x082c17ca  movs r2, #1
 *   0x082c17cc  orr r1, r1, #0x56
 *   0x082c17d0  add.w r0, r0, #0x334
 *   0x082c17d4  bl #0x82d287c
 *   0x082c17d8  mov r7, r0
 *   0x082c17da  cmp r0, #0
 *   0x082c17dc  beq #0x82c187a
 *   0x082c17de  ldrh.w r8, [r0]
 *   0x082c17e2  add r8, r0
 *   0x082c17e4  ldrb.w r0, [r8, #5]
 *   0x082c17e8  bl #0x82c0c10
 *   0x082c17ec  ldrh.w r1, [r6, #0x2f]
 *   0x082c17f0  bl #0x82c0818
 *   0x082c17f4  cbz r0, #0x82c1838
 *   0x082c17f6  ldrb r2, [r6, #0x11]
 *   0x082c17f8  ldrb.w r3, [r8, #6]
 *   0x082c17fc  cmp r2, r3
 *   0x082c17fe  bne #0x82c1838
 *   0x082c1800  mov r1, r8
 *   0x082c1802  mov r0, r6
 *   0x082c1804  bl #0x82c10a4
 *   0x082c1808  ldr r0, [r5]
 *   0x082c180a  ldr r3, [r4, #0xc]
 *   0x082c180c  ldrb r0, [r0, #4]
 *   0x082c180e  movs r2, #2
 *   0x082c1810  movs r1, #1
 *   0x082c1812  bl #0x82cf614
 *   0x082c1816  ldrb r3, [r4, #1]
 *   0x082c1818  strb.w r3, [sp, #4]
 *   0x082c181c  mov r0, r4
 *   0x082c181e  movs r3, #0x2b
 *   0x082c1820  strb.w r3, [sp, #5]
 *   0x082c1824  bl #0x82d2e18
 *   0x082c1828  mov r1, r0
 *   0x082c182a  add r0, sp, #4
 *   0x082c182c  bl #0x82bb5fc
 *   0x082c1830  mov r0, r7
 *   0x082c1832  bl #0x8309150
 *   0x082c1836  b #0x82c16da
 *   0x082c1838  ldr r0, [r5]
 *   0x082c183a  ldr r3, [r4, #0xc]
 *   0x082c183c  ldrb r0, [r0, #4]
 *   0x082c183e  movs r2, #3
 *   0x082c1840  movs r1, #0
 *   0x082c1842  bl #0x82cf614
 *   0x082c1846  ldrb r3, [r4, #1]
 *   0x082c1848  strb.w r3, [sp, #4]
 *   0x082c184c  movs r3, #0x2b
 *   0x082c184e  strb.w r3, [sp, #5]
 *   0x082c1852  mov r0, r4
 *   0x082c1854  movs r3, #0x20
 *   0x082c1856  strb.w r3, [sp, #6]
 *   0x082c185a  bl #0x82d2e18
 *   0x082c185e  mov r1, r0
 *   0x082c1860  add r0, sp, #4
 *   0x082c1862  bl #0x82bb61c
 *   0x082c1866  mov r0, r7
 *   0x082c1868  bl #0x8309150
 *   0x082c186c  movs r0, #0x11
 *   0x082c186e  bl #0x82abd62
 *   0x082c1872  movs r3, #5
 *   0x082c1874  strh r0, [r4, #8]
 *   0x082c1876  strb r3, [r4]
 *   0x082c1878  b #0x82c1666
 *   0x082c187a  ldr r0, [r5]
 *   0x082c187c  ldrb r1, [r4, #1]
 *   0x082c187e  movs r2, #0x2b
 *   0x082c1880  add.w r0, r0, #0x334
 *   0x082c1884  b #0x82c1794
 *   0x082c1886  ldr r0, [r5]
 *   0x082c1888  movs r2, #6
 *   0x082c188a  movs r1, #0x14
 *   0x082c188c  add.w r0, r0, #0x334
 *   0x082c1890  bl #0x82d287c
 *   0x082c1894  mov r5, r0
 *   0x082c1896  cmp r0, #0
 *   0x082c1898  beq.w #0x82c1734
 *   0x082c189c  ldrh r3, [r0]
 *   0x082c189e  add r3, r0
 *   0x082c18a0  ldrb r3, [r3, #1]
 *   0x082c18a2  cbz r3, #0x82c18b0
 *   0x082c18a4  ldr r1, [pc, #0x48]
 *   0x082c18a6  ldr r0, [pc, #0x4c]
 *   0x082c18a8  movw r2, #0x757
 *   0x082c18ac  bl #0x8267dd4
 *   0x082c18b0  mov r0, r5
 *   0x082c18b2  bl #0x8309150
 *   0x082c18b6  mov r0, r4
 *   0x082c18b8  bl #0x82d2e18
 *   0x082c18bc  movs r3, #0
 *   0x082c18be  mov r1, r0
 *   0x082c18c0  mov r2, r3
 *   0x082c18c2  mov r0, r6
 *   0x082c18c4  bl #0x82c0d44
 *   0x082c18c8  b #0x82c17be
 *   0x082c18ca  mov r0, r4
 *   0x082c18cc  bl #0x82d2e18
 *   0x082c18d0  movs r3, #0
 *   0x082c18d2  mov r1, r0
 *   0x082c18d4  movs r2, #0x20
 *   0x082c18d6  b #0x82c18c2
 *   0x082c18d8  ldr r1, [pc, #0x14]
 *   0x082c18da  ldr r0, [pc, #0x18]
 *   0x082c18dc  mov.w r2, #0x780
 *   0x082c18e0  bl #0x8267dd4
 *   0x082c18e4  b #0x82c1734
 *   0x082c18e6  movs r0, #1
 *   0x082c18e8  b #0x82c17c0
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08267dd4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0829b5d8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0829be28(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082abd62(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082bb5fc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082bb61c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082c0818(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082c0c10(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082c0cfe(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082c0d44(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082c1030(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082c10a4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082cf614(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082cf654(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d2854(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d285e(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d2868(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d287c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d2d38(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d2e18(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309150(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_082c1650(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082c1650;
L082c1650:
    *(uint32_t *)(_frame + 984) = r0;
    *(uint32_t *)(_frame + 988) = r1;
    *(uint32_t *)(_frame + 992) = r4;
    *(uint32_t *)(_frame + 996) = r5;
    *(uint32_t *)(_frame + 1000) = r6;
    *(uint32_t *)(_frame + 1004) = r7;
    *(uint32_t *)(_frame + 1008) = r8;
    *(uint32_t *)(_frame + 1012) = r9;
    *(uint32_t *)(_frame + 1016) = r10;
    *(uint32_t *)(_frame + 1020) = lr_;
    r5 = 0x14242DCCu;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5));
    r9 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 4));
    r6 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 684));
    r4 = r0;
    r10 = 0x00000001u;
L082c1666:
    r1 = r4;
    r0 = r9;
    r0 = ext_082d2d38(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082c18e6;
L082c1674:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4));
    { int64_t _d = (int64_t)(r3) - (0x00000005u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000005u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L082c18d8;
L082c167c:
    switch (r3) {
    case 0: goto L082c168c;
    case 1: goto L082c16a4;
    case 2: goto L082c1740;
    case 3: goto L082c17c6;
    case 4: goto L082c1886;
    case 5: goto L082c18ca;
    default: return r0; }
L082c168c:
    r0 = 0x00000007u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082cf654(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 8)) = (uint16_t)r0;
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 5));
    r0 = r6;
    r0 = ext_082c1030(r0, r1, r2, r3);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4)) = (uint8_t)r10;
    goto L082c1666;
L082c16a4:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 12));
    r2 = 0x00000007u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r9;
    r0 = ext_082cf614(r0, r1, r2, r3);
    r0 = r4;
    r6 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5));
    r0 = ext_082d2e18(r0, r1, r2, r3);
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1));
    r1 = r0;
    r0 = r6;
    r0 = ext_082c0cfe(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 5));
    if (r3 != 0) goto L082c16ee;
L082c16c8:
    r0 = 0x0000000Cu;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0829b5d8(r0, r1, r2, r3);
    r5 = r0;
    r0 = 0x00000011u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082abd62(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r5) - (r0);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (r0)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L082c16e2;
L082c16da:
    r0 = 0x0000000Cu;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0829b5d8(r0, r1, r2, r3);
    goto L082c16e8;
L082c16e2:
    r0 = 0x00000011u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082abd62(r0, r1, r2, r3);
L082c16e8:
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 8)) = (uint16_t)r0;
    r3 = 0x00000002u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082c1732;
L082c16ee:
    r0 = 0x00000002u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082cf654(r0, r1, r2, r3);
    r5 = r0;
    r0 = 0x00000003u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082cf654(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r5) - (r0);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (r0)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((fC && !fZ)) {
        r0 = 0x00000002u;
    }
    if ((!fC || fZ)) {
        r0 = 0x00000003u;
    }
    r0 = ext_082cf654(r0, r1, r2, r3);
    r5 = r0;
    r0 = 0x00000011u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082abd62(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (r5);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (r5)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fN == fV)) goto L082c1738;
L082c1714:
    r0 = 0x00000002u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082cf654(r0, r1, r2, r3);
    r5 = r0;
    r0 = 0x00000003u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082cf654(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r5) - (r0);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (r0)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((fC && !fZ)) {
        r0 = 0x00000002u;
    }
    if ((!fC || fZ)) {
        r0 = 0x00000003u;
    }
    r0 = ext_082cf654(r0, r1, r2, r3);
L082c172e:
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 8)) = (uint16_t)r0;
    r3 = 0x00000003u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082c1732:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4)) = (uint8_t)r3;
L082c1734:
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082c17c0;
L082c1738:
    r0 = 0x00000011u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082abd62(r0, r1, r2, r3);
    goto L082c172e;
L082c1740:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5));
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1));
    r2 = 0x0000002Bu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r0 + 0x00000334u;
    r0 = ext_082d2854(r0, r1, r2, r3);
    r7 = r0;
    if (r0 != 0) goto L082c1762;
L082c1752:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5));
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1));
    r2 = 0x0000002Bu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r0 + 0x00000334u;
    r0 = ext_082d285e(r0, r1, r2, r3);
    r7 = r0;
L082c1762:
    r5 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5));
    if (r7 == 0) goto L082c178c;
L082c1766:
    r0 = r4;
    r0 = ext_082d2e18(r0, r1, r2, r3);
    r1 = r0;
    r0 = r5;
    r0 = ext_0829be28(r0, r1, r2, r3);
    r3 = 0x000000FFu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 52)) = (uint8_t)r3;
    r0 = r7;
    r0 = ext_08309150(r0, r1, r2, r3);
    r0 = 0x00000011u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082abd62(r0, r1, r2, r3);
    r3 = 0x00000004u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 8)) = (uint16_t)r0;
    goto L082c1732;
L082c178c:
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1));
    r2 = 0x0000002Bu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r5 + 0x00000334u;
L082c1794:
    r0 = ext_082d2868(r0, r1, r2, r3);
    r5 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082c1734;
L082c179e:
    r8 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0));
    r8 = r8 + r0;
    r0 = r4;
    r0 = ext_082d2e18(r0, r1, r2, r3);
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + 2));
    r1 = r0;
    r3 = r7;
    r0 = r6;
    r0 = ext_082c0d44(r0, r1, r2, r3);
    r0 = r5;
    r0 = ext_08309150(r0, r1, r2, r3);
L082c17be:
    r0 = 0x00000002u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082c17c0:
    r4 = *(uint32_t *)(_frame + 992);
    r5 = *(uint32_t *)(_frame + 996);
    r6 = *(uint32_t *)(_frame + 1000);
    r7 = *(uint32_t *)(_frame + 1004);
    r8 = *(uint32_t *)(_frame + 1008);
    r9 = *(uint32_t *)(_frame + 1012);
    r10 = *(uint32_t *)(_frame + 1016);
    return r0;
L082c17c6:
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1));
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5));
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (r1 | 0x00000056u);
    r0 = r0 + 0x00000334u;
    r0 = ext_082d287c(r0, r1, r2, r3);
    r7 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082c187a;
L082c17de:
    r8 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0));
    r8 = r8 + r0;
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + 5));
    r0 = ext_082c0c10(r0, r1, r2, r3);
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6 + 47));
    r0 = ext_082c0818(r0, r1, r2, r3);
    if (r0 == 0) goto L082c1838;
L082c17f6:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 17));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + 6));
    { int64_t _d = (int64_t)(r2) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r3)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082c1838;
L082c1800:
    r1 = r8;
    r0 = r6;
    r0 = ext_082c10a4(r0, r1, r2, r3);
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 12));
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 4));
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082cf614(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1));
    *(volatile uint8_t *)((_frame + 988)) = (uint8_t)r3;
    r0 = r4;
    r3 = 0x0000002Bu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)((_frame + 989)) = (uint8_t)r3;
    r0 = ext_082d2e18(r0, r1, r2, r3);
    r1 = r0;
    r0 = (uint32_t)(uintptr_t)(_frame + 984) + 0x00000004u;
    r0 = ext_082bb5fc(r0, r1, r2, r3);
    r0 = r7;
    r0 = ext_08309150(r0, r1, r2, r3);
    goto L082c16da;
L082c1838:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 12));
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 4));
    r2 = 0x00000003u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082cf614(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1));
    *(volatile uint8_t *)((_frame + 988)) = (uint8_t)r3;
    r3 = 0x0000002Bu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)((_frame + 989)) = (uint8_t)r3;
    r0 = r4;
    r3 = 0x00000020u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)((_frame + 990)) = (uint8_t)r3;
    r0 = ext_082d2e18(r0, r1, r2, r3);
    r1 = r0;
    r0 = (uint32_t)(uintptr_t)(_frame + 984) + 0x00000004u;
    r0 = ext_082bb61c(r0, r1, r2, r3);
    r0 = r7;
    r0 = ext_08309150(r0, r1, r2, r3);
    r0 = 0x00000011u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082abd62(r0, r1, r2, r3);
    r3 = 0x00000005u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 8)) = (uint16_t)r0;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4)) = (uint8_t)r3;
    goto L082c1666;
L082c187a:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5));
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1));
    r2 = 0x0000002Bu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r0 + 0x00000334u;
    goto L082c1794;
L082c1886:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5));
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000014u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r0 + 0x00000334u;
    r0 = ext_082d287c(r0, r1, r2, r3);
    r5 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082c1734;
L082c189c:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0));
    r3 = r3 + r0;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 1));
    if (r3 == 0) goto L082c18b0;
L082c18a4:
    r1 = 0x0832FF4Eu;
    r0 = 0x0832E881u;
    r2 = 0x0757u;
    r0 = ext_08267dd4(r0, r1, r2, r3);
L082c18b0:
    r0 = r5;
    r0 = ext_08309150(r0, r1, r2, r3);
    r0 = r4;
    r0 = ext_082d2e18(r0, r1, r2, r3);
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r0;
    r2 = r3;
L082c18c2:
    r0 = r6;
    r0 = ext_082c0d44(r0, r1, r2, r3);
    goto L082c17be;
L082c18ca:
    r0 = r4;
    r0 = ext_082d2e18(r0, r1, r2, r3);
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r0;
    r2 = 0x00000020u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082c18c2;
L082c18d8:
    r1 = 0x0832FF4Eu;
    r0 = 0x0832E881u;
    r2 = 0x00000780u;
    r0 = ext_08267dd4(r0, r1, r2, r3);
    goto L082c1734;
L082c18e6:
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082c17c0;
    return r0;
}

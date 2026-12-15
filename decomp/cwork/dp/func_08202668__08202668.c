/*
 * func_08202668 — S865 CM4 image, flash 0x08202668, 578 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x08202668  push.w {r4, r5, r6, r7, r8, sb, sl, fp, lr}
 *   0x0820266c  sub sp, #0x34
 *   0x0820266e  movs r3, #0
 *   0x08202670  mov r4, r0
 *   0x08202672  movs r2, #1
 *   0x08202674  add r1, sp, #0x14
 *   0x08202676  mov.w r0, #0x100
 *   0x0820267a  str r3, [sp, #0x14]
 *   0x0820267c  strh.w r3, [sp, #0x18]
 *   0x08202680  bl #0x81ff2dc
 *   0x08202684  cbnz r0, #0x8202692
 *   0x08202686  ldr r1, [pc, #0x224]
 *   0x08202688  movs r2, #0x7b
 *   0x0820268a  add.w r0, r1, #0x5b
 *   0x0820268e  bl #0x8267e20
 *   0x08202692  movs r3, #0
 *   0x08202694  str r3, [sp, #0x1c]
 *   0x08202696  strh.w r3, [sp, #0x20]
 *   0x0820269a  bl #0x8221a30
 *   0x0820269e  add r1, sp, #0x14
 *   0x082026a0  mov r8, r0
 *   0x082026a2  movs r0, #1
 *   0x082026a4  bl #0x81fed7c
 *   0x082026a8  mov r5, r0
 *   0x082026aa  bl #0x821e998
 *   0x082026ae  mov r1, r0
 *   0x082026b0  movs r0, #1
 *   0x082026b2  bl #0x81fed7c
 *   0x082026b6  mov r7, r0
 *   0x082026b8  cbz r4, #0x82026c4
 *   0x082026ba  ldrb r3, [r4, #4]
 *   0x082026bc  cmp r3, #0x40
 *   0x082026be  beq #0x82026d0
 *   0x082026c0  cmp r3, #0x20
 *   0x082026c2  beq #0x82026d0
 *   0x082026c4  ldr r1, [pc, #0x1e8]
 *   0x082026c6  movs r2, #0x81
 *   0x082026c8  add.w r0, r1, #0x5b
 *   0x082026cc  bl #0x8267e20
 *   0x082026d0  ldrb r3, [r4, #0x11]
 *   0x082026d2  str r3, [sp, #8]
 *   0x082026d4  ldrb r3, [r4, #0x10]
 *   0x082026d6  str r3, [sp, #4]
 *   0x082026d8  ldr r3, [r4]
 *   0x082026da  ldr r1, [pc, #0x1d8]
 *   0x082026dc  ldr r3, [r3]
 *   0x082026de  str r3, [sp]
 *   0x082026e0  ldr r0, [pc, #0x1d4]
 *   0x082026e2  ldrb r3, [r4, #4]
 *   0x082026e4  movs r2, #4
 *   0x082026e6  bl #0x8309260
 *   0x082026ea  cbz r5, #0x82026ee
 *   0x082026ec  cbnz r7, #0x82026fa
 *   0x082026ee  ldr r1, [pc, #0x1cc]
 *   0x082026f0  movs r2, #0x84
 *   0x082026f2  add.w r0, r1, #0x5b
 *   0x082026f6  bl #0x8267e20
 *   0x082026fa  bl #0x821e998
 *   0x082026fe  movs r2, #6
 *   0x08202700  mov r1, r0
 *   0x08202702  add r0, sp, #0x1c
 *   0x08202704  bl #0x820c1e6
 *   0x08202708  movs r3, #1
 *   0x0820270a  strb r3, [r7, #0x13]
 *   0x0820270c  ldrb r3, [r4, #4]
 *   0x0820270e  cmp r3, #0x40
 *   0x08202710  bne #0x82027b8
 *   0x08202712  movs r6, #0
 *   0x08202714  movs r2, #6
 *   0x08202716  add r1, sp, #0x1c
 *   0x08202718  add.w r0, r5, #0xc
 *   0x0820271c  bl #0x820c1e6
 *   0x08202720  strd r6, r6, [r5, #0x2c]
 *   0x08202724  mov.w r3, #0x100
 *   0x08202728  ldr.w fp, [pc, #0x1a4]
 *   0x0820272c  ldr.w sl, [pc, #0x1a4]
 *   0x08202730  str r3, [r5, #0x20]
 *   0x08202732  strb r6, [r5, #0x13]
 *   0x08202734  movs r3, #0x34
 *   0x08202736  ldr.w r2, [fp]
 *   0x0820273a  ldrb r2, [r2]
 *   0x0820273c  cmp r2, r6
 *   0x0820273e  bhi #0x820277c
 *   0x08202740  movs r2, #6
 *   0x08202742  mov r1, r8
 *   0x08202744  add.w r0, r7, #0xc
 *   0x08202748  bl #0x820c1e6
 *   0x0820274c  mov r0, r8
 *   0x0820274e  bl #0x82219dc
 *   0x08202752  add r0, sp, #0x1c
 *   0x08202754  bl #0x8221a10
 *   0x08202758  ldrb r3, [r4, #4]
 *   0x0820275a  cmp r3, #0x40
 *   0x0820275c  ite eq
 *   0x0820275e  movs r0, #0x20
 *   0x08202760  movs r0, #0x40
 *   0x08202762  bl #0x8221b50
 *   0x08202766  mov.w sb, #1
 *   0x0820276a  ldr r0, [r4]
 *   0x0820276c  ldrb r1, [r4, #0x11]
 *   0x0820276e  mov r2, sb
 *   0x08202770  bl #0x81fe89c
 *   0x08202774  movs r0, #0
 *   0x08202776  add sp, #0x34
 *   0x08202778  pop.w {r4, r5, r6, r7, r8, sb, sl, fp, pc}
 *   0x0820277c  ldr.w r1, [sl]
 *   0x08202780  mul sb, r3, r6
 *   0x08202784  add.w sb, sb, #0xac
 *   0x08202788  add r1, sb
 *   0x0820278a  cmp r1, r7
 *   0x0820278c  beq #0x82027b4
 *   0x0820278e  cmp r1, r5
 *   0x08202790  beq #0x82027b4
 *   0x08202792  movs r0, #0
 *   0x08202794  bl #0x81fec5c
 *   0x08202798  ldr.w r1, [sl]
 *   0x0820279c  movs r0, #1
 *   0x0820279e  add r1, sb
 *   0x082027a0  bl #0x81fec5c
 *   0x082027a4  ldr.w r0, [sl]
 *   0x082027a8  movs r2, #0x34
 *   0x082027aa  movs r1, #0
 *   0x082027ac  add r0, sb
 *   0x082027ae  bl #0x820c1fc
 *   0x082027b2  movs r3, #0x34
 *   0x082027b4  adds r6, #1
 *   0x082027b6  b #0x8202736
 *   0x082027b8  ldr r6, [r4, #0xc]
 *   0x082027ba  cbnz r6, #0x82027c8
 *   0x082027bc  ldr r1, [pc, #0x100]
 *   0x082027be  movs r2, #0x9f
 *   0x082027c0  add.w r0, r1, #0x5b
 *   0x082027c4  bl #0x8267e20
 *   0x082027c8  ldrb r3, [r4, #0x11]
 *   0x082027ca  ldrb.w sb, [r6, #4]
 *   0x082027ce  cmp r3, #0
 *   0x082027d0  beq #0x8202862
 *   0x082027d2  ldr r1, [r4]
 *   0x082027d4  movs r2, #6
 *   0x082027d6  add.w r0, r5, #0xc
 *   0x082027da  bl #0x820c1e6
 *   0x082027de  ldr r3, [r6]
 *   0x082027e0  str r3, [r5, #0x20]
 *   0x082027e2  movw r3, #0x105
 *   0x082027e6  strh r3, [r5, #0x12]
 *   0x082027e8  movs r2, #6
 *   0x082027ea  mov r1, r8
 *   0x082027ec  add.w r0, r7, #0xc
 *   0x082027f0  bl #0x820c1e6
 *   0x082027f4  mov r0, r8
 *   0x082027f6  bl #0x82219dc
 *   0x082027fa  add r0, sp, #0x1c
 *   0x082027fc  bl #0x8221a10
 *   0x08202800  ldrb r3, [r4, #4]
 *   0x08202802  cmp r3, #0x40
 *   0x08202804  ite eq
 *   0x08202806  movs r0, #0x20
 *   0x08202808  movs r0, #0x40
 *   0x0820280a  bl #0x8221b50
 *   0x0820280e  ldr r3, [r6, #0x10]
 *   0x08202810  cbz r3, #0x8202832
 *   0x08202812  movs r2, #6
 *   0x08202814  add.w r1, r6, #8
 *   0x08202818  add r0, sp, #0x24
 *   0x0820281a  bl #0x820c1e6
 *   0x0820281e  ldr r3, [r6, #0x10]
 *   0x08202820  ldr r0, [pc, #0x94]
 *   0x08202822  ldr r1, [pc, #0xa0]
 *   0x08202824  str r3, [sp, #0x2c]
 *   0x08202826  movs r2, #0
 *   0x08202828  bl #0x8309260
 *   0x0820282c  add r0, sp, #0x24
 *   0x0820282e  bl #0x81ff8f0
 *   0x08202832  ldr r3, [r6, #0x1c]
 *   0x08202834  cbz r3, #0x8202856
 *   0x08202836  movs r2, #6
 *   0x08202838  add.w r1, r6, #0x14
 *   0x0820283c  add r0, sp, #0x24
 *   0x0820283e  bl #0x820c1e6
 *   0x08202842  ldr r3, [r6, #0x1c]
 *   0x08202844  ldr r0, [pc, #0x70]
 *   0x08202846  ldr r1, [pc, #0x7c]
 *   0x08202848  str r3, [sp, #0x2c]
 *   0x0820284a  movs r2, #0
 *   0x0820284c  bl #0x8309260
 *   0x08202850  add r0, sp, #0x24
 *   0x08202852  bl #0x81ff8f0
 *   0x08202856  movs r2, #0x20
 *   0x08202858  movs r1, #0
 *   0x0820285a  ldr r0, [pc, #0x6c]
 *   0x0820285c  bl #0x820c1fc
 *   0x08202860  b #0x820276a
 *   0x08202862  add r1, sp, #0x24
 *   0x08202864  movs r0, #1
 *   0x08202866  str r3, [sp, #0x24]
 *   0x08202868  strh.w r3, [sp, #0x28]
 *   0x0820286c  bl #0x81fed7c
 *   0x08202870  mov r5, r0
 *   0x08202872  cbnz r0, #0x8202880
 *   0x08202874  ldr r1, [pc, #0x54]
 *   0x08202876  movs r2, #0xaf
 *   0x08202878  add.w r0, r1, #0x5b
 *   0x0820287c  bl #0x8267e20
 *   0x08202880  ldr r1, [r4]
 *   0x08202882  movs r2, #6
 *   0x08202884  add.w r0, r5, #0xc
 *   0x08202888  bl #0x820c1e6
 *   0x0820288c  ldr r0, [r4]
 *   0x0820288e  bl #0x82752d4
 *   0x08202892  str r0, [r5, #8]
 *   0x08202894  ldr r3, [r6]
 *   0x08202896  str r3, [r5, #0x20]
 *   0x08202898  movs r2, #1
 *   0x0820289a  movw r3, #0x105
 *   0x0820289e  strh r3, [r5, #0x12]
 *   0x082028a0  mov r1, r5
 *   0x082028a2  mov r0, r2
 *   0x082028a4  bl #0x81febf4
 *   0x082028a8  b #0x820280e
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fe89c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081febf4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fec5c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fed7c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081ff2dc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081ff8f0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820c1e6(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820c1fc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0821e998(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082219dc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08221a10(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08221a30(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08221b50(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08267e20(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082752d4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_08202668(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08202668;
L08202668:
    *(uint32_t *)(_frame + 988) = r4;
    *(uint32_t *)(_frame + 992) = r5;
    *(uint32_t *)(_frame + 996) = r6;
    *(uint32_t *)(_frame + 1000) = r7;
    *(uint32_t *)(_frame + 1004) = r8;
    *(uint32_t *)(_frame + 1008) = r9;
    *(uint32_t *)(_frame + 1012) = r10;
    *(uint32_t *)(_frame + 1016) = r11;
    *(uint32_t *)(_frame + 1020) = lr_;
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = r0;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (uint32_t)(uintptr_t)(_frame + 936) + 0x00000014u;
    r0 = 0x00000100u;
    *(volatile uint32_t *)((_frame + 956)) = (uint32_t)r3;
    *(volatile uint16_t *)((_frame + 960)) = (uint16_t)r3;
    r0 = ext_081ff2dc(r0, r1, r2, r3);
    if (r0 != 0) goto L08202692;
L08202686:
    r1 = 0x06061D8Cu;
    r2 = 0x0000007Bu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r1 + 0x0000005Bu;
    r0 = ext_08267e20(r0, r1, r2, r3);
L08202692:
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 964)) = (uint32_t)r3;
    *(volatile uint16_t *)((_frame + 968)) = (uint16_t)r3;
    r0 = ext_08221a30(r0, r1, r2, r3);
    r1 = (uint32_t)(uintptr_t)(_frame + 936) + 0x00000014u;
    r8 = r0;
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fed7c(r0, r1, r2, r3);
    r5 = r0;
    r0 = ext_0821e998(r0, r1, r2, r3);
    r1 = r0;
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fed7c(r0, r1, r2, r3);
    r7 = r0;
    if (r4 == 0) goto L082026c4;
L082026ba:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    { int64_t _d = (int64_t)(r3) - (0x00000040u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000040u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082026d0;
L082026c0:
    { int64_t _d = (int64_t)(r3) - (0x00000020u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000020u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082026d0;
L082026c4:
    r1 = 0x06061E17u;
    r2 = 0x00000081u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r1 + 0x0000005Bu;
    r0 = ext_08267e20(r0, r1, r2, r3);
L082026d0:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 17));
    *(volatile uint32_t *)((_frame + 944)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 16));
    *(volatile uint32_t *)((_frame + 940)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4));
    r1 = 0x06061ED1u;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    *(volatile uint32_t *)((_frame + 936)) = (uint32_t)r3;
    r0 = 0x08338C50u;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    r2 = 0x00000004u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    if (r5 == 0) goto L082026ee;
L082026ec:
    if (r7 != 0) goto L082026fa;
L082026ee:
    r1 = 0x06061F34u;
    r2 = 0x00000084u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r1 + 0x0000005Bu;
    r0 = ext_08267e20(r0, r1, r2, r3);
L082026fa:
    r0 = ext_0821e998(r0, r1, r2, r3);
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r0;
    r0 = (uint32_t)(uintptr_t)(_frame + 936) + 0x0000001Cu;
    r0 = ext_0820c1e6(r0, r1, r2, r3);
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 19)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    { int64_t _d = (int64_t)(r3) - (0x00000040u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000040u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082027b8;
L08202712:
    r6 = 0x00000000u;
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (uint32_t)(uintptr_t)(_frame + 936) + 0x0000001Cu;
    r0 = r5 + 0x0000000Cu;
    r0 = ext_0820c1e6(r0, r1, r2, r3);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 44)) = r6;
    *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r5 + 44)) + 4) = r6;
    r3 = 0x00000100u;
    r11 = 0x14231F4Cu;
    r10 = 0x14231F50u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 32)) = (uint32_t)r3;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 19)) = (uint8_t)r6;
    r3 = 0x00000034u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L08202736:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r11));
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2));
    { int64_t _d = (int64_t)(r2) - (r6);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r6)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L0820277c;
L08202740:
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r8;
    r0 = r7 + 0x0000000Cu;
    r0 = ext_0820c1e6(r0, r1, r2, r3);
    r0 = r8;
    r0 = ext_082219dc(r0, r1, r2, r3);
    r0 = (uint32_t)(uintptr_t)(_frame + 936) + 0x0000001Cu;
    r0 = ext_08221a10(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    { int64_t _d = (int64_t)(r3) - (0x00000040u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000040u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r0 = 0x00000020u;
    }
    if (!fZ) {
        r0 = 0x00000040u;
    }
    r0 = ext_08221b50(r0, r1, r2, r3);
    r9 = 0x00000001u;
L0820276a:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4));
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 17));
    r2 = r9;
    r0 = ext_081fe89c(r0, r1, r2, r3);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = *(uint32_t *)(_frame + 988);
    r5 = *(uint32_t *)(_frame + 992);
    r6 = *(uint32_t *)(_frame + 996);
    r7 = *(uint32_t *)(_frame + 1000);
    r8 = *(uint32_t *)(_frame + 1004);
    r9 = *(uint32_t *)(_frame + 1008);
    r10 = *(uint32_t *)(_frame + 1012);
    r11 = *(uint32_t *)(_frame + 1016);
    return r0;
L0820277c:
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r10));
    r9 = r3 * r6;
    r9 = r9 + 0x000000ACu;
    r1 = r1 + r9;
    { int64_t _d = (int64_t)(r1) - (r7);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (r7)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082027b4;
L0820278e:
    { int64_t _d = (int64_t)(r1) - (r5);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (r5)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082027b4;
L08202792:
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fec5c(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r10));
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r1 + r9;
    r0 = ext_081fec5c(r0, r1, r2, r3);
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r10));
    r2 = 0x00000034u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r0 + r9;
    r0 = ext_0820c1fc(r0, r1, r2, r3);
    r3 = 0x00000034u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082027b4:
    { uint64_t _s = (uint64_t)(r6) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r6) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
    goto L08202736;
L082027b8:
    r6 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 12));
    if (r6 != 0) goto L082027c8;
L082027bc:
    r1 = 0x06061FE5u;
    r2 = 0x0000009Fu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r1 + 0x0000005Bu;
    r0 = ext_08267e20(r0, r1, r2, r3);
L082027c8:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 17));
    r9 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 4));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08202862;
L082027d2:
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4));
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r5 + 0x0000000Cu;
    r0 = ext_0820c1e6(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 32)) = (uint32_t)r3;
    r3 = 0x0105u;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 18)) = (uint16_t)r3;
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r8;
    r0 = r7 + 0x0000000Cu;
    r0 = ext_0820c1e6(r0, r1, r2, r3);
    r0 = r8;
    r0 = ext_082219dc(r0, r1, r2, r3);
    r0 = (uint32_t)(uintptr_t)(_frame + 936) + 0x0000001Cu;
    r0 = ext_08221a10(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    { int64_t _d = (int64_t)(r3) - (0x00000040u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000040u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r0 = 0x00000020u;
    }
    if (!fZ) {
        r0 = 0x00000040u;
    }
    r0 = ext_08221b50(r0, r1, r2, r3);
L0820280e:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 16));
    if (r3 == 0) goto L08202832;
L08202812:
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r6 + 0x00000008u;
    r0 = (uint32_t)(uintptr_t)(_frame + 936) + 0x00000024u;
    r0 = ext_0820c1e6(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 16));
    r0 = 0x08338C50u;
    r1 = 0x0606207Au;
    *(volatile uint32_t *)((_frame + 980)) = (uint32_t)r3;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = (uint32_t)(uintptr_t)(_frame + 936) + 0x00000024u;
    r0 = ext_081ff8f0(r0, r1, r2, r3);
L08202832:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 28));
    if (r3 == 0) goto L08202856;
L08202836:
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r6 + 0x00000014u;
    r0 = (uint32_t)(uintptr_t)(_frame + 936) + 0x00000024u;
    r0 = ext_0820c1e6(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 28));
    r0 = 0x08338C50u;
    r1 = 0x0606207Au;
    *(volatile uint32_t *)((_frame + 980)) = (uint32_t)r3;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = (uint32_t)(uintptr_t)(_frame + 936) + 0x00000024u;
    r0 = ext_081ff8f0(r0, r1, r2, r3);
L08202856:
    r2 = 0x00000020u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x14232004u;
    r0 = ext_0820c1fc(r0, r1, r2, r3);
    goto L0820276a;
L08202862:
    r1 = (uint32_t)(uintptr_t)(_frame + 936) + 0x00000024u;
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 972)) = (uint32_t)r3;
    *(volatile uint16_t *)((_frame + 976)) = (uint16_t)r3;
    r0 = ext_081fed7c(r0, r1, r2, r3);
    r5 = r0;
    if (r0 != 0) goto L08202880;
L08202874:
    r1 = 0x060620E3u;
    r2 = 0x000000AFu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r1 + 0x0000005Bu;
    r0 = ext_08267e20(r0, r1, r2, r3);
L08202880:
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4));
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r5 + 0x0000000Cu;
    r0 = ext_0820c1e6(r0, r1, r2, r3);
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4));
    r0 = ext_082752d4(r0, r1, r2, r3);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 8)) = (uint32_t)r0;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 32)) = (uint32_t)r3;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = 0x0105u;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 18)) = (uint16_t)r3;
    r1 = r5;
    r0 = r2;
    r0 = ext_081febf4(r0, r1, r2, r3);
    goto L0820280e;
    return r0;
}

/*
 * fn_082f85f8 — S865 CM4 image, flash 0x082F85F8, 482 bytes.
 * GENERATED candidate (tools/gen_band.py, sim backend) from
 * the original:
 *   0x082f85f8  push.w {r4, r5, r6, r7, r8, sb, sl, fp, lr}
 *   0x082f85fc  sub sp, #0x24
 *   0x082f85fe  mov sl, r3
 *   0x082f8600  movs r3, #0
 *   0x082f8602  strd r1, r2, [sp, #0xc]
 *   0x082f8606  mov r7, r0
 *   0x082f8608  str r3, [sp, #0x1c]
 *   0x082f860a  cmp r0, #0x12
 *   0x082f860c  bhi #0x82f8648
 *   0x082f860e  tbb [pc, r0]
 *   0x082f8626  mov.w r3, #0x1e0
 *   0x082f862a  str r3, [sp, #0x18]
 *   0x082f862c  movs r4, #1
 *   0x082f862e  movw r5, #0xe208
 *   0x082f8632  sub.w r3, r7, #8
 *   0x082f8636  mov.w sb, #0
 *   0x082f863a  uxtb r3, r3
 *   0x082f863c  mov fp, sb
 *   0x082f863e  str r3, [sp, #0x14]
 *   0x082f8640  uxtb.w r6, sb
 *   0x082f8644  cmp r6, r4
 *   0x082f8646  blo #0x82f8740
 *   0x082f8648  add sp, #0x24
 *   0x082f864a  pop.w {r4, r5, r6, r7, r8, sb, sl, fp, pc}
 *   0x082f864e  mov.w r3, #0x1e0
 *   0x082f8652  str r3, [sp, #0x18]
 *   0x082f8654  movs r4, #1
 *   0x082f8656  movw r5, #0xe209
 *   0x082f865a  b #0x82f8632
 *   0x082f865c  mov.w r3, #0x200
 *   0x082f8660  str r3, [sp, #0x18]
 *   0x082f8662  movs r4, #4
 *   0x082f8664  movw r5, #0xe20a
 *   0x082f8668  b #0x82f8632
 *   0x082f866a  mov.w r3, #0x200
 *   0x082f866e  str r3, [sp, #0x18]
 *   0x082f8670  movs r4, #4
 *   0x082f8672  movw r5, #0xe20e
 *   0x082f8676  b #0x82f8632
 *   0x082f8678  mov.w r3, #0x200
 *   0x082f867c  str r3, [sp, #0x18]
 *   0x082f867e  movs r4, #4
 *   0x082f8680  movw r5, #0xe212
 *   0x082f8684  b #0x82f8632
 *   0x082f8686  mov.w r3, #0x200
 *   0x082f868a  str r3, [sp, #0x18]
 *   0x082f868c  movs r4, #4
 *   0x082f868e  movw r5, #0xe216
 *   0x082f8692  b #0x82f8632
 *   0x082f8694  movs r3, #0x14
 *   0x082f8696  str r3, [sp, #0x18]
 *   0x082f8698  movs r4, #1
 *   0x082f869a  movw r5, #0xe21a
 *   0x082f869e  b #0x82f8632
 *   0x082f86a0  mov.w r3, #0x200
 *   0x082f86a4  str r3, [sp, #0x18]
 *   0x082f86a6  movs r4, #4
 *   0x082f86a8  mov.w r5, #0xe200
 *   0x082f86ac  b #0x82f8632
 *   0x082f86ae  mov.w r3, #0x200
 *   0x082f86b2  str r3, [sp, #0x18]
 *   0x082f86b4  movs r4, #3
 *   0x082f86b6  movw r5, #0xe220
 *   0x082f86ba  b #0x82f8632
 *   0x082f86bc  mov.w r3, #0x200
 *   0x082f86c0  str r3, [sp, #0x18]
 *   0x082f86c2  movs r4, #3
 *   0x082f86c4  movw r5, #0xe223
 *   0x082f86c8  b #0x82f8632
 *   0x082f86ca  mov.w r3, #0x200
 *   0x082f86ce  str r3, [sp, #0x18]
 *   0x082f86d0  movs r4, #3
 *   0x082f86d2  movw r5, #0xe230
 *   0x082f86d6  b #0x82f8632
 *   0x082f86d8  mov.w r3, #0x200
 *   0x082f86dc  str r3, [sp, #0x18]
 *   0x082f86de  movs r4, #3
 *   0x082f86e0  movw r5, #0xe233
 *   0x082f86e4  b #0x82f8632
 *   0x082f86e6  mov.w r3, #0x200
 *   0x082f86ea  str r3, [sp, #0x18]
 *   0x082f86ec  movs r4, #3
 *   0x082f86ee  movw r5, #0xe229
 *   0x082f86f2  b #0x82f8632
 *   0x082f86f4  mov.w r3, #0x200
 *   0x082f86f8  str r3, [sp, #0x18]
 *   0x082f86fa  movs r4, #3
 *   0x082f86fc  movw r5, #0xe22c
 *   0x082f8700  b #0x82f8632
 *   0x082f8702  mov.w r3, #0x194
 *   0x082f8706  str r3, [sp, #0x18]
 *   0x082f8708  movs r4, #1
 *   0x082f870a  b #0x82f86d2
 *   0x082f870c  mov.w r3, #0x200
 *   0x082f8710  str r3, [sp, #0x18]
 *   0x082f8712  movs r4, #1
 *   0x082f8714  movw r5, #0xe21b
 *   0x082f8718  b #0x82f8632
 *   0x082f871a  movs r3, #0x54
 *   0x082f871c  str r3, [sp, #0x18]
 *   0x082f871e  movs r4, #4
 *   0x082f8720  movw r5, #0xe21c
 *   0x082f8724  b #0x82f8632
 *   0x082f8726  movs r3, #0x14
 *   0x082f8728  str r3, [sp, #0x18]
 *   0x082f872a  movs r4, #1
 *   0x082f872c  movw r5, #0xe236
 *   0x082f8730  b #0x82f8632
 *   0x082f8732  mov.w r3, #0x190
 *   0x082f8736  str r3, [sp, #0x18]
 *   0x082f8738  movs r4, #1
 *   0x082f873a  movw r5, #0xe8fc
 *   0x082f873e  b #0x82f8632
 *   0x082f8740  cmp r6, #1
 *   0x082f8742  beq #0x82f87ac
 *   0x082f8744  cmp r6, #2
 *   0x082f8746  bne #0x82f8756
 *   0x082f8748  ldr r3, [sp, #0x14]
 *   0x082f874a  cmp r3, #5
 *   0x082f874c  bhi #0x82f8752
 *   0x082f874e  movs r3, #0xb5
 *   0x082f8750  str r3, [sp, #0x18]
 *   0x082f8752  mov r8, sl
 *   0x082f8754  b #0x82f8762
 *   0x082f8756  ldr r3, [sp, #0xc]
 *   0x082f8758  cmp r6, #3
 *   0x082f875a  ite ne
 *   0x082f875c  mov r8, r3
 *   0x082f875e  mov.w r8, #0
 *   0x082f8762  add r6, r5
 *   0x082f8764  uxth r6, r6
 *   0x082f8766  add r1, sp, #0x1c
 *   0x082f8768  mov r0, r6
 *   0x082f876a  bl #0x82357ec
 *   0x082f876e  ldr r3, [sp, #0x1c]
 *   0x082f8770  cbnz r0, #0x82f8774
 *   0x082f8772  cbnz r3, #0x82f8786
 *   0x082f8774  str r3, [sp]
 *   0x082f8776  ldr r1, [pc, #0x64]
 *   0x082f8778  mov r3, r0
 *   0x082f877a  movs r2, #2
 *   0x082f877c  movs r0, #0
 *   0x082f877e  bl #0x8235958
 *   0x082f8782  mov.w fp, #-1
 *   0x082f8786  ldrd r2, r3, [sp, #0x18]
 *   0x082f878a  cmp r3, r2
 *   0x082f878c  beq #0x82f87b2
 *   0x082f878e  str r2, [sp]
 *   0x082f8790  ldr r1, [pc, #0x4c]
 *   0x082f8792  movs r2, #2
 *   0x082f8794  movs r0, #0
 *   0x082f8796  bl #0x8235958
 *   0x082f879a  mov.w fp, #-1
 *   0x082f879e  ldr r1, [pc, #0x44]
 *   0x082f87a0  mov r3, r7
 *   0x082f87a2  movs r2, #1
 *   0x082f87a4  movs r0, #0
 *   0x082f87a6  bl #0x8235958
 *   0x082f87aa  b #0x82f87d4
 *   0x082f87ac  ldr.w r8, [sp, #0x10]
 *   0x082f87b0  b #0x82f8762
 *   0x082f87b2  cmp.w fp, #0
 *   0x082f87b6  bne #0x82f879e
 *   0x082f87b8  add r2, sp, #0x18
 *   0x082f87ba  mov r1, r8
 *   0x082f87bc  mov r0, r6
 *   0x082f87be  bl #0x82357e4
 *   0x082f87c2  ldr r3, [sp, #0x18]
 *   0x082f87c4  ldr r1, [pc, #0x20]
 *   0x082f87c6  strd r8, r3, [sp]
 *   0x082f87ca  movs r2, #3
 *   0x082f87cc  mov r3, r7
 *   0x082f87ce  movs r0, #0
 *   0x082f87d0  bl #0x8235900
 *   0x082f87d4  add.w sb, sb, #1
 *   0x082f87d8  b #0x82f8640
 * Proof decides: this file converts nothing until the ae2_probe
 * ladder records C-byte or C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082357e4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082357ec(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08235900(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08235958(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082f85f8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082f85f8;
L082f85f8:
    *(uint32_t *)(_frame + 988) = r4;
    *(uint32_t *)(_frame + 992) = r5;
    *(uint32_t *)(_frame + 996) = r6;
    *(uint32_t *)(_frame + 1000) = r7;
    *(uint32_t *)(_frame + 1004) = r8;
    *(uint32_t *)(_frame + 1008) = r9;
    *(uint32_t *)(_frame + 1012) = r10;
    *(uint32_t *)(_frame + 1016) = r11;
    *(uint32_t *)(_frame + 1020) = lr_;
    r10 = r3;
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 964)) = r1;
    *(volatile uint32_t *)((uint8_t *)((_frame + 964)) + 4) = r2;
    r7 = r0;
    *(volatile uint32_t *)((_frame + 980)) = (uint32_t)r3;
    { int64_t _d = (int64_t)(r0) - (0x00000012u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000012u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L082f8648;
L082f860e:
    switch (r0) {
    case 0: goto L082f8626;
    case 1: goto L082f864e;
    case 2: goto L082f865c;
    case 3: goto L082f866a;
    case 4: goto L082f8678;
    case 5: goto L082f8686;
    case 6: goto L082f8694;
    case 7: goto L082f86a0;
    case 8: goto L082f86ae;
    case 9: goto L082f86bc;
    case 10: goto L082f86ca;
    case 11: goto L082f86d8;
    case 12: goto L082f86e6;
    case 13: goto L082f86f4;
    case 14: goto L082f8702;
    case 15: goto L082f870c;
    case 16: goto L082f871a;
    case 17: goto L082f8732;
    case 18: goto L082f8726;
    default: return r0; }
L082f8626:
    r3 = 0x000001E0u;
    *(volatile uint32_t *)((_frame + 976)) = (uint32_t)r3;
    r4 = 0x00000001u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = 0xE208u;
L082f8632:
    r3 = r7 - 0x00000008u;
    r9 = 0x00000000u;
    r3 = r3 & 0xFFu;
    r11 = r9;
    *(volatile uint32_t *)((_frame + 972)) = (uint32_t)r3;
L082f8640:
    r6 = r9 & 0xFFu;
    { int64_t _d = (int64_t)(r6) - (r4);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (r4)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fC) goto L082f8740;
L082f8648:
    r4 = *(uint32_t *)(_frame + 988);
    r5 = *(uint32_t *)(_frame + 992);
    r6 = *(uint32_t *)(_frame + 996);
    r7 = *(uint32_t *)(_frame + 1000);
    r8 = *(uint32_t *)(_frame + 1004);
    r9 = *(uint32_t *)(_frame + 1008);
    r10 = *(uint32_t *)(_frame + 1012);
    r11 = *(uint32_t *)(_frame + 1016);
    return r0;
L082f864e:
    r3 = 0x000001E0u;
    *(volatile uint32_t *)((_frame + 976)) = (uint32_t)r3;
    r4 = 0x00000001u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = 0xE209u;
    goto L082f8632;
L082f865c:
    r3 = 0x00000200u;
    *(volatile uint32_t *)((_frame + 976)) = (uint32_t)r3;
    r4 = 0x00000004u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = 0xE20Au;
    goto L082f8632;
L082f866a:
    r3 = 0x00000200u;
    *(volatile uint32_t *)((_frame + 976)) = (uint32_t)r3;
    r4 = 0x00000004u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = 0xE20Eu;
    goto L082f8632;
L082f8678:
    r3 = 0x00000200u;
    *(volatile uint32_t *)((_frame + 976)) = (uint32_t)r3;
    r4 = 0x00000004u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = 0xE212u;
    goto L082f8632;
L082f8686:
    r3 = 0x00000200u;
    *(volatile uint32_t *)((_frame + 976)) = (uint32_t)r3;
    r4 = 0x00000004u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = 0xE216u;
    goto L082f8632;
L082f8694:
    r3 = 0x00000014u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 976)) = (uint32_t)r3;
    r4 = 0x00000001u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = 0xE21Au;
    goto L082f8632;
L082f86a0:
    r3 = 0x00000200u;
    *(volatile uint32_t *)((_frame + 976)) = (uint32_t)r3;
    r4 = 0x00000004u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = 0x0000E200u;
    goto L082f8632;
L082f86ae:
    r3 = 0x00000200u;
    *(volatile uint32_t *)((_frame + 976)) = (uint32_t)r3;
    r4 = 0x00000003u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = 0xE220u;
    goto L082f8632;
L082f86bc:
    r3 = 0x00000200u;
    *(volatile uint32_t *)((_frame + 976)) = (uint32_t)r3;
    r4 = 0x00000003u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = 0xE223u;
    goto L082f8632;
L082f86ca:
    r3 = 0x00000200u;
    *(volatile uint32_t *)((_frame + 976)) = (uint32_t)r3;
    r4 = 0x00000003u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082f86d2:
    r5 = 0xE230u;
    goto L082f8632;
L082f86d8:
    r3 = 0x00000200u;
    *(volatile uint32_t *)((_frame + 976)) = (uint32_t)r3;
    r4 = 0x00000003u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = 0xE233u;
    goto L082f8632;
L082f86e6:
    r3 = 0x00000200u;
    *(volatile uint32_t *)((_frame + 976)) = (uint32_t)r3;
    r4 = 0x00000003u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = 0xE229u;
    goto L082f8632;
L082f86f4:
    r3 = 0x00000200u;
    *(volatile uint32_t *)((_frame + 976)) = (uint32_t)r3;
    r4 = 0x00000003u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = 0xE22Cu;
    goto L082f8632;
L082f8702:
    r3 = 0x00000194u;
    *(volatile uint32_t *)((_frame + 976)) = (uint32_t)r3;
    r4 = 0x00000001u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082f86d2;
L082f870c:
    r3 = 0x00000200u;
    *(volatile uint32_t *)((_frame + 976)) = (uint32_t)r3;
    r4 = 0x00000001u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = 0xE21Bu;
    goto L082f8632;
L082f871a:
    r3 = 0x00000054u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 976)) = (uint32_t)r3;
    r4 = 0x00000004u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = 0xE21Cu;
    goto L082f8632;
L082f8726:
    r3 = 0x00000014u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 976)) = (uint32_t)r3;
    r4 = 0x00000001u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = 0xE236u;
    goto L082f8632;
L082f8732:
    r3 = 0x00000190u;
    *(volatile uint32_t *)((_frame + 976)) = (uint32_t)r3;
    r4 = 0x00000001u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = 0xE8FCu;
    goto L082f8632;
L082f8740:
    { int64_t _d = (int64_t)(r6) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000001u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082f87ac;
L082f8744:
    { int64_t _d = (int64_t)(r6) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000002u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082f8756;
L082f8748:
    r3 = *(volatile uint32_t *)((_frame + 972));
    { int64_t _d = (int64_t)(r3) - (0x00000005u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000005u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L082f8752;
L082f874e:
    r3 = 0x000000B5u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 976)) = (uint32_t)r3;
L082f8752:
    r8 = r10;
    goto L082f8762;
L082f8756:
    r3 = *(volatile uint32_t *)((_frame + 964));
    { int64_t _d = (int64_t)(r6) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000003u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r8 = r3;
    }
    if (fZ) {
        r8 = 0x00000000u;
    }
L082f8762:
    r6 = r6 + r5;
    r6 = r6 & 0xFFFFu;
    r1 = (uint32_t)(uintptr_t)(_frame + 952) + 0x0000001Cu;
    r0 = r6;
    r0 = ext_082357ec(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)((_frame + 980));
    if (r0 != 0) goto L082f8774;
L082f8772:
    if (r3 != 0) goto L082f8786;
L082f8774:
    *(volatile uint32_t *)((_frame + 952)) = (uint32_t)r3;
    r1 = 0x060986C6u;
    r3 = r0;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08235958(r0, r1, r2, r3);
    r11 = 0xFFFFFFFFu;
L082f8786:
    r2 = *(volatile uint32_t *)((_frame + 976));
    r3 = *(volatile uint32_t *)((uint8_t *)((_frame + 976)) + 4);
    { int64_t _d = (int64_t)(r3) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r2)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082f87b2;
L082f878e:
    *(volatile uint32_t *)((_frame + 952)) = (uint32_t)r2;
    r1 = 0x06098668u;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08235958(r0, r1, r2, r3);
    r11 = 0xFFFFFFFFu;
L082f879e:
    r1 = 0x0609647Eu;
    r3 = r7;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08235958(r0, r1, r2, r3);
    goto L082f87d4;
L082f87ac:
    r8 = *(volatile uint32_t *)((_frame + 968));
    goto L082f8762;
L082f87b2:
    { int64_t _d = (int64_t)(r11) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r11) ^ (0x00000000u)) & ((r11) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082f879e;
L082f87b8:
    r2 = (uint32_t)(uintptr_t)(_frame + 952) + 0x00000018u;
    r1 = r8;
    r0 = r6;
    r0 = ext_082357e4(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)((_frame + 976));
    r1 = 0x060964B5u;
    *(volatile uint32_t *)((_frame + 952)) = r8;
    *(volatile uint32_t *)((uint8_t *)((_frame + 952)) + 4) = r3;
    r2 = 0x00000003u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r7;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08235900(r0, r1, r2, r3);
L082f87d4:
    r9 = r9 + 0x00000001u;
    goto L082f8640;
    return r0;
}

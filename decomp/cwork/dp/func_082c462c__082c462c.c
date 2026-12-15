/*
 * func_082c462c — S865 CM4 image, flash 0x082C462C, 562 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x082c462c  push.w {r0, r1, r2, r3, r4, r5, r6, r7, r8, lr}
 *   0x082c4630  ldr r7, [pc, #0x22c]
 *   0x082c4632  ldr r6, [r7]
 *   0x082c4634  mov r4, r0
 *   0x082c4636  mov r1, r0
 *   0x082c4638  ldrb r0, [r6, #4]
 *   0x082c463a  bl #0x82d2d38
 *   0x082c463e  cmp r0, #0
 *   0x082c4640  beq #0x82c472e
 *   0x082c4642  ldrb r3, [r4]
 *   0x082c4644  ldr r1, [pc, #0x21c]
 *   0x082c4646  movs r2, #1
 *   0x082c4648  movs r0, #0
 *   0x082c464a  bl #0x81fd344
 *   0x082c464e  ldrb r3, [r4]
 *   0x082c4650  cmp r3, #5
 *   0x082c4652  bhi.w #0x82c4850
 *   0x082c4656  tbh [pc, r3, lsl #1]
 *   0x082c4666  movs r0, #0x11
 *   0x082c4668  bl #0x82cf654
 *   0x082c466c  movs r5, #1
 *   0x082c466e  strh r0, [r4, #8]
 *   0x082c4670  strb r5, [r4]
 *   0x082c4672  mov r0, r5
 *   0x082c4674  add sp, #0x10
 *   0x082c4676  pop.w {r4, r5, r6, r7, r8, pc}
 *   0x082c467a  add.w r5, r6, #0x19c
 *   0x082c467e  movs r1, #0x10
 *   0x082c4680  mov r0, r5
 *   0x082c4682  bl #0x8298fc4
 *   0x082c4686  ldr r3, [r4, #0xc]
 *   0x082c4688  ldrb r0, [r6, #4]
 *   0x082c468a  movs r2, #0x11
 *   0x082c468c  movs r1, #0
 *   0x082c468e  bl #0x82cf614
 *   0x082c4692  ldrb r1, [r4, #1]
 *   0x082c4694  str r1, [sp, #0xc]
 *   0x082c4696  mov r0, r4
 *   0x082c4698  bl #0x82d2e18
 *   0x082c469c  ldr r1, [sp, #0xc]
 *   0x082c469e  mov r2, r0
 *   0x082c46a0  mov r0, r5
 *   0x082c46a2  bl #0x82c40e4
 *   0x082c46a6  movs r3, #1
 *   0x082c46a8  strb.w r3, [r6, #0x229]
 *   0x082c46ac  movs r3, #2
 *   0x082c46ae  strb r3, [r4]
 *   0x082c46b0  b #0x82c4744
 *   0x082c46b2  ldrb r1, [r4, #1]
 *   0x082c46b4  ldr r0, [r7]
 *   0x082c46b6  movs r2, #1
 *   0x082c46b8  orr r1, r1, #0x16
 *   0x082c46bc  add.w r0, r0, #0x334
 *   0x082c46c0  bl #0x82d287c
 *   0x082c46c4  mov r5, r0
 *   0x082c46c6  cbz r0, #0x82c4732
 *   0x082c46c8  ldrh r1, [r0]
 *   0x082c46ca  movs r3, #0
 *   0x082c46cc  add r1, r0
 *   0x082c46ce  add.w r7, r6, #0x1ac
 *   0x082c46d2  strb.w r3, [r6, #0x229]
 *   0x082c46d6  movs r2, #0x10
 *   0x082c46d8  adds r1, #1
 *   0x082c46da  mov r0, r7
 *   0x082c46dc  bl #0x8309de0
 *   0x082c46e0  ldrb.w lr, [r6, #5]
 *   0x082c46e4  addw r3, r6, #0x1ef
 *   0x082c46e8  add.w r1, r6, #0x19c
 *   0x082c46ec  addw r0, r6, #0x1eb
 *   0x082c46f0  add.w r2, r6, #0x190
 *   0x082c46f4  add.w ip, r6, #0x180
 *   0x082c46f8  cmp.w lr, #0
 *   0x082c46fc  bne #0x82c4722
 *   0x082c46fe  strd r1, r7, [sp]
 *   0x082c4702  mov r1, r0
 *   0x082c4704  mov r0, ip
 *   0x082c4706  bl #0x82c3c7c
 *   0x082c470a  mov r0, r5
 *   0x082c470c  bl #0x8309150
 *   0x082c4710  movs r0, #5
 *   0x082c4712  bl #0x82cf654
 *   0x082c4716  strh r0, [r4, #8]
 *   0x082c4718  ldrb r5, [r6, #5]
 *   0x082c471a  cbnz r5, #0x82c472a
 *   0x082c471c  movs r3, #4
 *   0x082c471e  strb r3, [r4]
 *   0x082c4720  b #0x82c4672
 *   0x082c4722  strd r7, r1, [sp]
 *   0x082c4726  mov r1, ip
 *   0x082c4728  b #0x82c4706
 *   0x082c472a  movs r3, #3
 *   0x082c472c  strb r3, [r4]
 *   0x082c472e  movs r5, #1
 *   0x082c4730  b #0x82c4672
 *   0x082c4732  ldr r0, [r7]
 *   0x082c4734  ldrb r1, [r4, #1]
 *   0x082c4736  movs r2, #0xb
 *   0x082c4738  add.w r0, r0, #0x334
 *   0x082c473c  bl #0x82d2868
 *   0x082c4740  mov r3, r0
 *   0x082c4742  cbnz r0, #0x82c4748
 *   0x082c4744  movs r5, #0
 *   0x082c4746  b #0x82c4672
 *   0x082c4748  ldrh r2, [r0]
 *   0x082c474a  add r3, r2
 *   0x082c474c  ldrb r3, [r3, #2]
 *   0x082c474e  strb.w r3, [r6, #0xce]
 *   0x082c4752  bl #0x8309150
 *   0x082c4756  ldrb r3, [r4, #1]
 *   0x082c4758  ldr r0, [r7]
 *   0x082c475a  cmp r3, #0
 *   0x082c475c  mov.w r2, #1
 *   0x082c4760  ite eq
 *   0x082c4762  movs r1, #0x17
 *   0x082c4764  movs r1, #0x16
 *   0x082c4766  add.w r0, r0, #0x334
 *   0x082c476a  bl #0x82d287c
 *   0x082c476e  mov r4, r0
 *   0x082c4770  cbnz r0, #0x82c4776
 *   0x082c4772  movs r5, #2
 *   0x082c4774  b #0x82c4672
 *   0x082c4776  movs r0, #1
 *   0x082c4778  ldr r1, [pc, #0xec]
 *   0x082c477a  mov r2, r5
 *   0x082c477c  bl #0x81fd344
 *   0x082c4780  mov r0, r4
 *   0x082c4782  bl #0x8309150
 *   0x082c4786  b #0x82c4772
 *   0x082c4788  ldr r0, [r7]
 *   0x082c478a  ldr r3, [r4, #0xc]
 *   0x082c478c  ldrb r0, [r0, #4]
 *   0x082c478e  movs r2, #5
 *   0x082c4790  movs r1, #1
 *   0x082c4792  bl #0x82cf614
 *   0x082c4796  ldrb r1, [r4, #1]
 *   0x082c4798  str r1, [sp, #0xc]
 *   0x082c479a  mov r0, r4
 *   0x082c479c  bl #0x82d2e18
 *   0x082c47a0  ldr r1, [sp, #0xc]
 *   0x082c47a2  mov r2, r0
 *   0x082c47a4  add.w r0, r6, #0x180
 *   0x082c47a8  bl #0x82c4108
 *   0x082c47ac  movs r3, #4
 *   0x082c47ae  b #0x82c46ae
 *   0x082c47b0  ldrb r1, [r4, #1]
 *   0x082c47b2  ldr r0, [r7]
 *   0x082c47b4  movs r2, #1
 *   0x082c47b6  orr r1, r1, #0x18
 *   0x082c47ba  add.w r0, r0, #0x334
 *   0x082c47be  bl #0x82d287c
 *   0x082c47c2  mov r8, r0
 *   0x082c47c4  cmp r0, #0
 *   0x082c47c6  beq #0x82c4744
 *   0x082c47c8  ldrh r1, [r0]
 *   0x082c47ca  add r1, r0
 *   0x082c47cc  movs r2, #4
 *   0x082c47ce  adds r1, #1
 *   0x082c47d0  addw r0, r6, #0x1eb
 *   0x082c47d4  bl #0x83056a8
 *   0x082c47d8  mov r5, r0
 *   0x082c47da  add.w r0, r6, #0x190
 *   0x082c47de  cbz r5, #0x82c4824
 *   0x082c47e0  movs r3, #5
 *   0x082c47e2  strb.w r3, [r6, #0xce]
 *   0x082c47e6  movs r2, #0xc
 *   0x082c47e8  movs r1, #0
 *   0x082c47ea  bl #0x82665c0
 *   0x082c47ee  movs r5, #2
 *   0x082c47f0  mov r0, r8
 *   0x082c47f2  bl #0x8309150
 *   0x082c47f6  ldrb r3, [r6, #5]
 *   0x082c47f8  cmp r3, #0
 *   0x082c47fa  bne #0x82c4772
 *   0x082c47fc  ldr r0, [r7]
 *   0x082c47fe  ldr r3, [r4, #0xc]
 *   0x082c4800  ldrb r0, [r0, #4]
 *   0x082c4802  movs r2, #5
 *   0x082c4804  movs r1, #1
 *   0x082c4806  bl #0x82cf614
 *   0x082c480a  ldrb r1, [r4, #1]
 *   0x082c480c  str r1, [sp, #0xc]
 *   0x082c480e  mov r0, r4
 *   0x082c4810  bl #0x82d2e18
 *   0x082c4814  ldr r1, [sp, #0xc]
 *   0x082c4816  mov r2, r0
 *   0x082c4818  add.w r0, r6, #0x180
 *   0x082c481c  bl #0x82c4108
 *   0x082c4820  movs r3, #5
 *   0x082c4822  b #0x82c471e
 *   0x082c4824  mov r1, r0
 *   0x082c4826  strb.w r5, [r6, #0xce]
 *   0x082c482a  movs r2, #0xc
 *   0x082c482c  add.w r0, r6, #0x184
 *   0x082c4830  bl #0x8309de0
 *   0x082c4834  b #0x82c47f0
 *   0x082c4836  ldrb r1, [r4, #1]
 *   0x082c4838  ldr r0, [r7]
 *   0x082c483a  movs r2, #4
 *   0x082c483c  orr r1, r1, #0x18
 *   0x082c4840  add.w r0, r0, #0x334
 *   0x082c4844  bl #0x82d287c
 *   0x082c4848  cmp r0, #0
 *   0x082c484a  beq.w #0x82c4744
 *   0x082c484e  b #0x82c4782
 *   0x082c4850  ldr r1, [pc, #0x18]
 *   0x082c4852  ldr r0, [pc, #0x1c]
 *   0x082c4854  movw r2, #0xcef
 *   0x082c4858  bl #0x8267dd4
 *   0x082c485c  b #0x82c4744
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fd344(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082665c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08267dd4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08298fc4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082c3c7c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082c40e4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082c4108(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082cf614(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082cf654(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d2868(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d287c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d2d38(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d2e18(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083056a8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309150(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309de0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_082c462c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082c462c;
L082c462c:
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
    r7 = 0x14242DCCu;
    r6 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7));
    r4 = r0;
    r1 = r0;
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 4));
    r0 = ext_082d2d38(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082c472e;
L082c4642:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4));
    r1 = 0x060C8530u;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fd344(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4));
    { int64_t _d = (int64_t)(r3) - (0x00000005u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000005u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L082c4850;
L082c4656:
    switch (r3) {
    case 0: goto L082c4666;
    case 1: goto L082c467a;
    case 2: goto L082c46b2;
    case 3: goto L082c4788;
    case 4: goto L082c47b0;
    case 5: goto L082c4836;
    default: return r0; }
L082c4666:
    r0 = 0x00000011u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082cf654(r0, r1, r2, r3);
    r5 = 0x00000001u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 8)) = (uint16_t)r0;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4)) = (uint8_t)r5;
L082c4672:
    r0 = r5;
    r4 = *(uint32_t *)(_frame + 1000);
    r5 = *(uint32_t *)(_frame + 1004);
    r6 = *(uint32_t *)(_frame + 1008);
    r7 = *(uint32_t *)(_frame + 1012);
    r8 = *(uint32_t *)(_frame + 1016);
    return r0;
L082c467a:
    r5 = r6 + 0x0000019Cu;
    r1 = 0x00000010u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r5;
    r0 = ext_08298fc4(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 12));
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 4));
    r2 = 0x00000011u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082cf614(r0, r1, r2, r3);
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1));
    *(volatile uint32_t *)((_frame + 996)) = (uint32_t)r1;
    r0 = r4;
    r0 = ext_082d2e18(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)((_frame + 996));
    r2 = r0;
    r0 = r5;
    r0 = ext_082c40e4(r0, r1, r2, r3);
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 553)) = (uint8_t)r3;
    r3 = 0x00000002u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082c46ae:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4)) = (uint8_t)r3;
    goto L082c4744;
L082c46b2:
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1));
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7));
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (r1 | 0x00000016u);
    r0 = r0 + 0x00000334u;
    r0 = ext_082d287c(r0, r1, r2, r3);
    r5 = r0;
    if (r0 == 0) goto L082c4732;
L082c46c8:
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0));
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r1 + r0;
    r7 = r6 + 0x000001ACu;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 553)) = (uint8_t)r3;
    r2 = 0x00000010u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { uint64_t _s = (uint64_t)(r1) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r1) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    r0 = r7;
    r0 = ext_08309de0(r0, r1, r2, r3);
    lr_ = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 5));
    r3 = r6 + 0x000001EFu;
    r1 = r6 + 0x0000019Cu;
    r0 = r6 + 0x000001EBu;
    r2 = r6 + 0x00000190u;
    r12 = r6 + 0x00000180u;
    { int64_t _d = (int64_t)(lr_) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((lr_) ^ (0x00000000u)) & ((lr_) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082c4722;
L082c46fe:
    *(volatile uint32_t *)((_frame + 984)) = r1;
    *(volatile uint32_t *)((uint8_t *)((_frame + 984)) + 4) = r7;
    r1 = r0;
    r0 = r12;
L082c4706:
    r0 = ext_082c3c7c(r0, r1, r2, r3);
    r0 = r5;
    r0 = ext_08309150(r0, r1, r2, r3);
    r0 = 0x00000005u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082cf654(r0, r1, r2, r3);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 8)) = (uint16_t)r0;
    r5 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 5));
    if (r5 != 0) goto L082c472a;
L082c471c:
    r3 = 0x00000004u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082c471e:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4)) = (uint8_t)r3;
    goto L082c4672;
L082c4722:
    *(volatile uint32_t *)((_frame + 984)) = r7;
    *(volatile uint32_t *)((uint8_t *)((_frame + 984)) + 4) = r1;
    r1 = r12;
    goto L082c4706;
L082c472a:
    r3 = 0x00000003u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4)) = (uint8_t)r3;
L082c472e:
    r5 = 0x00000001u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082c4672;
L082c4732:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7));
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1));
    r2 = 0x0000000Bu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r0 + 0x00000334u;
    r0 = ext_082d2868(r0, r1, r2, r3);
    r3 = r0;
    if (r0 != 0) goto L082c4748;
L082c4744:
    r5 = 0x00000000u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082c4672;
L082c4748:
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0));
    r3 = r3 + r2;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 2));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 206)) = (uint8_t)r3;
    r0 = ext_08309150(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1));
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x00000001u;
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r1 = 0x00000017u;
    }
    if (!fZ) {
        r1 = 0x00000016u;
    }
    r0 = r0 + 0x00000334u;
    r0 = ext_082d287c(r0, r1, r2, r3);
    r4 = r0;
    if (r0 != 0) goto L082c4776;
L082c4772:
    r5 = 0x00000002u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082c4672;
L082c4776:
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x060C8574u;
    r2 = r5;
    r0 = ext_081fd344(r0, r1, r2, r3);
    r0 = r4;
L082c4782:
    r0 = ext_08309150(r0, r1, r2, r3);
    goto L082c4772;
L082c4788:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 12));
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 4));
    r2 = 0x00000005u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082cf614(r0, r1, r2, r3);
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1));
    *(volatile uint32_t *)((_frame + 996)) = (uint32_t)r1;
    r0 = r4;
    r0 = ext_082d2e18(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)((_frame + 996));
    r2 = r0;
    r0 = r6 + 0x00000180u;
    r0 = ext_082c4108(r0, r1, r2, r3);
    r3 = 0x00000004u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082c46ae;
L082c47b0:
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1));
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7));
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (r1 | 0x00000018u);
    r0 = r0 + 0x00000334u;
    r0 = ext_082d287c(r0, r1, r2, r3);
    r8 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082c4744;
L082c47c8:
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0));
    r1 = r1 + r0;
    r2 = 0x00000004u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { uint64_t _s = (uint64_t)(r1) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r1) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    r0 = r6 + 0x000001EBu;
    r0 = ext_083056a8(r0, r1, r2, r3);
    r5 = r0;
    r0 = r6 + 0x00000190u;
    if (r5 == 0) goto L082c4824;
L082c47e0:
    r3 = 0x00000005u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 206)) = (uint8_t)r3;
    r2 = 0x0000000Cu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082665c0(r0, r1, r2, r3);
    r5 = 0x00000002u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082c47f0:
    r0 = r8;
    r0 = ext_08309150(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 5));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082c4772;
L082c47fc:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 12));
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 4));
    r2 = 0x00000005u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082cf614(r0, r1, r2, r3);
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1));
    *(volatile uint32_t *)((_frame + 996)) = (uint32_t)r1;
    r0 = r4;
    r0 = ext_082d2e18(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)((_frame + 996));
    r2 = r0;
    r0 = r6 + 0x00000180u;
    r0 = ext_082c4108(r0, r1, r2, r3);
    r3 = 0x00000005u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082c471e;
L082c4824:
    r1 = r0;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 206)) = (uint8_t)r5;
    r2 = 0x0000000Cu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r6 + 0x00000184u;
    r0 = ext_08309de0(r0, r1, r2, r3);
    goto L082c47f0;
L082c4836:
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1));
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7));
    r2 = 0x00000004u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (r1 | 0x00000018u);
    r0 = r0 + 0x00000334u;
    r0 = ext_082d287c(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082c4744;
L082c484e:
    goto L082c4782;
L082c4850:
    r1 = 0x0832FF87u;
    r0 = 0x0832E881u;
    r2 = 0x0CEFu;
    r0 = ext_08267dd4(r0, r1, r2, r3);
    goto L082c4744;
    return r0;
}

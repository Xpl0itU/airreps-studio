/*
 * func_081ec670 — S865 CM4 image, flash 0x081EC670, 666 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x081ec670  push.w {r4, r5, r6, r7, r8, sb, sl, fp, lr}
 *   0x081ec674  sub sp, #0x34
 *   0x081ec676  ldrd r6, r4, [sp, #0x58]
 *   0x081ec67a  mov r7, r0
 *   0x081ec67c  mov r8, r1
 *   0x081ec67e  mov sb, r2
 *   0x081ec680  mov r5, r3
 *   0x081ec682  cbnz r4, #0x81ec692
 *   0x081ec684  ldr r1, [pc, #0x284]
 *   0x081ec686  movw r2, #0x2a5
 *   0x081ec68a  add.w r0, r1, #0x3a
 *   0x081ec68e  bl #0x8267e20
 *   0x081ec692  ldr r3, [r4, #0xc]
 *   0x081ec694  ands r2, r3, #2
 *   0x081ec698  bne #0x81ec6fe
 *   0x081ec69a  orr r3, r3, #2
 *   0x081ec69e  str r3, [r4, #0xc]
 *   0x081ec6a0  strb.w r2, [sp, #0x10]
 *   0x081ec6a4  mov r1, r8
 *   0x081ec6a6  mov r2, sb
 *   0x081ec6a8  add r0, sp, #0x18
 *   0x081ec6aa  bl #0x81ebdcc
 *   0x081ec6ae  add r2, sp, #0x18
 *   0x081ec6b0  movs r1, #1
 *   0x081ec6b2  add r0, sp, #0x10
 *   0x081ec6b4  bl #0x81ec5bc
 *   0x081ec6b8  mov r2, sb
 *   0x081ec6ba  mov r1, r8
 *   0x081ec6bc  add r0, sp, #0x18
 *   0x081ec6be  ldrb.w sl, [sp, #0x10]
 *   0x081ec6c2  bl #0x81ebdcc
 *   0x081ec6c6  ldr r3, [sp, #0x20]
 *   0x081ec6c8  str r3, [sp]
 *   0x081ec6ca  ldrb r3, [r4]
 *   0x081ec6cc  ldr r1, [pc, #0x240]
 *   0x081ec6ce  ldr r0, [pc, #0x244]
 *   0x081ec6d0  movs r2, #2
 *   0x081ec6d2  bl #0x8309260
 *   0x081ec6d6  ldr r3, [r4, #0x28]
 *   0x081ec6d8  ldr.w fp, [r4, #0x14]
 *   0x081ec6dc  adds r3, #1
 *   0x081ec6de  str r3, [r4, #0x28]
 *   0x081ec6e0  cmp.w fp, #0
 *   0x081ec6e4  beq #0x81ec704
 *   0x081ec6e6  strd r6, r4, [sp]
 *   0x081ec6ea  mov r3, r5
 *   0x081ec6ec  mov r2, sb
 *   0x081ec6ee  mov r1, r8
 *   0x081ec6f0  mov r0, r7
 *   0x081ec6f2  blx fp
 *   0x081ec6f4  cbnz r0, #0x81ec704
 *   0x081ec6f6  ldr r3, [r4, #0xc]
 *   0x081ec6f8  bic r3, r3, #2
 *   0x081ec6fc  str r3, [r4, #0xc]
 *   0x081ec6fe  add sp, #0x34
 *   0x081ec700  pop.w {r4, r5, r6, r7, r8, sb, sl, fp, pc}
 *   0x081ec704  and r3, sl, #0xef
 *   0x081ec708  cmp r3, #5
 *   0x081ec70a  ldr r2, [sp, #0x20]
 *   0x081ec70c  bne.w #0x81ec812
 *   0x081ec710  cmp r2, #5
 *   0x081ec712  bhi #0x81ec732
 *   0x081ec714  movs r3, #0
 *   0x081ec716  str r3, [r5]
 *   0x081ec718  str r3, [r6]
 *   0x081ec71a  ldr r3, [r4, #0x24]
 *   0x081ec71c  adds r3, #1
 *   0x081ec71e  cmp r3, #0x1e
 *   0x081ec720  str r3, [r4, #0x24]
 *   0x081ec722  bls #0x81ec6f6
 *   0x081ec724  ldrb r3, [r4]
 *   0x081ec726  ldr r1, [pc, #0x1f0]
 *   0x081ec728  ldr r0, [pc, #0x1e8]
 *   0x081ec72a  movs r2, #1
 *   0x081ec72c  bl #0x8309e10
 *   0x081ec730  b #0x81ec6f6
 *   0x081ec732  add r1, sp, #0x18
 *   0x081ec734  add r0, sp, #0x10
 *   0x081ec736  bl #0x81ec620
 *   0x081ec73a  cbnz r0, #0x81ec74c
 *   0x081ec73c  ldr r1, [pc, #0x1dc]
 *   0x081ec73e  movw r2, #0x276
 *   0x081ec742  add.w r0, r1, #0x3a
 *   0x081ec746  bl #0x8267e20
 *   0x081ec74a  b #0x81ec6f6
 *   0x081ec74c  movs r3, #0
 *   0x081ec74e  str r3, [r4, #0x24]
 *   0x081ec750  cmp r4, #0
 *   0x081ec752  beq #0x81ec7f4
 *   0x081ec754  ldr.w r8, [r4, #0x20]
 *   0x081ec758  cmp.w r8, #0
 *   0x081ec75c  beq #0x81ec7f4
 *   0x081ec75e  mov sb, r3
 *   0x081ec760  cmp.w r8, #0
 *   0x081ec764  bne #0x81ec7c4
 *   0x081ec766  cmp.w sb, #0
 *   0x081ec76a  beq #0x81ec7f4
 *   0x081ec76c  ldrb.w r3, [sb, #0xc]
 *   0x081ec770  cmp r3, #1
 *   0x081ec772  bne #0x81ec7f4
 *   0x081ec774  ldrh.w r3, [sp, #0x12]
 *   0x081ec778  add.w sl, r3, #4
 *   0x081ec77c  ldr.w r3, [sb, #0x14]
 *   0x081ec780  cmp r3, #0
 *   0x081ec782  beq #0x81ec7f0
 *   0x081ec784  ldrb r0, [r4]
 *   0x081ec786  add r2, sp, #0x18
 *   0x081ec788  add r1, sp, #0x10
 *   0x081ec78a  blx r3
 *   0x081ec78c  ldr.w r3, [sb, #8]
 *   0x081ec790  str r3, [r7]
 *   0x081ec792  ldr r3, [sp, #0x20]
 *   0x081ec794  cmp r3, r0
 *   0x081ec796  ite ls
 *   0x081ec798  str r3, [r5]
 *   0x081ec79a  str r0, [r5]
 *   0x081ec79c  cmp sl, r0
 *   0x081ec79e  ite hs
 *   0x081ec7a0  sub.w r3, sl, r0
 *   0x081ec7a4  movs r3, #0
 *   0x081ec7a6  str r3, [r6]
 *   0x081ec7a8  ldr r2, [r4, #0x30]
 *   0x081ec7aa  ldr r1, [pc, #0x174]
 *   0x081ec7ac  add r3, r2
 *   0x081ec7ae  str r3, [r4, #0x30]
 *   0x081ec7b0  ldr r3, [r6]
 *   0x081ec7b2  strd r0, r3, [sp]
 *   0x081ec7b6  ldr.w r3, [sb, #8]
 *   0x081ec7ba  movs r2, #3
 *   0x081ec7bc  ldr r0, [pc, #0x154]
 *   0x081ec7be  bl #0x8309260
 *   0x081ec7c2  b #0x81ec6f6
 *   0x081ec7c4  ldr.w r3, [r8, #0x10]
 *   0x081ec7c8  ldrb r0, [r4]
 *   0x081ec7ca  add r2, sp, #0x18
 *   0x081ec7cc  add r1, sp, #0x10
 *   0x081ec7ce  blx r3
 *   0x081ec7d0  cbz r0, #0x81ec7e6
 *   0x081ec7d2  cmp.w sb, #0
 *   0x081ec7d6  beq #0x81ec7ec
 *   0x081ec7d8  ldrb.w r2, [sb, #0xd]
 *   0x081ec7dc  ldrb.w r3, [r8, #0xd]
 *   0x081ec7e0  cmp r2, r3
 *   0x081ec7e2  it ls
 *   0x081ec7e4  mov sb, r8
 *   0x081ec7e6  ldr.w r8, [r8]
 *   0x081ec7ea  b #0x81ec760
 *   0x081ec7ec  mov sb, r8
 *   0x081ec7ee  b #0x81ec7e6
 *   0x081ec7f0  mov r0, r8
 *   0x081ec7f2  b #0x81ec78c
 *   0x081ec7f4  ldr r3, [sp, #0x18]
 *   0x081ec7f6  ldr r2, [sp, #0x20]
 *   0x081ec7f8  ldr r1, [r3, #4]
 *   0x081ec7fa  str r2, [r5]
 *   0x081ec7fc  movs r2, #0
 *   0x081ec7fe  str r2, [r6]
 *   0x081ec800  cmp r1, #0xa
 *   0x081ec802  it hs
 *   0x081ec804  movs r1, #0xa
 *   0x081ec806  ldr r2, [pc, #0x11c]
 *   0x081ec808  ldr r0, [r3]
 *   0x081ec80a  uxth r1, r1
 *   0x081ec80c  bl #0x81f42d0
 *   0x081ec810  b #0x81ec6f6
 *   0x081ec812  add.w r3, sl, #-1
 *   0x081ec816  cmp r3, #1
 *   0x081ec818  mov.w r3, #0
 *   0x081ec81c  bls #0x81ec824
 *   0x081ec81e  cmp.w sl, #4
 *   0x081ec822  bne #0x81ec8f2
 *   0x081ec824  str r2, [r5]
 *   0x081ec826  str r3, [r6]
 *   0x081ec828  ldr r1, [pc, #0xfc]
 *   0x081ec82a  ldrb r0, [r4]
 *   0x081ec82c  strb.w r3, [sp, #0xc]
 *   0x081ec830  add r2, sp, #0x10
 *   0x081ec832  strb.w r3, [sp, #0xd]
 *   0x081ec836  strh.w r3, [sp, #0xe]
 *   0x081ec83a  bl #0x81e2b94
 *   0x081ec83e  cmp r0, #0
 *   0x081ec840  bne #0x81ec8e2
 *   0x081ec842  add r2, sp, #0x18
 *   0x081ec844  movs r1, #1
 *   0x081ec846  add r0, sp, #0xc
 *   0x081ec848  bl #0x81ec5bc
 *   0x081ec84c  mov r2, r0
 *   0x081ec84e  cmp r0, #0
 *   0x081ec850  beq #0x81ec8e8
 *   0x081ec852  ldrb.w r3, [sp, #0xc]
 *   0x081ec856  subs r2, r3, #1
 *   0x081ec858  cmp r2, #1
 *   0x081ec85a  bhi #0x81ec8a0
 *   0x081ec85c  add r2, sp, #0x18
 *   0x081ec85e  movs r1, #2
 *   0x081ec860  add.w r0, sp, #0xe
 *   0x081ec864  bl #0x81ec5bc
 *   0x081ec868  cbz r0, #0x81ec8a4
 *   0x081ec86a  ldrb.w r1, [sp, #0xc]
 *   0x081ec86e  cmp r1, #1
 *   0x081ec870  beq #0x81ec876
 *   0x081ec872  cmp r1, #4
 *   0x081ec874  bne #0x81ec8be
 *   0x081ec876  add r2, sp, #0x18
 *   0x081ec878  movs r1, #1
 *   0x081ec87a  add.w r0, sp, #0xd
 *   0x081ec87e  bl #0x81ec5bc
 *   0x081ec882  ldrb.w r2, [sp, #0xd]
 *   0x081ec886  cbz r0, #0x81ec8ee
 *   0x081ec888  ldrb.w r3, [sp, #0xc]
 *   0x081ec88c  cmp r3, #1
 *   0x081ec88e  bne #0x81ec8d2
 *   0x081ec890  adds r2, #4
 *   0x081ec892  uxth r2, r2
 *   0x081ec894  ldr r3, [sp, #0x10]
 *   0x081ec896  str r3, [r7]
 *   0x081ec898  movs r3, #0
 *   0x081ec89a  str r3, [r5]
 *   0x081ec89c  str r2, [r6]
 *   0x081ec89e  b #0x81ec8a8
 *   0x081ec8a0  cmp r3, #4
 *   0x081ec8a2  beq #0x81ec8b4
 *   0x081ec8a4  movs r2, #0
 *   0x081ec8a6  movs r3, #4
 *   0x081ec8a8  strd r2, r3, [sp]
 *   0x081ec8ac  ldr r1, [pc, #0x7c]
 *   0x081ec8ae  ldr r3, [sp, #0x10]
 *   0x081ec8b0  movs r2, #3
 *   0x081ec8b2  b #0x81ec7bc
 *   0x081ec8b4  add r2, sp, #0x18
 *   0x081ec8b6  movs r1, #1
 *   0x081ec8b8  add.w r0, sp, #0xd
 *   0x081ec8bc  b #0x81ec864
 *   0x081ec8be  cmp r1, #2
 *   0x081ec8c0  bne #0x81ec8ec
 *   0x081ec8c2  add r2, sp, #0x18
 *   0x081ec8c4  add.w r0, sp, #0xe
 *   0x081ec8c8  bl #0x81ec5bc
 *   0x081ec8cc  ldrh.w r2, [sp, #0xe]
 *   0x081ec8d0  b #0x81ec886
 *   0x081ec8d2  cmp r3, #2
 *   0x081ec8d4  bne #0x81ec8da
 *   0x081ec8d6  adds r2, #5
 *   0x081ec8d8  b #0x81ec892
 *   0x081ec8da  cmp r3, #4
 *   0x081ec8dc  bne #0x81ec894
 *   0x081ec8de  adds r2, #3
 *   0x081ec8e0  b #0x81ec892
 *   0x081ec8e2  movs r2, #0
 *   0x081ec8e4  movs r3, #1
 *   0x081ec8e6  b #0x81ec8a8
 *   0x081ec8e8  movs r3, #2
 *   0x081ec8ea  b #0x81ec8a8
 *   0x081ec8ec  movs r2, #0
 *   0x081ec8ee  movs r3, #8
 *   0x081ec8f0  b #0x81ec8a8
 *   0x081ec8f2  str r2, [r5]
 *   0x081ec8f4  str r3, [r6]
 *   0x081ec8f6  ldr.w r1, [r8, #4]
 *   0x081ec8fa  ldr r2, [pc, #0x34]
 *   0x081ec8fc  ldr.w r0, [r8]
 *   0x081ec900  cmp r1, #0xa
 *   0x081ec902  it hs
 *   0x081ec904  movs r1, #0xa
 *   0x081ec906  uxth r1, r1
 *   0x081ec908  b #0x81ec80c
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081e2b94(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081ebdcc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081ec5bc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081ec620(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081f42d0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08267e20(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309e10(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_081ec670(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L081ec670;
L081ec670:
    *(uint32_t *)(_frame + 988) = r4;
    *(uint32_t *)(_frame + 992) = r5;
    *(uint32_t *)(_frame + 996) = r6;
    *(uint32_t *)(_frame + 1000) = r7;
    *(uint32_t *)(_frame + 1004) = r8;
    *(uint32_t *)(_frame + 1008) = r9;
    *(uint32_t *)(_frame + 1012) = r10;
    *(uint32_t *)(_frame + 1016) = r11;
    *(uint32_t *)(_frame + 1020) = lr_;
    r6 = *(volatile uint32_t *)((_frame + 1024));
    r4 = *(volatile uint32_t *)((uint8_t *)((_frame + 1024)) + 4);
    r7 = r0;
    r8 = r1;
    r9 = r2;
    r5 = r3;
    if (r4 != 0) goto L081ec692;
L081ec684:
    r1 = 0x06020F9Cu;
    r2 = 0x02A5u;
    r0 = r1 + 0x0000003Au;
    r0 = ext_08267e20(r0, r1, r2, r3);
L081ec692:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 12));
    r2 = (r3 & 0x00000002u);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081ec6fe;
L081ec69a:
    r3 = (r3 | 0x00000002u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 12)) = (uint32_t)r3;
    *(volatile uint8_t *)((_frame + 952)) = (uint8_t)r2;
    r1 = r8;
    r2 = r9;
    r0 = (uint32_t)(uintptr_t)(_frame + 936) + 0x00000018u;
    r0 = ext_081ebdcc(r0, r1, r2, r3);
    r2 = (uint32_t)(uintptr_t)(_frame + 936) + 0x00000018u;
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 936) + 0x00000010u;
    r0 = ext_081ec5bc(r0, r1, r2, r3);
    r2 = r9;
    r1 = r8;
    r0 = (uint32_t)(uintptr_t)(_frame + 936) + 0x00000018u;
    r10 = *(volatile uint8_t *)((_frame + 952));
    r0 = ext_081ebdcc(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)((_frame + 968));
    *(volatile uint32_t *)((_frame + 936)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4));
    r1 = 0x06021019u;
    r0 = 0x083393DCu;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 40));
    r11 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 20));
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 40)) = (uint32_t)r3;
    { int64_t _d = (int64_t)(r11) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r11) ^ (0x00000000u)) & ((r11) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081ec704;
L081ec6e6:
    *(volatile uint32_t *)((_frame + 936)) = r6;
    *(volatile uint32_t *)((uint8_t *)((_frame + 936)) + 4) = r4;
    r3 = r5;
    r2 = r9;
    r1 = r8;
    r0 = r7;
    r0 = ((uint32_t (*)(uint32_t, uint32_t, uint32_t, uint32_t))(uintptr_t)r11)(r0, r1, r2, r3);
    if (r0 != 0) goto L081ec704;
L081ec6f6:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 12));
    r3 = (r3 & ~0x00000002u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 12)) = (uint32_t)r3;
L081ec6fe:
    r4 = *(uint32_t *)(_frame + 988);
    r5 = *(uint32_t *)(_frame + 992);
    r6 = *(uint32_t *)(_frame + 996);
    r7 = *(uint32_t *)(_frame + 1000);
    r8 = *(uint32_t *)(_frame + 1004);
    r9 = *(uint32_t *)(_frame + 1008);
    r10 = *(uint32_t *)(_frame + 1012);
    r11 = *(uint32_t *)(_frame + 1016);
    return r0;
L081ec704:
    r3 = (r10 & 0x000000EFu);
    { int64_t _d = (int64_t)(r3) - (0x00000005u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000005u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = *(volatile uint32_t *)((_frame + 968));
    if (!fZ) goto L081ec812;
L081ec710:
    { int64_t _d = (int64_t)(r2) - (0x00000005u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000005u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L081ec732;
L081ec714:
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5)) = (uint32_t)r3;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 36));
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    { int64_t _d = (int64_t)(r3) - (0x0000001Eu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x0000001Eu)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 36)) = (uint32_t)r3;
    if ((!fC || fZ)) goto L081ec6f6;
L081ec724:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4));
    r1 = 0x06021065u;
    r0 = 0x083393DCu;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309e10(r0, r1, r2, r3);
    goto L081ec6f6;
L081ec732:
    r1 = (uint32_t)(uintptr_t)(_frame + 936) + 0x00000018u;
    r0 = (uint32_t)(uintptr_t)(_frame + 936) + 0x00000010u;
    r0 = ext_081ec620(r0, r1, r2, r3);
    if (r0 != 0) goto L081ec74c;
L081ec73c:
    r1 = 0x060210ACu;
    r2 = 0x0276u;
    r0 = r1 + 0x0000003Au;
    r0 = ext_08267e20(r0, r1, r2, r3);
    goto L081ec6f6;
L081ec74c:
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 36)) = (uint32_t)r3;
    { int64_t _d = (int64_t)(r4) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000000u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081ec7f4;
L081ec754:
    r8 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 32));
    { int64_t _d = (int64_t)(r8) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (0x00000000u)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081ec7f4;
L081ec75e:
    r9 = r3;
L081ec760:
    { int64_t _d = (int64_t)(r8) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (0x00000000u)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081ec7c4;
L081ec766:
    { int64_t _d = (int64_t)(r9) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r9) ^ (0x00000000u)) & ((r9) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081ec7f4;
L081ec76c:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r9 + 12));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081ec7f4;
L081ec774:
    r3 = *(volatile uint16_t *)((_frame + 954));
    r10 = r3 + 0x00000004u;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r9 + 20));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081ec7f0;
L081ec784:
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4));
    r2 = (uint32_t)(uintptr_t)(_frame + 936) + 0x00000018u;
    r1 = (uint32_t)(uintptr_t)(_frame + 936) + 0x00000010u;
    r0 = ((uint32_t (*)(uint32_t, uint32_t, uint32_t, uint32_t))(uintptr_t)r3)(r0, r1, r2, r3);
L081ec78c:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r9 + 8));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)((_frame + 968));
    { int64_t _d = (int64_t)(r3) - (r0);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r0)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((!fC || fZ)) {
        *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5)) = (uint32_t)r3;
    }
    if ((fC && !fZ)) {
        *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5)) = (uint32_t)r0;
    }
    { int64_t _d = (int64_t)(r10) - (r0);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r10) ^ (r0)) & ((r10) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fC) {
        r3 = r10 - r0;
    }
    if (!fC) {
        r3 = 0x00000000u;
    }
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6)) = (uint32_t)r3;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 48));
    r1 = 0x06021127u;
    r3 = r3 + r2;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 48)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    *(volatile uint32_t *)((_frame + 936)) = r0;
    *(volatile uint32_t *)((uint8_t *)((_frame + 936)) + 4) = r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r9 + 8));
    r2 = 0x00000003u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L081ec7bc:
    r0 = 0x083393DCu;
    r0 = ext_08309260(r0, r1, r2, r3);
    goto L081ec6f6;
L081ec7c4:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8 + 16));
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4));
    r2 = (uint32_t)(uintptr_t)(_frame + 936) + 0x00000018u;
    r1 = (uint32_t)(uintptr_t)(_frame + 936) + 0x00000010u;
    r0 = ((uint32_t (*)(uint32_t, uint32_t, uint32_t, uint32_t))(uintptr_t)r3)(r0, r1, r2, r3);
    if (r0 == 0) goto L081ec7e6;
L081ec7d2:
    { int64_t _d = (int64_t)(r9) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r9) ^ (0x00000000u)) & ((r9) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081ec7ec;
L081ec7d8:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r9 + 13));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + 13));
    { int64_t _d = (int64_t)(r2) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r3)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((!fC || fZ)) {
        r9 = r8;
    }
L081ec7e6:
    r8 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8));
    goto L081ec760;
L081ec7ec:
    r9 = r8;
    goto L081ec7e6;
L081ec7f0:
    r0 = r8;
    goto L081ec78c;
L081ec7f4:
    r3 = *(volatile uint32_t *)((_frame + 960));
    r2 = *(volatile uint32_t *)((_frame + 968));
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 4));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5)) = (uint32_t)r2;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6)) = (uint32_t)r2;
    { int64_t _d = (int64_t)(r1) - (0x0000000Au);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x0000000Au)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fC) {
        r1 = 0x0000000Au;
    }
    r2 = 0x0830EEB9u;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    r1 = r1 & 0xFFFFu;
L081ec80c:
    r0 = ext_081f42d0(r0, r1, r2, r3);
    goto L081ec6f6;
L081ec812:
    r3 = r10 + 0xFFFFFFFFu;
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = 0x00000000u;
    if ((!fC || fZ)) goto L081ec824;
L081ec81e:
    { int64_t _d = (int64_t)(r10) - (0x00000004u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r10) ^ (0x00000004u)) & ((r10) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081ec8f2;
L081ec824:
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5)) = (uint32_t)r2;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6)) = (uint32_t)r3;
    r1 = 0x0830EECCu;
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4));
    *(volatile uint8_t *)((_frame + 948)) = (uint8_t)r3;
    r2 = (uint32_t)(uintptr_t)(_frame + 936) + 0x00000010u;
    *(volatile uint8_t *)((_frame + 949)) = (uint8_t)r3;
    *(volatile uint16_t *)((_frame + 950)) = (uint16_t)r3;
    r0 = ext_081e2b94(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081ec8e2;
L081ec842:
    r2 = (uint32_t)(uintptr_t)(_frame + 936) + 0x00000018u;
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 936) + 0x0000000Cu;
    r0 = ext_081ec5bc(r0, r1, r2, r3);
    r2 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081ec8e8;
L081ec852:
    r3 = *(volatile uint8_t *)((_frame + 948));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    { int64_t _d = (int64_t)(r2) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000001u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L081ec8a0;
L081ec85c:
    r2 = (uint32_t)(uintptr_t)(_frame + 936) + 0x00000018u;
    r1 = 0x00000002u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 936) + 0x0000000Eu;
L081ec864:
    r0 = ext_081ec5bc(r0, r1, r2, r3);
    if (r0 == 0) goto L081ec8a4;
L081ec86a:
    r1 = *(volatile uint8_t *)((_frame + 948));
    { int64_t _d = (int64_t)(r1) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000001u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081ec876;
L081ec872:
    { int64_t _d = (int64_t)(r1) - (0x00000004u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000004u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081ec8be;
L081ec876:
    r2 = (uint32_t)(uintptr_t)(_frame + 936) + 0x00000018u;
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 936) + 0x0000000Du;
    r0 = ext_081ec5bc(r0, r1, r2, r3);
    r2 = *(volatile uint8_t *)((_frame + 949));
L081ec886:
    if (r0 == 0) goto L081ec8ee;
L081ec888:
    r3 = *(volatile uint8_t *)((_frame + 948));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081ec8d2;
L081ec890:
    { uint64_t _s = (uint64_t)(r2) + (0x00000004u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r2) ^ _res) & ((0x00000004u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
L081ec892:
    r2 = r2 & 0xFFFFu;
L081ec894:
    r3 = *(volatile uint32_t *)((_frame + 952));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7)) = (uint32_t)r3;
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5)) = (uint32_t)r3;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6)) = (uint32_t)r2;
    goto L081ec8a8;
L081ec8a0:
    { int64_t _d = (int64_t)(r3) - (0x00000004u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000004u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081ec8b4;
L081ec8a4:
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = 0x00000004u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L081ec8a8:
    *(volatile uint32_t *)((_frame + 936)) = r2;
    *(volatile uint32_t *)((uint8_t *)((_frame + 936)) + 4) = r3;
    r1 = 0x0602119Eu;
    r3 = *(volatile uint32_t *)((_frame + 952));
    r2 = 0x00000003u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L081ec7bc;
L081ec8b4:
    r2 = (uint32_t)(uintptr_t)(_frame + 936) + 0x00000018u;
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 936) + 0x0000000Du;
    goto L081ec864;
L081ec8be:
    { int64_t _d = (int64_t)(r1) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000002u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081ec8ec;
L081ec8c2:
    r2 = (uint32_t)(uintptr_t)(_frame + 936) + 0x00000018u;
    r0 = (uint32_t)(uintptr_t)(_frame + 936) + 0x0000000Eu;
    r0 = ext_081ec5bc(r0, r1, r2, r3);
    r2 = *(volatile uint16_t *)((_frame + 950));
    goto L081ec886;
L081ec8d2:
    { int64_t _d = (int64_t)(r3) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000002u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081ec8da;
L081ec8d6:
    { uint64_t _s = (uint64_t)(r2) + (0x00000005u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r2) ^ _res) & ((0x00000005u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    goto L081ec892;
L081ec8da:
    { int64_t _d = (int64_t)(r3) - (0x00000004u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000004u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081ec894;
L081ec8de:
    { uint64_t _s = (uint64_t)(r2) + (0x00000003u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r2) ^ _res) & ((0x00000003u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    goto L081ec892;
L081ec8e2:
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L081ec8a8;
L081ec8e8:
    r3 = 0x00000002u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L081ec8a8;
L081ec8ec:
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L081ec8ee:
    r3 = 0x00000008u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L081ec8a8;
L081ec8f2:
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5)) = (uint32_t)r2;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6)) = (uint32_t)r3;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8 + 4));
    r2 = 0x0830EED4u;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8));
    { int64_t _d = (int64_t)(r1) - (0x0000000Au);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x0000000Au)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fC) {
        r1 = 0x0000000Au;
    }
    r1 = r1 & 0xFFFFu;
    goto L081ec80c;
    return r0;
}

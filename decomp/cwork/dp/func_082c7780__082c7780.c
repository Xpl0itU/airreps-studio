/*
 * func_082c7780 — S865 CM4 image, flash 0x082C7780, 592 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x082c7780  push {r4, r5, r6, r7, lr}
 *   0x082c7782  ldr r6, [pc, #0x24c]
 *   0x082c7784  ldr r4, [r6]
 *   0x082c7786  sub sp, #0x14
 *   0x082c7788  mov r5, r0
 *   0x082c778a  mov r1, r0
 *   0x082c778c  ldrb r0, [r4, #4]
 *   0x082c778e  bl #0x82d2d38
 *   0x082c7792  cmp r0, #0
 *   0x082c7794  beq.w #0x82c79cc
 *   0x082c7798  ldrb r3, [r5]
 *   0x082c779a  ldr r1, [pc, #0x238]
 *   0x082c779c  movs r2, #1
 *   0x082c779e  movs r0, #0
 *   0x082c77a0  bl #0x81fd344
 *   0x082c77a4  ldrb r3, [r5]
 *   0x082c77a6  cmp r3, #4
 *   0x082c77a8  bhi.w #0x82c79be
 *   0x082c77ac  tbh [pc, r3, lsl #1]
 *   0x082c77ba  movs r0, #0x1c
 *   0x082c77bc  bl #0x829b5d8
 *   0x082c77c0  movw r2, #0x1388
 *   0x082c77c4  strh r0, [r5, #8]
 *   0x082c77c6  movs r1, #4
 *   0x082c77c8  add.w r0, r5, #0x10
 *   0x082c77cc  bl #0x82d2e0c
 *   0x082c77d0  movs r0, #1
 *   0x082c77d2  strb r0, [r5]
 *   0x082c77d4  add sp, #0x14
 *   0x082c77d6  pop {r4, r5, r6, r7, pc}
 *   0x082c77d8  ldrb.w r3, [r4, #0x228]
 *   0x082c77dc  cmp r3, #1
 *   0x082c77de  add.w r6, r4, #0x1d8
 *   0x082c77e2  bne #0x82c784c
 *   0x082c77e4  ldrb r0, [r4, #5]
 *   0x082c77e6  add.w r3, r4, #0x184
 *   0x082c77ea  adds r2, r4, #6
 *   0x082c77ec  add.w r1, r4, #0xd4
 *   0x082c77f0  str r3, [sp]
 *   0x082c77f2  cbnz r0, #0x82c7848
 *   0x082c77f4  mov r3, r2
 *   0x082c77f6  ldr r2, [pc, #0x1e0]
 *   0x082c77f8  mov r0, r6
 *   0x082c77fa  bl #0x82c3b70
 *   0x082c77fe  ldr r2, [r5, #0xc]
 *   0x082c7800  ldrb r0, [r4, #4]
 *   0x082c7802  movs r1, #1
 *   0x082c7804  bl #0x829b5ce
 *   0x082c7808  ldrb.w r7, [r4, #0x228]
 *   0x082c780c  cmp r7, #0
 *   0x082c780e  beq #0x82c78b2
 *   0x082c7810  ldrb.w r3, [r4, #0x227]
 *   0x082c7814  mov r0, r5
 *   0x082c7816  cmp r3, #0
 *   0x082c7818  bne #0x82c789e
 *   0x082c781a  bl #0x82d2e18
 *   0x082c781e  movs r2, #1
 *   0x082c7820  ldrb.w r3, [r4, #0x1d6]
 *   0x082c7824  strd r6, r2, [sp]
 *   0x082c7828  add.w r2, r4, #0x184
 *   0x082c782c  movs r1, #0x15
 *   0x082c782e  bl #0x829bd40
 *   0x082c7832  add.w r0, r5, #0x10
 *   0x082c7836  bl #0x82d198a
 *   0x082c783a  movs r0, #0x11
 *   0x082c783c  bl #0x82cf654
 *   0x082c7840  movs r3, #2
 *   0x082c7842  strh r0, [r5, #8]
 *   0x082c7844  strb r3, [r5]
 *   0x082c7846  b #0x82c78da
 *   0x082c7848  ldr r3, [pc, #0x18c]
 *   0x082c784a  b #0x82c77f8
 *   0x082c784c  ldrb.w r1, [r4, #0x1d6]
 *   0x082c7850  cmp r1, #0x10
 *   0x082c7852  bne #0x82c7870
 *   0x082c7854  add.w r0, r4, #0x19c
 *   0x082c7858  str r0, [sp, #0xc]
 *   0x082c785a  bl #0x8298fc4
 *   0x082c785e  ldr r0, [sp, #0xc]
 *   0x082c7860  mov r3, r6
 *   0x082c7862  add.w r2, r4, #0x184
 *   0x082c7866  add.w r1, r4, #0xd4
 *   0x082c786a  bl #0x82c3548
 *   0x082c786e  b #0x82c77fe
 *   0x082c7870  cmp r1, #0xf
 *   0x082c7872  bhi #0x82c77fe
 *   0x082c7874  add.w r0, r4, #0x19c
 *   0x082c7878  movs r1, #0x10
 *   0x082c787a  str r0, [sp, #0xc]
 *   0x082c787c  bl #0x8298fc4
 *   0x082c7880  ldr r0, [sp, #0xc]
 *   0x082c7882  add.w r2, r4, #0x184
 *   0x082c7886  add.w r1, r4, #0xd4
 *   0x082c788a  mov r3, r6
 *   0x082c788c  bl #0x82c3548
 *   0x082c7890  ldrb.w r1, [r4, #0x1d6]
 *   0x082c7894  mov r2, r6
 *   0x082c7896  mov r0, r6
 *   0x082c7898  bl #0x82c35b8
 *   0x082c789c  b #0x82c77fe
 *   0x082c789e  bl #0x82d2e18
 *   0x082c78a2  movs r2, #1
 *   0x082c78a4  ldrb.w r3, [r4, #0x1d6]
 *   0x082c78a8  strd r6, r2, [sp]
 *   0x082c78ac  addw r2, r4, #0x21f
 *   0x082c78b0  b #0x82c782c
 *   0x082c78b2  mov r0, r5
 *   0x082c78b4  bl #0x82d2e18
 *   0x082c78b8  movs r2, #1
 *   0x082c78ba  ldrb.w r3, [r4, #0x1d6]
 *   0x082c78be  movs r1, #5
 *   0x082c78c0  strd r6, r2, [sp]
 *   0x082c78c4  mov r2, r7
 *   0x082c78c6  b #0x82c782e
 *   0x082c78c8  ldr r0, [r6]
 *   0x082c78ca  movs r2, #6
 *   0x082c78cc  movs r1, #0xe
 *   0x082c78ce  add.w r0, r0, #0x334
 *   0x082c78d2  bl #0x82d287c
 *   0x082c78d6  mov r6, r0
 *   0x082c78d8  cbnz r0, #0x82c78de
 *   0x082c78da  movs r0, #0
 *   0x082c78dc  b #0x82c77d4
 *   0x082c78de  ldr r3, [r5, #0xc]
 *   0x082c78e0  ldrb r0, [r4, #4]
 *   0x082c78e2  movs r2, #0x11
 *   0x082c78e4  movs r1, #0
 *   0x082c78e6  bl #0x82cf614
 *   0x082c78ea  ldrb r1, [r5, #1]
 *   0x082c78ec  str r1, [sp, #0xc]
 *   0x082c78ee  mov r0, r5
 *   0x082c78f0  bl #0x82d2e18
 *   0x082c78f4  ldr r1, [sp, #0xc]
 *   0x082c78f6  mov r2, r0
 *   0x082c78f8  add.w r0, r4, #0x19c
 *   0x082c78fc  bl #0x82c416a
 *   0x082c7900  movs r0, #0x1c
 *   0x082c7902  bl #0x829b5d8
 *   0x082c7906  movs r3, #3
 *   0x082c7908  strh r0, [r5, #8]
 *   0x082c790a  strb r3, [r5]
 *   0x082c790c  mov r0, r6
 *   0x082c790e  bl #0x8309150
 *   0x082c7912  b #0x82c78da
 *   0x082c7914  ldr r0, [r6]
 *   0x082c7916  movs r3, #1
 *   0x082c7918  movs r2, #0x11
 *   0x082c791a  movs r1, #3
 *   0x082c791c  add.w r0, r0, #0x334
 *   0x082c7920  bl #0x82d2676
 *   0x082c7924  mov r7, r0
 *   0x082c7926  cbz r0, #0x82c7970
 *   0x082c7928  ldrb r0, [r4, #4]
 *   0x082c792a  ldr r2, [r5, #0xc]
 *   0x082c792c  movs r1, #1
 *   0x082c792e  bl #0x829b5ce
 *   0x082c7932  ldrb.w r6, [r4, #0x228]
 *   0x082c7936  mov r0, r5
 *   0x082c7938  cbz r6, #0x82c795e
 *   0x082c793a  bl #0x82d2e18
 *   0x082c793e  movs r2, #0
 *   0x082c7940  ldrb.w r3, [r4, #0x1d6]
 *   0x082c7944  strd r2, r2, [sp]
 *   0x082c7948  movs r1, #0x1d
 *   0x082c794a  bl #0x829bd40
 *   0x082c794e  movs r3, #1
 *   0x082c7950  strb.w r3, [r4, #0x1d4]
 *   0x082c7954  mov r0, r7
 *   0x082c7956  bl #0x8309150
 *   0x082c795a  movs r3, #4
 *   0x082c795c  b #0x82c7844
 *   0x082c795e  bl #0x82d2e18
 *   0x082c7962  ldrb.w r3, [r4, #0x1d6]
 *   0x082c7966  mov r2, r6
 *   0x082c7968  strd r6, r6, [sp]
 *   0x082c796c  movs r1, #0xd
 *   0x082c796e  b #0x82c794a
 *   0x082c7970  ldr r0, [r6]
 *   0x082c7972  ldrb r1, [r5, #1]
 *   0x082c7974  movs r2, #0x11
 *   0x082c7976  add.w r0, r0, #0x334
 *   0x082c797a  bl #0x82d2868
 *   0x082c797e  mov r3, r0
 *   0x082c7980  cmp r0, #0
 *   0x082c7982  beq #0x82c78da
 *   0x082c7984  ldrh r2, [r0]
 *   0x082c7986  strb.w r7, [r4, #0x1d4]
 *   0x082c798a  add r3, r2
 *   0x082c798c  ldrb r3, [r3, #2]
 *   0x082c798e  strb.w r3, [r4, #0x1e8]
 *   0x082c7992  bl #0x8309150
 *   0x082c7996  mov r0, r5
 *   0x082c7998  bl #0x82d2e18
 *   0x082c799c  bl #0x8309150
 *   0x082c79a0  movs r0, #2
 *   0x082c79a2  b #0x82c77d4
 *   0x082c79a4  ldr r0, [r6]
 *   0x082c79a6  movs r2, #6
 *   0x082c79a8  movs r1, #0xe
 *   0x082c79aa  add.w r0, r0, #0x334
 *   0x082c79ae  bl #0x82d287c
 *   0x082c79b2  cmp r0, #0
 *   0x082c79b4  beq #0x82c78da
 *   0x082c79b6  movs r3, #1
 *   0x082c79b8  strb.w r3, [r4, #0x1d3]
 *   0x082c79bc  b #0x82c799c
 *   0x082c79be  ldr r1, [pc, #0x1c]
 *   0x082c79c0  ldr r0, [pc, #0x1c]
 *   0x082c79c2  movw r2, #0x206b
 *   0x082c79c6  bl #0x8267dd4
 *   0x082c79ca  b #0x82c78da
 *   0x082c79cc  movs r0, #1
 *   0x082c79ce  b #0x82c77d4
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fd344(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08267dd4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08298fc4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0829b5ce(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0829b5d8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0829bd40(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082c3548(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082c35b8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082c3b70(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082c416a(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082cf614(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082cf654(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d198a(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d2676(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d2868(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d287c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d2d38(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d2e0c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d2e18(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309150(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_082c7780(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082c7780;
L082c7780:
    *(uint32_t *)(_frame + 1004) = r4;
    *(uint32_t *)(_frame + 1008) = r5;
    *(uint32_t *)(_frame + 1012) = r6;
    *(uint32_t *)(_frame + 1016) = r7;
    *(uint32_t *)(_frame + 1020) = lr_;
    r6 = 0x14242DCCu;
    r4 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    r5 = r0;
    r1 = r0;
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    r0 = ext_082d2d38(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082c79cc;
L082c7798:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5));
    r1 = 0x060C8A08u;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fd344(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5));
    { int64_t _d = (int64_t)(r3) - (0x00000004u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000004u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L082c79be;
L082c77ac:
    switch (r3) {
    case 0: goto L082c77ba;
    case 1: goto L082c77d8;
    case 2: goto L082c78c8;
    case 3: goto L082c7914;
    case 4: goto L082c79a4;
    default: return r0; }
L082c77ba:
    r0 = 0x0000001Cu;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0829b5d8(r0, r1, r2, r3);
    r2 = 0x1388u;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 8)) = (uint16_t)r0;
    r1 = 0x00000004u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r5 + 0x00000010u;
    r0 = ext_082d2e0c(r0, r1, r2, r3);
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5)) = (uint8_t)r0;
L082c77d4:
    r4 = *(uint32_t *)(_frame + 1004);
    r5 = *(uint32_t *)(_frame + 1008);
    r6 = *(uint32_t *)(_frame + 1012);
    r7 = *(uint32_t *)(_frame + 1016);
    return r0;
L082c77d8:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 552));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = r4 + 0x000001D8u;
    if (!fZ) goto L082c784c;
L082c77e4:
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 5));
    r3 = r4 + 0x00000184u;
    { uint64_t _s = (uint64_t)(r4) + (0x00000006u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000006u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    r1 = r4 + 0x000000D4u;
    *(volatile uint32_t *)((_frame + 984)) = (uint32_t)r3;
    if (r0 != 0) goto L082c7848;
L082c77f4:
    r3 = r2;
    r2 = 0x14242F14u;
L082c77f8:
    r0 = r6;
    r0 = ext_082c3b70(r0, r1, r2, r3);
L082c77fe:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 12));
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0829b5ce(r0, r1, r2, r3);
    r7 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 552));
    { int64_t _d = (int64_t)(r7) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000000u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082c78b2;
L082c7810:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 551));
    r0 = r5;
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082c789e;
L082c781a:
    r0 = ext_082d2e18(r0, r1, r2, r3);
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 470));
    *(volatile uint32_t *)((_frame + 984)) = r6;
    *(volatile uint32_t *)((uint8_t *)((_frame + 984)) + 4) = r2;
    r2 = r4 + 0x00000184u;
L082c782c:
    r1 = 0x00000015u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082c782e:
    r0 = ext_0829bd40(r0, r1, r2, r3);
    r0 = r5 + 0x00000010u;
    r0 = ext_082d198a(r0, r1, r2, r3);
    r0 = 0x00000011u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082cf654(r0, r1, r2, r3);
    r3 = 0x00000002u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 8)) = (uint16_t)r0;
L082c7844:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5)) = (uint8_t)r3;
    goto L082c78da;
L082c7848:
    r3 = 0x14242F14u;
    goto L082c77f8;
L082c784c:
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 470));
    { int64_t _d = (int64_t)(r1) - (0x00000010u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000010u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082c7870;
L082c7854:
    r0 = r4 + 0x0000019Cu;
    *(volatile uint32_t *)((_frame + 996)) = (uint32_t)r0;
    r0 = ext_08298fc4(r0, r1, r2, r3);
    r0 = *(volatile uint32_t *)((_frame + 996));
    r3 = r6;
    r2 = r4 + 0x00000184u;
    r1 = r4 + 0x000000D4u;
    r0 = ext_082c3548(r0, r1, r2, r3);
    goto L082c77fe;
L082c7870:
    { int64_t _d = (int64_t)(r1) - (0x0000000Fu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x0000000Fu)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L082c77fe;
L082c7874:
    r0 = r4 + 0x0000019Cu;
    r1 = 0x00000010u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 996)) = (uint32_t)r0;
    r0 = ext_08298fc4(r0, r1, r2, r3);
    r0 = *(volatile uint32_t *)((_frame + 996));
    r2 = r4 + 0x00000184u;
    r1 = r4 + 0x000000D4u;
    r3 = r6;
    r0 = ext_082c3548(r0, r1, r2, r3);
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 470));
    r2 = r6;
    r0 = r6;
    r0 = ext_082c35b8(r0, r1, r2, r3);
    goto L082c77fe;
L082c789e:
    r0 = ext_082d2e18(r0, r1, r2, r3);
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 470));
    *(volatile uint32_t *)((_frame + 984)) = r6;
    *(volatile uint32_t *)((uint8_t *)((_frame + 984)) + 4) = r2;
    r2 = r4 + 0x0000021Fu;
    goto L082c782c;
L082c78b2:
    r0 = r5;
    r0 = ext_082d2e18(r0, r1, r2, r3);
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 470));
    r1 = 0x00000005u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 984)) = r6;
    *(volatile uint32_t *)((uint8_t *)((_frame + 984)) + 4) = r2;
    r2 = r7;
    goto L082c782e;
L082c78c8:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x0000000Eu;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r0 + 0x00000334u;
    r0 = ext_082d287c(r0, r1, r2, r3);
    r6 = r0;
    if (r0 != 0) goto L082c78de;
L082c78da:
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082c77d4;
L082c78de:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 12));
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    r2 = 0x00000011u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082cf614(r0, r1, r2, r3);
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 1));
    *(volatile uint32_t *)((_frame + 996)) = (uint32_t)r1;
    r0 = r5;
    r0 = ext_082d2e18(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)((_frame + 996));
    r2 = r0;
    r0 = r4 + 0x0000019Cu;
    r0 = ext_082c416a(r0, r1, r2, r3);
    r0 = 0x0000001Cu;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0829b5d8(r0, r1, r2, r3);
    r3 = 0x00000003u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 8)) = (uint16_t)r0;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5)) = (uint8_t)r3;
    r0 = r6;
    r0 = ext_08309150(r0, r1, r2, r3);
    goto L082c78da;
L082c7914:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x00000011u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000003u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r0 + 0x00000334u;
    r0 = ext_082d2676(r0, r1, r2, r3);
    r7 = r0;
    if (r0 == 0) goto L082c7970;
L082c7928:
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 12));
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0829b5ce(r0, r1, r2, r3);
    r6 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 552));
    r0 = r5;
    if (r6 == 0) goto L082c795e;
L082c793a:
    r0 = ext_082d2e18(r0, r1, r2, r3);
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 470));
    *(volatile uint32_t *)((_frame + 984)) = r2;
    *(volatile uint32_t *)((uint8_t *)((_frame + 984)) + 4) = r2;
    r1 = 0x0000001Du;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082c794a:
    r0 = ext_0829bd40(r0, r1, r2, r3);
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 468)) = (uint8_t)r3;
    r0 = r7;
    r0 = ext_08309150(r0, r1, r2, r3);
    r3 = 0x00000004u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082c7844;
L082c795e:
    r0 = ext_082d2e18(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 470));
    r2 = r6;
    *(volatile uint32_t *)((_frame + 984)) = r6;
    *(volatile uint32_t *)((uint8_t *)((_frame + 984)) + 4) = r6;
    r1 = 0x0000000Du;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082c794a;
L082c7970:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 1));
    r2 = 0x00000011u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r0 + 0x00000334u;
    r0 = ext_082d2868(r0, r1, r2, r3);
    r3 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082c78da;
L082c7984:
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 468)) = (uint8_t)r7;
    r3 = r3 + r2;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 2));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 488)) = (uint8_t)r3;
    r0 = ext_08309150(r0, r1, r2, r3);
    r0 = r5;
    r0 = ext_082d2e18(r0, r1, r2, r3);
L082c799c:
    r0 = ext_08309150(r0, r1, r2, r3);
    r0 = 0x00000002u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082c77d4;
L082c79a4:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x0000000Eu;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r0 + 0x00000334u;
    r0 = ext_082d287c(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082c78da;
L082c79b6:
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 467)) = (uint8_t)r3;
    goto L082c799c;
L082c79be:
    r1 = 0x0832FF87u;
    r0 = 0x0832E881u;
    r2 = 0x206Bu;
    r0 = ext_08267dd4(r0, r1, r2, r3);
    goto L082c78da;
L082c79cc:
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082c77d4;
    return r0;
}

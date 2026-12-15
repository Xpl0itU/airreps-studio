/*
 * func_082934ac — S865 CM4 image, flash 0x082934AC, 532 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x082934ac  push {r4, r5, lr}
 *   0x082934ae  mov r4, r1
 *   0x082934b0  sub sp, #0x2c
 *   0x082934b2  movs r2, #2
 *   0x082934b4  adds r1, #8
 *   0x082934b6  mov r5, r0
 *   0x082934b8  add.w r0, sp, #0xa
 *   0x082934bc  bl #0x8281b58
 *   0x082934c0  ldrb r3, [r4, #6]
 *   0x082934c2  ldr r1, [pc, #0x1fc]
 *   0x082934c4  ldr r0, [pc, #0x1fc]
 *   0x082934c6  movs r2, #1
 *   0x082934c8  bl #0x81fc2e4
 *   0x082934cc  ldrb r3, [r4, #6]
 *   0x082934ce  cmp r3, #0x31
 *   0x082934d0  bne #0x8293554
 *   0x082934d2  ldrh.w r3, [sp, #0xa]
 *   0x082934d6  str r3, [sp]
 *   0x082934d8  movs r2, #1
 *   0x082934da  ldrb r3, [r4, #0xa]
 *   0x082934dc  ldr r1, [pc, #0x1e8]
 *   0x082934de  ldr r0, [pc, #0x1e4]
 *   0x082934e0  bl #0x81fc2e4
 *   0x082934e4  ldrb r3, [r4, #0xa]
 *   0x082934e6  subs r2, r3, #1
 *   0x082934e8  cmp r2, #0xc
 *   0x082934ea  bhi #0x82935de
 *   0x082934ec  tbb [pc, r2]
 *   0x082934fe  cmp r3, #0xd
 *   0x08293500  beq #0x8293506
 *   0x08293502  cmp r3, #1
 *   0x08293504  bne #0x8293512
 *   0x08293506  ldrb.w r3, [r5, #0x42]
 *   0x0829350a  ubfx r3, r3, #4, #4
 *   0x0829350e  strb.w r3, [r5, #0x43]
 *   0x08293512  ldrb r3, [r4, #0xa]
 *   0x08293514  strb.w r3, [sp, #0x14]
 *   0x08293518  movs r1, #0
 *   0x0829351a  ldrh.w r3, [sp, #0xa]
 *   0x0829351e  str r5, [sp, #0x10]
 *   0x08293520  strh.w r3, [sp, #0x16]
 *   0x08293524  str r1, [sp, #0x18]
 *   0x08293526  add r2, sp, #0x10
 *   0x08293528  ldr r0, [pc, #0x1a0]
 *   0x0829352a  bl #0x81fd558
 *   0x0829352e  b #0x82935be
 *   0x08293530  str r5, [sp, #0x10]
 *   0x08293532  add r5, sp, #0xc
 *   0x08293534  strb.w r3, [sp, #0x14]
 *   0x08293538  movs r2, #4
 *   0x0829353a  ldrh.w r3, [sp, #0xa]
 *   0x0829353e  strh.w r3, [sp, #0x16]
 *   0x08293542  add.w r1, r4, #0xb
 *   0x08293546  mov r0, r5
 *   0x08293548  bl #0x8281b58
 *   0x0829354c  str r5, [sp, #0x18]
 *   0x0829354e  add r2, sp, #0x10
 *   0x08293550  movs r1, #0
 *   0x08293552  b #0x8293528
 *   0x08293554  cmp r3, #0x30
 *   0x08293556  bne #0x829356c
 *   0x08293558  ldr r1, [pc, #0x174]
 *   0x0829355a  ldr r0, [pc, #0x168]
 *   0x0829355c  str r5, [sp, #0x10]
 *   0x0829355e  movs r2, #0
 *   0x08293560  bl #0x81fc2e4
 *   0x08293564  ldr r0, [pc, #0x16c]
 *   0x08293566  add r2, sp, #0x10
 *   0x08293568  movs r1, #0
 *   0x0829356a  b #0x829352a
 *   0x0829356c  cmp r3, #0x50
 *   0x0829356e  bne #0x82935a0
 *   0x08293570  ldrh.w r3, [sp, #0xa]
 *   0x08293574  ldr r1, [pc, #0x160]
 *   0x08293576  ldr r0, [pc, #0x14c]
 *   0x08293578  movs r2, #1
 *   0x0829357a  bl #0x81fc2e4
 *   0x0829357e  ldrh.w r3, [sp, #0xa]
 *   0x08293582  cmp r3, #1
 *   0x08293584  beq #0x829358c
 *   0x08293586  movs r2, #2
 *   0x08293588  ldrb r1, [r4, #6]
 *   0x0829358a  b #0x8293668
 *   0x0829358c  ldrb r3, [r4, #0xa]
 *   0x0829358e  ldr r0, [pc, #0x14c]
 *   0x08293590  str r5, [sp, #0x10]
 *   0x08293592  and r3, r3, #0x7f
 *   0x08293596  strb.w r3, [sp, #0x14]
 *   0x0829359a  add r2, sp, #0x10
 *   0x0829359c  movs r1, #0
 *   0x0829359e  b #0x829352a
 *   0x082935a0  cmp r3, #0x10
 *   0x082935a2  bne #0x82935e2
 *   0x082935a4  movs r2, #1
 *   0x082935a6  ldrb r3, [r4, #0xa]
 *   0x082935a8  ldr r1, [pc, #0x134]
 *   0x082935aa  ldr r0, [pc, #0x118]
 *   0x082935ac  bl #0x81fc2e4
 *   0x082935b0  ldrb r2, [r4, #0xa]
 *   0x082935b2  cmp r2, #2
 *   0x082935b4  bne #0x82935c2
 *   0x082935b6  mov r1, r4
 *   0x082935b8  mov r0, r5
 *   0x082935ba  bl #0x8293384
 *   0x082935be  add sp, #0x2c
 *   0x082935c0  pop {r4, r5, pc}
 *   0x082935c2  cmp r2, #3
 *   0x082935c4  bne #0x82935ce
 *   0x082935c6  ldr r0, [pc, #0x11c]
 *   0x082935c8  mov r2, r5
 *   0x082935ca  movs r1, #0
 *   0x082935cc  b #0x829352a
 *   0x082935ce  ldrb r3, [r4, #6]
 *   0x082935d0  str r3, [sp]
 *   0x082935d2  ldr r1, [pc, #0x114]
 *   0x082935d4  ldr r0, [pc, #0xec]
 *   0x082935d6  mov r3, r5
 *   0x082935d8  movs r2, #2
 *   0x082935da  bl #0x81fc2e4
 *   0x082935de  movs r2, #1
 *   0x082935e0  b #0x8293588
 *   0x082935e2  cmp r3, #0x11
 *   0x082935e4  bne #0x82935f8
 *   0x082935e6  ldr r1, [pc, #0x104]
 *   0x082935e8  ldr r0, [pc, #0xd8]
 *   0x082935ea  movs r2, #0
 *   0x082935ec  bl #0x81fc2e4
 *   0x082935f0  ldr r0, [pc, #0xfc]
 *   0x082935f2  mov r2, r5
 *   0x082935f4  movs r1, #0
 *   0x082935f6  b #0x829352a
 *   0x082935f8  cmp r3, #0x20
 *   0x082935fa  bne #0x829362c
 *   0x082935fc  str r5, [sp, #0x10]
 *   0x082935fe  mov r5, r4
 *   0x08293600  ldr r1, [pc, #0xf0]
 *   0x08293602  ldrb r3, [r5, #0x12]!
 *   0x08293606  ldr r0, [pc, #0xbc]
 *   0x08293608  movs r2, #1
 *   0x0829360a  bl #0x81fc2e4
 *   0x0829360e  movs r2, #2
 *   0x08293610  mov r1, r5
 *   0x08293612  add r0, sp, #0x14
 *   0x08293614  bl #0x8281b58
 *   0x08293618  ldrb.w r3, [sp, #0x14]
 *   0x0829361c  cbz r3, #0x8293624
 *   0x0829361e  ldrb r3, [r4, #0x13]
 *   0x08293620  strb.w r3, [sp, #0x15]
 *   0x08293624  ldr r0, [pc, #0xd0]
 *   0x08293626  add r2, sp, #0x10
 *   0x08293628  movs r1, #0
 *   0x0829362a  b #0x829352a
 *   0x0829362c  cmp r3, #0x40
 *   0x0829362e  bne #0x8293642
 *   0x08293630  ldr r1, [pc, #0xc8]
 *   0x08293632  ldr r0, [pc, #0x90]
 *   0x08293634  movs r2, #0
 *   0x08293636  bl #0x81fc2e4
 *   0x0829363a  ldr r0, [pc, #0xc4]
 *   0x0829363c  mov r2, r5
 *   0x0829363e  movs r1, #0
 *   0x08293640  b #0x829352a
 *   0x08293642  cmp r3, #0x41
 *   0x08293644  bne #0x8293658
 *   0x08293646  ldr r1, [pc, #0xbc]
 *   0x08293648  ldr r0, [pc, #0x78]
 *   0x0829364a  movs r2, #0
 *   0x0829364c  bl #0x81fc2e4
 *   0x08293650  ldr r0, [pc, #0xb4]
 *   0x08293652  mov r2, r5
 *   0x08293654  movs r1, #0
 *   0x08293656  b #0x829352a
 *   0x08293658  cmp r3, #0x74
 *   0x0829365a  bne #0x8293698
 *   0x0829365c  ldrh.w r3, [sp, #0xa]
 *   0x08293660  cmp r3, #0xb
 *   0x08293662  beq #0x8293670
 *   0x08293664  movs r2, #2
 *   0x08293666  movs r1, #0x74
 *   0x08293668  mov r0, r5
 *   0x0829366a  bl #0x8293248
 *   0x0829366e  b #0x82935be
 *   0x08293670  ldrb r3, [r4, #0xa]
 *   0x08293672  strb.w r3, [sp, #0x14]
 *   0x08293676  movs r2, #8
 *   0x08293678  add.w r1, r4, #0xb
 *   0x0829367c  add r0, sp, #0x18
 *   0x0829367e  str r5, [sp, #0x10]
 *   0x08293680  bl #0x8281b58
 *   0x08293684  movs r2, #2
 *   0x08293686  add.w r1, r4, #0x13
 *   0x0829368a  add r0, sp, #0x20
 *   0x0829368c  bl #0x8281b58
 *   0x08293690  ldr r0, [pc, #0x78]
 *   0x08293692  add r2, sp, #0x10
 *   0x08293694  movs r1, #0
 *   0x08293696  b #0x829352a
 *   0x08293698  cmp r3, #0x60
 *   0x0829369a  bne #0x82936b2
 *   0x0829369c  movs r2, #2
 *   0x0829369e  add.w r1, r4, #0xa
 *   0x082936a2  add r0, sp, #0x14
 *   0x082936a4  str r5, [sp, #0x10]
 *   0x082936a6  bl #0x8281b58
 *   0x082936aa  ldr r0, [pc, #0x64]
 *   0x082936ac  add r2, sp, #0x10
 *   0x082936ae  movs r1, #0
 *   0x082936b0  b #0x829352a
 *   0x082936b2  movs r2, #0
 *   0x082936b4  ldr r1, [pc, #0x5c]
 *   0x082936b6  ldr r0, [pc, #0xc]
 *   0x082936b8  bl #0x81fc2e4
 *   0x082936bc  movs r2, #0
 *   0x082936be  b #0x8293588
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc2e4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fd558(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08281b58(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08293248(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08293384(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_082934ac(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082934ac;
L082934ac:
    *(uint32_t *)(_frame + 1012) = r4;
    *(uint32_t *)(_frame + 1016) = r5;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = r1;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { uint64_t _s = (uint64_t)(r1) + (0x00000008u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r1) ^ _res) & ((0x00000008u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    r5 = r0;
    r0 = (uint32_t)(uintptr_t)(_frame + 968) + 0x0000000Au;
    r0 = ext_08281b58(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 6));
    r1 = 0x06033157u;
    r0 = 0x0830F7E3u;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 6));
    { int64_t _d = (int64_t)(r3) - (0x00000031u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000031u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08293554;
L082934d2:
    r3 = *(volatile uint16_t *)((_frame + 978));
    *(volatile uint32_t *)((_frame + 968)) = (uint32_t)r3;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 10));
    r1 = 0x060330E0u;
    r0 = 0x0830F7E3u;
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 10));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    { int64_t _d = (int64_t)(r2) - (0x0000000Cu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x0000000Cu)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L082935de;
L082934ec:
    switch (r2) {
    case 0: goto L082934fe;
    case 1: goto L082934fe;
    case 2: goto L082934fe;
    case 3: goto L082934fe;
    case 4: goto L08293530;
    case 5: goto L082934fe;
    case 6: goto L082934fe;
    case 7: goto L082934fe;
    case 8: goto L082934fe;
    case 9: goto L082935de;
    case 10: goto L082934fe;
    case 11: goto L082934fe;
    case 12: goto L082934fe;
    default: return r0; }
L082934fe:
    { int64_t _d = (int64_t)(r3) - (0x0000000Du);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x0000000Du)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08293506;
L08293502:
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08293512;
L08293506:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 66));
    r3 = (r3 >> 4) & 0x0000000Fu;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 67)) = (uint8_t)r3;
L08293512:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 10));
    *(volatile uint8_t *)((_frame + 988)) = (uint8_t)r3;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = *(volatile uint16_t *)((_frame + 978));
    *(volatile uint32_t *)((_frame + 984)) = (uint32_t)r5;
    *(volatile uint16_t *)((_frame + 990)) = (uint16_t)r3;
    *(volatile uint32_t *)((_frame + 992)) = (uint32_t)r1;
    r2 = (uint32_t)(uintptr_t)(_frame + 968) + 0x00000010u;
L08293528:
    r0 = 0x38000012u;
L0829352a:
    r0 = ext_081fd558(r0, r1, r2, r3);
    goto L082935be;
L08293530:
    *(volatile uint32_t *)((_frame + 984)) = (uint32_t)r5;
    r5 = (uint32_t)(uintptr_t)(_frame + 968) + 0x0000000Cu;
    *(volatile uint8_t *)((_frame + 988)) = (uint8_t)r3;
    r2 = 0x00000004u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = *(volatile uint16_t *)((_frame + 978));
    *(volatile uint16_t *)((_frame + 990)) = (uint16_t)r3;
    r1 = r4 + 0x0000000Bu;
    r0 = r5;
    r0 = ext_08281b58(r0, r1, r2, r3);
    *(volatile uint32_t *)((_frame + 992)) = (uint32_t)r5;
    r2 = (uint32_t)(uintptr_t)(_frame + 968) + 0x00000010u;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08293528;
L08293554:
    { int64_t _d = (int64_t)(r3) - (0x00000030u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000030u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0829356c;
L08293558:
    r1 = 0x06033084u;
    r0 = 0x0830F7E3u;
    *(volatile uint32_t *)((_frame + 984)) = (uint32_t)r5;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    r0 = 0x38000013u;
    r2 = (uint32_t)(uintptr_t)(_frame + 968) + 0x00000010u;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0829352a;
L0829356c:
    { int64_t _d = (int64_t)(r3) - (0x00000050u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000050u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082935a0;
L08293570:
    r3 = *(volatile uint16_t *)((_frame + 978));
    r1 = 0x0603301Au;
    r0 = 0x0830F7E3u;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    r3 = *(volatile uint16_t *)((_frame + 978));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0829358c;
L08293586:
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L08293588:
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 6));
    goto L08293668;
L0829358c:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 10));
    r0 = 0x38000011u;
    *(volatile uint32_t *)((_frame + 984)) = (uint32_t)r5;
    r3 = (r3 & 0x0000007Fu);
    *(volatile uint8_t *)((_frame + 988)) = (uint8_t)r3;
    r2 = (uint32_t)(uintptr_t)(_frame + 968) + 0x00000010u;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0829352a;
L082935a0:
    { int64_t _d = (int64_t)(r3) - (0x00000010u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000010u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082935e2;
L082935a4:
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 10));
    r1 = 0x06032FB3u;
    r0 = 0x0830F7E3u;
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 10));
    { int64_t _d = (int64_t)(r2) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000002u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082935c2;
L082935b6:
    r1 = r4;
    r0 = r5;
    r0 = ext_08293384(r0, r1, r2, r3);
L082935be:
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    return r0;
L082935c2:
    { int64_t _d = (int64_t)(r2) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000003u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082935ce;
L082935c6:
    r0 = 0x38000015u;
    r2 = r5;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0829352a;
L082935ce:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 6));
    *(volatile uint32_t *)((_frame + 968)) = (uint32_t)r3;
    r1 = 0x06032F61u;
    r0 = 0x0830F7E3u;
    r3 = r5;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc2e4(r0, r1, r2, r3);
L082935de:
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08293588;
L082935e2:
    { int64_t _d = (int64_t)(r3) - (0x00000011u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000011u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082935f8;
L082935e6:
    r1 = 0x06032EF9u;
    r0 = 0x0830F7E3u;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    r0 = 0x38000005u;
    r2 = r5;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0829352a;
L082935f8:
    { int64_t _d = (int64_t)(r3) - (0x00000020u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000020u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0829362c;
L082935fc:
    *(volatile uint32_t *)((_frame + 984)) = (uint32_t)r5;
    r5 = r4;
    r1 = 0x06032E92u;
    _ea = (uintptr_t)(((uint8_t *)(uintptr_t)r5 + 18));
    r3 = *(volatile uint8_t *)(((uint8_t *)_ea));
    r5 = (uint32_t)_ea;
    r0 = 0x0830F7E3u;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r5;
    r0 = (uint32_t)(uintptr_t)(_frame + 968) + 0x00000014u;
    r0 = ext_08281b58(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)((_frame + 988));
    if (r3 == 0) goto L08293624;
L0829361e:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 19));
    *(volatile uint8_t *)((_frame + 989)) = (uint8_t)r3;
L08293624:
    r0 = 0x38000014u;
    r2 = (uint32_t)(uintptr_t)(_frame + 968) + 0x00000010u;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0829352a;
L0829362c:
    { int64_t _d = (int64_t)(r3) - (0x00000040u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000040u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08293642;
L08293630:
    r1 = 0x06032E2Fu;
    r0 = 0x0830F7E3u;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    r0 = 0x38000016u;
    r2 = r5;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0829352a;
L08293642:
    { int64_t _d = (int64_t)(r3) - (0x00000041u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000041u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08293658;
L08293646:
    r1 = 0x06032DCEu;
    r0 = 0x0830F7E3u;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    r0 = 0x38000017u;
    r2 = r5;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0829352a;
L08293658:
    { int64_t _d = (int64_t)(r3) - (0x00000074u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000074u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08293698;
L0829365c:
    r3 = *(volatile uint16_t *)((_frame + 978));
    { int64_t _d = (int64_t)(r3) - (0x0000000Bu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x0000000Bu)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08293670;
L08293664:
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000074u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L08293668:
    r0 = r5;
    r0 = ext_08293248(r0, r1, r2, r3);
    goto L082935be;
L08293670:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 10));
    *(volatile uint8_t *)((_frame + 988)) = (uint8_t)r3;
    r2 = 0x00000008u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r4 + 0x0000000Bu;
    r0 = (uint32_t)(uintptr_t)(_frame + 968) + 0x00000018u;
    *(volatile uint32_t *)((_frame + 984)) = (uint32_t)r5;
    r0 = ext_08281b58(r0, r1, r2, r3);
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r4 + 0x00000013u;
    r0 = (uint32_t)(uintptr_t)(_frame + 968) + 0x00000020u;
    r0 = ext_08281b58(r0, r1, r2, r3);
    r0 = 0x38000018u;
    r2 = (uint32_t)(uintptr_t)(_frame + 968) + 0x00000010u;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0829352a;
L08293698:
    { int64_t _d = (int64_t)(r3) - (0x00000060u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000060u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082936b2;
L0829369c:
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r4 + 0x0000000Au;
    r0 = (uint32_t)(uintptr_t)(_frame + 968) + 0x00000014u;
    *(volatile uint32_t *)((_frame + 984)) = (uint32_t)r5;
    r0 = ext_08281b58(r0, r1, r2, r3);
    r0 = 0x38000019u;
    r2 = (uint32_t)(uintptr_t)(_frame + 968) + 0x00000010u;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0829352a;
L082936b2:
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x06032D84u;
    r0 = 0x0830F7E3u;
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08293588;
    return r0;
}

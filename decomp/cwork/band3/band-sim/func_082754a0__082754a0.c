/*
 * func_082754a0 — S865 CM4 image, flash 0x082754A0, 232 bytes.
 * GENERATED candidate (tools/gen_band.py, sim backend:
 * register-file simulation) from the original:
 *   0x082754a0  push {r4, r5, r6, r7, lr}
 *   0x082754a2  mov r4, r0
 *   0x082754a4  sub sp, #0x14
 *   0x082754a6  mov r5, r1
 *   0x082754a8  cbnz r1, #0x82754ba
 *   0x082754aa  ldr r2, [pc, #0xdc]
 *   0x082754ac  movw r3, #0x3db
 *   0x082754b0  add.w r1, r2, #0x51
 *   0x082754b4  mov r0, r5
 *   0x082754b6  bl #0x81fc7fc
 *   0x082754ba  ldr r6, [pc, #0xd0]
 *   0x082754bc  ldrb.w r2, [r6, #0x1c0]
 *   0x082754c0  ands r7, r2, #1
 *   0x082754c4  beq #0x82754d8
 *   0x082754c6  ldr r1, [pc, #0xc8]
 *   0x082754c8  ldr r0, [pc, #0xc8]
 *   0x082754ca  ldr r5, [pc, #0xcc]
 *   0x082754cc  movs r2, #0
 *   0x082754ce  bl #0x81fc310
 *   0x082754d2  mov r0, r5
 *   0x082754d4  add sp, #0x14
 *   0x082754d6  pop {r4, r5, r6, r7, pc}
 *   0x082754d8  bl #0x82832d0
 *   0x082754dc  cbnz r4, #0x82754f2
 *   0x082754de  ldr r1, [pc, #0xbc]
 *   0x082754e0  ldr r0, [pc, #0xb0]
 *   0x082754e2  ldr r5, [pc, #0xbc]
 *   0x082754e4  mov r3, r4
 *   0x082754e6  movs r2, #1
 *   0x082754e8  bl #0x81fc310
 *   0x082754ec  bl #0x82832ec
 *   0x082754f0  b #0x82754d2
 *   0x082754f2  ldr r1, [pc, #0xb0]
 *   0x082754f4  mov r2, r4
 *   0x082754f6  add.w r0, r6, #0x170
 *   0x082754fa  bl #0x8281ef2
 *   0x082754fe  cmp r0, #0
 *   0x08275500  beq #0x82754de
 *   0x08275502  ldrh r3, [r4, #0x16]
 *   0x08275504  strh.w r3, [sp, #4]
 *   0x08275508  movs r3, #1
 *   0x0827550a  strh.w r3, [sp, #6]
 *   0x0827550e  ldrb r3, [r5]
 *   0x08275510  ldrb.w r6, [r4, #0x42]
 *   0x08275514  cbnz r3, #0x827556a
 *   0x08275516  cbz r6, #0x827552a
 *   0x08275518  subs r3, r6, #1
 *   0x0827551a  uxtb r3, r3
 *   0x0827551c  strb.w r3, [r4, #0x42]
 *   0x08275520  cbz r3, #0x827552a
 *   0x08275522  bl #0x82832ec
 *   0x08275526  ldr r5, [pc, #0x80]
 *   0x08275528  b #0x82754d2
 *   0x0827552a  movs r3, #5
 *   0x0827552c  strh.w r3, [sp, #6]
 *   0x08275530  ldrb.w r3, [r4, #0x42]
 *   0x08275534  ldr r1, [pc, #0x74]
 *   0x08275536  ldr r0, [pc, #0x5c]
 *   0x08275538  movs r2, #1
 *   0x0827553a  bl #0x81fc2e4
 *   0x0827553e  movw r3, #0x80d
 *   0x08275542  strh.w r3, [sp, #8]
 *   0x08275546  movs r3, #4
 *   0x08275548  strb.w r3, [sp, #0xa]
 *   0x0827554c  ldr r2, [pc, #0x60]
 *   0x0827554e  add r3, sp, r3
 *   0x08275550  mov r1, r6
 *   0x08275552  add r0, sp, #8
 *   0x08275554  str.w r3, [sp, #0xb]
 *   0x08275558  bl #0x826bfb0
 *   0x0827555c  mov r5, r0
 *   0x0827555e  cbz r0, #0x8275564
 *   0x08275560  strb.w r6, [r4, #0x42]
 *   0x08275564  bl #0x82832ec
 *   0x08275568  b #0x82754d2
 *   0x0827556a  cmp r3, #1
 *   0x0827556c  bne #0x8275576
 *   0x0827556e  adds r3, r6, #1
 *   0x08275570  strb.w r3, [r4, #0x42]
 *   0x08275574  b #0x8275530
 *   0x08275576  ldr r1, [pc, #0x3c]
 *   0x08275578  ldr r0, [pc, #0x18]
 *   0x0827557a  ldr r5, [pc, #0x3c]
 *   0x0827557c  mov r2, r7
 *   0x0827557e  bl #0x81fc310
 *   0x08275582  bl #0x82832ec
 *   0x08275586  b #0x82754d2
 * Proof decides: this file converts nothing until ae2_probe.py
 * records C-byte or C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc2e4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fc310(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fc7fc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0826bfb0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08281ef2(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082832d0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082832ec(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_082754a0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082754a0;
L082754a0:
    *(uint32_t *)(_frame + 1004) = r4;
    *(uint32_t *)(_frame + 1008) = r5;
    *(uint32_t *)(_frame + 1012) = r6;
    *(uint32_t *)(_frame + 1016) = r7;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = r0;
    r5 = r1;
    if (r1 != 0) goto L082754ba;
L082754aa:
    r2 = 0x060D7706u;
    r3 = 0x03DBu;
    r1 = r2 + 0x00000051u;
    r0 = r5;
    r0 = ext_081fc7fc(r0, r1, r2, r3);
L082754ba:
    r6 = 0x14241518u;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 448));
    r7 = (r2 & 0x00000001u);
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082754d8;
L082754c6:
    r1 = 0x0604BCDEu;
    r0 = 0x0830F803u;
    r5 = 0x03FFFFF5u;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc310(r0, r1, r2, r3);
L082754d2:
    r0 = r5;
    r4 = *(uint32_t *)(_frame + 1004);
    r5 = *(uint32_t *)(_frame + 1008);
    r6 = *(uint32_t *)(_frame + 1012);
    r7 = *(uint32_t *)(_frame + 1016);
    return r0;
L082754d8:
    r0 = ext_082832d0(r0, r1, r2, r3);
    if (r4 != 0) goto L082754f2;
L082754de:
    r1 = 0x06046627u;
    r0 = 0x0830F803u;
    r5 = 0x10000004u;
    r3 = r4;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc310(r0, r1, r2, r3);
    r0 = ext_082832ec(r0, r1, r2, r3);
    goto L082754d2;
L082754f2:
    r1 = 0x08281EE9u;
    r2 = r4;
    r0 = r6 + 0x00000170u;
    r0 = ext_08281ef2(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082754de;
L08275502:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 22));
    *(volatile uint16_t *)((_frame + 988)) = (uint16_t)r3;
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)((_frame + 990)) = (uint16_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5));
    r6 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 66));
    if (r3 != 0) goto L0827556a;
L08275516:
    if (r6 == 0) goto L0827552a;
L08275518:
    { int64_t _d = (int64_t)(r6) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000001u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r3 = r3 & 0xFFu;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 66)) = (uint8_t)r3;
    if (r3 == 0) goto L0827552a;
L08275522:
    r0 = ext_082832ec(r0, r1, r2, r3);
    r5 = 0x03FFFFFAu;
    goto L082754d2;
L0827552a:
    r3 = 0x00000005u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)((_frame + 990)) = (uint16_t)r3;
L08275530:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 66));
    r1 = 0x060466D0u;
    r0 = 0x0830F803u;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    r3 = 0x080Du;
    *(volatile uint16_t *)((_frame + 992)) = (uint16_t)r3;
    r3 = 0x00000004u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)((_frame + 994)) = (uint8_t)r3;
    r2 = 0x08276205u;
    r3 = (uint32_t)(uintptr_t)(_frame + 984) + r3;
    r1 = r6;
    r0 = (uint32_t)(uintptr_t)(_frame + 984) + 0x00000008u;
    *(volatile uint32_t *)((_frame + 995)) = (uint32_t)r3;
    r0 = ext_0826bfb0(r0, r1, r2, r3);
    r5 = r0;
    if (r0 == 0) goto L08275564;
L08275560:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 66)) = (uint8_t)r6;
L08275564:
    r0 = ext_082832ec(r0, r1, r2, r3);
    goto L082754d2;
L0827556a:
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08275576;
L0827556e:
    { uint64_t _s = (uint64_t)(r6) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r6) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 66)) = (uint8_t)r3;
    goto L08275530;
L08275576:
    r1 = 0x06046684u;
    r0 = 0x0830F803u;
    r5 = 0x03FFFFF1u;
    r2 = r7;
    r0 = ext_081fc310(r0, r1, r2, r3);
    r0 = ext_082832ec(r0, r1, r2, r3);
    goto L082754d2;
    return r0;
}

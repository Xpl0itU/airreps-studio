/*
 * func_0827761c — S865 CM4 image, flash 0x0827761C, 176 bytes.
 * GENERATED candidate (tools/gen_band.py, sim backend:
 * register-file simulation) from the original:
 *   0x0827761c  push {r0, r1, r4, r5, r6, lr}
 *   0x0827761e  ldr r3, [pc, #0xac]
 *   0x08277620  mov r6, r0
 *   0x08277622  ldrh r2, [r3, #4]
 *   0x08277624  ldr r0, [r3]
 *   0x08277626  ldrb r3, [r3, #6]
 *   0x08277628  str r0, [sp]
 *   0x0827762a  mov r5, r1
 *   0x0827762c  strh.w r2, [sp, #4]
 *   0x08277630  strb.w r3, [sp, #6]
 *   0x08277634  cbz r6, #0x827763c
 *   0x08277636  subs r3, r1, #1
 *   0x08277638  cmp r3, #0xef
 *   0x0827763a  bls #0x827764c
 *   0x0827763c  ldr r2, [pc, #0x90]
 *   0x0827763e  mov.w r3, #0x164
 *   0x08277642  add.w r1, r2, #0x4b
 *   0x08277646  movs r0, #0
 *   0x08277648  bl #0x81fc7fc
 *   0x0827764c  bl #0x82832d0
 *   0x08277650  ldr r1, [pc, #0x80]
 *   0x08277652  ldr r0, [pc, #0x84]
 *   0x08277654  movs r2, #0
 *   0x08277656  bl #0x81fc2e4
 *   0x0827765a  movs r1, #0xf5
 *   0x0827765c  movs r0, #0
 *   0x0827765e  bl #0x8281af0
 *   0x08277662  mov r4, r0
 *   0x08277664  cbz r0, #0x82776b6
 *   0x08277666  movs r2, #3
 *   0x08277668  mov r1, sp
 *   0x0827766a  adds r0, #1
 *   0x0827766c  bl #0x8283798
 *   0x08277670  movs r2, #0xf1
 *   0x08277672  movs r1, #0
 *   0x08277674  adds r0, r4, #4
 *   0x08277676  bl #0x828380c
 *   0x0827767a  cmp r5, #0xdf
 *   0x0827767c  ite hi
 *   0x0827767e  movs r3, #0
 *   0x08277680  movs r3, #1
 *   0x08277682  mov r2, r5
 *   0x08277684  strb r3, [r4, #4]
 *   0x08277686  mov r1, r6
 *   0x08277688  adds r0, r4, #5
 *   0x0827768a  bl #0x8283798
 *   0x0827768e  ldr r3, [pc, #0x4c]
 *   0x08277690  movs r2, #0
 *   0x08277692  mov r1, r4
 *   0x08277694  movw r0, #0xc52
 *   0x08277698  bl #0x826c668
 *   0x0827769c  mov r5, r0
 *   0x0827769e  cbz r0, #0x82776b0
 *   0x082776a0  ldr r2, [pc, #0x3c]
 *   0x082776a2  mov.w r3, #0x17a
 *   0x082776a6  sub.w r1, r4, #0x13
 *   0x082776aa  movs r0, #0
 *   0x082776ac  bl #0x82824b0
 *   0x082776b0  bl #0x82832ec
 *   0x082776b4  b #0x82776c6
 *   0x082776b6  mov r2, r0
 *   0x082776b8  ldr r1, [pc, #0x28]
 *   0x082776ba  ldr r0, [pc, #0x1c]
 *   0x082776bc  ldr r5, [pc, #0x28]
 *   0x082776be  bl #0x81fc310
 *   0x082776c2  bl #0x82832ec
 *   0x082776c6  mov r0, r5
 *   0x082776c8  add sp, #8
 *   0x082776ca  pop {r4, r5, r6, pc}
 * Proof decides: this file converts nothing until ae2_probe.py
 * records C-byte or C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc2e4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fc310(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fc7fc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0826c668(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08281af0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082824b0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082832d0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082832ec(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08283798(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0828380c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_0827761c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    int _itfN = 0, _itfZ = 0, _itfC = 0, _itfV = 0;
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + sizeof(_frame); _p++) *_p = 0;
    (void)_frame; (void)lr_;
    goto L0827761c;
L0827761c:
    *(uint32_t *)(_frame + 1000) = r0;
    *(uint32_t *)(_frame + 1004) = r1;
    *(uint32_t *)(_frame + 1008) = r4;
    *(uint32_t *)(_frame + 1012) = r5;
    *(uint32_t *)(_frame + 1016) = r6;
    *(uint32_t *)(_frame + 1020) = lr_;
    r3 = 0x0830BD96u;
    r6 = r0;
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 4));
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 6));
    *(volatile uint32_t *)((_frame + 1000)) = (uint32_t)r0;
    r5 = r1;
    *(volatile uint16_t *)((_frame + 1004)) = (uint16_t)r2;
    *(volatile uint8_t *)((_frame + 1006)) = (uint8_t)r3;
    if (r6 == 0) goto L0827763c;
L08277636:
    { int64_t _d = (int64_t)(r1) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000001u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    { int64_t _d = (int64_t)(r3) - (0x000000EFu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x000000EFu)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L0827764c;
L0827763c:
    r2 = 0x060D7FC7u;
    r3 = 0x00000164u;
    r1 = r2 + 0x0000004Bu;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc7fc(r0, r1, r2, r3);
L0827764c:
    r0 = ext_082832d0(r0, r1, r2, r3);
    r1 = 0x06047461u;
    r0 = 0x0830F803u;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    r1 = 0x000000F5u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08281af0(r0, r1, r2, r3);
    r4 = r0;
    if (r0 == 0) goto L082776b6;
L08277666:
    r2 = 0x00000003u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (uint32_t)(uintptr_t)(_frame + 1000);
    { uint64_t _s = (uint64_t)(r0) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r0 = ext_08283798(r0, r1, r2, r3);
    r2 = 0x000000F1u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { uint64_t _s = (uint64_t)(r4) + (0x00000004u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000004u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r0 = ext_0828380c(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r5) - (0x000000DFu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x000000DFu)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    _itfN = fN; _itfZ = fZ; _itfC = fC; _itfV = fV;
    if ((_itfC && !_itfZ)) {
        r3 = 0x00000000u;
        _res = r3;
        fN = (int)(_res >> 31); fZ = (_res == 0);
    }
    if ((!_itfC || _itfZ)) {
        r3 = 0x00000001u;
        _res = r3;
        fN = (int)(_res >> 31); fZ = (_res == 0);
    }
    r2 = r5;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 4)) = (uint8_t)r3;
    r1 = r6;
    { uint64_t _s = (uint64_t)(r4) + (0x00000005u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000005u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r0 = ext_08283798(r0, r1, r2, r3);
    r3 = 0x08276C1Du;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r4;
    r0 = 0x0C52u;
    r0 = ext_0826c668(r0, r1, r2, r3);
    r5 = r0;
    if (r0 == 0) goto L082776b0;
L082776a0:
    r2 = 0x0832C667u;
    r3 = 0x0000017Au;
    r1 = r4 - 0x00000013u;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082824b0(r0, r1, r2, r3);
L082776b0:
    r0 = ext_082832ec(r0, r1, r2, r3);
    goto L082776c6;
L082776b6:
    r2 = r0;
    r1 = 0x0604740Fu;
    r0 = 0x0830F803u;
    r5 = 0x03FFFFF2u;
    r0 = ext_081fc310(r0, r1, r2, r3);
    r0 = ext_082832ec(r0, r1, r2, r3);
L082776c6:
    r0 = r5;
    r4 = *(uint32_t *)(_frame + 1008);
    r5 = *(uint32_t *)(_frame + 1012);
    r6 = *(uint32_t *)(_frame + 1016);
    return r0;
    return r0;
}

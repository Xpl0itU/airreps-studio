/*
 * func_0821e390 — S865 CM4 image, flash 0x0821E390, 200 bytes.
 * GENERATED candidate (tools/gen_band.py, sim backend:
 * register-file simulation) from the original:
 *   0x0821e390  push.w {r4, r5, r6, r7, r8, sb, sl, lr}
 *   0x0821e394  sub sp, #0x30
 *   0x0821e396  mov r6, r2
 *   0x0821e398  str r3, [sp]
 *   0x0821e39a  mov r7, r0
 *   0x0821e39c  mov r5, r1
 *   0x0821e39e  ldr r0, [pc, #0xb8]
 *   0x0821e3a0  mov r4, r3
 *   0x0821e3a2  movs r2, #2
 *   0x0821e3a4  mov r3, r1
 *   0x0821e3a6  ldr r1, [pc, #0xb4]
 *   0x0821e3a8  bl #0x8309260
 *   0x0821e3ac  cmp r6, #2
 *   0x0821e3ae  bne #0x821e3e6
 *   0x0821e3b0  cbnz r4, #0x821e3e6
 *   0x0821e3b2  cmp r5, #0x40
 *   0x0821e3b4  bne #0x821e3ee
 *   0x0821e3b6  bl #0x8221a30
 *   0x0821e3ba  mov r5, r0
 *   0x0821e3bc  bl #0x821e338
 *   0x0821e3c0  bl #0x821e084
 *   0x0821e3c4  mov r4, r0
 *   0x0821e3c6  cbnz r0, #0x821e3d6
 *   0x0821e3c8  ldr r1, [pc, #0x94]
 *   0x0821e3ca  movw r2, #0x24a
 *   0x0821e3ce  add.w r0, r1, #0x40
 *   0x0821e3d2  bl #0x8267e20
 *   0x0821e3d6  mov r1, r5
 *   0x0821e3d8  mov.w r0, #0x50000000
 *   0x0821e3dc  bl #0x8296754
 *   0x0821e3e0  movs r3, #2
 *   0x0821e3e2  str r0, [r4]
 *   0x0821e3e4  strh r3, [r4, #4]
 *   0x0821e3e6  movs r0, #0
 *   0x0821e3e8  add sp, #0x30
 *   0x0821e3ea  pop.w {r4, r5, r6, r7, r8, sb, sl, pc}
 *   0x0821e3ee  movs r2, #0x24
 *   0x0821e3f0  mov r1, r4
 *   0x0821e3f2  add r0, sp, #0xc
 *   0x0821e3f4  bl #0x82665c0
 *   0x0821e3f8  bl #0x821e338
 *   0x0821e3fc  movs r2, #6
 *   0x0821e3fe  add r1, sp, #0xc
 *   0x0821e400  mvn r0, #0x100
 *   0x0821e404  bl #0x81ff2dc
 *   0x0821e408  ldr.w sb, [pc, #0x5c]
 *   0x0821e40c  mov r6, r0
 *   0x0821e40e  mov.w sl, #6
 *   0x0821e412  cmp r6, r4
 *   0x0821e414  beq #0x821e3e6
 *   0x0821e416  bl #0x821e084
 *   0x0821e41a  mov r5, r0
 *   0x0821e41c  cbnz r0, #0x821e42a
 *   0x0821e41e  ldr r0, [pc, #0x44]
 *   0x0821e420  movw r2, #0x262
 *   0x0821e424  mov r1, sb
 *   0x0821e426  bl #0x8267e20
 *   0x0821e42a  add r3, sp, #0xc
 *   0x0821e42c  mla r8, sl, r4, r3
 *   0x0821e430  mov r1, r8
 *   0x0821e432  mov.w r0, #0x50000000
 *   0x0821e436  bl #0x8296754
 *   0x0821e43a  movs r3, #2
 *   0x0821e43c  strb r3, [r5, #4]
 *   0x0821e43e  str r0, [r5]
 *   0x0821e440  movs r2, #6
 *   0x0821e442  mov r1, r7
 *   0x0821e444  mov r0, r8
 *   0x0821e446  bl #0x820e4ae
 *   0x0821e44a  cmp r0, #0
 *   0x0821e44c  ite eq
 *   0x0821e44e  movs r3, #0x60
 *   0x0821e450  movs r3, #0x40
 *   0x0821e452  strb r3, [r5, #5]
 *   0x0821e454  adds r4, #1
 *   0x0821e456  b #0x821e412
 * Proof decides: this file converts nothing until ae2_probe.py
 * records C-byte or C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081ff2dc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820e4ae(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0821e084(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0821e338(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08221a30(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082665c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08267e20(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08296754(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_0821e390(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0821e390;
L0821e390:
    *(uint32_t *)(_frame + 992) = r4;
    *(uint32_t *)(_frame + 996) = r5;
    *(uint32_t *)(_frame + 1000) = r6;
    *(uint32_t *)(_frame + 1004) = r7;
    *(uint32_t *)(_frame + 1008) = r8;
    *(uint32_t *)(_frame + 1012) = r9;
    *(uint32_t *)(_frame + 1016) = r10;
    *(uint32_t *)(_frame + 1020) = lr_;
    r6 = r2;
    *(volatile uint32_t *)((_frame + 944)) = (uint32_t)r3;
    r7 = r0;
    r5 = r1;
    r0 = 0x08339484u;
    r4 = r3;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r1;
    r1 = 0x06081899u;
    r0 = ext_08309260(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r6) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000002u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0821e3e6;
L0821e3b0:
    if (r4 != 0) goto L0821e3e6;
L0821e3b2:
    { int64_t _d = (int64_t)(r5) - (0x00000040u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000040u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0821e3ee;
L0821e3b6:
    r0 = ext_08221a30(r0, r1, r2, r3);
    r5 = r0;
    r0 = ext_0821e338(r0, r1, r2, r3);
    r0 = ext_0821e084(r0, r1, r2, r3);
    r4 = r0;
    if (r0 != 0) goto L0821e3d6;
L0821e3c8:
    r1 = 0x060818EBu;
    r2 = 0x024Au;
    r0 = r1 + 0x00000040u;
    r0 = ext_08267e20(r0, r1, r2, r3);
L0821e3d6:
    r1 = r5;
    r0 = 0x50000000u;
    r0 = ext_08296754(r0, r1, r2, r3);
    r3 = 0x00000002u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4)) = (uint32_t)r0;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 4)) = (uint16_t)r3;
L0821e3e6:
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = *(uint32_t *)(_frame + 992);
    r5 = *(uint32_t *)(_frame + 996);
    r6 = *(uint32_t *)(_frame + 1000);
    r7 = *(uint32_t *)(_frame + 1004);
    r8 = *(uint32_t *)(_frame + 1008);
    r9 = *(uint32_t *)(_frame + 1012);
    r10 = *(uint32_t *)(_frame + 1016);
    return r0;
L0821e3ee:
    r2 = 0x00000024u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r4;
    r0 = (uint32_t)(uintptr_t)(_frame + 944) + 0x0000000Cu;
    r0 = ext_082665c0(r0, r1, r2, r3);
    r0 = ext_0821e338(r0, r1, r2, r3);
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (uint32_t)(uintptr_t)(_frame + 944) + 0x0000000Cu;
    r0 = ~0x00000100u;
    r0 = ext_081ff2dc(r0, r1, r2, r3);
    r9 = 0x06081968u;
    r6 = r0;
    r10 = 0x00000006u;
L0821e412:
    { int64_t _d = (int64_t)(r6) - (r4);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (r4)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0821e3e6;
L0821e416:
    r0 = ext_0821e084(r0, r1, r2, r3);
    r5 = r0;
    if (r0 != 0) goto L0821e42a;
L0821e41e:
    r0 = 0x060819A8u;
    r2 = 0x0262u;
    r1 = r9;
    r0 = ext_08267e20(r0, r1, r2, r3);
L0821e42a:
    r3 = (uint32_t)(uintptr_t)(_frame + 944) + 0x0000000Cu;
    r8 = r10 * r4 + r3;
    r1 = r8;
    r0 = 0x50000000u;
    r0 = ext_08296754(r0, r1, r2, r3);
    r3 = 0x00000002u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 4)) = (uint8_t)r3;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5)) = (uint32_t)r0;
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r7;
    r0 = r8;
    r0 = ext_0820e4ae(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    _itfN = fN; _itfZ = fZ; _itfC = fC; _itfV = fV;
    if (_itfZ) {
        r3 = 0x00000060u;
        _res = r3;
        fN = (int)(_res >> 31); fZ = (_res == 0);
    }
    if (!_itfZ) {
        r3 = 0x00000040u;
        _res = r3;
        fN = (int)(_res >> 31); fZ = (_res == 0);
    }
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 5)) = (uint8_t)r3;
    { uint64_t _s = (uint64_t)(r4) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    goto L0821e412;
    return r0;
}

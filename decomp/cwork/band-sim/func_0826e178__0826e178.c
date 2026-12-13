/*
 * func_0826e178 — S865 CM4 image, flash 0x0826E178, 120 bytes.
 * GENERATED candidate (tools/gen_band.py, sim backend:
 * register-file simulation) from the original:
 *   0x0826e178  push.w {r4, r5, r6, r7, r8, sb, lr}
 *   0x0826e17c  sub sp, #0x1c
 *   0x0826e17e  movs r2, #0x10
 *   0x0826e180  movs r1, #0
 *   0x0826e182  add r0, sp, #8
 *   0x0826e184  bl #0x82665c0
 *   0x0826e188  movs r1, #4
 *   0x0826e18a  add r0, sp, #8
 *   0x0826e18c  bl #0x82757a0
 *   0x0826e190  ldr.w r8, [pc, #0x64]
 *   0x0826e194  movs r5, #0
 *   0x0826e196  mov r7, r0
 *   0x0826e198  add r4, sp, #8
 *   0x0826e19a  mov r6, r5
 *   0x0826e19c  add.w sb, r8, #0x6e
 *   0x0826e1a0  cmp r5, r7
 *   0x0826e1a2  bne #0x826e1ba
 *   0x0826e1a4  bl #0x826dfa0
 *   0x0826e1a8  cbnz r0, #0x826e1ec
 *   0x0826e1aa  cmp r6, #0xff
 *   0x0826e1ac  bls #0x826e1b4
 *   0x0826e1ae  bl #0x826df18
 *   0x0826e1b2  movs r0, #2
 *   0x0826e1b4  add sp, #0x1c
 *   0x0826e1b6  pop.w {r4, r5, r6, r7, r8, sb, pc}
 *   0x0826e1ba  ldr r0, [r4]
 *   0x0826e1bc  cbnz r0, #0x826e1c8
 *   0x0826e1be  ldr r1, [pc, #0x30]
 *   0x0826e1c0  movs r3, #0xfe
 *   0x0826e1c2  mov r2, r8
 *   0x0826e1c4  bl #0x81fc7fc
 *   0x0826e1c8  ldr r0, [r4], #4
 *   0x0826e1cc  adds r0, #0x23
 *   0x0826e1ce  bne #0x826e1e0
 *   0x0826e1d0  ldr r1, [pc, #0x20]
 *   0x0826e1d2  str r0, [sp, #4]
 *   0x0826e1d4  mov.w r3, #0x100
 *   0x0826e1d8  mov r2, sb
 *   0x0826e1da  bl #0x81fc7fc
 *   0x0826e1de  ldr r0, [sp, #4]
 *   0x0826e1e0  bl #0x826e0f8
 *   0x0826e1e4  add r0, r6
 *   0x0826e1e6  uxth r6, r0
 *   0x0826e1e8  adds r5, #1
 *   0x0826e1ea  b #0x826e1a0
 *   0x0826e1ec  movs r0, #1
 *   0x0826e1ee  b #0x826e1b4
 * Proof decides: this file converts nothing until ae2_probe.py
 * records C-byte or C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc7fc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082665c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0826df18(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0826dfa0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0826e0f8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082757a0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_0826e178(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    (void)_frame; (void)lr_;
    goto L0826e178;
L0826e178:
    *(uint32_t *)(_frame + 996) = r4;
    *(uint32_t *)(_frame + 1000) = r5;
    *(uint32_t *)(_frame + 1004) = r6;
    *(uint32_t *)(_frame + 1008) = r7;
    *(uint32_t *)(_frame + 1012) = r8;
    *(uint32_t *)(_frame + 1016) = r9;
    *(uint32_t *)(_frame + 1020) = lr_;
    r2 = 0x00000010u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 968) + 0x00000008u;
    r0 = ext_082665c0(r0, r1, r2, r3);
    r1 = 0x00000004u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 968) + 0x00000008u;
    r0 = ext_082757a0(r0, r1, r2, r3);
    r8 = 0x060D4F1Du;
    r5 = 0x00000000u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = r0;
    r4 = (uint32_t)(uintptr_t)(_frame + 968) + 0x00000008u;
    r6 = r5;
    r9 = r8 + 0x0000006Eu;
L0826e1a0:
    { int64_t _d = (int64_t)(r5) - (r7);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (r7)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0826e1ba;
L0826e1a4:
    r0 = ext_0826dfa0(r0, r1, r2, r3);
    if (r0 != 0) goto L0826e1ec;
L0826e1aa:
    { int64_t _d = (int64_t)(r6) - (0x000000FFu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x000000FFu)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L0826e1b4;
L0826e1ae:
    r0 = ext_0826df18(r0, r1, r2, r3);
    r0 = 0x00000002u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0826e1b4:
    r4 = *(uint32_t *)(_frame + 996);
    r5 = *(uint32_t *)(_frame + 1000);
    r6 = *(uint32_t *)(_frame + 1004);
    r7 = *(uint32_t *)(_frame + 1008);
    r8 = *(uint32_t *)(_frame + 1012);
    r9 = *(uint32_t *)(_frame + 1016);
    return r0;
L0826e1ba:
    r0 = *(uint32_t *)(((uint8_t *)(uintptr_t)r4));
    if (r0 != 0) goto L0826e1c8;
L0826e1be:
    r1 = 0x060D4F67u;
    r3 = 0x000000FEu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = r8;
    r0 = ext_081fc7fc(r0, r1, r2, r3);
L0826e1c8:
    r0 = *(uint32_t *)(((uint8_t *)(uintptr_t)r4));
    r4 += 4;
    { uint64_t _s = (uint64_t)(r0) + (0x00000023u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000023u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    if (!fZ) goto L0826e1e0;
L0826e1d0:
    r1 = 0x060D4FD5u;
    *(uint32_t *)((_frame + 972)) = (uint32_t)r0;
    r3 = 0x00000100u;
    r2 = r9;
    r0 = ext_081fc7fc(r0, r1, r2, r3);
    r0 = *(uint32_t *)((_frame + 972));
L0826e1e0:
    r0 = ext_0826e0f8(r0, r1, r2, r3);
    r0 = r0 + r6;
    r6 = r0 & 0xFFFFu;
    { uint64_t _s = (uint64_t)(r5) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    goto L0826e1a0;
L0826e1ec:
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0826e1b4;
    return r0;
}

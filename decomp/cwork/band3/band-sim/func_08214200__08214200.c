/*
 * func_08214200 — S865 CM4 image, flash 0x08214200, 152 bytes.
 * GENERATED candidate (tools/gen_band.py, sim backend:
 * register-file simulation) from the original:
 *   0x08214200  push.w {r0, r1, r4, r5, r6, r7, r8, lr}
 *   0x08214204  mov r6, r2
 *   0x08214206  strd r2, r3, [sp]
 *   0x0821420a  ldr r0, [pc, #0x8c]
 *   0x0821420c  mov r5, r1
 *   0x0821420e  mov r4, r3
 *   0x08214210  movs r2, #3
 *   0x08214212  mov r3, r1
 *   0x08214214  ldr r1, [pc, #0x84]
 *   0x08214216  bl #0x8309260
 *   0x0821421a  cmp r6, #2
 *   0x0821421c  bne #0x8214292
 *   0x0821421e  cmp r4, #0
 *   0x08214220  bne #0x8214292
 *   0x08214222  cmp r5, #0x40
 *   0x08214224  bne #0x8214230
 *   0x08214226  add sp, #8
 *   0x08214228  pop.w {r4, r5, r6, r7, r8, lr}
 *   0x0821422c  b.w #0x8213a7c
 *   0x08214230  cmp r5, #0x20
 *   0x08214232  bne #0x821427e
 *   0x08214234  bl #0x8213b1c
 *   0x08214238  ldr r5, [pc, #0x64]
 *   0x0821423a  ldr.w r8, [pc, #0x6c]
 *   0x0821423e  movs r6, #0
 *   0x08214240  movs r7, #0
 *   0x08214242  cmp r4, #4
 *   0x08214244  bne #0x821425e
 *   0x08214246  bl #0x8210ae8
 *   0x0821424a  cmp r0, #1
 *   0x0821424c  ite hi
 *   0x0821424e  movs r1, #0
 *   0x08214250  movs r1, #1
 *   0x08214252  movs r0, #0xff
 *   0x08214254  add sp, #8
 *   0x08214256  pop.w {r4, r5, r6, r7, r8, lr}
 *   0x0821425a  b.w #0x81ff830
 *   0x0821425e  ldr r3, [r5, #0x10]
 *   0x08214260  cbz r3, #0x8214278
 *   0x08214262  cmp r3, r8
 *   0x08214264  bne #0x8214278
 *   0x08214266  ldr r3, [r5]
 *   0x08214268  mov r0, r5
 *   0x0821426a  strd r6, r7, [r3, #0x18]
 *   0x0821426e  bl #0x8210318
 *   0x08214272  mov r0, r5
 *   0x08214274  bl #0x820eb7c
 *   0x08214278  adds r4, #1
 *   0x0821427a  adds r5, #0x14
 *   0x0821427c  b #0x8214242
 *   0x0821427e  ldr r1, [pc, #0x24]
 *   0x08214280  mov.w r2, #0x1fe
 *   0x08214284  add.w r0, r1, #0x46
 *   0x08214288  add sp, #8
 *   0x0821428a  pop.w {r4, r5, r6, r7, r8, lr}
 *   0x0821428e  b.w #0x8267e20
 *   0x08214292  add sp, #8
 *   0x08214294  pop.w {r4, r5, r6, r7, r8, pc}
 * Proof decides: this file converts nothing until ae2_probe.py
 * records C-byte or C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0820eb7c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08210318(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08210ae8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08213b1c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_08214200(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08214200;
L08214200:
    *(uint32_t *)(_frame + 992) = r0;
    *(uint32_t *)(_frame + 996) = r1;
    *(uint32_t *)(_frame + 1000) = r4;
    *(uint32_t *)(_frame + 1004) = r5;
    *(uint32_t *)(_frame + 1008) = r6;
    *(uint32_t *)(_frame + 1012) = r7;
    *(uint32_t *)(_frame + 1016) = r8;
    *(uint32_t *)(_frame + 1020) = lr_;
    r6 = r2;
    *(volatile uint32_t *)((_frame + 992)) = r2;
    *(volatile uint32_t *)((uint8_t *)((_frame + 992)) + 4) = r3;
    r0 = 0x08339484u;
    r5 = r1;
    r4 = r3;
    r2 = 0x00000003u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r1;
    r1 = 0x0607732Bu;
    r0 = ext_08309260(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r6) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000002u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08214292;
L0821421e:
    { int64_t _d = (int64_t)(r4) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000000u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08214292;
L08214222:
    { int64_t _d = (int64_t)(r5) - (0x00000040u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000040u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08214230;
L08214226:
    r4 = *(uint32_t *)(_frame + 1000);
    r5 = *(uint32_t *)(_frame + 1004);
    r6 = *(uint32_t *)(_frame + 1008);
    r7 = *(uint32_t *)(_frame + 1012);
    r8 = *(uint32_t *)(_frame + 1016);
    lr_ = *(uint32_t *)(_frame + 1020);
    return r0;
L08214230:
    { int64_t _d = (int64_t)(r5) - (0x00000020u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000020u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0821427e;
L08214234:
    r0 = ext_08213b1c(r0, r1, r2, r3);
    r5 = 0x14232D08u;
    r8 = 0x082133DDu;
    r6 = 0x00000000u;
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = 0x00000000u;
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L08214242:
    { int64_t _d = (int64_t)(r4) - (0x00000004u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000004u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0821425e;
L08214246:
    r0 = ext_08210ae8(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000001u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    _itfN = fN; _itfZ = fZ; _itfC = fC; _itfV = fV;
    if ((_itfC && !_itfZ)) {
        r1 = 0x00000000u;
        _res = r1;
        fN = (int)(_res >> 31); fZ = (_res == 0);
    }
    if ((!_itfC || _itfZ)) {
        r1 = 0x00000001u;
        _res = r1;
        fN = (int)(_res >> 31); fZ = (_res == 0);
    }
    r0 = 0x000000FFu;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = *(uint32_t *)(_frame + 1000);
    r5 = *(uint32_t *)(_frame + 1004);
    r6 = *(uint32_t *)(_frame + 1008);
    r7 = *(uint32_t *)(_frame + 1012);
    r8 = *(uint32_t *)(_frame + 1016);
    lr_ = *(uint32_t *)(_frame + 1020);
    return r0;
L0821425e:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 16));
    if (r3 == 0) goto L08214278;
L08214262:
    { int64_t _d = (int64_t)(r3) - (r8);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r8)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08214278;
L08214266:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5));
    r0 = r5;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 24)) = r6;
    *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r3 + 24)) + 4) = r7;
    r0 = ext_08210318(r0, r1, r2, r3);
    r0 = r5;
    r0 = ext_0820eb7c(r0, r1, r2, r3);
L08214278:
    { uint64_t _s = (uint64_t)(r4) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    { uint64_t _s = (uint64_t)(r5) + (0x00000014u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000014u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    goto L08214242;
L0821427e:
    r1 = 0x0607738Fu;
    r2 = 0x000001FEu;
    r0 = r1 + 0x00000046u;
    r4 = *(uint32_t *)(_frame + 1000);
    r5 = *(uint32_t *)(_frame + 1004);
    r6 = *(uint32_t *)(_frame + 1008);
    r7 = *(uint32_t *)(_frame + 1012);
    r8 = *(uint32_t *)(_frame + 1016);
    lr_ = *(uint32_t *)(_frame + 1020);
    return r0;
L08214292:
    r4 = *(uint32_t *)(_frame + 1000);
    r5 = *(uint32_t *)(_frame + 1004);
    r6 = *(uint32_t *)(_frame + 1008);
    r7 = *(uint32_t *)(_frame + 1012);
    r8 = *(uint32_t *)(_frame + 1016);
    return r0;
    return r0;
}

/*
 * func_082966b8 — S865 CM4 image, flash 0x082966B8, 136 bytes.
 * GENERATED candidate (tools/gen_band.py, sim backend:
 * register-file simulation) from the original:
 *   0x082966b8  push.w {r4, r5, r6, r7, r8, sb, sl, fp, lr}
 *   0x082966bc  sub sp, #0x1c
 *   0x082966be  add.w fp, sp, #0x10
 *   0x082966c2  mov r5, r0
 *   0x082966c4  mov r8, r1
 *   0x082966c6  mov r0, fp
 *   0x082966c8  movs r1, #2
 *   0x082966ca  bl #0x82757a0
 *   0x082966ce  movs r6, #0
 *   0x082966d0  mov sb, r0
 *   0x082966d2  cmp r6, sb
 *   0x082966d4  bne #0x82966fe
 *   0x082966d6  bl #0x81fc7d8
 *   0x082966da  ldr r3, [pc, #0x64]
 *   0x082966dc  mov r1, r8
 *   0x082966de  str r0, [r3]
 *   0x082966e0  mov r0, r5
 *   0x082966e2  bl #0x8296680
 *   0x082966e6  mov r4, r0
 *   0x082966e8  cbz r0, #0x8296734
 *   0x082966ea  ldr r3, [pc, #0x58]
 *   0x082966ec  str r3, [sp]
 *   0x082966ee  movs r3, #0
 *   0x082966f0  mov r2, r3
 *   0x082966f2  add.w r1, r5, #0x23
 *   0x082966f6  movs r0, #0x40
 *   0x082966f8  bl #0x826e2f8
 *   0x082966fc  b #0x8296734
 *   0x082966fe  ldr.w r0, [fp, r6, lsl #2]
 *   0x08296702  ldr r3, [pc, #0x44]
 *   0x08296704  add.w sl, r0, #0x23
 *   0x08296708  movs r7, #0
 *   0x0829670a  cmp r7, #0xd
 *   0x0829670c  bne #0x8296712
 *   0x0829670e  adds r6, #1
 *   0x08296710  b #0x82966d2
 *   0x08296712  ldr r2, [r3], #4
 *   0x08296716  mov r0, sl
 *   0x08296718  strd r3, r3, [sp, #8]
 *   0x0829671c  blx r2
 *   0x0829671e  ldr r3, [sp, #8]
 *   0x08296720  mov r4, r0
 *   0x08296722  cbz r0, #0x829673c
 *   0x08296724  mov r3, r0
 *   0x08296726  strd r5, r7, [sp]
 *   0x0829672a  ldr r1, [pc, #0x20]
 *   0x0829672c  ldr r0, [pc, #0x20]
 *   0x0829672e  movs r2, #3
 *   0x08296730  bl #0x81fc310
 *   0x08296734  mov r0, r4
 *   0x08296736  add sp, #0x1c
 *   0x08296738  pop.w {r4, r5, r6, r7, r8, sb, sl, fp, pc}
 *   0x0829673c  adds r7, #1
 *   0x0829673e  b #0x829670a
 * Proof decides: this file converts nothing until ae2_probe.py
 * records C-byte or C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc310(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fc7d8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0826e2f8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082757a0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08296680(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_082966b8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082966b8;
L082966b8:
    *(uint32_t *)(_frame + 988) = r4;
    *(uint32_t *)(_frame + 992) = r5;
    *(uint32_t *)(_frame + 996) = r6;
    *(uint32_t *)(_frame + 1000) = r7;
    *(uint32_t *)(_frame + 1004) = r8;
    *(uint32_t *)(_frame + 1008) = r9;
    *(uint32_t *)(_frame + 1012) = r10;
    *(uint32_t *)(_frame + 1016) = r11;
    *(uint32_t *)(_frame + 1020) = lr_;
    r11 = (uint32_t)(uintptr_t)(_frame + 960) + 0x00000010u;
    r5 = r0;
    r8 = r1;
    r0 = r11;
    r1 = 0x00000002u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082757a0(r0, r1, r2, r3);
    r6 = 0x00000000u;
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r9 = r0;
L082966d2:
    { int64_t _d = (int64_t)(r6) - (r9);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (r9)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082966fe;
L082966d6:
    r0 = ext_081fc7d8(r0, r1, r2, r3);
    r3 = 0x14241950u;
    r1 = r8;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3)) = (uint32_t)r0;
    r0 = r5;
    r0 = ext_08296680(r0, r1, r2, r3);
    r4 = r0;
    if (r0 == 0) goto L08296734;
L082966ea:
    r3 = 0x03FFFFF1u;
    *(volatile uint32_t *)((_frame + 960)) = (uint32_t)r3;
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = r3;
    r1 = r5 + 0x00000023u;
    r0 = 0x00000040u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0826e2f8(r0, r1, r2, r3);
    goto L08296734;
L082966fe:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r11 + (r6 << 2)));
    r3 = 0x0832E37Cu;
    r10 = r0 + 0x00000023u;
    r7 = 0x00000000u;
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0829670a:
    { int64_t _d = (int64_t)(r7) - (0x0000000Du);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x0000000Du)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08296712;
L0829670e:
    { uint64_t _s = (uint64_t)(r6) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r6) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
    goto L082966d2;
L08296712:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    r3 += 4;
    r0 = r10;
    *(volatile uint32_t *)((_frame + 968)) = r3;
    *(volatile uint32_t *)((uint8_t *)((_frame + 968)) + 4) = r3;
    r0 = ((uint32_t (*)(uint32_t, uint32_t, uint32_t, uint32_t))(uintptr_t)r2)(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)((_frame + 968));
    r4 = r0;
    if (r0 == 0) goto L0829673c;
L08296724:
    r3 = r0;
    *(volatile uint32_t *)((_frame + 960)) = r5;
    *(volatile uint32_t *)((uint8_t *)((_frame + 960)) + 4) = r7;
    r1 = 0x06030FE2u;
    r0 = 0x0832E2E4u;
    r2 = 0x00000003u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc310(r0, r1, r2, r3);
L08296734:
    r0 = r4;
    r4 = *(uint32_t *)(_frame + 988);
    r5 = *(uint32_t *)(_frame + 992);
    r6 = *(uint32_t *)(_frame + 996);
    r7 = *(uint32_t *)(_frame + 1000);
    r8 = *(uint32_t *)(_frame + 1004);
    r9 = *(uint32_t *)(_frame + 1008);
    r10 = *(uint32_t *)(_frame + 1012);
    r11 = *(uint32_t *)(_frame + 1016);
    return r0;
L0829673c:
    { uint64_t _s = (uint64_t)(r7) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r7) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = _res;
    goto L0829670a;
    return r0;
}

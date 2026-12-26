/*
 * fn_0834714c — S865 CM4 image, flash 0x0834714C, 306 bytes.
 * GENERATED candidate (tools/gen_band.py, sim backend) from
 * the original:
 *   0x0834714c  push.w {r4, r5, r6, r7, r8, lr}
 *   0x08347150  mov r5, lr
 *   0x08347152  mov r4, r0
 *   0x08347154  cbnz r0, #0x8347162
 *   0x08347156  ldr r1, [pc, #0x128]
 *   0x08347158  ldr r0, [pc, #0x128]
 *   0x0834715a  mov.w r2, #0x210
 *   0x0834715e  bl #0x8366848
 *   0x08347162  ldr r3, [r4, #-0x10]
 *   0x08347166  str r5, [r4, #-0x10]
 *   0x0834716a  ldrh r5, [r4, #-0x4]
 *   0x0834716e  str r3, [r4, #-0x8]
 *   0x08347172  mov r0, r5
 *   0x08347174  bl #0x83661f8
 *   0x08347178  ldr r3, [r4, #-0xc]
 *   0x0834717c  adds r6, r0, #4
 *   0x0834717e  cmp r3, r6
 *   0x08347180  mov r7, r0
 *   0x08347182  beq #0x8347194
 *   0x08347184  cmp r4, #0
 *   0x08347186  ldr r1, [pc, #0x100]
 *   0x08347188  it eq
 *   0x0834718a  movs r3, #0
 *   0x0834718c  movs r2, #1
 *   0x0834718e  movs r0, #0
 *   0x08347190  bl #0x8366168
 *   0x08347194  ldr r3, [r4, #-0xc]
 *   0x08347198  cmp r6, r3
 *   0x0834719a  beq #0x83471a8
 *   0x0834719c  ldr r1, [pc, #0xe0]
 *   0x0834719e  ldr r0, [pc, #0xe4]
 *   0x083471a0  movw r2, #0x227
 *   0x083471a4  bl #0x8366848
 *   0x083471a8  cmp r5, #7
 *   0x083471aa  bhi #0x8347200
 *   0x083471ac  tbb [pc, r5]
 *   0x083471b8  ldr r3, [pc, #0xd0]
 *   0x083471ba  ldrb r3, [r3]
 *   0x083471bc  cbz r3, #0x8347200
 *   0x083471be  subs r5, #4
 *   0x083471c0  cmp r5, #2
 *   0x083471c2  bhi #0x83471d8
 *   0x083471c4  uxtb r5, r5
 *   0x083471c6  movs r3, #0xc
 *   0x083471c8  muls r5, r3, r5
 *   0x083471ca  ldr r3, [pc, #0xc4]
 *   0x083471cc  ldr r0, [r3, r5]
 *   0x083471ce  mov r1, r4
 *   0x083471d0  pop.w {r4, r5, r6, r7, r8, lr}
 *   0x083471d4  b.w #0x8347138
 *   0x083471d8  ldr r1, [pc, #0xa4]
 *   0x083471da  ldr r0, [pc, #0xa8]
 *   0x083471dc  movw r2, #0x187
 *   0x083471e0  bl #0x8366848
 *   0x083471e4  movs r5, #0
 *   0x083471e6  b #0x83471c6
 *   0x083471e8  ldr r0, [pc, #0xa8]
 *   0x083471ea  mov r1, r4
 *   0x083471ec  b #0x83471d0
 *   0x083471ee  movs r3, #7
 *   0x083471f0  ldr r0, [pc, #0xa4]
 *   0x083471f2  str r3, [r4, #-0x4]
 *   0x083471f6  mov r1, r4
 *   0x083471f8  b #0x83471d0
 *   0x083471fa  movs r3, #0
 *   0x083471fc  str r3, [r4, #-0x4]
 *   0x08347200  bl #0x8345c6a
 *   0x08347204  ldrh r3, [r4, #-0x4]
 *   0x08347208  cmp r3, #8
 *   0x0834720a  itttt ls
 *   0x0834720c  ldr r1, [pc, #0x8c]
 *   0x0834720e  ldr.w r2, [r1, r3, lsl #2]
 *   0x08347212  add.w r2, r2, #-1
 *   0x08347216  str.w r2, [r1, r3, lsl #2]
 *   0x0834721a  ldrd r2, r3, [r4, #-0x18]
 *   0x0834721e  str r3, [r2, #4]
 *   0x08347220  ldr r2, [r4, #-0x18]
 *   0x08347224  str r2, [r3]
 *   0x08347226  sub.w r6, r4, #0x18
 *   0x0834722a  strd r6, r6, [r4, #-0x18]
 *   0x0834722e  ldr r3, [r7, #0xc]
 *   0x08347230  subs r3, #1
 *   0x08347232  str r3, [r7, #0xc]
 *   0x08347234  subs r5, #2
 *   0x08347236  bl #0x8345c7a
 *   0x0834723a  cmp r5, #6
 *   0x0834723c  bhi #0x834726e
 *   0x0834723e  tbb [pc, r5]
 *   0x0834724a  movs r1, #2
 *   0x0834724c  mov r0, r6
 *   0x0834724e  pop.w {r4, r5, r6, r7, r8, lr}
 *   0x08347252  b.w #0x834745c
 *   0x08347256  movs r1, #1
 *   0x08347258  b #0x834724c
 *   0x0834725a  movs r0, #0
 *   0x0834725c  bl #0x8366b78
 *   0x08347260  ldr r3, [pc, #0x3c]
 *   0x08347262  adds r1, r6, r0
 *   0x08347264  ldr r3, [r3, #4]
 *   0x08347266  pop.w {r4, r5, r6, r7, r8, lr}
 *   0x0834726a  movs r0, #0
 *   0x0834726c  bx r3
 *   0x0834726e  pop.w {r4, r5, r6, r7, r8, lr}
 *   0x08347272  ldr r1, [pc, #0xc]
 *   0x08347274  ldr r0, [pc, #0xc]
 *   0x08347276  movw r2, #0x26b
 *   0x0834727a  b.w #0x8366848
 * Proof decides: this file converts nothing until the ae2_probe
 * ladder records C-byte or C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08345c6a(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08345c7a(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08366168(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083661f8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08366848(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08366b78(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_0834714c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    uint32_t r4 = *(volatile uint32_t *)(uintptr_t)0x50000000u;
    uint32_t r5 = *(volatile uint32_t *)(uintptr_t)0x50000004u;
    uint32_t r6 = *(volatile uint32_t *)(uintptr_t)0x50000008u;
    uint32_t r7 = *(volatile uint32_t *)(uintptr_t)0x5000000cu;
    uint32_t r8 = *(volatile uint32_t *)(uintptr_t)0x50000010u;
    uint32_t r9 = *(volatile uint32_t *)(uintptr_t)0x50000014u;
    uint32_t r10 = *(volatile uint32_t *)(uintptr_t)0x50000018u;
    uint32_t r11 = *(volatile uint32_t *)(uintptr_t)0x5000001cu;
    uint32_t r12 = *(volatile uint32_t *)(uintptr_t)0x50000020u;
    uint32_t lr_ = *(volatile uint32_t *)(uintptr_t)0x50000024u, _res = 0;
    uintptr_t _ea = 0; (void)_ea;
    int fN = 0, fZ = 0, fC = 0, fV = 0;
    int fpN = 0, fpZ = 0, fpC = 0, fpV = 0;
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + 1024; _p++) *_p = 0;
    (void)_frame; (void)lr_;
    goto L0834714c;
L0834714c:
    *(uint32_t *)(_frame + 1000) = r4;
    *(uint32_t *)(_frame + 1004) = r5;
    *(uint32_t *)(_frame + 1008) = r6;
    *(uint32_t *)(_frame + 1012) = r7;
    *(uint32_t *)(_frame + 1016) = r8;
    *(uint32_t *)(_frame + 1020) = lr_;
    r5 = lr_;
    r4 = r0;
    if (r0 != 0) goto L08347162;
L08347156:
    r1 = 0x0832E917u;
    r0 = 0x0832E881u;
    r2 = 0x00000210u;
    r0 = ext_08366848(r0, r1, r2, r3);
L08347162:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + -16));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + -16)) = (uint32_t)r5;
    r5 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + -4));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + -8)) = (uint32_t)r3;
    r0 = r5;
    r0 = ext_083661f8(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + -12));
    { uint64_t _s = (uint64_t)(r0) + (0x00000004u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000004u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
    { int64_t _d = (int64_t)(r3) - (r6);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r6)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = r0;
    if (fZ) goto L08347194;
L08347184:
    { int64_t _d = (int64_t)(r4) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000000u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x060C2E83u;
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r3 = 0x00000000u;
    }
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08366168(r0, r1, r2, r3);
L08347194:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + -12));
    { int64_t _d = (int64_t)(r6) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (r3)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L083471a8;
L0834719c:
    r1 = 0x0832E917u;
    r0 = 0x0832E881u;
    r2 = 0x0227u;
    r0 = ext_08366848(r0, r1, r2, r3);
L083471a8:
    { int64_t _d = (int64_t)(r5) - (0x00000007u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000007u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L08347200;
L083471ac:
    switch (r5) {
    case 0: goto L083471ee;
    case 1: goto L08347200;
    case 2: goto L08347200;
    case 3: goto L083471e8;
    case 4: goto L083471b8;
    case 5: goto L083471b8;
    case 6: goto L083471b8;
    case 7: goto L083471fa;
    default: return r0; }
L083471b8:
    r3 = 0x14241AFCu;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3));
    if (r3 == 0) goto L08347200;
L083471be:
    { int64_t _d = (int64_t)(r5) - (0x00000004u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000004u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    { int64_t _d = (int64_t)(r5) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000002u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L083471d8;
L083471c4:
    r5 = r5 & 0xFFu;
L083471c6:
    r3 = 0x0000000Cu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = r3 * r5;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = 0x04024438u;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + r5));
    r1 = r4;
L083471d0:
    r4 = *(uint32_t *)(_frame + 1000);
    r5 = *(uint32_t *)(_frame + 1004);
    r6 = *(uint32_t *)(_frame + 1008);
    r7 = *(uint32_t *)(_frame + 1012);
    r8 = *(uint32_t *)(_frame + 1016);
    lr_ = *(uint32_t *)(_frame + 1020);
    return r0;
L083471d8:
    r1 = 0x0832E917u;
    r0 = 0x0832E881u;
    r2 = 0x0187u;
    r0 = ext_08366848(r0, r1, r2, r3);
    r5 = 0x00000000u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L083471c6;
L083471e8:
    r0 = 0x14245DA0u;
    r1 = r4;
    goto L083471d0;
L083471ee:
    r3 = 0x00000007u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x14242F20u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + -4)) = (uint32_t)r3;
    r1 = r4;
    goto L083471d0;
L083471fa:
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + -4)) = (uint32_t)r3;
L08347200:
    r0 = ext_08345c6a(r0, r1, r2, r3);
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + -4));
    { int64_t _d = (int64_t)(r3) - (0x00000008u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000008u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* itttt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((!fC || fZ)) {
        r1 = 0x04024B74u;
    }
    if ((!fC || fZ)) {
        r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + (r3 << 2)));
    }
    if ((!fC || fZ)) {
        r2 = r2 + 0xFFFFFFFFu;
    }
    if ((!fC || fZ)) {
        *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + (r3 << 2))) = (uint32_t)r2;
    }
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + -24));
    r3 = *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r4 + -24)) + 4);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 4)) = (uint32_t)r3;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + -24));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3)) = (uint32_t)r2;
    r6 = r4 - 0x00000018u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + -24)) = r6;
    *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r4 + -24)) + 4) = r6;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 12));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 12)) = (uint32_t)r3;
    { int64_t _d = (int64_t)(r5) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000002u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    r0 = ext_08345c7a(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r5) - (0x00000006u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000006u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L0834726e;
L0834723e:
    switch (r5) {
    case 0: goto L08347256;
    case 1: goto L0834726e;
    case 2: goto L08347256;
    case 3: goto L08347256;
    case 4: goto L08347256;
    case 5: goto L0834725a;
    case 6: goto L0834724a;
    default: return r0; }
L0834724a:
    r1 = 0x00000002u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0834724c:
    r0 = r6;
    r4 = *(uint32_t *)(_frame + 1000);
    r5 = *(uint32_t *)(_frame + 1004);
    r6 = *(uint32_t *)(_frame + 1008);
    r7 = *(uint32_t *)(_frame + 1012);
    r8 = *(uint32_t *)(_frame + 1016);
    lr_ = *(uint32_t *)(_frame + 1020);
    return r0;
L08347256:
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0834724c;
L0834725a:
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08366b78(r0, r1, r2, r3);
    r3 = 0x142465D0u;
    { uint64_t _s = (uint64_t)(r6) + (r0);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r6) ^ _res) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 4));
    r4 = *(uint32_t *)(_frame + 1000);
    r5 = *(uint32_t *)(_frame + 1004);
    r6 = *(uint32_t *)(_frame + 1008);
    r7 = *(uint32_t *)(_frame + 1012);
    r8 = *(uint32_t *)(_frame + 1016);
    lr_ = *(uint32_t *)(_frame + 1020);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    return r0;
L0834726e:
    r4 = *(uint32_t *)(_frame + 1000);
    r5 = *(uint32_t *)(_frame + 1004);
    r6 = *(uint32_t *)(_frame + 1008);
    r7 = *(uint32_t *)(_frame + 1012);
    r8 = *(uint32_t *)(_frame + 1016);
    lr_ = *(uint32_t *)(_frame + 1020);
    r1 = 0x0832E917u;
    r0 = 0x0832E881u;
    r2 = 0x026Bu;
    return ext_08366848(r0, r1, r2, r3);
    return r0;
}

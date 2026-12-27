/*
 * fn_082174a8 — S865 CM4 image, flash 0x082174A8, 118 bytes.
 * GENERATED candidate (tools/gen_band.py, sim backend) from
 * the original:
 *   0x082174a8  push {r0, r1, r2, r4, r5, r6, r7, lr}
 *   0x082174aa  mov r6, r1
 *   0x082174ac  mov r5, r0
 *   0x082174ae  bl #0x81fdb00
 *   0x082174b2  mov r7, r0
 *   0x082174b4  bl #0x82186b0
 *   0x082174b8  ldr r3, [pc, #0x64]
 *   0x082174ba  ldr r4, [r0, #4]
 *   0x082174bc  cmp r6, r3
 *   0x082174be  bne #0x82174c4
 *   0x082174c0  ldr r5, [r5]
 *   0x082174c2  b #0x82174d0
 *   0x082174c4  ldr r3, [pc, #0x5c]
 *   0x082174c6  cmp r6, r3
 *   0x082174c8  beq #0x82174c0
 *   0x082174ca  ldr r3, [pc, #0x5c]
 *   0x082174cc  cmp r6, r3
 *   0x082174ce  beq #0x82174c0
 *   0x082174d0  tst.w r7, #0xbf
 *   0x082174d4  bne #0x82174e2
 *   0x082174d6  cbz r5, #0x8217502
 *   0x082174d8  mov r1, r5
 *   0x082174da  movs r0, #3
 *   0x082174dc  bl #0x82186b8
 *   0x082174e0  mov r4, r0
 *   0x082174e2  cbz r4, #0x82174ee
 *   0x082174e4  ldrh r3, [r4, #0xa]
 *   0x082174e6  tst.w r3, #2
 *   0x082174ea  it eq
 *   0x082174ec  movs r4, #0
 *   0x082174ee  ldr r1, [pc, #0x3c]
 *   0x082174f0  ldr r0, [pc, #0x3c]
 *   0x082174f2  str r6, [sp]
 *   0x082174f4  mov r3, r4
 *   0x082174f6  movs r2, #2
 *   0x082174f8  bl #0x8309260
 *   0x082174fc  mov r0, r4
 *   0x082174fe  add sp, #0xc
 *   0x08217500  pop {r4, r5, r6, r7, pc}
 *   0x08217502  cmp r4, #0
 *   0x08217504  bne #0x82174e4
 *   0x08217506  movs r0, #1
 *   0x08217508  bl #0x8219828
 *   0x0821750c  cbz r0, #0x8217518
 *   0x0821750e  ldrb r3, [r0]
 *   0x08217510  cbz r3, #0x8217518
 *   0x08217512  adds r1, r0, #1
 *   0x08217514  movs r0, #2
 *   0x08217516  b #0x82174dc
 *   0x08217518  movs r1, #0
 *   0x0821751a  movs r0, #0xf
 *   0x0821751c  b #0x82174dc
 * Proof decides: this file converts nothing until the ae2_probe
 * ladder records C-byte or C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fdb00(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082186b0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082186b8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08219828(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082174a8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    int fpN = 0, fpZ = 0, fpC = 0, fpV = 0;
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + 1024; _p++) *_p = 0;
    (void)_frame; (void)lr_;
    goto L082174a8;
L082174a8:
    *(uint32_t *)(_frame + 992) = r0;
    *(uint32_t *)(_frame + 996) = r1;
    *(uint32_t *)(_frame + 1000) = r2;
    *(uint32_t *)(_frame + 1004) = r4;
    *(uint32_t *)(_frame + 1008) = r5;
    *(uint32_t *)(_frame + 1012) = r6;
    *(uint32_t *)(_frame + 1016) = r7;
    *(uint32_t *)(_frame + 1020) = lr_;
    r6 = r1;
    r5 = r0;
    r0 = ext_081fdb00(r0, r1, r2, r3);
    r7 = r0;
    r0 = ext_082186b0(r0, r1, r2, r3);
    r3 = 0xF815000Fu;
    r4 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 4));
    { int64_t _d = (int64_t)(r6) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (r3)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082174c4;
L082174c0:
    r5 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5));
    goto L082174d0;
L082174c4:
    r3 = 0xF8150010u;
    { int64_t _d = (int64_t)(r6) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (r3)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082174c0;
L082174ca:
    r3 = 0xF8150011u;
    { int64_t _d = (int64_t)(r6) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (r3)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082174c0;
L082174d0:
    _res = (r7 & 0x000000BFu);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082174e2;
L082174d6:
    if (r5 == 0) goto L08217502;
L082174d8:
    r1 = r5;
    r0 = 0x00000003u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082174dc:
    r0 = ext_082186b8(r0, r1, r2, r3);
    r4 = r0;
L082174e2:
    if (r4 == 0) goto L082174ee;
L082174e4:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 10));
    _res = (r3 & 0x00000002u);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r4 = 0x00000000u;
    }
L082174ee:
    r1 = 0x0607A4D6u;
    r0 = 0x08339484u;
    *(volatile uint32_t *)((_frame + 992)) = (uint32_t)r6;
    r3 = r4;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = r4;
    r4 = *(uint32_t *)(_frame + 1004);
    r5 = *(uint32_t *)(_frame + 1008);
    r6 = *(uint32_t *)(_frame + 1012);
    r7 = *(uint32_t *)(_frame + 1016);
    return r0;
L08217502:
    { int64_t _d = (int64_t)(r4) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000000u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082174e4;
L08217506:
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08219828(r0, r1, r2, r3);
    if (r0 == 0) goto L08217518;
L0821750e:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0));
    if (r3 == 0) goto L08217518;
L08217512:
    { uint64_t _s = (uint64_t)(r0) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    r0 = 0x00000002u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082174dc;
L08217518:
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x0000000Fu;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082174dc;
    return r0;
}

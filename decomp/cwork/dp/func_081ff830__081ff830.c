/*
 * func_081ff830 — S865 CM4 image, flash 0x081FF830, 92 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x081ff830  push {r4, r5, lr}
 *   0x081ff832  sub sp, #0x14
 *   0x081ff834  mov r4, r0
 *   0x081ff836  str r1, [sp]
 *   0x081ff838  mov r3, r0
 *   0x081ff83a  mov r5, r1
 *   0x081ff83c  ldr r0, [pc, #0x4c]
 *   0x081ff83e  ldr r1, [pc, #0x50]
 *   0x081ff840  movs r2, #2
 *   0x081ff842  bl #0x8309260
 *   0x081ff846  cmp r4, #0xff
 *   0x081ff848  beq #0x81ff872
 *   0x081ff84a  ldr r3, [pc, #0x48]
 *   0x081ff84c  ldrb r2, [r3]
 *   0x081ff84e  cmp r2, r4
 *   0x081ff850  beq #0x81ff872
 *   0x081ff852  strb r4, [r3]
 *   0x081ff854  subs r3, r4, #1
 *   0x081ff856  rsbs r4, r3, #0
 *   0x081ff858  ldr r0, [pc, #0x3c]
 *   0x081ff85a  adcs r4, r3
 *   0x081ff85c  movs r2, #1
 *   0x081ff85e  add r1, sp, #0xc
 *   0x081ff860  strb.w r4, [sp, #0xc]
 *   0x081ff864  bl #0x8252344
 *   0x081ff868  ldr r0, [pc, #0x2c]
 *   0x081ff86a  movs r2, #1
 *   0x081ff86c  add r1, sp, #0xc
 *   0x081ff86e  bl #0x81ff7fc
 *   0x081ff872  cmp r5, #0xff
 *   0x081ff874  beq #0x81ff880
 *   0x081ff876  ldr r3, [pc, #0x24]
 *   0x081ff878  ldrb r2, [r3]
 *   0x081ff87a  cmp r2, r5
 *   0x081ff87c  it ne
 *   0x081ff87e  strb r5, [r3]
 *   0x081ff880  movs r1, #0xff
 *   0x081ff882  mov r0, r1
 *   0x081ff884  bl #0x81ff084
 *   0x081ff888  add sp, #0x14
 *   0x081ff88a  pop {r4, r5, pc}
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081ff084(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081ff7fc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08252344(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_081ff830(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L081ff830;
L081ff830:
    *(uint32_t *)(_frame + 1012) = r4;
    *(uint32_t *)(_frame + 1016) = r5;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = r0;
    *(volatile uint32_t *)((_frame + 992)) = (uint32_t)r1;
    r3 = r0;
    r5 = r1;
    r0 = 0x08338C50u;
    r1 = 0x0606002Cu;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r4) - (0x000000FFu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x000000FFu)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081ff872;
L081ff84a:
    r3 = 0x14231F60u;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3));
    { int64_t _d = (int64_t)(r2) - (r4);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r4)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081ff872;
L081ff852:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3)) = (uint8_t)r4;
    { int64_t _d = (int64_t)(r4) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000001u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    { int64_t _d = (int64_t)(0x00000000u) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((0x00000000u) ^ (r3)) & ((0x00000000u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    r0 = 0xF8210001u;
    { uint64_t _s = (uint64_t)(r4) + (r3) + fC;
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (uint32_t)(uintptr_t)(_frame + 992) + 0x0000000Cu;
    *(volatile uint8_t *)((_frame + 1004)) = (uint8_t)r4;
    r0 = ext_08252344(r0, r1, r2, r3);
    r0 = 0xF8210001u;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (uint32_t)(uintptr_t)(_frame + 992) + 0x0000000Cu;
    r0 = ext_081ff7fc(r0, r1, r2, r3);
L081ff872:
    { int64_t _d = (int64_t)(r5) - (0x000000FFu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x000000FFu)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081ff880;
L081ff876:
    r3 = 0x14207046u;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3));
    { int64_t _d = (int64_t)(r2) - (r5);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r5)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3)) = (uint8_t)r5;
    }
L081ff880:
    r1 = 0x000000FFu;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r1;
    r0 = ext_081ff084(r0, r1, r2, r3);
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    return r0;
    return r0;
}

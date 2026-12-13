/*
 * func_082954dc — S865 CM4 image, flash 0x082954DC, 66 bytes.
 * GENERATED candidate (tools/gen_band.py, sim backend:
 * register-file simulation) from the original:
 *   0x082954dc  push {r3, r4, r5, lr}
 *   0x082954de  mov r4, r0
 *   0x082954e0  bl #0x82832d0
 *   0x082954e4  mov r0, r4
 *   0x082954e6  bl #0x82950f2
 *   0x082954ea  cmp r0, #0
 *   0x082954ec  ite ne
 *   0x082954ee  mov r5, r4
 *   0x082954f0  movs r5, #0
 *   0x082954f2  mov r0, r5
 *   0x082954f4  bl #0x8277480
 *   0x082954f8  ldr r3, [pc, #0x24]
 *   0x082954fa  cmp r4, #0x38
 *   0x082954fc  strb r5, [r3, #8]
 *   0x082954fe  beq #0x8295504
 *   0x08295500  cmp r4, #0x34
 *   0x08295502  bne #0x829550a
 *   0x08295504  movs r0, #1
 *   0x08295506  bl #0x82954b4
 *   0x0829550a  mov r3, r4
 *   0x0829550c  ldr r1, [pc, #0x14]
 *   0x0829550e  ldr r0, [pc, #0x18]
 *   0x08295510  movs r2, #1
 *   0x08295512  bl #0x81fc310
 *   0x08295516  pop.w {r3, r4, r5, lr}
 *   0x0829551a  b.w #0x82832ec
 * Proof decides: this file converts nothing until ae2_probe.py
 * records C-byte or C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc310(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08277480(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082832d0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082950f2(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082954b4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_082954dc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    (void)_frame; (void)lr_;
    goto L082954dc;
L082954dc:
    *(uint32_t *)(_frame + 1008) = r3;
    *(uint32_t *)(_frame + 1012) = r4;
    *(uint32_t *)(_frame + 1016) = r5;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = r0;
    r0 = ext_082832d0(r0, r1, r2, r3);
    r0 = r4;
    r0 = ext_082950f2(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    _itfN = fN; _itfZ = fZ; _itfC = fC; _itfV = fV;
    if (!_itfZ) {
        r5 = r4;
    }
    if (_itfZ) {
        r5 = 0x00000000u;
        _res = r5;
        fN = (int)(_res >> 31); fZ = (_res == 0);
    }
    r0 = r5;
    r0 = ext_08277480(r0, r1, r2, r3);
    r3 = 0x1424193Cu;
    { int64_t _d = (int64_t)(r4) - (0x00000038u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000038u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(uint8_t *)(((uint8_t *)(uintptr_t)r3 + 8)) = (uint8_t)r5;
    if (fZ) goto L08295504;
L08295500:
    { int64_t _d = (int64_t)(r4) - (0x00000034u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000034u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0829550a;
L08295504:
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082954b4(r0, r1, r2, r3);
L0829550a:
    r3 = r4;
    r1 = 0x06031933u;
    r0 = 0x0832E2E4u;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc310(r0, r1, r2, r3);
    r3 = *(uint32_t *)(_frame + 1008);
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    lr_ = *(uint32_t *)(_frame + 1020);
    return r0;
    return r0;
}

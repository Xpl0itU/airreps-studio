/*
 * fn_081dad28 — S865 CM4 image, flash 0x081DAD28, 46 bytes.
 * GENERATED candidate (tools/gen_band.py, sim backend) from
 * the original:
 *   0x081dad28  cmp r0, #3
 *   0x081dad2a  push {r4, lr}
 *   0x081dad2c  bhi #0x81dad4a
 *   0x081dad2e  add.w r4, r1, #0x100
 *   0x081dad32  cmp.w r4, #0x200
 *   0x081dad36  bhs #0x81dad50
 *   0x081dad38  add.w r3, r2, #0x100
 *   0x081dad3c  cmp.w r3, #0x200
 *   0x081dad40  bhs #0x81dad50
 *   0x081dad42  bl #0x81db944
 *   0x081dad46  movs r0, #0
 *   0x081dad48  pop {r4, pc}
 *   0x081dad4a  mvn r0, #5
 *   0x081dad4e  b #0x81dad48
 *   0x081dad50  mov.w r0, #-1
 *   0x081dad54  b #0x81dad48
 * Proof decides: this file converts nothing until the ae2_probe
 * ladder records C-byte or C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081db944(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_081dad28(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L081dad28;
L081dad28:
    { int64_t _d = (int64_t)(r0) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000003u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(uint32_t *)(_frame + 1016) = r4;
    *(uint32_t *)(_frame + 1020) = lr_;
    if ((fC && !fZ)) goto L081dad4a;
L081dad2e:
    r4 = r1 + 0x00000100u;
    { int64_t _d = (int64_t)(r4) - (0x00000200u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000200u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fC) goto L081dad50;
L081dad38:
    r3 = r2 + 0x00000100u;
    { int64_t _d = (int64_t)(r3) - (0x00000200u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000200u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fC) goto L081dad50;
L081dad42:
    r0 = ext_081db944(r0, r1, r2, r3);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L081dad48:
    r4 = *(uint32_t *)(_frame + 1016);
    return r0;
L081dad4a:
    r0 = ~0x00000005u;
    goto L081dad48;
L081dad50:
    r0 = 0xFFFFFFFFu;
    goto L081dad48;
    return r0;
}

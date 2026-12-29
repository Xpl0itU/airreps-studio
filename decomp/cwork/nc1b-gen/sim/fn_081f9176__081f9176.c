/*
 * fn_081f9176 — S865 CM4 image, flash 0x081F9176, 348 bytes.
 * GENERATED candidate (tools/gen_band.py, sim backend) from
 * the original:
 *   0x081f9176  movs r4, #0xff
 *   0x081f9178  ldrb r3, [r5, #1]
 *   0x081f917a  cmp r3, #0x5a
 *   0x081f917c  bne.w #0x81f92ce
 *   0x081f9180  mov r3, r6
 *   0x081f9182  movs r2, #1
 *   0x081f9184  mov r1, r7
 *   0x081f9186  movs r0, #0x5b
 *   0x081f9188  bl #0x81f4214
 *   0x081f918c  cbz r0, #0x81f9190
 *   0x081f918e  strb r4, [r0]
 *   0x081f9190  add sp, #0xc
 *   0x081f9192  pop.w {r4, r5, r6, r7, r8, sb, pc}
 *   0x081f92ce  movs r0, #0
 *   0x081f92d0  b #0x81f9190
 * Proof decides: this file converts nothing until the ae2_probe
 * ladder records C-byte or C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081f4214(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_081f9176(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L081f9176;
L081f9176:
    r4 = 0x000000FFu;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 1));
    { int64_t _d = (int64_t)(r3) - (0x0000005Au);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x0000005Au)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081f92ce;
L081f9180:
    r3 = r6;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r7;
    r0 = 0x0000005Bu;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081f4214(r0, r1, r2, r3);
    if (r0 == 0) goto L081f9190;
L081f918e:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0)) = (uint8_t)r4;
L081f9190:
    r4 = *(uint32_t *)(_frame + 1036);
    r5 = *(uint32_t *)(_frame + 1040);
    r6 = *(uint32_t *)(_frame + 1044);
    r7 = *(uint32_t *)(_frame + 1048);
    r8 = *(uint32_t *)(_frame + 1052);
    r9 = *(uint32_t *)(_frame + 1056);
    return r0;
L081f92ce:
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L081f9190;
    return r0;
}

/*
 * fn_082cc0ba — S865 CM4 image, flash 0x082CC0BA, 32 bytes.
 * GENERATED candidate (tools/gen_band.py, sim backend) from
 * the original:
 *   0x082cc0ba  push {r3, r4, r5, lr}
 *   0x082cc0bc  sub.w r3, r0, #0x11
 *   0x082cc0c0  cmp r3, #7
 *   0x082cc0c2  mov r2, r0
 *   0x082cc0c4  bhi #0x82cc0d2
 *   0x082cc0c6  bl #0x82cc06c
 *   0x082cc0ca  cbnz r0, #0x82cc0d6
 *   0x082cc0cc  mov r0, r2
 *   0x082cc0ce  bl #0x82cc05c
 *   0x082cc0d2  movs r0, #0
 *   0x082cc0d4  pop {r3, r4, r5, pc}
 *   0x082cc0d6  movs r0, #1
 *   0x082cc0d8  b #0x82cc0d4
 * Proof decides: this file converts nothing until the ae2_probe
 * ladder records C-byte or C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082cc05c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082cc06c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082cc0ba(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082cc0ba;
L082cc0ba:
    *(uint32_t *)(_frame + 1008) = r3;
    *(uint32_t *)(_frame + 1012) = r4;
    *(uint32_t *)(_frame + 1016) = r5;
    *(uint32_t *)(_frame + 1020) = lr_;
    r3 = r0 - 0x00000011u;
    { int64_t _d = (int64_t)(r3) - (0x00000007u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000007u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = r0;
    if ((fC && !fZ)) goto L082cc0d2;
L082cc0c6:
    r0 = ext_082cc06c(r0, r1, r2, r3);
    if (r0 != 0) goto L082cc0d6;
L082cc0cc:
    r0 = r2;
    r0 = ext_082cc05c(r0, r1, r2, r3);
L082cc0d2:
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082cc0d4:
    r3 = *(uint32_t *)(_frame + 1008);
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    return r0;
L082cc0d6:
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082cc0d4;
    return r0;
}

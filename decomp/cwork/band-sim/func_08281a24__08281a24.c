/*
 * func_08281a24 — S865 CM4 image, flash 0x08281A24, 34 bytes.
 * GENERATED candidate (tools/gen_band.py, sim backend:
 * register-file simulation) from the original:
 *   0x08281a24  push {r3, r4, r5, lr}
 *   0x08281a26  ldr r4, [pc, #0x20]
 *   0x08281a28  mov r5, r0
 *   0x08281a2a  ldr r4, [r4]
 *   0x08281a2c  cbz r4, #0x8281a3e
 *   0x08281a2e  movs r2, #7
 *   0x08281a30  mov r1, r5
 *   0x08281a32  add.w r0, r4, #0x22
 *   0x08281a36  bl #0x8283808
 *   0x08281a3a  cmp r0, #0
 *   0x08281a3c  bne #0x8281a2a
 *   0x08281a3e  subs r0, r4, #0
 *   0x08281a40  it ne
 *   0x08281a42  movs r0, #1
 *   0x08281a44  pop {r3, r4, r5, pc}
 * Proof decides: this file converts nothing until ae2_probe.py
 * records C-byte or C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08283808(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_08281a24(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08281a24;
L08281a24:
    *(uint32_t *)(_frame + 1008) = r3;
    *(uint32_t *)(_frame + 1012) = r4;
    *(uint32_t *)(_frame + 1016) = r5;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = 0x14241548u;
    r5 = r0;
L08281a2a:
    r4 = *(uint32_t *)(((uint8_t *)(uintptr_t)r4));
    if (r4 == 0) goto L08281a3e;
L08281a2e:
    r2 = 0x00000007u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r5;
    r0 = r4 + 0x00000022u;
    r0 = ext_08283808(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08281a2a;
L08281a3e:
    { int64_t _d = (int64_t)(r4) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000000u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    _itfN = fN; _itfZ = fZ; _itfC = fC; _itfV = fV;
    if (!_itfZ) {
        r0 = 0x00000001u;
        _res = r0;
        fN = (int)(_res >> 31); fZ = (_res == 0);
    }
    r3 = *(uint32_t *)(_frame + 1008);
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    return r0;
    return r0;
}

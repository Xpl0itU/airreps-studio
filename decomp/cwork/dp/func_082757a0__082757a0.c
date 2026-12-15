/*
 * func_082757a0 — S865 CM4 image, flash 0x082757A0, 54 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x082757a0  push.w {r4, r5, r6, r7, r8, lr}
 *   0x082757a4  ldr r6, [pc, #0x30]
 *   0x082757a6  mov r8, r0
 *   0x082757a8  ldr.w r5, [r6, #0x170]
 *   0x082757ac  mov r7, r1
 *   0x082757ae  movs r4, #0
 *   0x082757b0  adds r6, #0x14
 *   0x082757b2  cbz r5, #0x82757b8
 *   0x082757b4  cmp r4, r7
 *   0x082757b6  blo #0x82757be
 *   0x082757b8  mov r0, r4
 *   0x082757ba  pop.w {r4, r5, r6, r7, r8, pc}
 *   0x082757be  movs r2, #6
 *   0x082757c0  mov r1, r6
 *   0x082757c2  add.w r0, r5, #0x23
 *   0x082757c6  bl #0x8283808
 *   0x082757ca  cbz r0, #0x82757d2
 *   0x082757cc  str.w r5, [r8, r4, lsl #2]
 *   0x082757d0  adds r4, #1
 *   0x082757d2  ldr r5, [r5]
 *   0x082757d4  b #0x82757b2
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08283808(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_082757a0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082757a0;
L082757a0:
    *(uint32_t *)(_frame + 1000) = r4;
    *(uint32_t *)(_frame + 1004) = r5;
    *(uint32_t *)(_frame + 1008) = r6;
    *(uint32_t *)(_frame + 1012) = r7;
    *(uint32_t *)(_frame + 1016) = r8;
    *(uint32_t *)(_frame + 1020) = lr_;
    r6 = 0x14241518u;
    r8 = r0;
    r5 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 368));
    r7 = r1;
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { uint64_t _s = (uint64_t)(r6) + (0x00000014u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r6) ^ _res) & ((0x00000014u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
L082757b2:
    if (r5 == 0) goto L082757b8;
L082757b4:
    { int64_t _d = (int64_t)(r4) - (r7);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (r7)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fC) goto L082757be;
L082757b8:
    r0 = r4;
    r4 = *(uint32_t *)(_frame + 1000);
    r5 = *(uint32_t *)(_frame + 1004);
    r6 = *(uint32_t *)(_frame + 1008);
    r7 = *(uint32_t *)(_frame + 1012);
    r8 = *(uint32_t *)(_frame + 1016);
    return r0;
L082757be:
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r6;
    r0 = r5 + 0x00000023u;
    r0 = ext_08283808(r0, r1, r2, r3);
    if (r0 == 0) goto L082757d2;
L082757cc:
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8 + (r4 << 2))) = (uint32_t)r5;
    { uint64_t _s = (uint64_t)(r4) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
L082757d2:
    r5 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5));
    goto L082757b2;
    return r0;
}

/*
 * func_0827a830 — S865 CM4 image, flash 0x0827A830, 46 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x0827a830  push.w {r4, r5, r6, r7, r8, lr}
 *   0x0827a834  mov r6, r0
 *   0x0827a836  mov r7, r1
 *   0x0827a838  bl #0x827e608
 *   0x0827a83c  ldr r3, [pc, #0x20]
 *   0x0827a83e  ldr r5, [pc, #0x24]
 *   0x0827a840  ldrb.w r8, [r3]
 *   0x0827a844  movs r4, #0
 *   0x0827a846  cmp r8, r4
 *   0x0827a848  bhi #0x827a84e
 *   0x0827a84a  pop.w {r4, r5, r6, r7, r8, pc}
 *   0x0827a84e  ldr r3, [r5, #8]
 *   0x0827a850  cbz r3, #0x827a858
 *   0x0827a852  mov r1, r7
 *   0x0827a854  mov r0, r6
 *   0x0827a856  blx r3
 *   0x0827a858  adds r4, #1
 *   0x0827a85a  adds r5, #0x10
 *   0x0827a85c  b #0x827a846
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0827e608(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_0827a830(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0827a830;
L0827a830:
    *(uint32_t *)(_frame + 1000) = r4;
    *(uint32_t *)(_frame + 1004) = r5;
    *(uint32_t *)(_frame + 1008) = r6;
    *(uint32_t *)(_frame + 1012) = r7;
    *(uint32_t *)(_frame + 1016) = r8;
    *(uint32_t *)(_frame + 1020) = lr_;
    r6 = r0;
    r7 = r1;
    r0 = ext_0827e608(r0, r1, r2, r3);
    r3 = 0x0832CA2Cu;
    r5 = 0x0832C9ECu;
    r8 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3));
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0827a846:
    { int64_t _d = (int64_t)(r8) - (r4);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (r4)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L0827a84e;
L0827a84a:
    r4 = *(uint32_t *)(_frame + 1000);
    r5 = *(uint32_t *)(_frame + 1004);
    r6 = *(uint32_t *)(_frame + 1008);
    r7 = *(uint32_t *)(_frame + 1012);
    r8 = *(uint32_t *)(_frame + 1016);
    return r0;
L0827a84e:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 8));
    if (r3 == 0) goto L0827a858;
L0827a852:
    r1 = r7;
    r0 = r6;
    r0 = ((uint32_t (*)(uint32_t, uint32_t, uint32_t, uint32_t))(uintptr_t)r3)(r0, r1, r2, r3);
L0827a858:
    { uint64_t _s = (uint64_t)(r4) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    { uint64_t _s = (uint64_t)(r5) + (0x00000010u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000010u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    goto L0827a846;
    return r0;
}

/*
 * func_0827a380 — S865 CM4 image, flash 0x0827A380, 44 bytes.
 * GENERATED candidate (tools/gen_band.py, sim backend:
 * register-file simulation) from the original:
 *   0x0827a380  push {r0, r1, r2, r4, r5, lr}
 *   0x0827a382  movs r4, #0
 *   0x0827a384  mov r5, r0
 *   0x0827a386  add r0, sp, #4
 *   0x0827a388  str r4, [sp, #4]
 *   0x0827a38a  bl #0x81fd9d0
 *   0x0827a38e  ldr r1, [sp, #4]
 *   0x0827a390  mov r3, r4
 *   0x0827a392  cmp r3, r0
 *   0x0827a394  blo #0x827a39e
 *   0x0827a396  movs r2, #0
 *   0x0827a398  mov r0, r2
 *   0x0827a39a  add sp, #0xc
 *   0x0827a39c  pop {r4, r5, pc}
 *   0x0827a39e  ldr.w r2, [r1, r3, lsl #2]
 *   0x0827a3a2  ldrh r4, [r2, #2]
 *   0x0827a3a4  cmp r4, r5
 *   0x0827a3a6  beq #0x827a398
 *   0x0827a3a8  adds r3, #1
 *   0x0827a3aa  b #0x827a392
 * Proof decides: this file converts nothing until ae2_probe.py
 * records C-byte or C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fd9d0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_0827a380(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    (void)_frame; (void)lr_;
    goto L0827a380;
L0827a380:
    *(uint32_t *)(_frame + 1000) = r0;
    *(uint32_t *)(_frame + 1004) = r1;
    *(uint32_t *)(_frame + 1008) = r2;
    *(uint32_t *)(_frame + 1012) = r4;
    *(uint32_t *)(_frame + 1016) = r5;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = r0;
    r0 = (uint32_t)(uintptr_t)(_frame + 1000) + 0x00000004u;
    *(uint32_t *)((_frame + 1004)) = (uint32_t)r4;
    r0 = ext_081fd9d0(r0, r1, r2, r3);
    r1 = *(uint32_t *)((_frame + 1004));
    r3 = r4;
L0827a392:
    { int64_t _d = (int64_t)(r3) - (r0);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r0)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fC) goto L0827a39e;
L0827a396:
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0827a398:
    r0 = r2;
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    return r0;
L0827a39e:
    r2 = *(uint32_t *)(((uint8_t *)(uintptr_t)r1 + (r3 << 2)));
    r4 = *(uint16_t *)(((uint8_t *)(uintptr_t)r2 + 2));
    { int64_t _d = (int64_t)(r4) - (r5);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (r5)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0827a398;
L0827a3a8:
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    goto L0827a392;
    return r0;
}

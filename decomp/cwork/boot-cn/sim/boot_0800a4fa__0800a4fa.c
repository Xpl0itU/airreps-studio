/*
 * boot_0800a4fa — boot region, flash 0x0800A4FA, 42 bytes.
 * GENERATED candidate (Task CN, gen_bootregion_ce.py / gen_band.py sim backend:
 * register-file simulation) from the original:
 *   0x0800a4fa  push {r4, r5, r6, lr}
 *   0x0800a4fc  ldr r3, [r0, #0x14]
 *   0x0800a4fe  ldr r2, [r3, #4]
 *   0x0800a500  movs r4, #0
 *   0x0800a502  cmp r2, r1
 *   0x0800a504  ldr r6, [r3, #4]
 *   0x0800a506  ldr r5, [r3], #8
 *   0x0800a50a  bls #0x800a51a
 *   0x0800a50c  add r1, r6
 *   0x0800a50e  ldr r0, [r0, #4]
 *   0x0800a510  subs r1, r1, r2
 *   0x0800a512  mla r1, r5, r1, r4
 *   0x0800a516  add r0, r1
 *   0x0800a518  pop {r4, r5, r6, pc}
 *   0x0800a51a  mla r4, r5, r6, r4
 *   0x0800a51e  ldr r5, [r3, #4]
 *   0x0800a520  add r2, r5
 *   0x0800a522  b #0x800a502
 * Proof decides: this file converts nothing until bootregion_probe.py records C-byte or C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

__attribute__((section(".text.func_0800a4fa"), used))
uint32_t boot_0800a4fa(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    for (int _k = 0; _k < 2048; _k++) _frame[_k] = (uint8_t)((_k - 1024) & 0xFF);
    goto L0800a4fa;
L0800a4fa:
    *(uint32_t *)(_frame + 1008) = r4;
    *(uint32_t *)(_frame + 1012) = r5;
    *(uint32_t *)(_frame + 1016) = r6;
    *(uint32_t *)(_frame + 1020) = lr_;
    r3 = *(uint32_t *)(((uint8_t *)(uintptr_t)r0 + 20));
    r2 = *(uint32_t *)(((uint8_t *)(uintptr_t)r3 + 4));
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0800a502:
    { int64_t _d = (int64_t)(r2) - (r1);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r1)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = *(uint32_t *)(((uint8_t *)(uintptr_t)r3 + 4));
    r5 = *(uint32_t *)(((uint8_t *)(uintptr_t)r3));
    r3 += 8;
    if ((!fC || fZ)) goto L0800a51a;
L0800a50c:
    r1 = r1 + r6;
    r0 = *(uint32_t *)(((uint8_t *)(uintptr_t)r0 + 4));
    { int64_t _d = (int64_t)(r1) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (r2)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    r1 = r5 * r1 + r4;
    r0 = r0 + r1;
    r4 = *(uint32_t *)(_frame + 1008);
    r5 = *(uint32_t *)(_frame + 1012);
    r6 = *(uint32_t *)(_frame + 1016);
    return r0;
L0800a51a:
    r4 = r5 * r6 + r4;
    r5 = *(uint32_t *)(((uint8_t *)(uintptr_t)r3 + 4));
    r2 = r2 + r5;
    goto L0800a502;
    return r0;
}

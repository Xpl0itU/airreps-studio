/*
 * func_083611d8 — S865 CM4 image, flash 0x083611D8, 22 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x083611d8  push {r4, lr}
 *   0x083611da  ldrd r0, r4, [r0]
 *   0x083611de  mov r3, r1
 *   0x083611e0  umull r0, r1, r0, r1
 *   0x083611e4  mla r1, r3, r4, r1
 *   0x083611e8  strd r0, r1, [r2]
 *   0x083611ec  pop {r4, pc}
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t func_083611d8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L083611d8;
L083611d8:
    *(uint32_t *)(_frame + 1016) = r4;
    *(uint32_t *)(_frame + 1020) = lr_;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0));
    r4 = *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r0)) + 4);
    r3 = r1;
    { uint64_t _p = (uint64_t)r0 * (uint64_t)r1; r0 = (uint32_t)_p; r1 = (uint32_t)(_p >> 32); }
    r1 = r3 * r4 + r1;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2)) = r0;
    *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r2)) + 4) = r1;
    r4 = *(uint32_t *)(_frame + 1016);
    return r0;
    return r0;
}

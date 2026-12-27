/*
 * boot_080068b0 — boot region, flash 0x080068B0, entry of shared-body
 * unit span [0x080068B0, 0x08006BA8).
 * GENERATED candidate (Task HO, gen_band.py sim backend with the
 * descent floor at the unit base) from the original:
 *   0x080068b0  cbnz r3, #0x80068c8
 *   0x080068b2  cbnz r2, #0x80068c8
 *   0x080068b4  cmp r1, #0
 *   0x080068b6  it eq
 *   0x080068b8  cmp r0, #0
 *   0x080068ba  itt ne
 *   0x080068bc  mov.w r1, #-1
 *   0x080068c0  mov.w r0, #-1
 *   0x080068c4  b.w #0x8006ba4
 *   0x080068c8  sub.w ip, sp, #8
 *   0x080068cc  strd ip, lr, [sp, #-0x10]!
 *   0x080068d0  bl #0x80068e0
 *   0x080068d4  ldr.w lr, [sp, #4]
 *   0x080068d8  ldrd r2, r3, [sp, #8]
 *   0x080068dc  add sp, #0x10
 *   0x080068de  bx lr
 *   0x08006ba4  bx lr
 * Proof decides: this file converts nothing until
 * bootregion_probe.py records C-semantic for the entry.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_080068e0(uint32_t, uint32_t, uint32_t, uint32_t);
__attribute__((section(".text.func_080068b0"), used))
uint32_t boot_080068b0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L080068b0;
L080068b0:
    if (r3 != 0) goto L080068c8;
L080068b2:
    if (r2 != 0) goto L080068c8;
L080068b4:
    { int64_t _d = (int64_t)(r1) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000000u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        { int64_t _d = (int64_t)(r0) - (0x00000000u);
          _res = (uint32_t)_d; fC = (_d >= 0);
          fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
        fN = (int)(_res >> 31); fZ = (_res == 0);
    }
    /* itt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r1 = 0xFFFFFFFFu;
    }
    if (!fZ) {
        r0 = 0xFFFFFFFFu;
    }
    goto L08006ba4;
L080068c8:
    r12 = (uint32_t)(uintptr_t)(_frame + 1024) - 0x00000008u;
    *(volatile uint32_t *)((_frame + 1008)) = r12;
    *(volatile uint32_t *)((uint8_t *)((_frame + 1008)) + 4) = lr_;
    r0 = ext_080068e0(r0, r1, r2, r3);
    lr_ = *(volatile uint32_t *)((_frame + 1012));
    r2 = *(volatile uint32_t *)((_frame + 1016));
    r3 = *(volatile uint32_t *)((uint8_t *)((_frame + 1016)) + 4);
    return r0;
L08006ba4:
    return r0;
    return r0;
}

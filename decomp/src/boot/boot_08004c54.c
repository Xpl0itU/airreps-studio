/*
 * boot_08004c54 — boot region, flash 0x08004C54, entry of shared-body
 * unit span [0x08004C54, 0x08004C88).
 * GENERATED candidate (Task HO, gen_band.py sim backend with the
 * descent floor at the unit base) from the original:
 *   0x08004c54  push {r0, r1, r2, lr}
 *   0x08004c56  movs r2, #2
 *   0x08004c58  movs r3, #0
 *   0x08004c5a  add r1, sp, #4
 *   0x08004c5c  mov r0, r2
 *   0x08004c5e  strh.w r3, [sp, #4]
 *   0x08004c62  bl #0x8004a9c
 *   0x08004c66  cbnz r0, #0x8004c84
 *   0x08004c68  ldrb.w r3, [sp, #4]
 *   0x08004c6c  cmp r3, #0x2f
 *   0x08004c6e  bne #0x8004c84
 *   0x08004c70  ldrb.w r3, [sp, #5]
 *   0x08004c74  cmp r3, #1
 *   0x08004c76  bhi #0x8004c84
 *   0x08004c78  ite eq
 *   0x08004c7a  movs r0, #1
 *   0x08004c7c  movs r0, #0
 *   0x08004c7e  add sp, #0xc
 *   0x08004c80  ldr pc, [sp], #4
 *   0x08004c84  movs r0, #0
 *   0x08004c86  b #0x8004c7e
 * Proof decides: this file converts nothing until
 * bootregion_probe.py records C-semantic for the entry.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08004a9c(uint32_t, uint32_t, uint32_t, uint32_t);
__attribute__((section(".text.func_08004c54"), used))
uint32_t boot_08004c54(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08004c54;
L08004c54:
    *(uint32_t *)(_frame + 1008) = r0;
    *(uint32_t *)(_frame + 1012) = r1;
    *(uint32_t *)(_frame + 1016) = r2;
    *(uint32_t *)(_frame + 1020) = lr_;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (uint32_t)(uintptr_t)(_frame + 1008) + 0x00000004u;
    r0 = r2;
    *(volatile uint16_t *)((_frame + 1012)) = (uint16_t)r3;
    r0 = ext_08004a9c(r0, r1, r2, r3);
    if (r0 != 0) goto L08004c84;
L08004c68:
    r3 = *(volatile uint8_t *)((_frame + 1012));
    { int64_t _d = (int64_t)(r3) - (0x0000002Fu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x0000002Fu)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08004c84;
L08004c70:
    r3 = *(volatile uint8_t *)((_frame + 1013));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L08004c84;
L08004c78:
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r0 = 0x00000001u;
    }
    if (!fZ) {
        r0 = 0x00000000u;
    }
L08004c7e:
    return r0; /* ldr pc, [sp..] */
L08004c84:
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08004c7e;
    return r0;
}

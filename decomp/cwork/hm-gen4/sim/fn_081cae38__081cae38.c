/*
 * fn_081cae38 — S865 CM4 image, flash 0x081CAE38, 822 bytes.
 * GENERATED candidate (tools/gen_band.py, sim backend) from
 * the original:
 *   0x081cae38  cbnz r3, #0x81cae50
 *   0x081cae3a  cbnz r2, #0x81cae50
 *   0x081cae3c  cmp r1, #0
 *   0x081cae3e  it eq
 *   0x081cae40  cmp r0, #0
 *   0x081cae42  itt ne
 *   0x081cae44  mov.w r1, #-1
 *   0x081cae48  mov.w r0, #-1
 *   0x081cae4c  b.w #0x81cb16c
 *   0x081cae50  sub.w ip, sp, #8
 *   0x081cae54  strd ip, lr, [sp, #-0x10]!
 *   0x081cae58  bl #0x81caea8
 *   0x081cae5c  ldr.w lr, [sp, #4]
 *   0x081cae60  ldrd r2, r3, [sp, #8]
 *   0x081cae64  add sp, #0x10
 *   0x081cae66  bx lr
 *   0x081cb16c  bx lr
 * Proof decides: this file converts nothing until the ae2_probe
 * ladder records C-byte or C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081caea8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_081cae38(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L081cae38;
L081cae38:
    if (r3 != 0) goto L081cae50;
L081cae3a:
    if (r2 != 0) goto L081cae50;
L081cae3c:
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
    goto L081cb16c;
L081cae50:
    r12 = (uint32_t)(uintptr_t)(_frame + 1024) - 0x00000008u;
    *(volatile uint32_t *)((_frame + 1008)) = r12;
    *(volatile uint32_t *)((uint8_t *)((_frame + 1008)) + 4) = lr_;
    r0 = ext_081caea8(r0, r1, r2, r3);
    lr_ = *(volatile uint32_t *)((_frame + 1012));
    r2 = *(volatile uint32_t *)((_frame + 1016));
    r3 = *(volatile uint32_t *)((uint8_t *)((_frame + 1016)) + 4);
    return r0;
L081cb16c:
    return r0;
    return r0;
}

/*
 * app_fn_081DC1C0 -- S865 stock function at 0x081dc1c0.
 *
 * Task IJ3 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block. The render's frame store is
 * a dead save, so the frame is dropped. The select is the
 * render's IT pair on the carry of (d - 0x1F); the +3 arm
 * is the signed-less-than-zero test on the product (the
 * compare against 0 cannot overflow, so (fN != fV) is the
 * sign test).
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ3 / adjudication-ij3.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081dbaf8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081dc0e0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_081dc1c0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a0; (void)a3;
    const uint32_t G = 0x1420A75Cu;
    uint32_t b1 = *(volatile uint8_t *)((uint8_t *)(uintptr_t)G + 1);
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)G + 2) = 0u;
    uint32_t t = ext_081dc0e0(b1, a1, a2, 0u);
    uint32_t d = (t - 1u) & 0xFFFFu;
    uint32_t sel = (d >= 0x1Fu) ? 0u : t;
    uint32_t b1b = *(volatile uint8_t *)((uint8_t *)(uintptr_t)G + 1);
    uint32_t u = ext_081dbaf8(b1b, sel, a2, d);
    int32_t m = (int32_t)(int16_t)(u & 0xFFFFu) * (int32_t)(int16_t)0x72;
    if (m < 0)
        m += 3;
    uint32_t h14 = *(volatile uint16_t *)((uint8_t *)(uintptr_t)G + 14);
    uint32_t q = (uint32_t)((int32_t)sel + (m >> 2));
    uint32_t q16 = (uint32_t)((int32_t)(q << 16) >> 16);
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)G + 16) = q16 * h14;
    uint32_t b1c = *(volatile uint8_t *)((uint8_t *)(uintptr_t)G + 1);
    uint32_t slot = G + (b1c << 1);
    *(volatile uint16_t *)((uint8_t *)(uintptr_t)slot + 6) = (uint16_t)q16;
    uint32_t b2 = *(volatile uint8_t *)((uint8_t *)(uintptr_t)G + 2);
    /* OZ P1-L5B fix (ASM-AUDIT-P1K4 §4.1): stock stores the
     * packed q16 at [sp] (str r1, [sp] @0x081dc208) as the
     * log call's fifth, stack-passed argument and makes the
     * call by BL; the twin dropped the stack argument, and
     * the bare return let GCC sibling-call the veneer, so
     * the real log body ran with the entry SP. Pass q16 as
     * the fifth argument, bind the result and take a
     * volatile post-call frame reload (P1-H form) so the
     * frame stays live across the call. */
    uint32_t _frame[4];
    _frame[0] = b2;
    uint32_t res = ext_08309260(0x08338DBCu, 0x0600F35Fu, 2u, b2, q16);
    (void)*(volatile uint32_t *)(_frame + 0);
    return res;
}

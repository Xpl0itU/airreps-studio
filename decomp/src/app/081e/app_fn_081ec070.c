/*
 * app_fn_081EC070 -- S865 stock function at 0x081EC070.
 *
 * Task IJ (2026-12-27) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block. The render's dispatch is an
 * indirect call through the word at the returned record +
 * 24 when nonzero, with that word as the fourth argument;
 * the fallback call receives it (or a3, when there is no
 * record) the same way. Proof is the fw-opt adjudication
 * of this source (see RESULTS-IJ / adjudication-ij.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081ebc0c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081ebeb8(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081ec070(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t v = ext_081ebeb8(a0 & 0xFFu, a1, a2, a3);
    uint32_t v2;
    if (v != 0) {
        uint32_t fp = *(volatile uint32_t *)((uint8_t *)(uintptr_t)v + 24);
        if (fp != 0)
            v2 = ((uint32_t (*)(uint32_t, uint32_t, uint32_t, uint32_t))(uintptr_t)fp)(a0, a1, a2, fp);
        else
            v2 = ext_081ebc0c(a0, a1, a2, fp);
    } else {
        /* OZ P1-L8 fix (ASM-AUDIT-P1K7 §2): stock makes this
         * call by BL and returns its result; the bare
         * call-and-return let GCC sibling-call it, so the
         * real 0x81ebc0c body ran with the entry SP. Bind
         * the result and take a volatile post-call frame
         * reload (P1-H form) so the frame stays live across
         * the call. */
        uint32_t _frame[1];
        _frame[0] = a0;
        v2 = ext_081ebc0c(a0, a1, a2, a3);
        (void)*(volatile uint32_t *)(_frame + 0);
    }
    if (v == 0)
        return v2;
    uint32_t w56 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)v + 56);
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)v + 56) = w56 + 1u;
    uint32_t w60 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)v + 60);
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)v + 60) = w60 + v2;
    if (v2 < a2) {
        uint32_t w52 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)v + 52);
        *(volatile uint32_t *)((uint8_t *)(uintptr_t)v + 52) = w52 + 1u;
    }
    return v2;
}

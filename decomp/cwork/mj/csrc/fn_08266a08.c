/*
 * app_fn_08266A08 -- S865 stock function at 0x08266a08.
 *
 * Task IJ3 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: flag bookkeeping
 * dropped as scaffolding; behaviour transcribed block by
 * block. The frame is retained: the first callee receives
 * frame + 1015 and the tail path reads that byte back
 * after the call, so the entry saves of a0 and a1 and the
 * render's zeroing prelude stay; the dead saves are
 * dropped.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ3 / adjudication-ij3.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081cf610(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08261b1c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_08266a08(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a2; (void)a3;
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + 1024; _p++) *_p = 0;
    *(uint32_t *)(_frame + 1008) = a0;
    *(uint32_t *)(_frame + 1012) = a1;
    uint32_t b = *(volatile uint8_t *)(uintptr_t)0x1424051Au;
    if (b == 0) {
        uint32_t t = ext_081cf610(8u, (uint32_t)(uintptr_t)(_frame + 1015),
                                  1u, b);
        if (t == 0) {
            *(volatile uint8_t *)(uintptr_t)0x1424051Au = 1u;
            uint32_t fb = *(volatile uint8_t *)(_frame + 1015);
            *(volatile uint32_t *)(uintptr_t)0x0428F000u = fb;
            return *(volatile uint8_t *)(_frame + 1015);
        }
        ext_08261b1c(0x08329B3Au, 0x60u, 0x08329B7Du, 0x08312F05u);
    }
    return *(volatile uint32_t *)(uintptr_t)0x0428F000u;
}

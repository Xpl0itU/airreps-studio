/*
 * app_fn_0828C56C -- S865 stock function at 0x0828c56c.
 *
 * Task IJ6 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: behaviour transcribed
 * block by block. The render's frame is retained because
 * the descriptor at _frame + 1008 is passed to
 * ext_0828c2cc. It zeroes the +1012 slot, picks a selector
 * string (0x08311F05 when a1 is zero, else 0x0830E857)
 * into +1008, runs ext_081cb184 and stores its low
 * halfword at +1012, then returns the ext_0828c2cc
 * result on the descriptor.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ6 / adjudication-ij6.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081cb184(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0828c2cc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_0828c56c(uint32_t arg0, uint32_t arg1, uint32_t arg2, uint32_t arg3)
{
    (void)arg3;
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + 1024; _p++) *_p = 0;
    *(uint32_t *)(_frame + 1008) = arg0;
    *(uint32_t *)(_frame + 1012) = arg1;
    *(uint32_t *)(_frame + 1012) = 0;
    uint32_t sel = (arg1 == 0) ? 0x08311F05u : 0x0830E857u;
    *(uint32_t *)(_frame + 1008) = sel;
    uint32_t v = ext_081cb184(sel, arg1, arg2, 0x08311F05u);
    *(uint16_t *)(_frame + 1012) = (uint16_t)v;
    return ext_0828c2cc(arg0, (uint32_t)(uintptr_t)(_frame + 1008),
                        arg2, 0x08311F05u);
}

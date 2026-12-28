/*
 * app_fn_0823321C -- S865 stock function at 0x0823321c.
 *
 * Task IJ6 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: behaviour transcribed
 * block by block. The render's frame is retained because
 * the descriptor at _frame + 744 is passed to all three
 * calls. It submits the descriptor through ext_08309de0,
 * writes the (0, a1) pair into it, submits its +8 tail
 * through ext_08309de0 again, and returns the
 * ext_08308bb0 result on the word at 0x1423552C with the
 * descriptor.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ6 / adjudication-ij6.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08308bb0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309de0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_0823321c(uint32_t arg0, uint32_t arg1, uint32_t arg2, uint32_t arg3)
{
    (void)arg2;
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + 1024; _p++) *_p = 0;

    ext_08309de0((uint32_t)(uintptr_t)(_frame + 744), 0x0830AA80u,
                 0x108u, arg3);
    *(uint32_t *)(_frame + 744) = 0;
    *(uint32_t *)(_frame + 748) = arg1;
    ext_08309de0((uint32_t)(uintptr_t)(_frame + 744) + 8u, arg0, arg1, arg3);
    uint32_t w = *(volatile uint32_t *)(uintptr_t)0x1423552Cu;
    return ext_08308bb0(w, (uint32_t)(uintptr_t)(_frame + 744), 0, 0);
}

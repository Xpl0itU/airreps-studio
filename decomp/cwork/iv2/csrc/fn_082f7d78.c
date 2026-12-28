/*
 * app_fn_082F7D78 -- S865 stock function at 0x082f7d78.
 *
 * Task IJ3 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: flag bookkeeping
 * dropped as scaffolding; behaviour transcribed block by
 * block. The frame is retained: the buffer at
 * frame + 1004 is passed to three callees, so the render's
 * zeroing prelude stays; the dead saves are dropped.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ3 / adjudication-ij3.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082357e8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08235958(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082665c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309de0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082f7d78(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a1; (void)a2;
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + 1024; _p++) *_p = 0;
    uint32_t buf = (uint32_t)(uintptr_t)(_frame + 1004);
    ext_082665c0(buf, 0u, 9u, a3);
    ext_08309de0(buf, a0, 8u, a3);
    uint32_t t = ext_082357e8(0xE1E5u, buf, 9u, a3);
    if (t != 0)
        return ext_08235958(0u, 0x060984FAu, 1u, t);
    return t;
}

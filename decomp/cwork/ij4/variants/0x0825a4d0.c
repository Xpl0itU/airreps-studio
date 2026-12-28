/*
 * app_fn_0825A4D0 -- S865 stock function at 0x0825a4d0.
 *
 * Task IJ4 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: flag bookkeeping
 * dropped as scaffolding; behaviour transcribed block by
 * block. The frame is retained: the buffer at frame + 816
 * is formatted by the first callee and passed on to the
 * last. The return value is the last callee's result.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ4 / adjudication-ij4.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08259ef4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309de0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_0825a4d0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a1; (void)a2;
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + 1024; _p++) *_p = 0;
    uint32_t buf = (uint32_t)(uintptr_t)(_frame + 816) + 0x00000004u;
    ext_08309de0(buf, 0x0830AD1Bu, 0x000000BCu, a3);
    ext_08309260(0x08339008u, 0x060B6770u, 0x00000001u, a0);
    return ext_08259ef4(a0, buf, 0x000000BCu, a0);
}

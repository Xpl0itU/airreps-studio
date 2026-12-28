/*
 * app_fn_081FB3B6 -- S865 stock function at 0x081fb3b6.
 *
 * Task IJ4 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: flag bookkeeping and
 * the IT arms transcribed as the explicit zero/nonzero
 * cases. The frame is retained only as the shared buffer
 * at frame + 976 whose address both callees receive. The
 * return value is the render's (0 - s) / (1 - s) pair
 * with s the doubled first-result flag.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ4 / adjudication-ij4.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fb230(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fb302(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_081fb3b6(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a3;
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + 1024; _p++) *_p = 0;
    uint32_t buf = (uint32_t)(uintptr_t)(_frame + 976);
    uint32_t u = ext_081fb230(buf, a0, a1, a2);
    uint32_t v = ext_081fb302(buf, a2, a1, a2);
    uint32_t s = ((u != 0) ? 1u : 0u) << 1;
    return (v != 0) ? (0u - s) : (1u - s);
}

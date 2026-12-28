/*
 * app_fn_0834AB7C -- S865 stock function at 0x0834ab7c.
 *
 * Task IJ4 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: flag bookkeeping
 * dropped as scaffolding; behaviour transcribed block by
 * block. The frame is retained: the two-word record at
 * frame + 1000 is passed by address to the parse callee
 * twice and updated in place between the calls, exactly
 * as the render does (including its multiply-shift chain
 * for the low-bits field). The return value is the
 * negated quotient, or the first callee's nonzero result.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ4 / adjudication-ij4.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0834aa9c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0835ea44(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_0834ab7c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + 1024; _p++) *_p = 0;
    *(volatile uint32_t *)(_frame + 1000) = a0;
    *(volatile uint32_t *)(_frame + 1004) = a1;
    uint32_t u = ext_0834aa9c(a0, a1, a2, a3);
    if (u != 0)
        return u;
    ext_0835ea44(a2, a0, (uint32_t)(uintptr_t)(_frame + 1000), a3);
    uint32_t val = *(volatile uint32_t *)(_frame + 1000);
    uint32_t q = a1 ? (val / a1) : 0u;
    uint32_t prod = a1 * q;
    *(volatile uint32_t *)(_frame + 1000) = prod;
    uint32_t m = prod & 0x00000003u;
    uint32_t t = (m << 5) - m;
    uint32_t m2 = m + (t << 2);
    uint32_t m3 = m2 + (m2 << 2);
    *(volatile uint16_t *)(_frame + 1004) = (uint16_t)m3;
    ext_0835ea44(a2, (uint32_t)(uintptr_t)(_frame + 1000), a2, t);
    return 0u - q;
}

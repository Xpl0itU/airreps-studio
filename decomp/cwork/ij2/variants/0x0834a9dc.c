/*
 * app_fn_0834A9DC -- S865 stock function at 0x0834a9dc.
 *
 * Task IJ2 (2026-12-27) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block.
 * The byte at _frame + 1024 is a stack-passed
 * argument, read as in the render.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ2 / adjudication-ij2.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0834773c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_0834a9dc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    static volatile uint8_t _frame[2048];
    for (volatile uint8_t *zp = _frame; zp < _frame + 1024; zp++) *zp = 0;
    uint32_t base = 0;
    if (a0 > 4u) base = ext_0834773c(a0, a1, a2, a3) & 7u;
    uint32_t num = 0x14u * a1 + ((a3 >> 1) + (a2 >> 1));
    uint32_t sarg = *(volatile uint8_t *)(_frame + 1024);
    uint32_t den = (sarg + 0x64u) + ((a3 + (a3 << 1)) >> 2);
    uint32_t q = den ? (0x64u * num) / den : 0u;
    return base + q;
}

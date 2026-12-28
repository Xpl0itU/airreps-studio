/*
 * app_fn_08277CC4 -- S865 stock function at 0x08277cc4.
 *
 * Task IJ3 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block.
 * The frame array is retained: the render builds a small
 * record in it and passes frame pointers to both callees;
 * those stores are transcribed verbatim rather than modelled.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ3 / adjudication-ij3.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08277c78(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08283798(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_08277cc4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a1; (void)a2; (void)a3;
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + 1024; _p++) *_p = 0;
    *(volatile uint16_t *)(_frame + 1006) = (uint16_t)a0;
    uint32_t hw = *(volatile uint16_t *)(uintptr_t)0x0830BDAB;
    *(volatile uint16_t *)(_frame + 1012) = (uint16_t)hw;
    *(volatile uint8_t *)(_frame + 1014) = 0u;
    *(volatile uint8_t *)(_frame + 1012) = 2u;
    ext_08283798((uint32_t)(uintptr_t)(_frame + 1013),
                 (uint32_t)(uintptr_t)(_frame + 1006), 2u, 0u);
    return ext_08277c78((uint32_t)(uintptr_t)(_frame + 1012), 3u, 2u, 0u);
}

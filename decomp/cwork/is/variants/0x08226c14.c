/*
 * build_descriptor_submit__08226c14 -- S865 stock function at 0x08226c14.
 *
 * Task IJ2 (2026-12-27) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block.
 * The frame array is retained: the render reads the word
 * at _frame + 1024, above its own saved slots, and passes
 * it to the callee; that read is transcribed verbatim
 * rather than modelled.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ2 / adjudication-ij2.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08226b20(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t build_descriptor_submit__08226c14(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + 1024; _p++) *_p = 0;
    ext_08309260(0x08338908u, 0x0608AED6u, 0u, a3);
    *(volatile uint32_t *)(_frame + 908) = 0x10u;
    *(volatile uint8_t *)(_frame + 912) = 0u;
    uint32_t above = *(volatile uint32_t *)(_frame + 1024);
    *(volatile uint8_t *)(_frame + 913) = (uint8_t)a0;
    *(volatile uint32_t *)(_frame + 916) = a1;
    *(volatile uint32_t *)(_frame + 920) = a2;
    *(volatile uint32_t *)(_frame + 924) = a3;
    *(volatile uint32_t *)(_frame + 928) = above;
    return ext_08226b20(0xFFFFFFFFu,
                        (uint32_t)(uintptr_t)(_frame + 908), 0u, above);
}

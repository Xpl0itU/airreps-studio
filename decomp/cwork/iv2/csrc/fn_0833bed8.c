/*
 * app_fn_0833BED8 -- S865 stock function at 0x0833bed8.
 *
 * Task IJ3 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: flag bookkeeping dropped
 * as scaffolding; behaviour transcribed block by block.
 * The frame array is retained: the render reads its
 * stack-passed arguments from _frame + 1024 and above and
 * builds a record in the frame below that line; every read
 * and store is transcribed verbatim rather than modelled.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ3 / adjudication-ij3.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0833fe90(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0833ff10(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08340170(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_0833bed8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + 1024; _p++) *_p = 0;
    uint32_t ptr = *(volatile uint32_t *)(uintptr_t)0x14240554;
    uint32_t byte = *(volatile uint8_t *)((uint8_t *)(uintptr_t)ptr + 28);
    if (byte == 1)
        return a0;
    uint32_t r = ext_0833ff10(a0, a1, a2, byte);
    if (r < 0x4B8u)
        ext_0833fe90(0x08329C3Eu, 0x08329B92u, 0x7A6u, byte);
    *(volatile uint32_t *)(_frame + 992) =
        *(volatile uint32_t *)(_frame + 1028);
    uint32_t w = *(volatile uint32_t *)(_frame + 1024);
    uint32_t self = (uint32_t)(uintptr_t)(_frame + 984) + 0x34u;
    *(volatile uint32_t *)(_frame + 984) = self;
    *(volatile uint32_t *)(_frame + 988) = w;
    *(volatile uint32_t *)(_frame + 1004) = self;
    return ext_08340170(a0, a1, a3,
                        *(volatile uint32_t *)(_frame + 1032));
}

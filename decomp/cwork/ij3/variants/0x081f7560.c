/*
 * app_fn_081F7560 -- S865 stock function at 0x081f7560.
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

uint32_t ext_081f7474(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_081f7560(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + 1024; _p++) *_p = 0;
    *(volatile uint32_t *)(_frame + 1008) =
        *(volatile uint8_t *)(_frame + 1040);
    *(volatile uint32_t *)(_frame + 1004) =
        *(volatile uint8_t *)(_frame + 1036);
    *(volatile uint32_t *)(_frame + 1000) = 2u;
    *(volatile uint32_t *)(_frame + 996) =
        *(volatile uint16_t *)(_frame + 1032);
    *(volatile uint32_t *)(_frame + 992) =
        *(volatile uint8_t *)(_frame + 1028);
    *(volatile uint32_t *)(_frame + 984) = a3;
    *(volatile uint32_t *)(_frame + 988) =
        *(volatile uint8_t *)(_frame + 1024);
    return ext_081f7474(a0, a1, a2, 1u);
}

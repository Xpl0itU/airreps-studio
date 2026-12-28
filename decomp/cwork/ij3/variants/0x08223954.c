/*
 * app_fn_08223954 -- S865 stock function at 0x08223954.
 *
 * Task IJ3 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: flag bookkeeping
 * dropped as scaffolding; behaviour transcribed block by
 * block. The frame is retained with the render's zeroing
 * prelude over [0, 1024) only: the record built at
 * frame + 984 is passed to the callee, and the three gate
 * bytes are read from frame + 1024, +1028 and +1032 --
 * the harness-poked stack-argument area above the zeroed
 * bound -- transcribed verbatim, never modelled.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ3 / adjudication-ij3.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0822345c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_08223954(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + 1024; _p++) *_p = 0;
    uint32_t gate1 = *(volatile uint8_t *)(_frame + 1028);
    uint32_t b1024 = *(volatile uint8_t *)(_frame + 1024);
    uint32_t gate2 = *(volatile uint8_t *)(_frame + 1032);
    *(volatile uint32_t *)(_frame + 996) = 0u;
    *(volatile uint16_t *)(_frame + 996) = (uint16_t)a3;
    *(volatile uint8_t *)(_frame + 998) = (uint8_t)b1024;
    *(volatile uint32_t *)(_frame + 988) = 0u;
    *(volatile uint32_t *)(_frame + 992) = 0u;
    *(volatile uint8_t *)(_frame + 988) = 1u;
    *(volatile uint8_t *)(_frame + 990) = (uint8_t)a0;
    *(volatile uint16_t *)(_frame + 992) = (uint16_t)a1;
    *(volatile uint8_t *)(_frame + 994) = (uint8_t)a2;
    uint32_t ret = 1;
    if (gate1 != 0)
        ret = ext_0822345c(1u, (uint32_t)(uintptr_t)(_frame + 988), a2,
                           b1024);
    if (gate2 != 0)
        ret = ext_0822345c(2u, (uint32_t)(uintptr_t)(_frame + 988), a2,
                           b1024);
    return ret;
}

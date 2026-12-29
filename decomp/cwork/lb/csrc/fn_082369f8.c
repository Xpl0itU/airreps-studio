/*
 * app_fn_082369F8 -- S865 stock function at 0x082369f8.
 *
 * Task IJ4 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: flag bookkeeping
 * dropped as scaffolding; behaviour transcribed block by
 * block. The frame is retained: the record at frame + 956
 * is passed to the first and fourth callees and is filled
 * in place on the nonzero path. All record stores are
 * transcribed in the render's order.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ4 / adjudication-ij4.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081d9428(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081d96b0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082665c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309e10(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082369f8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a1; (void)a2;
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + 1024; _p++) *_p = 0;
    uint32_t rec = (uint32_t)(uintptr_t)(_frame + 952) + 0x00000004u;
    ext_082665c0(rec, 0u, 0x00000034u, a3);
    if (a0 == 0)
        return ext_08309e10(0x08338CF8u, 0x060997D9u, 0u, a3);
    ext_08309260(0x08338CF8u, 0x0609982Eu, 0u, a3);
    *(volatile uint32_t *)(_frame + 956) = 0x00000003u;
    *(volatile uint32_t *)(_frame + 960) = 0x00000001u;
    *(volatile uint32_t *)(_frame + 964) = 0x0000000Eu;
    *(volatile uint32_t *)(_frame + 968) = 0x00000300u;
    *(volatile uint32_t *)(_frame + 988) = 0x00003E80u;
    *(volatile uint32_t *)(_frame + 972) = 0u;
    *(volatile uint32_t *)(_frame + 976) = 0u;
    *(volatile uint32_t *)(_frame + 980) = 0u;
    *(volatile uint32_t *)(_frame + 984) = 0u;
    *(volatile uint16_t *)(_frame + 1000) = (uint16_t)0u;
    uint32_t u = ext_081d96b0(rec, 0x00000034u, 0x0000000Bu, 0x00003E80u);
    return ext_081d9428(0x00000041u, 0u, u, 0x00000001u);
}

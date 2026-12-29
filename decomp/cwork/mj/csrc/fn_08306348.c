/*
 * app_fn_08306348 -- S865 stock function at 0x08306348.
 *
 * Task IJ2 (2026-12-27) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block.
 * The frame is a working buffer: a descriptor is
 * built at _frame + 896 and passed to ext_08308220
 * by pointer, so the frame and its stores stay.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ2 / adjudication-ij2.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08308220(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_08306348(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a1; (void)a2; (void)a3;
    static volatile uint8_t _frame[2048];
    for (volatile uint8_t *zp = _frame; zp < _frame + 1024; zp++) *zp = 0;
    uint32_t p = (uint32_t)(uintptr_t)(_frame + 896) + 0x74u;
    *(volatile uint32_t *)(_frame + 904) = a0;
    *(volatile uint32_t *)(_frame + 920) = a0;
    *(volatile uint32_t *)(_frame + 924) = 0x7FFFFFFFu;
    *(volatile uint32_t *)(_frame + 912) = 0x7FFFFFFFu;
    uint32_t w = *(volatile uint32_t *)(uintptr_t)p;
    p += 4u;
    *(volatile uint32_t *)(_frame + 916) = 0xFFFF0208u;
    *(volatile uint32_t *)(_frame + 900) = p;
    uint32_t v = ext_08308220(
        *(volatile uint32_t *)(uintptr_t)0x14208D8Cu,
        (uint32_t)(uintptr_t)(_frame + 896) + 8u, w, p);
    uint32_t slot = *(volatile uint32_t *)(_frame + 904);
    *(volatile uint8_t *)(uintptr_t)slot = 0u;
    return v;
}

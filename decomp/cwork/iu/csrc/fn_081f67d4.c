/*
 * app_fn_081F67D4 -- S865 stock function at 0x081f67d4.
 *
 * Task IJ3 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: flag bookkeeping
 * dropped as scaffolding; behaviour transcribed block by
 * block. The frame is retained: the record at
 * frame + 944 is passed to three callees (at offsets
 * 0x1C and 0x1D), so the render's zeroing prelude stays;
 * the dead saves are dropped. The three guard exits
 * return 3.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ3 / adjudication-ij3.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081edbe2(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081f7592(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082665c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_081f67d4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a2;
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + 1024; _p++) *_p = 0;
    uint32_t rec = (uint32_t)(uintptr_t)(_frame + 944);
    ext_082665c0(rec + 0x1Cu, 0u, 0x21u, a3);
    if (a0 == 0)
        return 3;
    uint32_t h5 = *(volatile uint16_t *)((uint8_t *)(uintptr_t)a0 + 5);
    if (h5 == 0)
        return 3;
    uint32_t h8 = *(volatile uint16_t *)((uint8_t *)(uintptr_t)a0 + 8);
    if (h8 <= 8u)
        return 3;
    uint32_t b10 = *(volatile uint8_t *)((uint8_t *)(uintptr_t)a0 + 10);
    uint32_t w15 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)a0 + 15);
    uint32_t w11 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)a0 + 11);
    uint32_t t = ext_081edbe2(rec + 0x1Du, w11, w15, b10);
    *(volatile uint32_t *)(_frame + 956) =
        *(volatile uint8_t *)((uint8_t *)(uintptr_t)a0 + 7);
    *(volatile uint32_t *)(_frame + 952) =
        *(volatile uint16_t *)((uint8_t *)(uintptr_t)a0 + 5);
    *(volatile uint32_t *)(_frame + 948) =
        *(volatile uint8_t *)((uint8_t *)(uintptr_t)a0 + 4);
    *(volatile uint8_t *)(_frame + 972) = (uint8_t)t;
    *(volatile uint32_t *)(_frame + 944) =
        *(volatile uint8_t *)((uint8_t *)(uintptr_t)a0 + 3);
    *(volatile uint32_t *)(_frame + 960) = a1;
    uint32_t h1 = *(volatile uint16_t *)((uint8_t *)(uintptr_t)a0 + 1);
    return ext_081f7592(rec + 0x1Cu, 0x21u, 2u, h1);
}

/*
 * app_fn_08240B68 -- S865 stock function at 0x08240b68.
 *
 * Task IJ2 (2026-12-27) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block.
 * The frame is a working buffer: the byte at
 * _frame + 999 is passed to ext_081d0730 by
 * pointer, so the frame and its store stay.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ2 / adjudication-ij2.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081d0730(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081d075a(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_08240b68(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a3;
    static volatile uint8_t _frame[2048];
    for (volatile uint8_t *zp = _frame; zp < _frame + 1024; zp++) *zp = 0;
    *(volatile uint8_t *)(_frame + 999) = (uint8_t)a0;
    uint32_t b = *(volatile uint8_t *)(uintptr_t)0x1423A42Cu;
    uint32_t v = ext_081d0730(1u, b,
                              (uint32_t)(uintptr_t)(_frame + 992) + 7u, 1u);
    uint32_t b2 = *(volatile uint8_t *)(uintptr_t)0x1423A42Cu;
    ext_081d075a(1u, b2, a1, a2);
    return v;
}

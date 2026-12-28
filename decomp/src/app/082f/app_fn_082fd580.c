/*
 * app_fn_082FD580 -- S865 stock function at 0x082fd580.
 *
 * Task IJ2 (2026-12-27) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block.
 * The frame is a working buffer: the 0x30-byte
 * block at _frame + 952 is passed to ext_082fd214
 * by pointer, so the frame and its stores stay.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ2 / adjudication-ij2.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082665c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082fd214(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082fd530(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082fd580(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a0; (void)a1;
    static volatile uint8_t _frame[2048];
    for (volatile uint8_t *zp = _frame; zp < _frame + 1024; zp++) *zp = 0;
    uint32_t mode = *(volatile uint8_t *)(uintptr_t)0x142466DCu;
    if (mode != 1u) {
        uint32_t t = ext_082fd530(3u, 0u, a2, a3);
        *(volatile uint8_t *)(uintptr_t)0x142466DCu = 1u;
        return t;
    }
    uint32_t b = *(volatile uint8_t *)(uintptr_t)0x14247320u;
    uint32_t w = *(volatile uint32_t *)(uintptr_t)0x14247324u;
    ext_082665c0((uint32_t)(uintptr_t)(_frame + 952), 0u, 0x30u, w);
    *(volatile uint8_t *)(_frame + 968) = (uint8_t)mode;
    uint32_t t = ext_082fd214(b, w, (uint32_t)(uintptr_t)(_frame + 952), w);
    if (t == 0) *(volatile uint8_t *)(uintptr_t)0x142466DCu = 0u;
    return t;
}

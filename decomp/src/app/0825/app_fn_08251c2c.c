/*
 * app_fn_08251C2C -- S865 stock function at 0x08251c2c.
 *
 * Task IJ4 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: flag bookkeeping
 * dropped as scaffolding; behaviour transcribed block by
 * block. The frame is retained: the pointer frame - 16 is
 * passed to three callees, so the frame stores (including
 * the argument word at frame + 1012) are observable and
 * transcribed. The byte at a0 + 16 is loaded twice,
 * exactly as the render does.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ4 / adjudication-ij4.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081cb184(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0822b1f4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08251c00(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082665c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08305484(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_08251c2c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a1; (void)a2;
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + 1024; _p++) *_p = 0;
    uint32_t below = (uint32_t)(uintptr_t)(_frame + -16);
    ext_082665c0(below, 0u, 0x00000408u, a3);
    uint32_t b = *(volatile uint8_t *)((uint8_t *)(uintptr_t)a0 + 16);
    ext_08309260(0x08339008u, 0x060AC6A8u, 0x00000001u, b);
    uint32_t v1 = 0x060AC6A8u;
    uint32_t tag;
    if (*(volatile uint8_t *)((uint8_t *)(uintptr_t)a0 + 16) == 2u) {
        uint32_t w0 = *(volatile uint32_t *)(uintptr_t)a0;
        uint32_t s = (*(volatile uint32_t *)((uint8_t *)(uintptr_t)a0 + 8) + 1u) + w0;
        uint32_t v = ext_08305484(s, v1, 0x00000001u, w0);
        v1 = 0x060AC6EFu;
        ext_08309260(0x08339008u, v1, 0x00000001u, v);
        ext_08251c00(v, v1, 0x00000001u, v);
        tag = 0x00000040u;
    } else {
        tag = 0x00000080u;
    }
    *(volatile uint32_t *)(_frame + 1012) = tag;
    uint32_t t = ext_081cb184(below, v1, 0x00000001u, tag);
    *(volatile uint16_t *)(_frame + 1008) = (uint16_t)t;
    ext_0822b1f4(below, v1, 0x00000001u, tag);
    return 0;
}

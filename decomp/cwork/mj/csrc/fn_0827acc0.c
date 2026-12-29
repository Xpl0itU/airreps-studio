/*
 * app_fn_0827ACC0 -- S865 stock function at 0x0827acc0.
 *
 * Task IJ2 (2026-12-27) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block.
 * The frame is a working buffer: a descriptor is
 * built at _frame + 992 and passed to ext_0827aa78
 * by pointer, so the frame and its stores stay.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ2 / adjudication-ij2.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc7fc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0827aa78(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082822e4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082824b0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08283798(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_0827acc0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    static volatile uint8_t _frame[2048];
    for (volatile uint8_t *zp = _frame; zp < _frame + 1024; zp++) *zp = 0;
    if (a0 == 0)
        ext_081fc7fc(0u, 0x060DA792u + 0x4Au, 0x060DA792u, 0x344u);
    if (a1 == 0)
        ext_081fc7fc(0u, 0x060DA7F6u + 0x4Au, 0x060DA7F6u, 0x345u);
    uint32_t h = ext_082822e4(0u, a2 + 6u, 0x0832C8DDu, 0x348u);
    if (h == 0) return 0x03FFFFF2u;
    ext_08283798(h, a1, 6u, a3);
    uint32_t w = *(volatile uint32_t *)((uint8_t *)(uintptr_t)a1 + 6);
    ext_08283798(h + 6u, w, a2, a3);
    *(volatile uint8_t *)(_frame + 992) = 5u;
    uint32_t b32 = *(volatile uint8_t *)((uint8_t *)(uintptr_t)a0 + 32);
    *(volatile uint8_t *)(_frame + 993) = (uint8_t)b32;
    *(volatile uint16_t *)(_frame + 994) = (uint16_t)(a2 + 6u);
    *(volatile uint32_t *)(_frame + 996) = h;
    uint32_t v = ext_0827aa78(
        *(volatile uint32_t *)((uint8_t *)(uintptr_t)a0 + 12),
        (uint32_t)(uintptr_t)(_frame + 992), 0u, b32);
    ext_082824b0(0u, h, 0x0832C8DDu, 0x358u);
    return v;
}

/*
 * app_fn_0827AB5C -- S865 stock function at 0x0827ab5c.
 *
 * Task IJ3 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: flag bookkeeping
 * dropped as scaffolding; behaviour transcribed block by
 * block. The frame is retained: the tail builds an
 * eight-byte packet at frame + 1000 (tag byte 2, the
 * incremented counter byte, halfword 4, and a1) and passes
 * its address to the last callee, so the render's zeroing
 * prelude stays; the dead saves are dropped.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ3 / adjudication-ij3.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc7fc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0827aa78(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_0827ab5c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a2; (void)a3;
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + 1024; _p++) *_p = 0;
    if (a0 == 0)
        ext_081fc7fc(0u, 0x060DA4B5u + 0x4Au, 0x060DA4B5u, 0x2F3u);
    if (a1 == 0)
        ext_081fc7fc(0u, 0x060DA519u + 0x4Au, 0x060DA519u, 0x2F4u);
    uint32_t rec = *(volatile uint32_t *)((uint8_t *)(uintptr_t)a0 + 12);
    *(volatile uint32_t *)(_frame + 1004) = a1;
    *(volatile uint8_t *)(_frame + 1000) = 2u;
    uint32_t cnt = (*(volatile uint8_t *)((uint8_t *)(uintptr_t)rec + 30)
                    + 1u) & 0xFFu;
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)rec + 30) = (uint8_t)cnt;
    *(volatile uint16_t *)(_frame + 1002) = 4u;
    uint32_t ptr = *(volatile uint32_t *)((uint8_t *)(uintptr_t)a0 + 12);
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)a0 + 31) = (uint8_t)cnt;
    *(volatile uint8_t *)(_frame + 1001) = (uint8_t)cnt;
    return ext_0827aa78(ptr, (uint32_t)(uintptr_t)(_frame + 1000),
                        0x0827C7E9u, cnt);
}

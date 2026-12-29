/*
 * app_fn_081E4FC8 -- S865 stock function at 0x081e4fc8.
 *
 * Task IJ4 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: flag bookkeeping
 * dropped as scaffolding; behaviour transcribed block by
 * block. The frame is retained: the word at frame + 996
 * is set to 4 and its address is passed to the second
 * callee. The bit-report calls reload the status byte
 * each time, as the render does. The return value is the
 * second callee's result, saved across the report calls.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ4 / adjudication-ij4.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081e63e0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_081e4fc8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + 1024; _p++) *_p = 0;
    *(uint32_t *)(_frame + 992) = a0;
    *(uint32_t *)(_frame + 996) = a1;
    *(uint32_t *)(_frame + 1000) = a2;
    uint32_t base = 0x04024404u;
    uint32_t logf = 0x08339318u;
    uint32_t names = 0x0601A37Eu;
    *(volatile uint32_t *)(_frame + 996) = 0x00000004u;
    uint32_t w = *(volatile uint32_t *)(uintptr_t)base;
    ext_08309260(logf, names, 0x00000001u, w);
    uint32_t v = ext_081e63e0(0x0000F080u, base,
                              (uint32_t)(uintptr_t)(_frame + 992) + 0x00000004u,
                              w);
    ext_08309260(logf, names + 0x0000002Cu, 0x00000001u,
                 *(volatile uint8_t *)(uintptr_t)base & 0x00000001u);
    ext_08309260(logf, names + 0x00000059u, 0x00000001u,
                 (*(volatile uint8_t *)(uintptr_t)base >> 1) & 0x00000001u);
    ext_08309260(logf, names + 0x0000008Du, 0x00000001u,
                 (*(volatile uint8_t *)(uintptr_t)base >> 2) & 0x00000001u);
    ext_08309260(logf, names + 0x000000C3u, 0x00000001u,
                 (*(volatile uint8_t *)(uintptr_t)base >> 3) & 0x00000001u);
    ext_08309260(logf, names + 0x000000F2u, 0x00000001u,
                 (*(volatile uint8_t *)(uintptr_t)base >> 4) & 0x00000001u);
    ext_08309260(logf, names + 0x00000124u, 0x00000001u,
                 (*(volatile uint8_t *)(uintptr_t)base >> 5) & 0x00000001u);
    ext_08309260(logf, names + 0x00000151u, 0x00000001u,
                 (*(volatile uint8_t *)(uintptr_t)base >> 6) & 0x00000001u);
    ext_08309260(logf, names + 0x0000017Cu, 0x00000001u,
                 *(volatile uint8_t *)((uint8_t *)(uintptr_t)base + 1)
                 & 0x00000001u);
    ext_08309260(logf, names + 0x000001ADu, 0x00000001u,
                 *(volatile uint32_t *)(uintptr_t)base);
    return v;
}

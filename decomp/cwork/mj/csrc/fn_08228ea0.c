/*
 * app_fn_08228EA0 -- S865 stock function at 0x08228ea0.
 *
 * Task IJ4 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: flag bookkeeping
 * dropped as scaffolding; behaviour transcribed block by
 * block. The frame is retained on the main path: the
 * record at frame + 792 is built in place and its
 * address is passed to the first callee. Both non-main
 * entries reach the shared tail directly. The return
 * value is 0 on every path, as the render leaves it.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ4 / adjudication-ij4.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0822644c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082665c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082fd5d0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_08228ea0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a0; (void)a3;
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + 1024; _p++) *_p = 0;
    uint32_t mode = *(volatile uint8_t *)((uint8_t *)(uintptr_t)0x142352CCu + 1);
    if (mode > 1u) {
        if (mode == 2u)
            ext_082fd5d0(0u, a1, a2, mode - 0x00000001u);
    } else {
        uint32_t rec = (uint32_t)(uintptr_t)(_frame + 792) + 0x00000010u;
        ext_082665c0(rec, 0u, 0x000000C0u, mode);
        uint32_t b = *(volatile uint8_t *)(uintptr_t)0x142352C0u;
        *(volatile uint8_t *)(_frame + 892) = (uint8_t)b;
        ext_08309260(0x08338908u, 0x0608EEE0u, 0x00000001u, b);
        *(volatile uint32_t *)(_frame + 796) = 0u;
        *(volatile uint32_t *)(_frame + 800) = 0u;
        *(volatile uint32_t *)(_frame + 792) = rec;
        ext_0822644c(0x00000001u, 0u, 0u, 0x00000015u);
        *(volatile uint8_t *)(uintptr_t)0x142352C0u = (uint8_t)0u;
    }
    *(volatile uint8_t *)(uintptr_t)0x142352C1u = (uint8_t)0u;
    ext_08309260(0x08338908u, 0x0608EF1Fu, 0x00000001u,
                 *(volatile uint8_t *)((uint8_t *)(uintptr_t)0x142352CCu + 1));
    return 0;
}

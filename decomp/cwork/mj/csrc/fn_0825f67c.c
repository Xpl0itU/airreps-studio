/*
 * app_fn_0825F67C -- S865 stock function at 0x0825f67c.
 *
 * Task IJ3 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block.
 * The frame array is retained: the record built at
 * _frame + 920 is passed to callees by pointer and its
 * fields are stored in the render's order. The copy loop
 * moves two 8-byte chunks from 0x08317FCA to _frame + 968,
 * and the loop-exit source pointer is the third call's
 * fourth argument, as the render passes it.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ3 / adjudication-ij3.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc5bc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082665c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309de0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_0825f67c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a0; (void)a1; (void)a2; (void)a3;
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + 1024; _p++) *_p = 0;
    *(volatile uint32_t *)(_frame + 944) = 0u;
    *(volatile uint32_t *)(_frame + 948) = 0u;
    *(volatile uint32_t *)(_frame + 952) = 0u;
    *(volatile uint32_t *)(_frame + 956) = 0u;
    uint32_t src = 0x08317FCAu;
    uint32_t dst = (uint32_t)(uintptr_t)(_frame + 968);
    uint32_t dst0 = dst;
    do {
        uint32_t w0 = *(volatile uint32_t *)(uintptr_t)src;
        uint32_t w1 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)src + 4);
        *(volatile uint32_t *)(uintptr_t)dst = w0;
        *(volatile uint32_t *)((uint8_t *)(uintptr_t)dst + 4) = w1;
        dst += 8u;
        src += 8u;
    } while (src != 0x08317FCAu + 0x10u);
    *(volatile uint32_t *)(_frame + 976) = 0u;
    ext_082665c0((uint32_t)(uintptr_t)(_frame + 920) + 0x3Cu, 0u, 0x1Cu,
                 src);
    const uint32_t G = 0x14208183u;
    *(volatile uint8_t *)(_frame + 945) =
        *(volatile uint8_t *)((uint8_t *)(uintptr_t)G + 16);
    *(volatile uint8_t *)(_frame + 946) =
        *(volatile uint8_t *)((uint8_t *)(uintptr_t)G + 17);
    *(volatile uint8_t *)(_frame + 947) =
        *(volatile uint8_t *)((uint8_t *)(uintptr_t)G + 18);
    *(volatile uint32_t *)(_frame + 936) = dst0;
    *(volatile uint32_t *)(_frame + 928) =
        (uint32_t)(uintptr_t)(_frame + 920) + 0x18u;
    *(volatile uint32_t *)(_frame + 932) = 0x10u;
    uint32_t f38 = (uint32_t)(uintptr_t)(_frame + 920) + 0x38u;
    *(volatile uint32_t *)(_frame + 924) = 0x20u;
    *(volatile uint32_t *)(_frame + 940) = 0x10u;
    *(volatile uint32_t *)(_frame + 920) = f38;
    ext_081fc5bc((uint32_t)(uintptr_t)(_frame + 920),
                 (uint32_t)(uintptr_t)(_frame + 920) + 8u,
                 (uint32_t)(uintptr_t)(_frame + 920) + 0x10u, 0x20u);
    return ext_08309de0(G + 0xFu, f38, 0x10u, 0x20u);
}

/*
 * app_fn_082CAC18 -- S865 stock function at 0x082cac18.
 *
 * Task IJ4 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: flag bookkeeping
 * dropped as scaffolding; behaviour transcribed block by
 * block. The frame is retained for the one saved byte at
 * frame + 996 on the state-1 path, which is stored and
 * reloaded exactly as the render does. This is a
 * single-pass state handler (no loop back), unlike its
 * sibling state machines.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ4 / adjudication-ij4.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08267dd4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082cab84(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082cf614(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082cf654(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d261e(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d2d38(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d2e18(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309150(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082cac18(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a1;
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + 1024; _p++) *_p = 0;
    *(uint32_t *)(_frame + 992) = a0;
    *(uint32_t *)(_frame + 996) = a1;
    *(uint32_t *)(_frame + 1000) = a2;
    uint32_t glob = *(volatile uint32_t *)(uintptr_t)0x14242DCCu;
    uint32_t cnt = *(volatile uint8_t *)((uint8_t *)(uintptr_t)glob + 4);
    uint32_t v = ext_082d2d38(cnt, a0, a2, a3);
    if (v == 0)
        return 1;
    uint32_t b = *(volatile uint8_t *)(uintptr_t)a0;
    if (b == 1) {
        uint32_t addr = (*(volatile uint32_t *)((uint8_t *)(uintptr_t)0xB0010000u
                                                + 260) & ~0x00000003u)
            + *(volatile uint32_t *)((uint8_t *)(uintptr_t)glob + 176);
        ext_082cf614(*(volatile uint8_t *)((uint8_t *)(uintptr_t)glob + 4),
                     b, 0x0000000Cu,
                     *(volatile uint32_t *)((uint8_t *)(uintptr_t)a0 + 12));
        uint32_t saved = *(volatile uint8_t *)((uint8_t *)(uintptr_t)a0 + 1);
        *(volatile uint32_t *)(_frame + 996) = saved;
        uint32_t node = ext_082d2e18(a0, saved, 0x0000000Cu,
                     *(volatile uint32_t *)((uint8_t *)(uintptr_t)a0 + 12));
        ext_082cab84(glob, *(volatile uint32_t *)(_frame + 996), node,
                     *(volatile uint32_t *)((uint8_t *)(uintptr_t)a0 + 12));
        uint32_t calc = addr & ~0xF0000000u;
        calc &= ~0x00000001u;
        calc += *(volatile uint16_t *)((uint8_t *)(uintptr_t)glob + 124) << 1;
        calc &= ~0xF0000000u;
        *(volatile uint32_t *)((uint8_t *)(uintptr_t)glob + 140) = calc;
        *(volatile uint8_t *)(uintptr_t)a0 = (uint8_t)0x00000002u;
        return 0;
    }
    if (b == 2) {
        uint32_t u = ext_082d261e(
            *(volatile uint32_t *)(uintptr_t)0x14242DCCu + 0x00000334u,
            *(volatile uint8_t *)((uint8_t *)(uintptr_t)a0 + 1) | 0x000000FEu,
            0x00000011u, 0x00000004u);
        if (u == 0)
            return 1;
        *(volatile uint8_t *)((uint8_t *)(uintptr_t)0x142422A4u + 122) =
            (uint8_t)0u;
        ext_08309150(u,
            *(volatile uint8_t *)((uint8_t *)(uintptr_t)a0 + 1) | 0x000000FEu,
            0u, 0x142422A4u);
        return b;
    }
    if (b == 0) {
        uint32_t u = ext_082cf654(0x0000000Cu, a0, a2, a3);
        *(volatile uint16_t *)((uint8_t *)(uintptr_t)a0 + 8) = (uint16_t)u;
        *(volatile uint8_t *)(uintptr_t)a0 = (uint8_t)0x00000001u;
        return 1;
    }
    ext_08267dd4(0x0832E881u, 0x083304F9u, 0x00000313u, a3);
    return 0;
}

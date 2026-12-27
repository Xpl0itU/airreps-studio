/*
 * app_fn_082CE82C -- S865 stock function at 0x082CE82C.
 *
 * Task IJ (2026-12-27) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block. The render dispatches on the
 * byte at a0 (0, 1, 2, or other) after a common prologue;
 * the global pointer at 0x14242DCC is reloaded at each use,
 * as written. Proof is the fw-opt adjudication of this
 * source (see RESULTS-IJ / adjudication-ij.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fd344(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08267dd4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082ce220(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082ce404(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082cf614(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082cf654(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d2676(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d2d38(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d2e18(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309150(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082ce82c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a1; (void)a2; (void)a3;
    uint32_t b = *(volatile uint8_t *)(uintptr_t)a0;
    ext_081fd344(0u, 0x060CA413u, 1u, b);
    uint32_t g = *(volatile uint32_t *)(uintptr_t)0x14242DCCu;
    uint32_t b4 = *(volatile uint8_t *)((uint8_t *)(uintptr_t)g + 4);
    uint32_t v = ext_082d2d38(b4, a0, 1u, g);
    if (v == 0)
        return 1u;
    uint32_t bb = *(volatile uint8_t *)(uintptr_t)a0;
    if (bb == 1u) {
        uint32_t gg = *(volatile uint32_t *)(uintptr_t)0x14242DCCu;
        uint32_t v3 = ext_082d2676(gg + 0x334u, 0x75u, 0u, bb);
        if (v3 == 0)
            return 0u;
        uint32_t h = *(volatile uint16_t *)(uintptr_t)v3;
        uint32_t gg2 = *(volatile uint32_t *)(uintptr_t)0x14242DCCu;
        uint32_t bb2 = *(volatile uint8_t *)((uint8_t *)(uintptr_t)(v3 + h) + 5);
        *(volatile uint8_t *)((uint8_t *)(uintptr_t)gg2 + 641) = (uint8_t)bb2;
        *(volatile uint8_t *)((uint8_t *)(uintptr_t)gg2 + 640) = (uint8_t)bb;
        ext_08309150(v3, h, gg2, bb2);
        uint32_t b251 = *(volatile uint8_t *)(uintptr_t)(0x14242DCCu + 251u);
        uint32_t gg3 = *(volatile uint32_t *)(uintptr_t)0x14242DCCu;
        ext_082ce220(gg3, b251, gg2, bb2);
        uint32_t gg4 = *(volatile uint32_t *)(uintptr_t)0x14242DCCu;
        uint32_t w12 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)a0 + 12);
        uint32_t b4b = *(volatile uint8_t *)((uint8_t *)(uintptr_t)gg4 + 4);
        ext_082cf614(b4b, bb, 6u, w12);
        uint32_t b1v = *(volatile uint8_t *)((uint8_t *)(uintptr_t)a0 + 1);
        uint32_t gg5 = *(volatile uint32_t *)(uintptr_t)0x14242DCCu;
        uint32_t v5 = ext_082d2e18(a0, b1v, 6u, w12);
        uint32_t b642 = *(volatile uint8_t *)((uint8_t *)(uintptr_t)gg5 + 642);
        ext_082ce404(b642, b1v, v5, w12);
        *(volatile uint8_t *)(uintptr_t)a0 = 2u;
        return 0u;
    }
    if (bb == 2u) {
        uint32_t gg = *(volatile uint32_t *)(uintptr_t)0x14242DCCu;
        uint32_t v3 = ext_082d2676(gg + 0x334u, 0x75u, 1u, 4u);
        if (v3 == 0)
            return 0u;
        ext_08309150(v3, 0x75u, 1u, 4u);
        return bb;
    }
    if (bb == 0u) {
        uint32_t v2 = ext_082cf654(6u, a0, 1u, g);
        *(volatile uint16_t *)((uint8_t *)(uintptr_t)a0 + 8) = (uint16_t)v2;
        *(volatile uint8_t *)(uintptr_t)a0 = 1u;
        return 1u;
    }
    ext_08267dd4(0x0832E881u, 0x08330604u, 0x384u, g);
    return 0u;
}

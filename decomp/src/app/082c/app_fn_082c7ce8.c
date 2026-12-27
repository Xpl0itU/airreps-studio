/*
 * app_fn_082C7CE8 -- S865 stock function at 0x082C7CE8.
 *
 * Task IJ (2026-12-27) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block. In the byte == 1 arm the
 * render passes a pointer into its frame at offset 1004
 * whose first two bytes it has just written over the saved
 * a1 word; the local array below reproduces those bytes
 * (offsets from the array base, the render's frame + 1000).
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ / adjudication-ij.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fd344(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08267dd4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082bb5fc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082cf614(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082cf654(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d287c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d2d38(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d2e18(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309150(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082c7ce8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a3;
    uint32_t g = *(volatile uint32_t *)(uintptr_t)0x14242DCCu;
    uint32_t b4 = *(volatile uint8_t *)((uint8_t *)(uintptr_t)g + 4);
    uint32_t v = ext_082d2d38(b4, a0, a2, g);
    if (v == 0)
        return 1u;
    uint32_t b0 = *(volatile uint8_t *)(uintptr_t)a0;
    ext_081fd344(0u, 0x060C8B28u, 1u, b0);
    b0 = *(volatile uint8_t *)(uintptr_t)a0;
    if (b0 == 0) {
        uint32_t v2 = ext_082cf654(2u, 0x060C8B28u, 1u, b0);
        *(volatile uint16_t *)((uint8_t *)(uintptr_t)a0 + 8) = (uint16_t)v2;
        *(volatile uint8_t *)(uintptr_t)a0 = 1u;
        return 1u;
    }
    if (b0 != 1u) {
        ext_08267dd4(0x0832E881u, 0x0832FF87u, 0x217Du, b0);
        return 0u;
    }
    uint32_t b1 = *(volatile uint8_t *)((uint8_t *)(uintptr_t)a0 + 1);
    uint32_t gg = *(volatile uint32_t *)(uintptr_t)0x14242DCCu;
    uint32_t s4 = ext_082d287c(gg + 0x334u, b1 | 0x1Eu, 1u, b0);
    if (s4 == 0)
        return 0u;
    uint32_t h = *(volatile uint16_t *)(uintptr_t)s4;
    uint32_t gg2 = *(volatile uint32_t *)(uintptr_t)0x14242DCCu;
    uint32_t bb = *(volatile uint8_t *)((uint8_t *)(uintptr_t)(h + s4) + 1);
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)gg2 + 471) = (uint8_t)bb;
    ext_082cf614(*(volatile uint8_t *)((uint8_t *)(uintptr_t)gg2 + 4), 0u, 2u,
                 *(volatile uint32_t *)((uint8_t *)(uintptr_t)a0 + 12));
    uint8_t abuf[8];
    for (volatile uint8_t *zp = abuf; zp < abuf + 8; zp++) *zp = 0;
    *(uint32_t *)(abuf + 0) = a0;
    *(uint32_t *)(abuf + 4) = a1;
    abuf[4] = (uint8_t)b1;
    abuf[5] = 0xFu;
    uint32_t abufaddr = (uint32_t)(uintptr_t)abuf;
    uint32_t v5 = ext_082d2e18(a0, 0u, 2u, 0xFu);
    ext_082bb5fc(abufaddr + 4u, v5, 2u, 0xFu);
    ext_08309150(s4, v5, 2u, 0xFu);
    return 2u;
}

/*
 * app_fn_08245AA4 -- S865 stock function at 0x08245aa4.
 *
 * Task IJ3 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block. The render's ITETE arms are
 * the (x, y) pair select: (0x40, 9) when the byte at
 * 0x1423A680 + 8 is zero or the word at 0x1423A680 is not
 * 0xA, else (0x50, 6). Returns 0.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ3 / adjudication-ij3.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0824554c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08245604(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082458c8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_08245aa4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a0; (void)a1; (void)a2; (void)a3;
    const uint32_t H = 0x1423A680u;
    const uint32_t G = 0x1423A6B0u;
    uint32_t x = 0x40u, y = 9u;
    uint32_t b8 = *(volatile uint8_t *)((uint8_t *)(uintptr_t)H + 8);
    if (b8 != 0) {
        uint32_t w = *(volatile uint32_t *)(uintptr_t)H;
        if (w == 0xAu) {
            x = 0x50u;
            y = 6u;
        }
    }
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)G + 162) = (uint8_t)x;
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)G + 163) = (uint8_t)y;
    *(volatile uint16_t *)((uint8_t *)(uintptr_t)G + 158) = 1u;
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)G + 160) = 1u;
    ext_08245604(G, 2u, 0u, 1u);
    *(volatile uint16_t *)((uint8_t *)(uintptr_t)G + 950) = 0x102u;
    *(volatile uint16_t *)((uint8_t *)(uintptr_t)G + 954) = 0xD3Fu;
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)G + 952) = 1u;
    ext_082458c8(G, 2u, 0u, 0xD3Fu);
    *(volatile uint16_t *)((uint8_t *)(uintptr_t)G + 10) = 0x101u;
    *(volatile uint16_t *)((uint8_t *)(uintptr_t)G + 12) = 0x101u;
    uint32_t b20 = *(volatile uint8_t *)((uint8_t *)(uintptr_t)H + 20);
    ext_0824554c(G, b20, 0u, 0x101u);
    return 0;
}

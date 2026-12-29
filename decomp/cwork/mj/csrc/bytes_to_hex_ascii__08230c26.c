/*
 * bytes_to_hex_ascii__08230c26 -- S865 stock function at 0x08230c26.
 *
 * Task IJ3 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block. The two ITE pairs are the
 * hex-digit offsets: the low nibble tests itself against
 * 9, the high nibble's arm tests the whole byte against
 * 0x9F, exactly as rendered. Returns a0.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ3 / adjudication-ij3.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t bytes_to_hex_ascii__08230c26(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a2; (void)a3;
    uint32_t dst = a0 + (a1 << 1);
    uint32_t src = a1 + a0;
    while (src != a0) {
        src -= 1u;
        uint32_t b = *(volatile uint8_t *)(uintptr_t)src;
        uint32_t lo = b & 0xFu;
        uint32_t loch = lo + ((lo <= 9u) ? 0x30u : 0x37u);
        uint32_t hi = b >> 4;
        uint32_t hich = hi + ((b <= 0x9Fu) ? 0x30u : 0x37u);
        *(volatile uint8_t *)((uint8_t *)(uintptr_t)dst - 1) =
            (uint8_t)loch;
        *(volatile uint8_t *)((uint8_t *)(uintptr_t)dst - 2) =
            (uint8_t)hich;
        dst -= 2u;
    }
    return a0;
}

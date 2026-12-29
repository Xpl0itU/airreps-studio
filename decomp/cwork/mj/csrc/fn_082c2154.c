/*
 * app_fn_082C2154 -- S865 stock function at 0x082C2154.
 *
 * Task IJ (2026-12-27) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block. The render switches on the
 * byte at a0 (values 0..3; a larger byte takes the early
 * path at the end of the render). In case 1 the render
 * round-trips the call result's low half through a frame
 * slot and reads its low byte back; that is the (v & 0xFF)
 * below, and the branch on (v & 0xFF00) replaces the byte
 * with 0. In case 2 the render's clz/shift pair on a byte
 * value feeds only a frame slot nothing reloads, so it is
 * not reproduced. Proof is the
 * fw-opt adjudication of this source (see RESULTS-IJ /
 * adjudication-ij.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fd344(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08267dd4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082bba9c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082cc2b8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d31c8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d32dc(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082c2154(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a1; (void)a2; (void)a3;
    uint32_t g = *(volatile uint32_t *)(uintptr_t)0x14242DCCu;
    uint32_t b = *(volatile uint8_t *)(uintptr_t)a0;
    uint32_t r8v = *(volatile uint32_t *)((uint8_t *)(uintptr_t)g + 684);
    ext_081fd344(0u, 0x060599B8u, 1u, b);
    b = *(volatile uint8_t *)(uintptr_t)a0;
    if (b > 3u) {
        ext_08267dd4(0x0832E881u, 0x0832FF4Eu, 0x0AA8u, b);
        return 1u;
    }
    switch (b) {
    case 0:
        ext_082d32dc(g + 0x2E8u, a0, 10u, b);
        *(volatile uint8_t *)(uintptr_t)a0 = 1u;
        return 1u;
    case 1: {
        uint32_t v = ext_082bba9c(g + 6u, g + 0xBAu, 1u, b);
        uint32_t b2 = (v & 0xFF00u) == 0 ? (v & 0xFFu) : 0u;
        if (b2 > 3u)
            ext_08267dd4(0x0832E881u, 0x0832FF4Eu, 0x0A83u, b2);
        else
            *(volatile uint8_t *)((uint8_t *)(uintptr_t)r8v + 53)
                = (uint8_t)b2;
        *(volatile uint8_t *)(uintptr_t)a0 = 2u;
        return 2u;
    }
    case 2: {
        uint32_t w = *(volatile uint32_t *)(uintptr_t)0x14242DCCu;
        uint32_t b5 = *(volatile uint8_t *)((uint8_t *)(uintptr_t)w + 5);
        (void)b5;
        ext_082d31c8(g + 0x2E8u, a0, 1u, 0x3Cu);
        *(volatile uint8_t *)(uintptr_t)a0 = 3u;
        return 1u;
    }
    default: { /* case 3 */
        uint32_t w = *(volatile uint32_t *)(uintptr_t)0x14242DCCu;
        uint32_t b5 = *(volatile uint8_t *)((uint8_t *)(uintptr_t)w + 5);
        if (b5 == 0)
            ext_082cc2b8(w + 0x324u, 2u, 10u, b);
        return 0u;
    }
    }
}

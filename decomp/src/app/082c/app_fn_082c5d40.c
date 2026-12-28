/*
 * app_fn_082C5D40 -- S865 stock function at 0x082c5d40.
 *
 * Task IJ3 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block. The render's switch on the
 * state byte is transcribed as a switch; its frame stores
 * in cases 2 and 4 hold a clz-derived value that nothing
 * reads back, so only the byte load feeding it is kept.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ3 / adjudication-ij3.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08267dd4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d3114(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d31c8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d32dc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082c5d40(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a1; (void)a2; (void)a3;
    uint32_t W = *(volatile uint32_t *)(uintptr_t)0x14242DCCu;
    uint32_t st = *(volatile uint8_t *)(uintptr_t)a0;
    uint32_t base = W + 0x2E8u;
    switch (st) {
    case 0:
        *(volatile uint8_t *)((uint8_t *)(uintptr_t)W + 206) = 0u;
        *(volatile uint8_t *)((uint8_t *)(uintptr_t)W + 208) = 2u;
        ext_082d32dc(base, a0, 3u, W);
        *(volatile uint8_t *)(uintptr_t)a0 = 2u;
        return 1;
    case 2:
        (void)*(volatile uint8_t *)((uint8_t *)(uintptr_t)W + 5);
        ext_082d31c8(base, a0, 1u, 0x2Cu);
        *(volatile uint8_t *)(uintptr_t)a0 = 3u;
        return 1;
    case 3: {
        uint32_t b206 = *(volatile uint8_t *)((uint8_t *)(uintptr_t)W + 206);
        if (b206 != 0) {
            *(volatile uint8_t *)((uint8_t *)(uintptr_t)W + 208) = 0u;
            return 0;
        }
        ext_082d3114(a0, 9u, 0u, 2u);
        *(volatile uint8_t *)(uintptr_t)a0 = 4u;
        return 3;
    }
    case 4:
        (void)*(volatile uint8_t *)((uint8_t *)(uintptr_t)W + 5);
        ext_082d31c8(base, a0, 1u, 0x2Du);
        *(volatile uint8_t *)(uintptr_t)a0 = 5u;
        return 1;
    case 5:
        return 0;
    default:
        ext_08267dd4(0x0832E881u, 0x0832FF87u, 0x15B2u, W);
        return 1;
    }
}

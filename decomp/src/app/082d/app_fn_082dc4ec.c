/*
 * app_fn_082DC4EC -- S865 stock function at 0x082dc4ec.
 *
 * Task IJ4 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: flag bookkeeping
 * dropped as scaffolding; behaviour transcribed block by
 * block. The render's frame stores in the second section
 * are dead (never read back, no address escapes), so no
 * frame is retained. The three sections are gated by the
 * three flag bytes; the return value is the last log
 * callee result that ran, or the first argument when
 * none did, as the render leaves it.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ4 / adjudication-ij4.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fd344(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082dc4ec(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a2; (void)a3;
    uint32_t ret = a0;
    uint32_t b228 = *(volatile uint8_t *)((uint8_t *)(uintptr_t)a0 + 228);
    if (b228 == 0) {
        *(volatile uint8_t *)((uint8_t *)(uintptr_t)a1 + 44) = (uint8_t)b228;
    } else {
        ret = ext_081fd344(0x00000001u, 0x060CE980u, 0u, b228);
        uint32_t p = *(volatile uint32_t *)((uint8_t *)(uintptr_t)a0 + 232);
        uint32_t q = p + *(volatile uint16_t *)(uintptr_t)p;
        *(volatile uint8_t *)((uint8_t *)(uintptr_t)a1 + 44) = (uint8_t)1u;
        *(volatile uint8_t *)((uint8_t *)(uintptr_t)a1 + 45) =
            *(volatile uint8_t *)((uint8_t *)(uintptr_t)a0 + 229);
        *(volatile uint8_t *)((uint8_t *)(uintptr_t)a1 + 46) =
            *(volatile uint8_t *)((uint8_t *)(uintptr_t)q + 5);
        *(volatile uint16_t *)((uint8_t *)(uintptr_t)a1 + 48) =
            *(volatile uint16_t *)((uint8_t *)(uintptr_t)q + 6);
        *(volatile uint16_t *)((uint8_t *)(uintptr_t)a1 + 50) =
            *(volatile uint16_t *)((uint8_t *)(uintptr_t)q + 8);
        *(volatile uint16_t *)((uint8_t *)(uintptr_t)a1 + 52) =
            *(volatile uint16_t *)((uint8_t *)(uintptr_t)q + 10);
        *(volatile uint16_t *)((uint8_t *)(uintptr_t)a1 + 54) =
            *(volatile uint16_t *)((uint8_t *)(uintptr_t)q + 12);
        *(volatile uint16_t *)((uint8_t *)(uintptr_t)a1 + 56) =
            *(volatile uint16_t *)((uint8_t *)(uintptr_t)q + 14);
    }
    uint32_t b236 = *(volatile uint8_t *)((uint8_t *)(uintptr_t)a0 + 236);
    if (b236 == 0) {
        *(volatile uint8_t *)((uint8_t *)(uintptr_t)a1 + 58) = (uint8_t)b236;
    } else {
        uint32_t p = *(volatile uint32_t *)((uint8_t *)(uintptr_t)a0 + 240);
        uint32_t q = p + *(volatile uint16_t *)(uintptr_t)p;
        *(volatile uint8_t *)((uint8_t *)(uintptr_t)a1 + 58) = (uint8_t)1u;
        *(volatile uint8_t *)((uint8_t *)(uintptr_t)a1 + 59) =
            *(volatile uint8_t *)((uint8_t *)(uintptr_t)q + 1);
        *(volatile uint8_t *)((uint8_t *)(uintptr_t)a1 + 60) =
            *(volatile uint8_t *)((uint8_t *)(uintptr_t)q + 2);
        *(volatile uint8_t *)((uint8_t *)(uintptr_t)a1 + 61) =
            *(volatile uint8_t *)((uint8_t *)(uintptr_t)q + 3);
        *(volatile uint8_t *)((uint8_t *)(uintptr_t)a1 + 62) =
            *(volatile uint8_t *)((uint8_t *)(uintptr_t)q + 4);
        *(volatile uint8_t *)((uint8_t *)(uintptr_t)a1 + 63) =
            *(volatile uint8_t *)((uint8_t *)(uintptr_t)q + 5);
        *(volatile uint16_t *)((uint8_t *)(uintptr_t)a1 + 64) =
            *(volatile uint16_t *)((uint8_t *)(uintptr_t)q + 6);
        ret = ext_081fd344(0x00000001u, 0x060CE9C0u, 0x00000006u,
                           *(volatile uint8_t *)((uint8_t *)(uintptr_t)q + 1));
    }
    uint32_t b221 = *(volatile uint8_t *)((uint8_t *)(uintptr_t)a0 + 221);
    if (b221 == 0) {
        *(volatile uint8_t *)((uint8_t *)(uintptr_t)a1 + 42) = (uint8_t)b221;
        return ret;
    }
    ret = ext_081fd344(0x00000001u, 0x060CEA10u, 0u, b221);
    uint32_t p = *(volatile uint32_t *)((uint8_t *)(uintptr_t)a0 + 224);
    uint32_t q = p + *(volatile uint16_t *)(uintptr_t)p;
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)a1 + 42) = (uint8_t)1u;
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)a1 + 43) =
        *(volatile uint8_t *)((uint8_t *)(uintptr_t)a0 + 222);
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)a1 + 38) =
        *(volatile uint8_t *)((uint8_t *)(uintptr_t)q + 2);
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)a1 + 39) =
        *(volatile uint8_t *)((uint8_t *)(uintptr_t)q + 3);
    *(volatile uint16_t *)((uint8_t *)(uintptr_t)a1 + 40) =
        *(volatile uint16_t *)((uint8_t *)(uintptr_t)q + 4);
    return ret;
}

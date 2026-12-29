/*
 * app_fn_082045E0 -- S865 stock function at 0x082045e0.
 *
 * Task IJ4 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: flag bookkeeping
 * dropped as scaffolding; behaviour transcribed block by
 * block. The render's frame spill slots are dead, so no
 * frame is retained. The scan writes the argument byte
 * into the first 0xFF slot and returns 0; exhausting the
 * eight slots logs twice more and returns 0x03FFFFF1.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ4 / adjudication-ij4.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08204110(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082045e0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a1; (void)a2; (void)a3;
    ext_08309260(0x08338C6Cu, 0x06064167u, 0x00000001u, a0);
    ext_08204110(a0, 0x06064167u, 0x00000001u, a0);
    ext_08309260(0x08338C6Cu, 0x060641C1u, 0x00000001u, a0 & 0xFFu);
    uint32_t p = 0x1423250Cu;
    for (uint32_t i = 0;; i++) {
        if (i == 8) {
            ext_08309260(0x08338C6Cu, 0x06064218u, 0u, i);
            ext_08309260(0x08338C6Cu, 0x0606427Au, 0x00000001u, a0);
            return 0x03FFFFF1u;
        }
        uint32_t c = *(volatile uint8_t *)(uintptr_t)p;
        p++;
        if (c == 0x000000FFu) {
            *(volatile uint8_t *)((uint8_t *)(uintptr_t)0x1423250Cu + i) =
                (uint8_t)a0;
            return 0;
        }
    }
}

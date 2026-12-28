/*
 * table_index_of_word__0823d668 -- S865 stock function at 0x0823d668.
 *
 * Task IJ3 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block. The render's frame stores on
 * the found path are dead saves (no frame pointer
 * escapes), so the frame is dropped. The table stride is
 * the render's 0x2C multiplier.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ3 / adjudication-ij3.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08267e20(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t table_index_of_word__0823d668(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a0; (void)a2; (void)a3;
    for (uint32_t i = 0;; i++) {
        if (i == 6u)
            break;
        uint32_t w = *(volatile uint32_t *)(
            (uint8_t *)(uintptr_t)0x14207690u + 0x2Cu * i);
        if (w == a1)
            return i & 0xFFu;
    }
    ext_08309260(0x0833928Cu, 0x0609E8B0u, 3u, a1);
    ext_08267e20(0x0609E8FCu + 0x4Au, 0x0609E8FCu, 0x134u, a1);
    return 0xFFu;
}

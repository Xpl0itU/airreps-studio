/*
 * state_byte_transition__082cacec -- S865 stock function at 0x082cacec.
 *
 * Task IJ3 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block. The render's one frame store
 * is a dead save (no frame pointer escapes), so the frame
 * is dropped. The b == 1 path's callee result is discarded
 * and the function returns 1, as rendered.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ3 / adjudication-ij3.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08267dd4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d31c8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d32dc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t state_byte_transition__082cacec(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a1; (void)a2; (void)a3;
    uint32_t b = *(volatile uint8_t *)(uintptr_t)a0;
    uint32_t tbl = *(volatile uint32_t *)(uintptr_t)0x14242DCCu + 0x2E8u;
    if (b == 1) {
        ext_082d31c8(tbl, a0, 0u, 0x1Eu);
        *(volatile uint8_t *)(uintptr_t)a0 = 2u;
        return 1;
    }
    if (b == 2)
        return 0;
    if (b == 0) {
        ext_082d32dc(tbl, a0, 0xAu, 0x14242DCCu);
        *(volatile uint8_t *)(uintptr_t)a0 = 1u;
        return 1;
    }
    ext_08267dd4(0x0832E881u, 0x083304F9u, 0x33Cu, 0x14242DCCu);
    return 1;
}

/*
 * state_byte_transition__082b8a94 -- S865 stock function at 0x082b8a94.
 *
 * Task IJ4 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: flag bookkeeping
 * dropped as scaffolding; behaviour transcribed block by
 * block. The render's frame record store is dead, so no
 * frame is retained. The return value is 0 only for the
 * state byte 1, and 1 on both other arms.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ4 / adjudication-ij4.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08267dd4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d31c8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t state_byte_transition__082b8a94(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a1; (void)a2; (void)a3;
    uint32_t b = *(volatile uint8_t *)(uintptr_t)a0;
    if (b == 1)
        return 0;
    if (b != 0) {
        ext_08267dd4(0x0832E881u, 0x0832FDF6u, 0x000000D0u, b);
        return 1;
    }
    uint32_t tbl = *(volatile uint32_t *)(uintptr_t)0x14242404u;
    ext_082d31c8(tbl + 0x0000020Cu, a0, 0x00000003u, 0x00000017u);
    *(volatile uint8_t *)(uintptr_t)a0 = (uint8_t)1u;
    return 1;
}

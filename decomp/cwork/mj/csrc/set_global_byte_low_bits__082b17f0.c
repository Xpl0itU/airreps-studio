/*
 * set_global_byte_low_bits__082b17f0 -- S865 stock function at 0x082b17f0.
 *
 * Task IJ4 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: flag bookkeeping and
 * the ITE arms transcribed as the explicit zero/nonzero
 * cases. The render's frame spill slots are dead, so no
 * frame is retained. The return value is the masked byte,
 * as the render leaves it in the return register after
 * the store.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ4 / adjudication-ij4.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fd344(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t set_global_byte_low_bits__082b17f0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a1; (void)a2;
    ext_081fd344(0u, 0x0605B02Cu, 0u, a3);
    uint32_t b = *(volatile uint8_t *)((uint8_t *)(uintptr_t)0x14242404u
                                       + 844);
    uint32_t masked = b & ~0x00000003u;
    uint32_t sel = (a0 != 0) ? 0x00000003u : 0x00000001u;
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)0x14242404u + 844) =
        (uint8_t)(sel | masked);
    return masked;
}

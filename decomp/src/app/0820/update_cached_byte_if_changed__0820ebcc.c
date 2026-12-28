/*
 * update_cached_byte_if_changed__0820ebcc -- S865 stock function at 0x0820ebcc.
 *
 * Task IJ4 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: flag bookkeeping
 * dropped as scaffolding; behaviour transcribed block by
 * block. The render's frame spill slots are dead (their
 * restores are never used), so no frame is retained. The
 * byte compare is a full-word compare against the entry
 * a1, as the render computes it.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ4 / adjudication-ij4.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08267e20(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t update_cached_byte_if_changed__0820ebcc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a2;
    uint32_t res = a0;
    if (a0 == 0)
        res = ext_08267e20(0x060727BFu + 0x0000004Du, 0x060727BFu,
                           0x000000DDu, a3);
    uint32_t b = *(volatile uint8_t *)((uint8_t *)(uintptr_t)a0 + 11);
    if (b != a1) {
        res = ext_08309260(0x08339484u, 0x06072813u, 0x00000001u, a1);
        *(volatile uint8_t *)((uint8_t *)(uintptr_t)a0 + 11) = (uint8_t)a1;
    }
    return res;
}

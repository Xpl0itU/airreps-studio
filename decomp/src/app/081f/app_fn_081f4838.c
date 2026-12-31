/*
 * app_fn_081F4838 -- S865 stock function at 0x081f4838.
 *
 * Task IJ2 (2026-12-27) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ2 / adjudication-ij2.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081ebdfc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082665c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_081f4838(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a0; (void)a1; (void)a2;
    ext_08309260(0x083393DCu, 0x0602491Cu, 0u, a3);
    uint32_t v = *(volatile uint32_t *)(uintptr_t)0x142312B0u;
    if (v == 0) {
        *(volatile uint32_t *)(uintptr_t)0x142312B0u = 0x142312A4u;
        v = 0x142312A4u;
    }
    ext_082665c0(v, 0u, 0xCu, v);
    uint32_t p = *(volatile uint32_t *)(uintptr_t)0x142312B0u;
    *(volatile uint16_t *)((uint8_t *)(uintptr_t)p + 6) = 0xFFFFu;
    *(volatile uint16_t *)((uint8_t *)(uintptr_t)p + 8) = 0xFFFFu;
    *(volatile uint16_t *)((uint8_t *)(uintptr_t)p + 10) = 0xFFFFu;
    /* OC Phase 1 (NX R1 F11): stock tail-branches to the
     * registration function 0x081ebdfc with (0xD, the
     * handler address 0x081F48A9, 0xFFFF, the block
     * pointer); the return value coincides, the store
     * does not. Restore it. */
    return ext_081ebdfc(0x0Du, 0x081F48A9u, 0xFFFFu, p);
}

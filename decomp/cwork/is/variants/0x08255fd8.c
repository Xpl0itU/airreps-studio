/*
 * state_byte_clamp_transition__08255fd8 -- S865 stock function at 0x08255fd8.
 *
 * Task IJ4 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: flag bookkeeping
 * dropped as scaffolding; behaviour transcribed block by
 * block. The render's frame spill slots are dead, so no
 * frame is retained. The three return shapes (log result,
 * third argument, 0) follow the render's exits exactly.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ4 / adjudication-ij4.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08255d18(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08256fe4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t state_byte_clamp_transition__08255fd8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a3;
    uint32_t s = ext_08309260(0x08338F98u, 0x060B1811u, 0x00000001u,
                              *(volatile uint8_t *)(uintptr_t)a1);
    uint32_t b = *(volatile uint8_t *)(uintptr_t)a1;
    if (b == 6)
        return s;
    if (b > 2) {
        *(volatile uint8_t *)(uintptr_t)a1 = (uint8_t)6u;
        ext_08255d18(0x00000003u, 0x060B1811u, 0x00000001u, 0x00000006u);
        return a2;
    }
    ext_08256fe4(a0, 0x060B1811u, 0x00000001u, b);
    ext_08255d18(0x00000001u, 0x060B1811u, 0x00000001u, b);
    return 0;
}

/*
 * app_fn_0835BE7C -- S865 stock function at 0x0835be7c.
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

uint32_t ext_08366578(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_0835be7c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a0; (void)a1; (void)a2; (void)a3;
    const uint32_t b = 0x04025B98u;
    const uint32_t c = 0xB0010000u;
    *(volatile uint8_t *)(uintptr_t)(b + 428u) = 0u;
    *(volatile uint8_t *)(uintptr_t)(b + 469u) = 0u;
    *(volatile uint32_t *)(uintptr_t)(b + 528u)
        = *(volatile uint32_t *)(uintptr_t)(c + 260u);
    uint32_t hw = *(volatile uint16_t *)(uintptr_t)(c + 264u);
    *(volatile uint16_t *)(uintptr_t)(b + 532u) = (uint16_t)hw;
    *(volatile uint8_t *)(uintptr_t)(b + 524u) = 0u;
    /* OC fix (NX R3 F17): stock tail-calls thunk
     * 0x08366578 at 0x0835BEA4 with (b + 0x1AD, 0, 0x28,
     * the halfword from c + 264); its result is the
     * return. */
    return ext_08366578(b + 0x1ADu, 0u, 0x28u, hw);
}

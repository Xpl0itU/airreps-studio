/*
 * app_fn_082A8278 -- S865 stock function at 0x082a8278.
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

uint32_t ext_081fd344(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082989c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309070(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082a8278(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t v = ext_08309070(a0, a1, a2, a3);
    if (v == 0xFFu) return 0u;
    uint32_t b = *(volatile uint8_t *)(uintptr_t)(0x14242404u + 2041u);
    *(volatile uint8_t *)(uintptr_t)(0x14242404u + 2041u) = (uint8_t)(b - 1u);
    ext_081fd344(0u, 0x0605BBA3u, 1u, v);
    ext_082989c0(v, 0x0605BBA3u, 1u, v);
    uint32_t t = *(volatile uint32_t *)(uintptr_t)(0xB0010000u + 752u);
    (void)t;
    return 1u;
}

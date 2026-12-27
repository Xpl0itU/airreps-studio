/*
 * app_fn_082A2608 -- S865 stock function at 0x082A2608.
 *
 * Task IJ (2026-12-27) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block. Proof is the fw-opt
 * adjudication of this source (see RESULTS-IJ /
 * adjudication-ij.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fd344(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082b4a98(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309150(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082a2608(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a2; (void)a3;
    uint32_t base = a0 + *(volatile uint16_t *)(uintptr_t)a0;
    uint32_t b2 = *(volatile uint8_t *)(uintptr_t)(base + 2u);
    *(volatile uint8_t *)(uintptr_t)(a1 + 274u) = (uint8_t)b2;
    uint32_t b3 = *(volatile uint8_t *)(uintptr_t)(base + 3u);
    *(volatile uint8_t *)(uintptr_t)(a1 + 273u) = (uint8_t)b3;
    ext_08309150(a0, a1, b2, b3);
    uint32_t v = ext_082b4a98(a1, 0u, b2, b3);
    ext_081fd344(0u, v == 0 ? 0x060C4FB6u : 0x060C4F64u, 0u, b3);
    return 0u;
}

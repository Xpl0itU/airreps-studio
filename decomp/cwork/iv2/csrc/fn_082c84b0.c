/*
 * app_fn_082C84B0 -- S865 stock function at 0x082c84b0.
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
uint32_t ext_08267dd4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d261e(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309150(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082c84b0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a1; (void)a2; (void)a3;
    uint32_t b = *(volatile uint8_t *)(uintptr_t)a0;
    ext_081fd344(0u, 0x060C8C8Cu, 1u, b);
    uint32_t b2 = *(volatile uint8_t *)(uintptr_t)a0;
    if (b2 != 0) {
        ext_08267dd4(0x0832E881u, 0x0832FF87u, 0x23BFu, b2);
        return 0;
    }
    uint32_t w = *(volatile uint32_t *)(uintptr_t)0x14242DCCu;
    uint32_t arg1 = *(volatile uint8_t *)((uint8_t *)(uintptr_t)a0 + 1)
        | 0xFEu;
    uint32_t t = ext_082d261e(w + 0x334u, arg1, 0x18u, 1u);
    if (t == 0) return 0;
    ext_08309150(t, arg1, 0x18u, 1u);
    return 2;
}

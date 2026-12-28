/*
 * app_fn_0821D744 -- S865 stock function at 0x0821d744.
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

uint32_t ext_082186b0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082186b8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_0821d744(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t v = ext_082186b0(a0, a1, a2, a3);
    uint32_t w = *(volatile uint32_t *)((uint8_t *)(uintptr_t)v + 4);
    uint32_t code;
    if (w == 0) {
        uint32_t t = ext_082186b8(0x0Fu, w, a2, a3);
        if (t == 0) {
            code = 0;
            *(volatile uint8_t *)((uint8_t *)(uintptr_t)v + 12) = 1u;
            ext_08309260(0x08339484u, 0x0608098Fu, 1u, code);
            return code;
        }
    }
    code = (a0 == 0) ? 0u : 0x30u;
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)v + 12) = 1u;
    ext_08309260(0x08339484u, 0x0608098Fu, 1u, code);
    return code;
}

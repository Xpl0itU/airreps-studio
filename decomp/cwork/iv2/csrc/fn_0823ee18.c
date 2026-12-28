/*
 * app_fn_0823EE18 -- S865 stock function at 0x0823ee18.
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

uint32_t ext_081e2f3c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081e479c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08308e80(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0830a0c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_0823ee18(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a0; (void)a1; (void)a3;
    uint8_t fbuf[16];
    for (volatile uint8_t *zp = fbuf; zp < fbuf + 16; zp++) *zp = 0;
    uint32_t base = (uint32_t)(uintptr_t)fbuf;
    ext_0830a0c0(1u, base + 4u, a2, 0u);
    uint32_t last;
    for (;;) {
        uint32_t b = *(volatile uint8_t *)(uintptr_t)(0x14239FCCu + 1u);
        uint32_t v1 = ext_081e2f3c(b, 0x16u, 0u, 0u);
        last = ext_0830a0c0(1u, base + 8u, 0u, 0u);
        if (last != 0) break;
        last = ext_08308e80(*(uint32_t *)(fbuf + 4), *(uint32_t *)(fbuf + 8),
                            base + 12u, 0u);
        if (last != 0) break;
        if (v1 == 0) break;
    }
    return ext_081e479c(0x0609FAD9u, *(uint32_t *)(fbuf + 12), last, 0u);
}

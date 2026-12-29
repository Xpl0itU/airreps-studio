/*
 * app_fn_08202EB8 -- S865 stock function at 0x08202eb8.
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

uint32_t ext_08202d60(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0830a0c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_08202eb8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a0;
    ext_0830a0c0(0u, 0x14232028u, a2, a3);
    uint32_t r0v = ext_08309260(0x08338C50u, 0x0606283Fu, 0u, a3);
    uint32_t idx = a1 & 0xFFu;
    uint32_t val, ptr;
    if (idx <= 4u) {
        ptr = 0x0830FDD3u;
        val = *(volatile uint8_t *)(uintptr_t)(ptr + idx);
    } else {
        ptr = a3;
        val = 0;
    }
    uint32_t v = ext_08202d60(r0v, idx, 0u, ptr);
    if (v == 0) return v;
    if (*(volatile uint32_t *)((uint8_t *)(uintptr_t)v + 20) == 0) return v;
    return val;
}

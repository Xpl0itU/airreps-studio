/*
 * app_fn_081E9FF8 -- S865 stock function at 0x081e9ff8.
 *
 * Task IJ2 (2026-12-27) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block.
 * The render's frame cells at +1000/+1004 only
 * restate the third argument and the stack-passed
 * halfword at _frame + 1024 in a local descriptor
 * nothing reads back; they are dropped as
 * scaffolding.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ2 / adjudication-ij2.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08221b84(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_081e9ff8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a1;
    uint32_t t = ext_08309260(0x083388D0u, 0x0601E01Au, 3u, a0);
    if (a0 != 0) return 0;
    if (a3 == 0) return 1;
    uint32_t v = ext_08221b84(t, 0x0601E01Au, 3u, a0);
    *(volatile uint8_t *)(uintptr_t)0x14230958u = (uint8_t)v;
    ext_08309260(0x083388D0u, 0x0601E076u, 1u, v);
    *(volatile uint8_t *)(uintptr_t)a2
        = *(volatile uint8_t *)(uintptr_t)0x14230958u;
    return 1;
}

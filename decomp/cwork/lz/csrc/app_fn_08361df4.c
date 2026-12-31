/*
 * app_fn_08361DF4 -- S865 stock function at 0x08361df4.
 *
 * Task IJ3 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ3 / adjudication-ij3.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0835ee90(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0836240c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08366848(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_08361df4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a1; (void)a2;
    uint32_t p = ext_0836240c(0xFFu, 0u, 2u, a3);
    if (p == 0)
        /* OC fix (NX R3 F19): the null path tail-calls
         * thunk 0x08366848 at 0x08361E24 with the logger
         * arguments (0x0832E881, 0x0833158E, 0x86B, a3);
         * the logger's result is the return, not its
         * first argument. */
        return ext_08366848(0x0832E881u, 0x0833158Eu, 0x86Bu, a3);
    uint32_t n = *(volatile uint16_t *)(uintptr_t)p;
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)p + n) = 0x18u;
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)(p + n) + 1) = (uint8_t)a0;
    /* OC fix (NX R3 F19): the success path tail-calls
     * 0x0835EE90 (p, 7, length halfword, a3) at
     * 0x08361E14; its result is the return. */
    return ext_0835ee90(p, 7u, n, a3);
}

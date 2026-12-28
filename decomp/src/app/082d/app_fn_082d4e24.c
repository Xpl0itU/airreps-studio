/*
 * app_fn_082D4E24 -- S865 stock function at 0x082d4e24.
 *
 * Task IJ3 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block. The ITE pairs are the
 * unsigned (a1 <= 1) tests; case 3 tests (a1 - 1) <= 1,
 * i.e. a1 <= 2. Out-of-range returns a0 - 1, as rendered.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ3 / adjudication-ij3.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_082d4e24(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a2; (void)a3;
    uint32_t d = a0 - 1u;
    if (d > 3u)
        return d;
    switch (d) {
    case 0:
        return 3;
    case 1:
        return (a1 <= 1u) ? 0xCu : 0xEu;
    case 2:
        return (a1 <= 1u) ? 8u : 0xAu;
    default:
        return (a1 <= 2u) ? 4u : 6u;
    }
}

/*
 * app_fn_082D4E24 -- S865 stock function at 0x082d4e24.
 *
 * Task IJ3 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block. The ITE pairs are the
 * unsigned (a1 <= 1) tests; case 3 tests (a1 - 1) <= 1
 * unsigned, i.e. a1 in {1, 2} (a1 == 0 wraps, so it takes
 * the 6 arm). Out-of-range returns a0 - 1, as rendered.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ3 / adjudication-ij3.json).
 *
 * Task OE fix (NX-2 conviction): the dispatch is a TBB
 * whose table bytes at 0x082d4e2e (0a 0c 11 02) were
 * misread as an executed `lsrs r2, r1, #0x10`; stock never
 * writes r2 on any arm, so the tail passes entry a2, and
 * the a0 == 4 arm is the (a1 - 1) <= 1 test above, not
 * a1 <= 2.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08309900(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082d4e24(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t d = a0 - 1u;
    if (d > 3u)
        return d;
    uint32_t code;
    switch (d) {
    case 0:
        code = 3u;
        break;
    case 1:
        code = (a1 <= 1u) ? 0xCu : 0xEu;
        break;
    case 2:
        code = (a1 <= 1u) ? 8u : 0xAu;
        break;
    default:
        code = (a1 == 1u || a1 == 2u) ? 4u : 6u;
        break;
    }
    return ext_08309900(code, code, a2, a3);
}

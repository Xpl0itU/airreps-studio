/*
 * app_fn_08251F08 -- S865 stock function at 0x08251f08.
 *
 * Task IJ2 (2026-12-27) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block.
 * The render's frame stores at +984..+996 only
 * restate the argument values in a local descriptor
 * that nothing reads back; they are dropped as
 * scaffolding.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ2 / adjudication-ij2.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0824079c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309830(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309de0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309e10(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_08251f08(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    if (a2 != 0 && a3 != 0) {
        uint32_t v = ext_08309830(a3, a1, a2, a3);
        if (v == 0) {
            ext_08309e10(0x08339008u, 0x060AC9D0u, 0u, a3);
            return 0x03FFFFF1u;
        }
        ext_08309de0(v, a2, a3, a3);
    }
    ext_0824079c(0u, 2u, 8u, a0 | (a1 << 16));
    return 0;
}

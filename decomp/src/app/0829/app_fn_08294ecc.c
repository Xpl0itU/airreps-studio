/*
 * app_fn_08294ECC -- S865 stock function at 0x08294ecc.
 *
 * Task IJ3 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block. The multiply is the
 * render's signed halfword multiply 9 * (int16)result + 1.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ3 / adjudication-ij3.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc2e4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08285974(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_08294ecc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a1; (void)a2;
    uint32_t t = ext_08285974(0u, a0, 0x082947F5u, a3);
    uint32_t v = 0;
    if (t != 0)
        v = (uint32_t)((int32_t)(int16_t)9 * (int32_t)(int16_t)(t & 0xFFFFu)
                       + 1);
    ext_081fc2e4(0x0830F7C8u, 0x0602A008u, 1u, v);
    return v;
}

/*
 * app_fn_081F0F5C -- S865 stock function at 0x081f0f5c.
 *
 * Task IJ6 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: behaviour transcribed
 * block by block. The render's frame spill slots are dead,
 * so no frame is retained. A small dispatch on the entry
 * value: above 3 it returns 2, equal to 3 it returns the
 * value itself, below 3 it runs ext_081f0efc with the
 * value minus 3 and returns its result, or a2 when that
 * fails.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ6 / adjudication-ij6.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081f0efc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_081f0f5c(uint32_t arg0, uint32_t arg1, uint32_t arg2, uint32_t arg3)
{
    (void)arg3;
    if (arg0 == 3u)
        return arg0;
    if (arg0 != 1u && arg0 != 2u)
        return 2;
    uint32_t v = ext_081f0efc(arg1, arg1, arg2, arg0 - 3u);
    if (v != 0)
        return v;
    return arg2;
}

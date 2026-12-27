/*
 * app_fn_081D7460 -- S865 stock function at 0x081D7460.
 *
 * Task IJ (2026-12-27) readability rewrite of the shipped
 * gen_band register-machine render: frame stores and flag
 * bookkeeping dropped as scaffolding; the render is a
 * straight-line sequence of four calls with constant
 * arguments, transcribed in order. Only the last call's
 * result is returned. Proof is the fw-opt adjudication of
 * this source (see RESULTS-IJ / adjudication-ij.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081d9428(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081d9bac(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081e0c2c(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081d7460(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a0; (void)a1; (void)a2; (void)a3;
    ext_081d9428(0x2503u, 0u, 0u, 1u);
    ext_081d9428(0x0501u, 0u, 0u, 1u);
    ext_081e0c2c(0x16u, 0u, 0u, 1u);
    return ext_081d9bac(5u, 0u, 0u, 1u);
}

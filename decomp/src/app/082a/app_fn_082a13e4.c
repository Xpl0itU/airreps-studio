/*
 * app_fn_082A13E4 -- S865 stock function at 0x082A13E4.
 *
 * Task IJ (2026-12-27) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block. The render retries
 * ext_082d2fdc with three constants until one returns
 * nonzero; the all-zero fall-through and the zero-byte
 * path converge on the same final call with different
 * fourth arguments (the record pointer, resp. 0), as
 * written. Proof is the fw-opt adjudication of this source
 * (see RESULTS-IJ / adjudication-ij.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082d0ab0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d0d90(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d2fdc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309150(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082a13e4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a3;
    uint32_t p = *(volatile uint16_t *)(uintptr_t)a0 + a0;
    uint32_t b = *(volatile uint8_t *)((uint8_t *)(uintptr_t)p - 3);
    uint32_t v = ext_082d0ab0(b, a1, a2, p);
    uint32_t x1 = v + 0x2B0u;
    uint32_t r = ext_082d2fdc(0x21u, x1, a2, p);
    if (r == 0)
        r = ext_082d2fdc(0x17u, x1, a2, p);
    if (r == 0)
        r = ext_082d2fdc(0x31u, x1, a2, p);
    if (r == 0) {
        ext_08309150(a0, x1, a2, p);
        return 0u;
    }
    uint32_t b46 = *(volatile uint8_t *)((uint8_t *)(uintptr_t)v + 46);
    if (b46 != 0) {
        ext_082d0d90(v, 0u, a0, b46);
        return 0u;
    }
    ext_08309150(a0, x1, a2, b46);
    return 0u;
}

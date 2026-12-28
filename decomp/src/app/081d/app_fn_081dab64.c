/*
 * app_fn_081DAB64 -- S865 stock function at 0x081dab64.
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

uint32_t ext_081da890(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081daa04(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083095a0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083098a0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_081dab64(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t v = ext_081da890(a0, a1, a2, a3) + 0x64u;
    if (v == 0) return v;
    ext_083095a0(0x92u, a1, a2, a3);
    uint32_t t = ext_081daa04(a0, a1, a2, a3);
    ext_083098a0(0x92u, a1, a2, a3);
    *(volatile uint8_t *)(uintptr_t)0x1420A385u = 0u;
    return t;
}

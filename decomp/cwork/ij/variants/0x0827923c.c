/*
 * app_fn_0827923C -- S865 stock function at 0x0827923C.
 *
 * Task IJ (2026-12-27) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block. Proof is the fw-opt
 * adjudication of this source (see RESULTS-IJ /
 * adjudication-ij.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc2e4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082752bc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08281ef2(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0827923c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t v = ext_082752bc(a1, a1, a2, a3);
    if (v == 0)
        return 0x03FFFFF1u;
    uint32_t b = *(volatile uint8_t *)(uintptr_t)(0x142086D0u + 1u);
    ext_081fc2e4(0x0830F803u, 0x060462E7u, 1u, b);
    uint32_t b2 = *(volatile uint8_t *)(uintptr_t)(0x142086D0u + 1u);
    *(volatile uint8_t *)(uintptr_t)a0 = (uint8_t)b2;
    *(volatile uint32_t *)(uintptr_t)(0x142086D0u + 12u) = a0 + 1u;
    uint32_t w = *(volatile uint32_t *)(uintptr_t)(0x14241518u + 48u);
    if (w != 0)
        ext_08281ef2(w, 0x0827902Du, 0x142086D0u, 0x14241518u);
    return 0u;
}

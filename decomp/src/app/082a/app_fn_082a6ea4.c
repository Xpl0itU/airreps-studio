/*
 * app_fn_082A6EA4 -- S865 stock function at 0x082A6EA4.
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

uint32_t ext_082abc2c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082abdb2(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309150(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309de0(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082a6ea4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a1;
    uint32_t w = *(volatile uint16_t *)(uintptr_t)a0;
    uint32_t v = ext_082abdb2(0x2001u, 1u, a2, a3);
    if (v == 0)
        return 1u;
    uint32_t addr3 = a0 + w + 3u;
    ext_08309de0(0x14242337u, addr3, 8u, a3);
    ext_08309150(a0, addr3, 8u, a3);
    ext_082abc2c(v, addr3, 8u, a3);
    return 0u;
}

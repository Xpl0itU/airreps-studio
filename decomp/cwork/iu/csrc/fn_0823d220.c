/*
 * app_fn_0823D220 -- S865 stock function at 0x0823d220.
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

uint32_t ext_081d44d4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_0823d220(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a0; (void)a1; (void)a3;
    uint8_t fbuf[8];
    for (volatile uint8_t *zp = fbuf; zp < fbuf + 8; zp++) *zp = 0;
    uint32_t base = (uint32_t)(uintptr_t)fbuf;
    ext_081d44d4(base + 4u, base + 3u, a2, 0u);
    uint32_t v = *(uint32_t *)(fbuf + 4);
    *(volatile uint8_t *)(uintptr_t)0x1420768Du = (uint8_t)v;
    return ext_08309260(0x08339318u, 0x0609D9DCu, 1u, v & 0xFFu);
}

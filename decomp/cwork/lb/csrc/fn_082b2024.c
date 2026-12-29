/*
 * app_fn_082B2024 -- S865 stock function at 0x082b2024.
 *
 * Task IJ4 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: flag bookkeeping
 * dropped as scaffolding; behaviour transcribed block by
 * block. The render's frame spill slots are dead, so no
 * frame is retained. The null-allocation path returns 0;
 * the working path returns 1.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ4 / adjudication-ij4.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0829b5b2(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082aee70(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d11a0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309de0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082b2024(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a0; (void)a1; (void)a2; (void)a3;
    uint32_t tbl = *(volatile uint32_t *)(uintptr_t)0x14242404u;
    uint32_t base = *(volatile uint32_t *)((uint8_t *)(uintptr_t)tbl + 172);
    uint32_t v = ext_0829b5b2(
        *(volatile uint8_t *)((uint8_t *)(uintptr_t)tbl + 4),
        0x00000003u, 0x00000019u, tbl);
    if (v == 0)
        return 0;
    uint32_t h = *(volatile uint16_t *)(uintptr_t)v;
    uint32_t end = v + h;
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)v + h) = (uint8_t)0x0Bu;
    ext_082aee70(base + 0x00000010u, base + 0x00000020u,
                 base + 0x00000030u, h);
    ext_08309de0(end + 1, base + 0x00000008u, 0x00000008u, h);
    ext_08309de0(end + 9, base + 0x00000030u, 0x00000010u, h);
    ext_082d11a0(v, 0u, 0x00000010u, h);
    return 1;
}

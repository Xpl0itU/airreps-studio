/*
 * app_fn_0829ED10 -- S865 stock function at 0x0829ed10.
 *
 * Task IJ4 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: flag bookkeeping
 * dropped as scaffolding; behaviour transcribed block by
 * block. The render's frame record store is dead, so no
 * frame is retained. The return values are the render's:
 * 0 on the lookup-failure and success paths, 1 when the
 * final probe fails.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ4 / adjudication-ij4.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fd344(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08267dd4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0829b938(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d0ab0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309150(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_0829ed10(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t end = *(volatile uint16_t *)(uintptr_t)a0 + a0;
    uint32_t u = ext_082d0ab0(
        *(volatile uint8_t *)((uint8_t *)(uintptr_t)end - 3), a1, a2, end);
    ext_081fd344(0u, 0x060C3CCDu, 0u, end);
    if (u == 0) {
        ext_08267dd4(0x0832E881u, 0x0832EE9Au, 0x00000168u, end);
        return 0;
    }
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)u + 658) = (uint8_t)0u;
    *(volatile uint16_t *)((uint8_t *)(uintptr_t)u + 648) = (uint16_t)0u;
    uint32_t v = ext_0829b938(
        *(volatile uint8_t *)((uint8_t *)(uintptr_t)u + 4), 0u, 0u,
        0x000000FFu);
    if (v == 0)
        return 1;
    ext_08309150(a0, 0u, 0u, 0x000000FFu);
    return 0;
}

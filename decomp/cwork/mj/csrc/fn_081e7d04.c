/*
 * app_fn_081E7D04 -- S865 stock function at 0x081e7d04.
 *
 * Task IJ4 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: flag bookkeeping
 * dropped as scaffolding; behaviour transcribed block by
 * block. The render's frame spill slots are dead, so no
 * frame is retained. The guards return ~4 (0xFFFFFFFB);
 * the null-table path logs and returns 0xFFFFFFFF.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ4 / adjudication-ij4.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081e5f68(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081e60e0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081e6128(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_081e7d04(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a3;
    uint32_t slot = 0x0000001Cu * a0
        + *(volatile uint32_t *)((uint8_t *)(uintptr_t)0x14230368u + 8);
    if (a1 == 0 || a2 == 0)
        return ~0x00000004u;
    uint32_t lim = *(volatile uint32_t *)((uint8_t *)(uintptr_t)0x14230368u + 4);
    if (lim <= a0)
        return ~0x00000004u;
    uint32_t p = *(volatile uint32_t *)(uintptr_t)0x14230368u;
    if (p == 0) {
        ext_081e5f68(0x0601B8CAu, 0x00000001u, 0x00000051u, 0u);
        return 0xFFFFFFFFu;
    }
    uint32_t u = ext_081e60e0(a0, a1, lim, p);
    *(volatile uint32_t *)(uintptr_t)a1 =
        *(volatile uint32_t *)((uint8_t *)(uintptr_t)slot + 4);
    uint32_t w = *(volatile uint32_t *)((uint8_t *)(uintptr_t)slot + 8);
    *(volatile uint32_t *)(uintptr_t)a2 = w;
    ext_081e6128(u, a1, lim, w);
    return 0;
}

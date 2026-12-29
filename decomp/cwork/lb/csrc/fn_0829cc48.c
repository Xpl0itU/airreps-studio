/*
 * app_fn_0829CC48 -- S865 stock function at 0x0829cc48.
 *
 * Task IJ4 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: flag bookkeeping
 * dropped as scaffolding; behaviour transcribed block by
 * block. The render's frame spill slots are dead (their
 * restores are never used), so no frame is retained. The
 * two middle callees' results are discarded, as the
 * render discards them; the byte stores and the indirect
 * word copy run in the render's order.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ4 / adjudication-ij4.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fd370(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0829b5b2(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082b027c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d11a0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_0829cc48(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a1; (void)a2;
    uint32_t v = ext_0829b5b2(0x000000FFu, 0x00000003u, 0x00000008u, a3);
    if (v == 0)
        return 0;
    uint32_t len = *(volatile uint16_t *)(uintptr_t)v;
    uint32_t end = v + len;
    ext_081fd370(0u, 0x0605D71Du, 0u, a3);
    ext_082b027c(a0, 0x0605D71Du, 0u, a3);
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)v + len) = (uint8_t)0x00000003u;
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)end + 1) = (uint8_t)a0;
    uint32_t slot = 0x00000054u * a0 + 0x14242404u;
    uint32_t w = *(volatile uint32_t *)((uint8_t *)(uintptr_t)
                     *(volatile uint32_t *)((uint8_t *)(uintptr_t)slot + 260) + 8);
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)end + 4) = w;
    ext_082d11a0(v, 0u, 0u, w);
    return 1;
}

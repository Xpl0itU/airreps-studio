/*
 * app_fn_082B0C40 -- S865 stock function at 0x082b0c40.
 *
 * Task IJ4 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: flag bookkeeping
 * dropped as scaffolding; behaviour transcribed block by
 * block. The render's frame spill slots are dead, so no
 * frame is retained. The state loop's fourth argument
 * register starts as the entry argument and becomes 1
 * after the first state-0 pass; it is tracked in v3.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ4 / adjudication-ij4.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082b0690(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082b0714(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082cf654(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d1942(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d198a(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d2d38(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d2e0c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d2e18(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082b0c40(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a1;
    uint32_t glob = *(volatile uint32_t *)(uintptr_t)0x14242404u;
    uint32_t cnt = *(volatile uint8_t *)((uint8_t *)(uintptr_t)glob + 4);
    uint32_t v3 = a3;
    for (;;) {
        uint32_t v = ext_082d2d38(cnt, a0, a2, v3);
        if (v == 0)
            return 1;
        uint32_t b = *(volatile uint8_t *)(uintptr_t)a0;
        if (b == 1) {
            uint32_t node = ext_082d2e18(a0, a0, a2, v3);
            ext_082b0690(cnt, node, a2, v3);
            ext_082d198a(a0 + 0x00000010u, node, a2, v3);
            *(volatile uint8_t *)(uintptr_t)a0 = (uint8_t)0x00000002u;
            *(volatile uint8_t *)((uint8_t *)(uintptr_t)
                *(volatile uint32_t *)(uintptr_t)0x14242404u + 232) =
                (uint8_t)b;
            return 0;
        }
        if (b == 2) {
            uint32_t u = ext_082b0714(v, a0, a2, v3);
            if (u == 0)
                return u;
            ext_082d1942(a0 + 0x00000018u, a0, a2, v3);
            *(volatile uint8_t *)((uint8_t *)(uintptr_t)
                *(volatile uint32_t *)(uintptr_t)0x14242404u + 232) =
                (uint8_t)0x00000003u;
            return b;
        }
        if (b != 0)
            return 0;
        uint32_t u = ext_082cf654(0x00000009u, a0, a2, v3);
        *(volatile uint16_t *)((uint8_t *)(uintptr_t)a0 + 8) = (uint16_t)u;
        ext_082d2e0c(a0 + 0x00000010u, 0x00000004u, 0x00009C40u, v3);
        *(volatile uint8_t *)(uintptr_t)a0 = (uint8_t)0x00000001u;
        *(volatile uint8_t *)((uint8_t *)(uintptr_t)
            *(volatile uint32_t *)(uintptr_t)0x14242404u + 232) = (uint8_t)b;
        v3 = 0x00000001u;
    }
}

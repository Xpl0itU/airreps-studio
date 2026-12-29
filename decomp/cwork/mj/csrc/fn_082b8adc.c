/*
 * app_fn_082B8ADC -- S865 stock function at 0x082b8adc.
 *
 * Task IJ4 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: flag bookkeeping and
 * the IT-block scaffolding transcribed to the plain
 * conditionals they evaluate to; behaviour transcribed
 * block by block. The render's frame spill slots are dead
 * (their restores are never used), so no frame is
 * retained. The state loop's fourth argument register is
 * updated by the state-0 arm and is tracked in v3.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ4 / adjudication-ij4.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08267dd4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082cf634(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082cf654(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d11a0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d287c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d2d38(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d2e18(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309150(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082b8adc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
            ext_082cf634(*(volatile uint8_t *)((uint8_t *)(uintptr_t)glob + 4),
                         b, 0x00000004u, node);
            uint32_t len = *(volatile uint16_t *)(uintptr_t)node;
            uint32_t tail = node + len;
            *(volatile uint8_t *)((uint8_t *)(uintptr_t)node + len) =
                (uint8_t)0x00000028u;
            *(volatile uint8_t *)((uint8_t *)(uintptr_t)tail + 1) = (uint8_t)
                ((*(volatile uint8_t *)((uint8_t *)(uintptr_t)glob + 78) >> 1)
                 & 0x00000001u);
            uint32_t q = ((*(volatile uint8_t *)((uint8_t *)(uintptr_t)glob + 79)
                           << 2) / 5u) & 0xFFu;
            if (q < 5u)
                q = 5u;
            uint32_t s = (uint32_t)((int32_t)(q + (q << 1)) >> 1);
            *(volatile uint8_t *)((uint8_t *)(uintptr_t)tail + 2) = (uint8_t)q;
            uint32_t q2 = (uint32_t)((int32_t)(q + (s & 0xFFu)) >> 1);
            *(volatile uint8_t *)((uint8_t *)(uintptr_t)tail + 3) = (uint8_t)s;
            *(volatile uint8_t *)((uint8_t *)(uintptr_t)glob + 79) = (uint8_t)q2;
            ext_082d11a0(node, 0x00000002u, q2, tail);
            *(volatile uint8_t *)(uintptr_t)a0 = (uint8_t)0x00000002u;
            return 0;
        }
        if (b == 2) {
            uint32_t v2 = ext_082d287c(
                *(volatile uint32_t *)(uintptr_t)0x14242404u + 0x00000190u,
                0x00000028u, 0x00000005u, v3);
            if (v2 == 0)
                return 0;
            ext_08309150(v2, 0x00000028u, 0x00000005u, v3);
            return b;
        }
        if (b != 0) {
            ext_08267dd4(0x0832E881u, 0x0832FDF6u, 0x00000121u, v3);
            return 0;
        }
        uint32_t nv = 0x00000502u
            | (*(volatile uint16_t *)((uint8_t *)(uintptr_t)glob + 78)
               & 0x000000FDu);
        *(volatile uint16_t *)((uint8_t *)(uintptr_t)glob + 78) = (uint16_t)nv;
        uint32_t u = ext_082cf654(0x00000004u, a0, a2, nv);
        *(volatile uint8_t *)(uintptr_t)a0 = (uint8_t)1u;
        *(volatile uint16_t *)((uint8_t *)(uintptr_t)a0 + 8) = (uint16_t)u;
        v3 = nv;
    }
}

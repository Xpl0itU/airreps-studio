/*
 * app_fn_081DECE0 -- S865 stock function at 0x081dece0.
 *
 * Task IJ4 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: flag bookkeeping
 * dropped as scaffolding; behaviour transcribed block by
 * block. The render's frame spill slots are dead, so no
 * frame is retained. The register value is the low
 * halfword of the register at base + 80 with bit 13
 * cleared (the render's shift pair), and the five code
 * stores to base + 132 each pair with the same two
 * callees in order.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ4 / adjudication-ij4.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081de118(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081de12c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081de158(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081de1dc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081dec34(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08308fc0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_081dece0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a0; (void)a1;
    uint32_t base = 0xA2080000u;
    uint32_t v = ext_081de12c(0x00000006u, 0x00000001u, a2, a3);
    uint32_t w = ext_081de1dc(v, 0x00000001u, a2, a3);
    (void)w;
    uint32_t x = (*(volatile uint32_t *)((uint8_t *)(uintptr_t)base + 80)
                 & ~0x00002000u) & 0xFFFFu;
    ext_081dec34(0u, x | 0x00002000u, a2, a3);
    ext_08308fc0(0x00000064u, x | 0x00002000u, a2, a3);
    ext_081dec34(0u, x | 0x00003000u, a2, a3);
    uint32_t y = ext_08308fc0(0x00000005u, x | 0x00003000u, a2, a3);
    y = ext_081de158(y, x | 0x00003000u, a2, a3);
    static const uint32_t codes[5] = {
        0x00000022u, 0x00000023u, 0x00000027u, 0x00000025u, 0x0000002Du
    };
    for (int i = 0; i < 5; i++) {
        *(volatile uint32_t *)((uint8_t *)(uintptr_t)base + 132) = codes[i];
        y = ext_081de118(y, x | 0x00003000u, a2, codes[i]);
        y = ext_081de158(y, x | 0x00003000u, a2, codes[i]);
    }
    ext_08308fc0(0x00000032u, x | 0x00003000u, a2, 0x0000002Du);
    return 0;
}

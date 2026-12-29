/*
 * app_fn_08365CF4 -- S865 stock function at 0x08365CF4.
 *
 * Task IJ (2026-12-27) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block. The render's signed-division
 * expressions are copied verbatim (they encode the
 * divide-by-zero and overflow behaviour of the original
 * instruction). Proof is the fw-opt adjudication of this
 * source (see RESULTS-IJ / adjudication-ij.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_08365cf4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a1; (void)a2; (void)a3;
    uint32_t d = *(volatile uint8_t *)(uintptr_t)0x1420891Du;
    uint32_t q = (uint32_t)(d == 0 ? 0 : ((int32_t)a0 == (-2147483647 - 1) && (int32_t)d == -1) ? (-2147483647 - 1) : (int32_t)a0 / (int32_t)d);
    uint32_t q8 = q & 0xFFu;
    uint32_t b = *(volatile uint8_t *)(uintptr_t)0x14208924u;
    uint32_t sel = b >= q8 ? q8 : b;
    uint32_t c1 = *(volatile uint8_t *)(uintptr_t)(0x14245EE4u + 1u);
    uint32_t c0 = *(volatile uint8_t *)(uintptr_t)0x14245EE4u;
    if (c0 != 0 && c1 == 2u && d > 1u) {
        uint32_t t = *(volatile uint8_t *)(uintptr_t)0x14208925u >> 2;
        sel = (uint32_t)(t == 0 ? 0 : ((int32_t)a0 == (-2147483647 - 1) && (int32_t)t == -1) ? (-2147483647 - 1) : (int32_t)a0 / (int32_t)t) & 0xFFu;
    }
    uint32_t base1 = *(volatile uint32_t *)(uintptr_t)0x14241D8Cu;
    uint32_t base2 = *(volatile uint32_t *)(uintptr_t)0x14208948u;
    uint32_t w = *(volatile uint16_t *)((uint8_t *)(uintptr_t)base1 + (sel << 1));
    *(volatile uint16_t *)((uint8_t *)(uintptr_t)base2 + 20) = (uint16_t)w;
    if (c1 <= 1u)
        *(volatile uint8_t *)((uint8_t *)(uintptr_t)base2 + 36) = 0xF7u;
    uint32_t p = *(volatile uint32_t *)(uintptr_t)0x14241D50u;
    uint32_t h = *(volatile uint16_t *)((uint8_t *)(uintptr_t)p + (sel << 1));
    *(volatile uint32_t *)(uintptr_t)0xB1000034u = h | (h << 16);
    uint32_t w2 = *(volatile uint32_t *)(uintptr_t)0xB1000000u;
    *(volatile uint32_t *)(uintptr_t)0xB1000000u = (w2 & ~0x30u) | 0x20u;
    return w;
}

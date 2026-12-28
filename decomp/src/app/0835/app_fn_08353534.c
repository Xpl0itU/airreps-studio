/*
 * app_fn_08353534 -- S865 stock function at 0x08353534.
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

uint32_t ext_0834773c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0834b484(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0835e52c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_08353534(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    const uint32_t b = 0x04025B98u;
    const uint32_t c = 0x0402445Cu;
    uint32_t sel = *(volatile uint16_t *)(uintptr_t)(b + 174u);
    if (sel == 0) sel = *(volatile uint16_t *)(uintptr_t)(b + 176u);
    uint32_t v = ext_0835e52c(a0, a1, a2, a3);
    uint32_t w = *(volatile uint32_t *)(uintptr_t)(0x14245CB0u + 4u);
    uint32_t d = (v - w) & 0xFFFFu;
    uint32_t f126 = *(volatile uint16_t *)(uintptr_t)(b + 126u) + d;
    *(volatile uint16_t *)(uintptr_t)(b + 126u) = (uint16_t)f126;
    uint32_t r0v = ext_0834b484(0x0Au, d, a2, f126);
    if (sel != 0) {
        uint32_t reg = *(volatile uint32_t *)(uintptr_t)(0xB0010000u + 260u);
        uint32_t f178 = *(volatile uint16_t *)(uintptr_t)(b + 178u);
        reg = (reg & ~0xF0000000u) & ~3u;
        uint32_t out = reg;
        if (f178 != sel) {
            uint32_t b32 = *(volatile uint8_t *)(uintptr_t)(c + 32u);
            if (b32 != 0) {
                uint32_t f180 = *(volatile uint16_t *)(uintptr_t)(b + 180u);
                uint32_t lim = (f180 >= 0x800u) ? 0x3FFu : 0x7Fu;
                uint32_t u = ext_0834773c(r0v, d, a2, f180);
                r0v = u;
                uint32_t m = ((lim & u) << 1) & ~3u;
                out = (m + reg) & ~0xF0000000u;
            }
        }
        *(volatile uint32_t *)(uintptr_t)(b + 168u) = out;
    }
    *(volatile uint8_t *)(uintptr_t)(b + 92u) = 1u;
    *(volatile uint32_t *)(uintptr_t)(c + 28u) = 0xFFu;
    *(volatile uint32_t *)(uintptr_t)(c + 20u) = 0u;
    return r0v;
}

/*
 * app_fn_08339684 -- S865 stock function at 0x08339684.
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

static inline uint32_t rd32(uint32_t base, uint32_t off)
{
    return *(volatile uint32_t *)((uint8_t *)(uintptr_t)base + off);
}
uint32_t fn_08339684(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a1; (void)a2; (void)a3;
    const uint32_t b0 = 0xA2020000u;
    const uint32_t b1 = 0xA2220000u;
    if (a0 > 0x15u) {
        uint32_t t = a0 - 0x16u;
        if (t <= 8u)
            return *(volatile uint8_t *)(uintptr_t)(a0 + 0x142094A1u - 22u);
        return 0u;
    }
    switch (a0) {
    case 0:  return rd32(b0, 560) & 7u;
    case 1:  return (rd32(b0, 560) >> 8) & 7u;
    case 2:  return (rd32(b0, 560) >> 16) & 7u;
    case 3:  return (rd32(b0, 560) >> 24) & 7u;
    case 4:  return rd32(b0, 564) & 7u;
    case 5:  return (rd32(b0, 564) >> 8) & 3u;
    case 6:  return rd32(b0, 568) & 7u;
    case 7:  return (rd32(b0, 568) >> 8) & 7u;
    case 8:  return (rd32(b0, 568) >> 16) & 7u;
    case 9:  return (rd32(b0, 568) >> 24) & 7u;
    case 10: return rd32(b0, 576) & 1u;
    case 11: return (rd32(b0, 572) >> 8) & 3u;
    case 12: return (rd32(b0, 572) >> 16) & 3u;
    case 13: return (rd32(b0, 576) >> 8) & 1u;
    case 14: return rd32(b1, 516) & 1u;
    case 15: return rd32(b1, 512) & 3u;
    case 16: return (rd32(b1, 512) >> 8) & 3u;
    case 17: return (rd32(b1, 512) >> 16) & 3u;
    case 18: return rd32(b0, 772) & 3u;
    case 19: return (rd32(b0, 772) >> 8) & 3u;
    case 20: return (rd32(b0, 772) >> 16) & 3u;
    default: return (rd32(b0, 772) >> 24) & 3u;
    }
}

/*
 * app_fn_083536A4 -- S865 stock function at 0x083536a4.
 *
 * Task IJ4 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: flag bookkeeping and
 * the IT-block arms transcribed to the plain conditionals
 * they evaluate to; behaviour transcribed block by block.
 * The frame is retained for the two trailing record words
 * (frame + 992 is passed to the last callee and
 * frame + 996 is stored). Register bases that change
 * mid-body are written as the absolute addresses they
 * hold at each step.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ4 / adjudication-ij4.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0834a9a4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0834ae10(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0834baf4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0834e554(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0835e52c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08366878(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_083536a4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + 1024; _p++) *_p = 0;
    *(uint32_t *)(_frame + 992) = a0;
    *(uint32_t *)(_frame + 996) = a1;
    *(uint32_t *)(_frame + 1000) = a2;
    uint32_t base = 0x04025B98u;
    uint32_t alt = 0x0402445Cu;
    uint32_t v = ext_0834baf4(0x00000001u, a1, a2, a3);
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)base + 92) = (uint8_t)0x00000002u;
    ext_0834a9a4(v, a1, a2, 0x00000002u);
    uint32_t b160 = *(volatile uint8_t *)((uint8_t *)(uintptr_t)base + 160);
    uint32_t b161 = *(volatile uint8_t *)((uint8_t *)(uintptr_t)base + 161);
    uint32_t sel = (b160 > 1u) ? b161 : 0u;
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)base + 161) =
        (uint8_t)(b161 ^ 0x00000001u);
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)0x04297350u + 4) =
        sel * 0x00000028u + 0x00000028u + 0x04297720u;
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)alt + 106) = (uint8_t)1u;
    uint32_t h174 = *(volatile uint16_t *)((uint8_t *)(uintptr_t)base + 174);
    uint32_t h = (h174 != 0) ? h174
        : *(volatile uint16_t *)((uint8_t *)(uintptr_t)base + 176);
    uint32_t h178 = *(volatile uint16_t *)((uint8_t *)(uintptr_t)base + 178);
    uint32_t v3 = h;
    if (h178 == h) {
        uint32_t p = 0xB0010000u;
        v3 = *(volatile uint8_t *)((uint8_t *)(uintptr_t)p + 1285)
            & ~0x0000001Fu;
        *(volatile uint8_t *)((uint8_t *)(uintptr_t)p + 1285) = (uint8_t)v3;
    }
    uint32_t res = ext_0834e554(0x04025C3Cu,
        *(volatile uint8_t *)((uint8_t *)(uintptr_t)base + 93),
        (uint32_t)(int32_t)*(volatile int16_t *)((uint8_t *)(uintptr_t)base + 124),
        v3);
    if (res != 0) {
        uint32_t p = 0xB0010000u;
        uint32_t b = *(volatile uint8_t *)((uint8_t *)(uintptr_t)p + 1286);
        *(volatile uint8_t *)((uint8_t *)(uintptr_t)p + 1286) = (uint8_t)
            ((b & ~0x0000001Fu) | ((b + 0x00000010u) & 0x0000001Fu));
    }
    uint32_t h172 = *(volatile uint16_t *)((uint8_t *)(uintptr_t)base + 172);
    if (h172 <= 1u) {
        h172 = 0x00000002u;
        *(volatile uint16_t *)((uint8_t *)(uintptr_t)base + 172) =
            (uint16_t)h172;
    }
    h172 = *(volatile uint16_t *)((uint8_t *)(uintptr_t)base + 172);
    uint32_t p = 0xB0010000u;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)p + 492) = h172 << 1;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)p + 496) = 0u;
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)p + 1297) = (uint8_t)0u;
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)p + 412) = (uint8_t)1u;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)p + 388) = 0x04297354u;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)p + 504) = 0u;
    uint32_t u0 = ext_08366878(0x00000001u, 0x00000001u, h178, 0x04297354u);
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)p + 416) = 0x000000C3u;
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)p + 420) = (uint8_t)1u;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)alt + 28) = 0x00000006u;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)alt + 20) = 0x04010DA9u;
    uint32_t u = ext_0835e52c(u0, 0x00000001u, h178, 0x04010DA9u);
    *(volatile uint16_t *)(_frame + 996) = (uint16_t)0u;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)0x14245CB0u + 4) = u;
    uint32_t masked = (u & ~0xF0000000u) & ~0x00000003u;
    uint32_t b0 = *(volatile uint8_t *)(uintptr_t)alt;
    *(volatile uint32_t *)(_frame + 992) = masked;
    uint32_t out = ext_0834ae10(0x04024480u,
                                (uint32_t)(uintptr_t)(_frame + 992),
                                0x0000000Au, b0);
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)alt + 32) = (uint8_t)0u;
    uint32_t c = *(volatile uint16_t *)((uint8_t *)(uintptr_t)0x14245CF6u + 22);
    *(volatile uint16_t *)((uint8_t *)(uintptr_t)0x14245CF6u + 22) =
        (uint16_t)(c + 0x00000001u);
    return out;
}

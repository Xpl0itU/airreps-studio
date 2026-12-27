/*
 * app_fn_082925A4 -- S865 stock function at 0x082925A4.
 *
 * Task IJ (2026-12-27) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block. The render packs fields from
 * the two records the ext_082914ac calls return into bytes
 * at a0 + 28 and a0 + 63; the second record's gate is the
 * low bit of its byte at +8, which the render tests
 * through a shift into the sign bit. Proof is the fw-opt
 * adjudication of this source (see RESULTS-IJ /
 * adjudication-ij.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc33c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0827c944(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082914ac(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0829179c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309de0(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082925a4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    if (a0 == 0 || a1 == 0) {
        ext_081fc33c(0x0830F7E3u, 0x06032AC7u, 0u, a3);
        return 0x03FFFFF1u;
    }
    uint32_t v = ext_082914ac(a1, 0u, a2, a3);
    if (v == 0) {
        ext_081fc33c(0x0830F7E3u, 0x06032A81u, 0u, a3);
        return 0x03FFFFF1u;
    }
    ext_08309de0(a0 + 0xAu, v + 0x24u, 0x12u, a3);
    uint32_t b64 = *(volatile uint8_t *)((uint8_t *)(uintptr_t)v + 64);
    uint32_t c28 = *(volatile uint8_t *)((uint8_t *)(uintptr_t)a0 + 28);
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)a0 + 28)
        = (uint8_t)((c28 & ~7u) | (b64 & 7u));
    uint32_t b64b = *(volatile uint8_t *)((uint8_t *)(uintptr_t)v + 64);
    uint32_t c28b = *(volatile uint8_t *)((uint8_t *)(uintptr_t)a0 + 28);
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)a0 + 28)
        = (uint8_t)((c28b & ~0x78u) | (((b64b >> 3) << 3) & 0x78u));
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)a0 + 29)
        = *(volatile uint8_t *)((uint8_t *)(uintptr_t)v + 65);
    uint32_t b66 = *(volatile uint8_t *)((uint8_t *)(uintptr_t)v + 66);
    uint32_t c30 = *(volatile uint8_t *)((uint8_t *)(uintptr_t)a0 + 30);
    uint32_t t30 = (c30 & ~0xFu) | (b66 & 0xFu);
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)a0 + 30) = (uint8_t)t30;
    uint32_t b67 = *(volatile uint8_t *)((uint8_t *)(uintptr_t)v + 67);
    uint32_t c30b = (t30 & ~0xF0u) | ((b67 << 4) & 0xF0u);
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)a0 + 30) = (uint8_t)c30b;
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)a0 + 31)
        = *(volatile uint8_t *)((uint8_t *)(uintptr_t)v + 67);
    *(volatile uint16_t *)((uint8_t *)(uintptr_t)a0 + 32)
        = *(volatile uint16_t *)((uint8_t *)(uintptr_t)v + 68);
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)a0 + 34) = 0u;
    uint32_t v2 = ext_0827c944(a0, v, b66, c30b);
    uint32_t s5 = ext_0829179c(v2, v, b66, c30b);
    ext_081fc33c(0x0830F7E3u, 0x060326D2u, 1u, s5);
    if (s5 == 0)
        return 0u;
    uint32_t b8 = *(volatile uint8_t *)((uint8_t *)(uintptr_t)s5 + 8);
    ext_081fc33c(0x0830F7E3u, 0x060326D2u, 1u, b8 & 1u);
    uint32_t b8b = *(volatile uint8_t *)((uint8_t *)(uintptr_t)s5 + 8);
    if ((b8b & 1u) == 0)
        return 0u;
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)a0 + 34)
        = (uint8_t)(b8b & 1u);
    s5 = ext_082914ac(a1, 1u, b8b << 31, b8b & 1u);
    ext_081fc33c(0x0830F7E3u, 0x06032695u, 1u, s5);
    if (s5 == 0)
        return 0u;
    ext_081fc33c(0x0830F7E3u, 0x06032695u, 1u, s5);
    uint32_t b92 = *(volatile uint8_t *)((uint8_t *)(uintptr_t)s5 + 92);
    uint32_t c63 = *(volatile uint8_t *)((uint8_t *)(uintptr_t)a0 + 63);
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)a0 + 63)
        = (uint8_t)((c63 & ~7u) | (b92 & 7u));
    uint32_t b92b = *(volatile uint8_t *)((uint8_t *)(uintptr_t)s5 + 92);
    uint32_t c63b = *(volatile uint8_t *)((uint8_t *)(uintptr_t)a0 + 63);
    uint32_t bit = (b92b >> 3) & 1u;
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)a0 + 63)
        = (uint8_t)((c63b & ~8u) | ((bit << 3) & 8u));
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)a0 + 64)
        = *(volatile uint8_t *)((uint8_t *)(uintptr_t)s5 + 93);
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)a0 + 65)
        = *(volatile uint8_t *)((uint8_t *)(uintptr_t)s5 + 94);
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)a0 + 66)
        = *(volatile uint8_t *)((uint8_t *)(uintptr_t)s5 + 95);
    ext_081fc33c(0x0830F7E3u, 0x060324A0u, 5u, b92 & 7u);
    ext_0827c944(a0 + 0x23u, s5, 5u, b92 & 7u);
    return 0u;
}

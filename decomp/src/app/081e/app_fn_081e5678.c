/*
 * app_fn_081E5678 -- S865 stock function at 0x081e5678.
 *
 * Task IJ4 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: flag bookkeeping
 * dropped as scaffolding; behaviour transcribed block by
 * block. The frame is retained: the record at frame + 992
 * is rewritten on every path and read back, and the
 * bytes at frame + 1011..1013 are stored and reloaded.
 * The branch on the shifted first result is bit 1 of
 * that value, as the render computes it.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ4 / adjudication-ij4.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081d0ee6(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081d0eea(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081dd92c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081ddb54(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081ddb8c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081e5560(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08308db0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_081e5678(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + 1024; _p++) *_p = 0;
    *(volatile uint16_t *)(_frame + 1012) = (uint16_t)0u;
    uint32_t x = ext_081d0ee6(a0, a1, a2, 0u);
    uint32_t y = ext_081d0eea(x, a1, a2, 0u);
    *(volatile uint32_t *)(_frame + 996) = y;
    *(volatile uint32_t *)(_frame + 1000) =
        *(volatile uint32_t *)((uint8_t *)(uintptr_t)0x0830E8B8u + (y << 2));
    *(volatile uint32_t *)(_frame + 992) = 0x0830E5DDu;
    uint32_t s0 = ext_08308db0(0x08339318u, 0x0830E882u, 0x00000181u,
                               0x00000001u);
    if ((int32_t)(x << 0x1Eu) < 0) {
        uint32_t z = ext_081dd92c(s0, 0x0830E882u, 0x00000181u, x << 0x1Eu);
        *(volatile uint32_t *)(_frame + 996) = z;
        *(volatile uint32_t *)(_frame + 1000) =
            *(volatile uint32_t *)((uint8_t *)(uintptr_t)0x0830E990u + (z << 2));
        *(volatile uint32_t *)(_frame + 992) = 0x0830E5FCu;
        ext_08308db0(0x08339318u, 0x0830E882u, 0x0000018Eu, 0x00000001u);
    } else {
        *(volatile uint32_t *)(_frame + 996) = x;
        *(volatile uint32_t *)(_frame + 1000) =
            *(volatile uint32_t *)((uint8_t *)(uintptr_t)0x0830E924u + (x << 2));
        *(volatile uint32_t *)(_frame + 992) = 0x0830E61Cu;
        ext_08308db0(0x08339318u, 0x0830E882u, 0x00000191u, 0x00000001u);
    }
    uint32_t bit = *(volatile uint8_t *)((uint8_t *)(uintptr_t)0x04024404u + 1)
        & 0x00000001u;
    if (bit == 0)
        ext_08309260(0x08339318u, 0x0601A8B5u, 0u, 0x04024404u);
    ext_08309260(0x08339318u, 0x0601A8F1u, 0x00000001u,
                 *(volatile uint32_t *)(uintptr_t)0xE0101000u);
    ext_08309260(0x08339318u, 0x0601A919u, 0x00000001u,
                 *(volatile uint32_t *)(uintptr_t)0xE0101004u);
    uint32_t t = *(volatile uint32_t *)(uintptr_t)0xA2240214u;
    uint32_t s3 = ext_08309260(0x08339318u, 0x0601A941u, 0x00000001u, t);
    uint32_t w = ext_081e5560(s3, 0x0601A941u, 0x00000001u, t);
    *(volatile uint8_t *)(uintptr_t)0x14206EB0u = (uint8_t)w;
    *(volatile uint32_t *)(_frame + 996) =
        *(volatile uint32_t *)((uint8_t *)(uintptr_t)0x0830E894u + (w << 2));
    *(volatile uint32_t *)(_frame + 992) = 0x0830E63Au;
    ext_08308db0(0x08339318u, 0x0830E882u, 0x000001B1u, 0x00000001u);
    ext_081ddb8c(0u, (uint32_t)(uintptr_t)(_frame + 992) + 0x00000014u,
                 0x00000002u, 0x00000001u);
    *(volatile uint8_t *)(_frame + 1011) = (uint8_t)1u;
    ext_081ddb54(0u, (uint32_t)(uintptr_t)(_frame + 992) + 0x00000013u,
                 0x00000001u, 0x00000001u);
    *(volatile uint8_t *)(_frame + 1011) = (uint8_t)0u;
    ext_081ddb54(0x00000001u, (uint32_t)(uintptr_t)(_frame + 992) + 0x00000013u,
                 0x00000001u, 0u);
    *(volatile uint32_t *)(_frame + 992) =
        *(volatile uint8_t *)(_frame + 1012);
    return ext_08309260(0x08339318u, 0x0601A969u, 0x00000002u,
                        *(volatile uint8_t *)(_frame + 1013));
}

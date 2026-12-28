/*
 * app_fn_082156E4 -- S865 stock function at 0x082156e4.
 *
 * Task IJ4 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: flag bookkeeping
 * dropped as scaffolding; behaviour transcribed block by
 * block. The frame is retained for the tail's byte
 * scatter into frame + 968..992 (the render's own frame
 * stores, transcribed in order). The fourth lookup's
 * argument registers are path-dependent and are tracked
 * in v1/v2; the tail reloads the fields it passes, as
 * the render does.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ4 / adjudication-ij4.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08215684(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08216f7c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082186b8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08218ca0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08267e20(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0828daa4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309de0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082156e4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a1;
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + 1024; _p++) *_p = 0;
    uint32_t self = a0;
    uint32_t v = ext_082186b8(0x00000003u,
        *(volatile uint32_t *)((uint8_t *)(uintptr_t)self + 8), a2, a3);
    uint32_t keep = v;
    uint32_t field8 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)self + 8);
    if (v == 0) {
        v = ext_082186b8(0x00000002u, field8, a2, a3);
        keep = v;
    }
    if (v == 0) {
        v = ext_082186b8(0x00000005u, 0u, a2, a3);
        keep = v;
        uint32_t v1 = 0u;
        uint32_t v2 = a2;
        uint32_t prev = v;
        if (v == 0) {
            prev = ext_08267e20(0x06078AAEu + 0x00000046u, 0x06078AAEu,
                                0x000002CCu, a3);
            v1 = 0x06078AAEu;
            v2 = 0x000002CCu;
        }
        uint32_t s = ext_08215684(prev, v1, v2, a3);
        *(volatile uint32_t *)((uint8_t *)(uintptr_t)keep + 24) = s;
        *(volatile uint8_t *)((uint8_t *)(uintptr_t)s + 8) = (uint8_t)0u;
        uint32_t t = ext_08218ca0(
            *(volatile uint32_t *)((uint8_t *)(uintptr_t)self + 8),
            v1, v2, 0u);
        uint32_t node = *(volatile uint32_t *)((uint8_t *)(uintptr_t)keep + 24);
        *(volatile uint32_t *)((uint8_t *)(uintptr_t)node + 24) = t;
        *(volatile uint32_t *)((uint8_t *)(uintptr_t)node + 28) = v1;
        *(volatile uint8_t *)((uint8_t *)(uintptr_t)
            *(volatile uint32_t *)((uint8_t *)(uintptr_t)keep + 24) + 18) =
            (uint8_t)0x00000002u;
    }
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)keep + 96) =
        *(volatile uint32_t *)(uintptr_t)self;
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)keep + 100) =
        *(volatile uint8_t *)((uint8_t *)(uintptr_t)self + 4);
    ext_08309de0(keep + 4u,
        *(volatile uint32_t *)((uint8_t *)(uintptr_t)self + 8),
        0x00000006u,
        *(volatile uint8_t *)((uint8_t *)(uintptr_t)self + 4));
    uint32_t u = ext_0828daa4(*(volatile uint32_t *)(uintptr_t)self,
        0x00000001u, 0x00000006u,
        *(volatile uint8_t *)((uint8_t *)(uintptr_t)self + 4));
    ext_08216f7c(keep, 0x3C001200u, self,
        *(volatile uint8_t *)((uint8_t *)(uintptr_t)self + 4));
    *(volatile uint32_t *)(_frame + 992) =
        *(volatile uint8_t *)((uint8_t *)(uintptr_t)field8 + 5);
    *(volatile uint32_t *)(_frame + 988) =
        *(volatile uint8_t *)((uint8_t *)(uintptr_t)field8 + 4);
    *(volatile uint32_t *)(_frame + 984) =
        *(volatile uint8_t *)((uint8_t *)(uintptr_t)field8 + 3);
    *(volatile uint32_t *)(_frame + 980) =
        *(volatile uint8_t *)((uint8_t *)(uintptr_t)field8 + 2);
    *(volatile uint32_t *)(_frame + 976) =
        *(volatile uint8_t *)((uint8_t *)(uintptr_t)field8 + 1);
    uint32_t b0 = *(volatile uint8_t *)(uintptr_t)field8;
    *(volatile uint32_t *)(_frame + 968) = keep;
    *(volatile uint32_t *)(_frame + 972) = b0;
    ext_08309260(0x08339484u, 0x06078B12u, 0x00000008u,
        *(volatile uint32_t *)((uint8_t *)(uintptr_t)keep + 96));
    return u;
}

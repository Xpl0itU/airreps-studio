/*
 * app_fn_0835833C -- S865 stock function at 0x0835833c.
 *
 * Task IJ2 (2026-12-27) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block.
 * The frame is a working buffer: a struct at
 * _frame + 960 is built field by field and passed
 * to the calls by pointer offsets, so the frame
 * and its stores stay. Argument registers are
 * tracked explicitly (r0v/r2v/r3v).
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ2 / adjudication-ij2.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0834bc10(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0834c2fc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0835e4e0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0835e6f4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0835e814(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0835ea44(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_0835833c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a1; (void)a3;
    static volatile uint8_t _frame[2048];
    for (volatile uint8_t *zp = _frame; zp < _frame + 1024; zp++) *zp = 0;
    uint32_t fb = (uint32_t)(uintptr_t)(_frame + 960);
    uint32_t r0v = a0, r2v = a2;
    uint32_t r3v = *(volatile uint8_t *)((uint8_t *)(uintptr_t)a0 + 347);
    int enter = (r3v != 0)
        || ((int32_t)*(volatile int8_t *)((uint8_t *)(uintptr_t)a0 + 52) < 0);
    if (enter) {
        uint32_t b46 = *(volatile uint8_t *)((uint8_t *)(uintptr_t)a0 + 46);
        if (b46 == 0) return r0v;
        uint32_t p16 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)a0 + 16);
        uint32_t h10 = *(volatile uint16_t *)((uint8_t *)(uintptr_t)p16 + 10);
        *(volatile uint32_t *)(_frame + 964) = b46;
        *(volatile uint32_t *)(_frame + 960)
            = *(volatile uint8_t *)((uint8_t *)(uintptr_t)a0 + 44);
        r2v = *(volatile uint8_t *)(uintptr_t)a0;
        r0v = ext_0835e4e0(0x060CD8D9u, 4u, r2v, h10);
        r3v = h10;
    }
    uint32_t p16b = *(volatile uint32_t *)((uint8_t *)(uintptr_t)a0 + 16);
    r0v = ext_0835e814(p16b + 0x6Cu, fb + 8u, r2v, r3v);
    uint32_t self40 = a0 + 0x40u;
    r0v = ext_0835ea44(self40, fb + 8u, fb + 16u, r3v);
    uint32_t cell = *(volatile uint32_t *)(_frame + 976);
    if (cell > 4u) return r0v;
    if (*(volatile uint8_t *)((uint8_t *)(uintptr_t)a0 + 44) != 0) return r0v;
    uint32_t p16c = *(volatile uint32_t *)((uint8_t *)(uintptr_t)a0 + 16);
    uint32_t w112 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)p16c + 112);
    uint32_t h108 = *(volatile uint16_t *)((uint8_t *)(uintptr_t)p16c + 108);
    *(volatile uint16_t *)(_frame + 996) = (uint16_t)h108;
    *(volatile uint32_t *)(_frame + 992) = w112;
    *(volatile uint32_t *)(_frame + 1000) = 2u;
    *(volatile uint16_t *)(_frame + 1004) = 0x4E2u;
    r0v = ext_0835ea44(self40, fb + 32u, fb + 24u, 0x4E2u);
    r0v = ext_0834bc10(*(volatile uint8_t *)(uintptr_t)a0,
                       fb + 32u, fb + 24u, 0x4E2u);
    *(volatile uint32_t *)(_frame + 960)
        = *(volatile uint8_t *)(uintptr_t)a0;
    r0v = ext_0834c2fc(fb + 24u, fb + 32u, self40, fb + 40u);
    r0v = ext_0835e6f4(0x82u, a0 + 80u, self40, fb + 40u);
    uint32_t h322 = *(volatile uint16_t *)((uint8_t *)(uintptr_t)a0 + 322);
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)a0 + 44) = 1u;
    if (h322 > 1u) {
        *(volatile uint8_t *)((uint8_t *)(uintptr_t)a0 + 46) = 1u;
        return r0v;
    }
    if (*(volatile uint8_t *)((uint8_t *)(uintptr_t)a0 + 1) == 8u)
        *(volatile uint8_t *)((uint8_t *)(uintptr_t)a0 + 46) = 1u;
    return r0v;
}

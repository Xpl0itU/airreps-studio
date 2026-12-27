/*
 * app_fn_0829803C -- S865 stock function at 0x0829803c.
 *
 * Task IJ2 (2026-12-27) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block.
 * The frame is a working buffer: a descriptor is
 * built at _frame + 976 and passed to ext_0826bfb0
 * by pointer, so the frame and its stores stay.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ2 / adjudication-ij2.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc2e4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0826bfb0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082832d0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082832ec(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_0829803c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a3;
    static volatile uint8_t _frame[2048];
    for (volatile uint8_t *zp = _frame; zp < _frame + 1024; zp++) *zp = 0;
    uint32_t obj = *(volatile uint32_t *)(uintptr_t)a0;
    *(volatile uint16_t *)(_frame + 996)
        = *(volatile uint16_t *)((uint8_t *)(uintptr_t)obj + 22);
    uint32_t w4 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)a0 + 4);
    *(volatile uint32_t *)(_frame + 998) = w4;
    uint32_t w8 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)a0 + 8);
    *(volatile uint32_t *)(_frame + 1002) = w8;
    ext_082832d0(a0, a1, a2, w8);
    *(volatile uint16_t *)(_frame + 988) = 0xFDC6u;
    *(volatile uint8_t *)(_frame + 990) = 0x0Au;
    *(volatile uint32_t *)(_frame + 991)
        = (uint32_t)(uintptr_t)(_frame + 976) + 0x14u;
    uint32_t v = ext_0826bfb0((uint32_t)(uintptr_t)(_frame + 976) + 0x0Cu,
                              0u, 0x08297D99u,
                              (uint32_t)(uintptr_t)(_frame + 976) + 0x14u);
    *(volatile uint32_t *)(_frame + 976) = v;
    uint32_t t = ext_081fc2e4(0x0830F7DDu, 0x06051325u, 2u, obj);
    ext_082832ec(t, 0x06051325u, 2u, obj);
    return v;
}

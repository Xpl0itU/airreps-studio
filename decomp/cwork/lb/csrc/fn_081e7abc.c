/*
 * app_fn_081E7ABC -- S865 stock function at 0x081e7abc.
 *
 * Task IJ4 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: flag bookkeeping
 * dropped as scaffolding; behaviour transcribed block by
 * block. The frame is retained: the record at frame + 968
 * is filled by the first of the two tail callees and its
 * bytes are read back to form the second call's
 * arguments. The error returns are the render's exact
 * constants (~4, ~3 and 0xFFFFFFFF by path).
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ4 / adjudication-ij4.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081e6258(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081e85e0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_081e7abc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + 1024; _p++) *_p = 0;
    if (a0 == 0)
        return ~0x00000004u;
    uint32_t v = ext_081e6258(a0, a1, a2, a3);
    if (v == 0)
        return 0xFFFFFFFFu;
    uint32_t base = 0x14230368u;
    uint32_t f12 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)base + 12);
    if (f12 == 0)
        return 0xFFFFFFFFu;
    uint32_t idx = *(volatile uint32_t *)((uint8_t *)(uintptr_t)base + 20);
    if (idx == 0)
        return 0xFFFFFFFFu;
    uint32_t p24 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)base + 24);
    uint32_t p28 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)base + 28);
    uint32_t cur = *(volatile uint32_t *)((uint8_t *)(uintptr_t)p28
                                         + (idx << 2));
    uint32_t prev = *(volatile uint32_t *)((uint8_t *)(uintptr_t)p28
                                          + (idx << 2) - 4);
    uint32_t diff = cur - prev;
    if (p24 >= diff)
        return ~0x00000003u;
    uint32_t base32 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)base + 32);
    uint32_t s = prev + p24;
    uint32_t h0 = *(volatile uint16_t *)((uint8_t *)(uintptr_t)base32
                                        + (s << 2));
    uint32_t h1 = *(volatile uint16_t *)((uint8_t *)(uintptr_t)base32
                                        + (s << 2) + 2);
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)base + 24) = p24 + 1;
    uint32_t addr = 0x0000001Cu * h0
        + *(volatile uint32_t *)((uint8_t *)(uintptr_t)base + 8);
    uint32_t total = *(volatile uint32_t *)((uint8_t *)(uintptr_t)addr + 16)
        + (h1 + (h1 << 2));
    uint32_t b2 = *(volatile uint16_t *)((uint8_t *)(uintptr_t)total + 2);
    uint32_t b1 = *(volatile uint8_t *)((uint8_t *)(uintptr_t)total + 1);
    *(volatile uint32_t *)(_frame + 980) = h0;
    *(volatile uint32_t *)(_frame + 968) = 0x00000014u;
    ext_081e85e0(h0, b1, b2,
                 (uint32_t)(uintptr_t)(_frame + 968) + 0x00000014u);
    uint32_t r2 = *(volatile uint16_t *)(_frame + 992)
        + *(volatile uint8_t *)(_frame + 994) + 0x00000014u;
    *(volatile uint32_t *)(_frame + 968) = *(volatile uint8_t *)(_frame + 995);
    ext_081e85e0(*(volatile uint32_t *)(_frame + 980),
                 *(volatile uint8_t *)(_frame + 989), r2, a0);
    return 0;
}

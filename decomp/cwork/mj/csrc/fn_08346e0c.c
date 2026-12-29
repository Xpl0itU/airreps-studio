/*
 * app_fn_08346E0C -- S865 stock function at 0x08346e0c.
 *
 * Task IJ3 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block. The render's frame stores are
 * dead saves, so the frame is dropped. The counter update
 * is its IT/ITT arms under the unsigned (a2 & 0xFFFF) <= 8
 * test; the final call takes the counter base and the
 * incremented count on that path, and a1/a2 otherwise, as
 * the render's registers flow. Returns a0 + 0x18.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ3 / adjudication-ij3.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08345c6a(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08345c7a(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083661f8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_08346e0c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t obj = ext_083661f8(a2, a1, a2, a3);
    uint32_t hdr = obj + 4u;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)a0 + 8) = 0u;
    *(volatile uint32_t *)(uintptr_t)a0 = a0;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)a0 + 4) = a0;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)a0 + 12) = hdr;
    ext_08345c6a(obj, a1, a2, 0u);
    uint32_t c = *(volatile uint32_t *)((uint8_t *)(uintptr_t)obj + 12);
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)obj + 12) = c + 1u;
    uint32_t n = *(volatile uint32_t *)((uint8_t *)(uintptr_t)obj + 4);
    *(volatile uint32_t *)(uintptr_t)a0 = n;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)a0 + 4) = hdr;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)n + 4) = a0;
    uint32_t lo = a2 & 0xFFFFu;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)obj + 4) = a0;
    uint32_t c1 = a1, c2 = a2;
    if (lo <= 8u) {
        const uint32_t base = 0x04024B74u;
        uint32_t cnt = *(volatile uint32_t *)((uint8_t *)(uintptr_t)base
                                              + (lo << 2));
        cnt += 1u;
        *(volatile uint32_t *)((uint8_t *)(uintptr_t)base + (lo << 2)) =
            cnt;
        c1 = base;
        c2 = cnt;
    }
    uint32_t merged = a2 | (a1 << 16);
    ext_08345c7a(obj, c1, c2, lo);
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)a0 + 16) = a3;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)a0 + 20) = merged;
    return a0 + 0x18u;
}

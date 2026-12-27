/*
 * app_fn_0826BC54 -- S865 stock function at 0x0826bc54.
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

uint32_t ext_08281ea4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0829688c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082968cc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0829728c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_0826bc54(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t t = ext_0829728c(ext_0829688c(a0, a1, a2, a3), a1, a2, a3);
    uint32_t r2v, r3v;
    if (t == 0) {
        uint32_t p = *(volatile uint32_t *)(uintptr_t)0x142416FCu;
        uint32_t q = *(volatile uint32_t *)(uintptr_t)0x14241898u;
        ext_08281ea4(p + 0x24u, q, t, 0x142416FCu);
        uint32_t g = *(volatile uint32_t *)(uintptr_t)0x14241898u;
        *(volatile uint32_t *)(uintptr_t)g = g;
        r2v = t;
        r3v = 0x142416FCu;
    } else {
        uint32_t pp = *(volatile uint32_t *)(uintptr_t)0x142416FCu;
        *(volatile uint32_t *)((uint8_t *)(uintptr_t)pp + 36) = pp + 0x24u;
        uint32_t dst = *(volatile uint32_t *)(uintptr_t)0x14241898u;
        *(volatile uint8_t *)(uintptr_t)dst = 0u;
        *(volatile uint8_t *)((uint8_t *)(uintptr_t)dst + 1) = 0u;
        *(volatile uint8_t *)((uint8_t *)(uintptr_t)dst + 2) = 0u;
        *(volatile uint8_t *)((uint8_t *)(uintptr_t)dst + 3) = 0u;
        *(volatile uint16_t *)((uint8_t *)(uintptr_t)dst + 4) = 0u;
        *(volatile uint16_t *)((uint8_t *)(uintptr_t)dst + 6) = 0u;
        uint32_t dst2 = *(volatile uint32_t *)(uintptr_t)0x142418B4u;
        *(volatile uint16_t *)((uint8_t *)(uintptr_t)dst2 + 4) = 0u;
        *(volatile uint16_t *)((uint8_t *)(uintptr_t)dst2 + 6) = 0u;
        *(volatile uint8_t *)(uintptr_t)dst2 = 0u;
        *(volatile uint8_t *)((uint8_t *)(uintptr_t)dst2 + 1) = 0u;
        *(volatile uint8_t *)((uint8_t *)(uintptr_t)dst2 + 2) = 0u;
        *(volatile uint8_t *)((uint8_t *)(uintptr_t)dst2 + 3) = 0u;
        r2v = dst2;
        r3v = 0;
    }
    return ext_082968cc(t, a1, r2v, r3v);
}

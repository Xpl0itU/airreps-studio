/*
 * app_fn_0820F2DC -- S865 stock function at 0x0820f2dc.
 *
 * Task IJ3 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block. The object pointer is
 * reloaded from *a0 before every store, as rendered. The
 * return value is the allocation result, or the second
 * log call's result when allocation returned 0.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ3 / adjudication-ij3.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08221fd0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08267e20(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_0820f2dc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    if (a0 == 0)
        ext_08267e20(0x0607341Cu + 0x51u, 0x0607341Cu, 0xE0u, a3);
    uint32_t p = ext_08221fd0(1u, a1, a2, a3);
    *(volatile uint32_t *)(uintptr_t)a0 = p;
    uint32_t ret = p;
    if (p == 0)
        ret = ext_08267e20(0x06073471u + 0x51u, 0x06073471u, 0xE3u, a3);
    uint32_t obj = *(volatile uint32_t *)(uintptr_t)a0;
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)obj + 18) = 6u;
    obj = *(volatile uint32_t *)(uintptr_t)a0;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)obj + 32) = 0x08210425u;
    obj = *(volatile uint32_t *)(uintptr_t)a0;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)obj + 36) = 0x08210379u;
    obj = *(volatile uint32_t *)(uintptr_t)a0;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)obj + 40) = 0x0820FC81u;
    obj = *(volatile uint32_t *)(uintptr_t)a0;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)obj + 44) = 0x0820FE65u;
    obj = *(volatile uint32_t *)(uintptr_t)a0;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)obj + 48) = 0x0820EED1u;
    return ret;
}

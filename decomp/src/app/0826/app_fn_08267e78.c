/*
 * app_fn_08267E78 -- S865 stock function at 0x08267E78.
 *
 * Task IJ (2026-12-27) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block. The render's stores back
 * into its own frame slots on the last path are never
 * reloaded and are not reproduced; its loads are kept, in
 * the render's order. The first path's return value is
 * the constant the render leaves in r0. Proof is the
 * fw-opt adjudication of this source (see RESULTS-IJ /
 * adjudication-ij.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0826774c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08267818(uint32_t, uint32_t, uint32_t, uint32_t,
                      uint32_t, uint32_t);

uint32_t fn_08267e78(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a1; (void)a2; (void)a3;
    uint32_t base = 0x14240558u;
    uint32_t w0 = *(volatile uint32_t *)(uintptr_t)base;
    if (w0 == 1u) {
        uint32_t w8 = *(volatile uint32_t *)(uintptr_t)(base + 8u);
        uint32_t w12 = *(volatile uint32_t *)(uintptr_t)(base + 12u);
        uint32_t w4 = *(volatile uint32_t *)(uintptr_t)(base + 4u);
        return ext_0826774c(0x0832A20Du, w4, w8, w12);
    }
    if (w0 != 2u && w0 != 3u)
        return a0;
    uint32_t w12 = *(volatile uint32_t *)(uintptr_t)(base + 12u);
    uint32_t w8 = *(volatile uint32_t *)(uintptr_t)(base + 8u);
    uint32_t v4 = *(volatile uint32_t *)(uintptr_t)(base + 4u);
    uint32_t v16 = *(volatile uint32_t *)(uintptr_t)(base + 16u);
    return ext_08267818(0u, v16, 3u, v4, w8, w12);
}

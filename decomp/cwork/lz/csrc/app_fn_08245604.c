/*
 * app_fn_08245604 -- S865 stock function at 0x08245604.
 *
 * Task IJ4 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: flag bookkeeping
 * dropped as scaffolding; behaviour transcribed block by
 * block. The render's frame record stores are dead
 * (never read back, no address escapes), so no frame is
 * retained. The return value is 0, as the render's tail
 * leaves it.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ4 / adjudication-ij4.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08244bec(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08244c20(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08244e84(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08244f34(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_08245604(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    ext_08244e84(0u, *(volatile uint8_t *)((uint8_t *)(uintptr_t)a0 + 162),
                 a2, a3);
    ext_08244f34(0u, *(volatile uint8_t *)((uint8_t *)(uintptr_t)a0 + 163),
                 0u, *(volatile uint8_t *)(uintptr_t)a0);
    ext_08244c20(0u, 0x00000001u, a1, 0u);
    return ext_08244bec(0u, 0x00000001u, a1, 0u);
}

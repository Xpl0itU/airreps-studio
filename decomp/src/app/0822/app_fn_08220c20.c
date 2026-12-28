/*
 * app_fn_08220C20 -- S865 stock function at 0x08220c20.
 *
 * Task IJ3 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block. The render's frame stores
 * are dead saves (no frame pointer escapes), so the frame
 * is dropped. The IT arm is the (t == 0) test.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ3 / adjudication-ij3.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081e640c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_08220c20(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t b = *(volatile uint8_t *)((uint8_t *)(uintptr_t)a0 + 6);
    uint32_t t = ext_081e640c(b + 0x1860u, a1, a2, a3);
    ext_08309260(0x08338C88u, 0x06084570u, 4u, a0);
    return (t == 0) ? 0u : 0x03FFFFF1u;
}

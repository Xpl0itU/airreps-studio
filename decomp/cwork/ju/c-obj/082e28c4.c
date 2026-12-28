/*
 * app_fn_082E28C4 -- S865 stock function at 0x082e28c4.
 *
 * Task IJ4 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: flag bookkeeping
 * dropped as scaffolding; behaviour transcribed block by
 * block. The render's frame spill slots are dead, so no
 * frame is retained. The fourth argument of the second
 * and third release calls is the 0 the render leaves in
 * the register after the first clear, transcribed
 * literally. The return value is the third field's
 * release result, or 0 when it was already clear.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ4 / adjudication-ij4.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08309150(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082e28c4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t p = *(volatile uint32_t *)((uint8_t *)(uintptr_t)a0 + 296);
    if (p != 0) {
        ext_08309150(p, a1, a2, a3);
        *(volatile uint32_t *)((uint8_t *)(uintptr_t)a0 + 296) = 0u;
    }
    p = *(volatile uint32_t *)((uint8_t *)(uintptr_t)a0 + 300);
    if (p != 0) {
        ext_08309150(p, a1, a2, 0u);
        *(volatile uint32_t *)((uint8_t *)(uintptr_t)a0 + 300) = 0u;
    }
    p = *(volatile uint32_t *)((uint8_t *)(uintptr_t)a0 + 304);
    if (p == 0)
        return 0;
    uint32_t r = ext_08309150(p, a1, a2, 0u);
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)a0 + 304) = 0u;
    return r;
}

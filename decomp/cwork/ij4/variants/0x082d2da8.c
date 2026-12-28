/*
 * app_fn_082D2DA8 -- S865 stock function at 0x082d2da8.
 *
 * Task IJ4 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: flag bookkeeping
 * dropped as scaffolding; behaviour transcribed block by
 * block. The render's frame spill slots are dead (their
 * restores are never used and the frame address never
 * escapes), so no frame is retained. Both halves reload
 * the fields they test, exactly as the render does, and
 * every callee's third argument is the entry a2.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ4 / adjudication-ij4.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08267dd4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d189e(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309bb0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082d2da8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a3;
    uint32_t obj = a1;
    if (*(volatile uint16_t *)((uint8_t *)(uintptr_t)obj + 8) != 0) {
        uint32_t w = *(volatile uint32_t *)((uint8_t *)(uintptr_t)obj + 12);
        if (w != 0)
            ext_08267dd4(0x0832E881u, 0x08330730u, 0x0365u, w);
        uint32_t v = ext_08309bb0(
            *(volatile uint16_t *)((uint8_t *)(uintptr_t)obj + 8),
            0x00000001u, a2, w);
        *(volatile uint32_t *)((uint8_t *)(uintptr_t)obj + 12) = v;
        if (v == 0)
            return 0;
        *(volatile uint16_t *)((uint8_t *)(uintptr_t)obj + 8) = (uint16_t)0;
    }
    if (*(volatile uint8_t *)((uint8_t *)(uintptr_t)obj + 16) == 0)
        return 1;
    uint32_t w2 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)obj + 36);
    if (w2 != 0)
        ext_08267dd4(0x0832E881u, 0x08330730u, 0x036Fu, w2);
    uint32_t v2 = ext_082d189e(a0,
        *(volatile uint8_t *)((uint8_t *)(uintptr_t)obj + 32), a2, w2);
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)obj + 36) = v2;
    if (v2 == 0)
        return 0;
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)obj + 16) = (uint8_t)0;
    return 1;
}

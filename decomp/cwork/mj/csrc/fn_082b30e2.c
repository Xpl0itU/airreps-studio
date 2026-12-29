/*
 * app_fn_082B30E2 -- S865 stock function at 0x082b30e2.
 *
 * Task IJ4 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: flag bookkeeping
 * dropped as scaffolding; behaviour transcribed block by
 * block. The render's frame spill slots are dead, so no
 * frame is retained. The return value is the
 * destination-plus-offset the render leaves in the return
 * register after the last loop step (dst + 36), tracked
 * explicitly here.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ4 / adjudication-ij4.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_082b30e2(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a2; (void)a3;
    uint32_t dst = *(volatile uint32_t *)((uint8_t *)(uintptr_t)a0 + 224);
    *(volatile uint16_t *)((uint8_t *)(uintptr_t)dst + 43) =
        *(volatile uint16_t *)((uint8_t *)(uintptr_t)a1 + 1);
    *(volatile uint16_t *)((uint8_t *)(uintptr_t)dst + 45) =
        *(volatile uint16_t *)((uint8_t *)(uintptr_t)a1 + 3);
    *(volatile uint16_t *)((uint8_t *)(uintptr_t)dst + 47) =
        *(volatile uint16_t *)((uint8_t *)(uintptr_t)a1 + 5);
    *(volatile uint16_t *)((uint8_t *)(uintptr_t)dst + 49) =
        *(volatile uint16_t *)((uint8_t *)(uintptr_t)a1 + 7);
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)dst + 55) =
        *(volatile uint8_t *)((uint8_t *)(uintptr_t)a1 + 9);
    uint32_t ret = a0;
    for (uint32_t i = 0; i != 6; i++) {
        uint32_t j = i + 4;
        ret = dst + (j << 2);
        *(volatile uint16_t *)((uint8_t *)(uintptr_t)ret + 3) =
            *(volatile uint16_t *)((uint8_t *)(uintptr_t)
                (a1 + (j << 1)) + 4);
    }
    uint32_t b = *(volatile uint8_t *)((uint8_t *)(uintptr_t)dst + 1);
    b = (b & ~0x00000006u) | 0x00000006u;
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)dst + 1) = (uint8_t)b;
    return ret;
}

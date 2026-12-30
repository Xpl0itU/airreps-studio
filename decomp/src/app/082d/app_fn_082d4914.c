/*
 * app_fn_082D4914 -- S865 stock function at 0x082d4914.
 *
 * Task IJ4 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: flag bookkeeping
 * dropped as scaffolding; behaviour transcribed block by
 * block. The render's frame slots are dead spills (two
 * mid-body stores are never read back and no frame
 * address escapes), so no frame is retained and the two
 * loads that fed only those stores are dropped with them.
 * The field copies into the destination record are
 * transcribed in the render's order, odd offsets
 * included. The return value is the second argument.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ4 / adjudication-ij4.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fd344(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d11a0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082d4914(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a2; (void)a3;
    uint32_t src = *(volatile uint32_t *)((uint8_t *)(uintptr_t)a0 + 684);
    uint32_t dst = *(volatile uint16_t *)(uintptr_t)a1 + a1;
    ext_081fd344(0u, 0x060CB80Bu, 0x00000003u,
                 *(volatile uint16_t *)(uintptr_t)
                     *(volatile uint32_t *)((uint8_t *)(uintptr_t)src + 8));
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)dst + 2) = (uint8_t)0x00000009u;
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)dst + 4) = (uint8_t)0x00000010u;
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)dst + 3) = (uint8_t)0u;
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)dst + 6) = (uint8_t)0x00000017u;
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)dst + 7) = (uint8_t)0u;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)dst + 8) =
        *(volatile uint32_t *)((uint8_t *)(uintptr_t)src + 28);
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)dst + 12) =
        *(volatile uint8_t *)((uint8_t *)(uintptr_t)src + 14);
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)dst + 13) =
        *(volatile uint8_t *)((uint8_t *)(uintptr_t)src + 17);
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)dst + 14) =
        *(volatile uint8_t *)((uint8_t *)(uintptr_t)src + 18);
    *(volatile uint16_t *)((uint8_t *)(uintptr_t)dst + 15) =
        *(volatile uint16_t *)((uint8_t *)(uintptr_t)src + 20);
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)dst + 17) =
        *(volatile uint8_t *)((uint8_t *)(uintptr_t)src + 19);
    *(volatile uint16_t *)((uint8_t *)(uintptr_t)dst + 18) =
        *(volatile uint16_t *)((uint8_t *)(uintptr_t)src + 22);
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)dst + 21) =
        *(volatile uint8_t *)((uint8_t *)(uintptr_t)src + 12);
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)dst + 20) =
        *(volatile uint8_t *)((uint8_t *)(uintptr_t)src + 24);
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)dst + 22) =
        *(volatile uint8_t *)((uint8_t *)(uintptr_t)src + 13);
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)dst + 23) =
        *(volatile uint8_t *)((uint8_t *)(uintptr_t)src + 15);
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)dst + 24) =
        *(volatile uint8_t *)((uint8_t *)(uintptr_t)src + 16);
    uint32_t inner = *(volatile uint16_t *)(uintptr_t)
            *(volatile uint32_t *)((uint8_t *)(uintptr_t)src + 8);
    *(volatile uint16_t *)((uint8_t *)(uintptr_t)dst + 25) =
        (uint16_t)inner;
    return ext_082d11a0(a1, 6u, 0x17u, inner);
}

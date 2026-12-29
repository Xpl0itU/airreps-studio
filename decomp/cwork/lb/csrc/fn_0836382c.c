/*
 * app_fn_0836382C -- S865 stock function at 0x0836382c.
 *
 * Task IJ4 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: flag bookkeeping
 * dropped as scaffolding; behaviour transcribed block by
 * block. The body toggles register bits at the fixed base
 * (each set and clear is a separate load-modify-store, as
 * the render does), then writes the two computed fields.
 * The return value is the first argument, untouched.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ4 / adjudication-ij4.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_0836382c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a1; (void)a2; (void)a3;
    uint32_t base = 0xB0010000u;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)base + 1372) =
        *(volatile uint32_t *)((uint8_t *)(uintptr_t)base + 1372)
        | 0x00000002u;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)base + 1372) =
        *(volatile uint32_t *)((uint8_t *)(uintptr_t)base + 1372)
        & ~0x00000002u;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)base + 1416) =
        *(volatile uint32_t *)((uint8_t *)(uintptr_t)base + 1416)
        | 0x00000020u;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)base + 1416) =
        *(volatile uint32_t *)((uint8_t *)(uintptr_t)base + 1416)
        & ~0x00000020u;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)base + 1416) =
        *(volatile uint32_t *)((uint8_t *)(uintptr_t)base + 1416)
        | 0x00000080u;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)base + 1416) =
        *(volatile uint32_t *)((uint8_t *)(uintptr_t)base + 1416)
        & ~0x00000080u;
    uint32_t b = *(volatile uint8_t *)((uint8_t *)(uintptr_t)a0 + 22);
    uint32_t prod = (((b - 1) & 0x001FFFFFu) * 0x000004E2u) & 0x001FFFFFu;
    uint32_t old = *(volatile uint32_t *)((uint8_t *)(uintptr_t)base + 1328);
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)base + 1328) =
        (old & ~0x001FFFFFu) | prod;
    uint32_t v = *(volatile uint32_t *)((uint8_t *)(uintptr_t)base + 1328);
    uint32_t old2 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)base + 1332);
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)base + 1332) =
        (old2 & ~0x001FFFFFu) | ((v + 0x000000C8u) & 0x001FFFFFu);
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)base + 1416) =
        *(volatile uint32_t *)((uint8_t *)(uintptr_t)base + 1416)
        | 0x00000002u;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)base + 1368) =
        *(volatile uint32_t *)((uint8_t *)(uintptr_t)base + 1368)
        | 0x00000002u;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)base + 1372) =
        *(volatile uint32_t *)((uint8_t *)(uintptr_t)base + 1372)
        | 0x00000001u;
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)base + 1310) = (uint8_t)1u;
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)base + 1311) = (uint8_t)1u;
    return a0;
}

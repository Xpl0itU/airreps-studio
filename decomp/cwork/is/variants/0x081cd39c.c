/*
 * hw_channel_kick_wait_clear__081cd39c -- S865 stock function at 0x081cd39c.
 *
 * Task IJ4 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: flag bookkeeping
 * dropped as scaffolding; behaviour transcribed block by
 * block. The render touches no frame slot, so no frame is
 * retained. The poll loop is the render's: it spins while
 * the status word at 0xA2130C00 + 32 has any of the mask
 * bits set.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ4 / adjudication-ij4.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t hw_channel_kick_wait_clear__081cd39c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a1; (void)a2; (void)a3;
    uint32_t reg = (a0 + 0x00A20000u + 0x00001300u) << 8;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)reg + 12) = 0u;
    *(volatile uint32_t *)(uintptr_t)reg = 0u;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)reg + 4) = 0x00000001u;
    uint32_t mask = 1u << (a0 & 0xFFu);
    while ((*(volatile uint32_t *)((uint8_t *)(uintptr_t)0xA2130C00u + 32)
            & mask) != 0) {
    }
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)reg + 8) = 0x00000010u;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)reg + 20) = 0x00000001u;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)reg + 28) = 0xFFFFFFFFu;
    return mask;
}

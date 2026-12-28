/*
 * record_field_product_sum__082b7c4c -- S865 stock function at 0x082b7c4c.
 *
 * Task IJ3 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block. Pure arithmetic over the
 * argument record; the branch selects the product's tail
 * term (prod + w40 when the byte at +3 is non-zero, else
 * prod - w40), as rendered.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ3 / adjudication-ij3.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t record_field_product_sum__082b7c4c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a1; (void)a2; (void)a3;
    uint32_t h14 = *(volatile uint16_t *)((uint8_t *)(uintptr_t)a0 + 14);
    uint32_t b5 = *(volatile uint8_t *)((uint8_t *)(uintptr_t)a0 + 5);
    uint32_t w40 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)a0 + 40);
    uint32_t prod = h14 * 0x4E2u;
    uint32_t b8 = *(volatile uint8_t *)((uint8_t *)(uintptr_t)a0 + 8);
    uint32_t diff = b8 - b5;
    uint32_t b7 = *(volatile uint8_t *)((uint8_t *)(uintptr_t)a0 + 7);
    uint32_t prod2 = diff * b7;
    uint32_t w48 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)a0 + 48);
    uint32_t acc = prod * prod2 + w48;
    uint32_t b3 = *(volatile uint8_t *)((uint8_t *)(uintptr_t)a0 + 3);
    uint32_t tail = (b3 != 0) ? prod + w40 : prod - w40;
    return acc + tail;
}

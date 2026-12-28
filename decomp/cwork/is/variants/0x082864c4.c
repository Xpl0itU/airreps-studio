/*
 * parse_header_fields__082864c4 -- S865 stock function at 0x082864c4.
 *
 * Task IJ4 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: flag bookkeeping and
 * the IT arms transcribed as the explicit low-bit cases
 * (both store arms write the same halfword; the pointer
 * field takes +4 when the low bit is clear, +3 when set).
 * The render's frame spill slots are dead, so no frame is
 * retained. The return value is 0.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ4 / adjudication-ij4.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t parse_header_fields__082864c4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a3;
    *(volatile uint8_t *)(uintptr_t)a0 =
        *(volatile uint8_t *)(uintptr_t)a1;
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)a0 + 1) =
        *(volatile uint8_t *)((uint8_t *)(uintptr_t)a1 + 1);
    uint32_t c = *(volatile uint8_t *)((uint8_t *)(uintptr_t)a1 + 2);
    uint32_t v = c >> 1;
    uint32_t src;
    if ((c & 0x00000001u) == 0) {
        v |= *(volatile uint8_t *)((uint8_t *)(uintptr_t)a1 + 3) << 7;
        src = a1 + 4;
    } else {
        src = a1 + 3;
    }
    *(volatile uint16_t *)((uint8_t *)(uintptr_t)a0 + 2) = (uint16_t)v;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)a0 + 4) = src;
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)a0 + 8) =
        *(volatile uint8_t *)((uint8_t *)(uintptr_t)(a2 + a1) - 1);
    return 0;
}

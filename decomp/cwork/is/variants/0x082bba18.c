/*
 * bitmap_test_and_set__082bba18 -- S865 stock function at 0x082bba18.
 *
 * Task IJ4 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: flag bookkeeping and
 * the IT-block scaffolding transcribed to the plain
 * conditional they evaluate to; behaviour transcribed
 * block by block. The render touches no frame slot, so no
 * frame is retained. The tested bit is bit (a1 - 1) & 7 of
 * the byte at a0 + ((a1 - 1) >> 3 & 0x1F) + 796: if it is
 * set the function returns 0; otherwise it sets the bit
 * in place and returns 1.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ4 / adjudication-ij4.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t bitmap_test_and_set__082bba18(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a2; (void)a3;
    uint32_t d = a1 - 1u;
    uint32_t idx = ((d >> 3) & 0x0000001Fu) + a0;
    uint32_t sh = d & 0x00000007u;
    uint32_t byte = *(volatile uint8_t *)((uint8_t *)(uintptr_t)idx + 796);
    uint32_t top = (uint32_t)((int32_t)byte >> (sh & 0xFFu)) << 0x1Fu;
    if ((int32_t)top < 0)
        return 0;
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)idx + 796) =
        (uint8_t)((1u << (sh & 0xFFu)) | byte);
    return 1u;
}

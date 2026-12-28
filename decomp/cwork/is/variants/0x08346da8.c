/*
 * hw_timestamp_pair_advance__08346da8 -- S865 stock function at 0x08346da8.
 *
 * Task IJ4 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: flag bookkeeping
 * dropped as scaffolding; behaviour transcribed block by
 * block. The render spills the two arguments to the frame
 * and reads them straight back; the values are used
 * directly here and no frame is retained. The two
 * conditional adjustments are the render's IT arms on
 * the unsigned (total > 0x09C3) test. The return value is
 * the first argument, unchanged.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ4 / adjudication-ij4.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t hw_timestamp_pair_advance__08346da8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a2; (void)a3;
    uint32_t sum = *(volatile uint32_t *)((uint8_t *)(uintptr_t)0xB0010000u
                                          + 260) + a0;
    uint32_t tot = *(volatile uint16_t *)((uint8_t *)(uintptr_t)0xB0010000u
                                          + 264) + (uint16_t)a1;
    int over = (tot > 0x000009C3u);
    if (over)
        sum += 4;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)0xB0000000u + 260) =
        sum & ~0x00000003u;
    if (over)
        tot -= 0x000009C4u;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)0xB0000000u + 264) = tot;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)0xB0000000u + 268) =
        0x00000001u;
    return a0;
}

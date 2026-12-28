/*
 * app_fn_08230BC2 -- S865 stock function at 0x08230bc2.
 *
 * Task IJ6 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: behaviour transcribed
 * block by block. The render's frame spill slots are dead,
 * so no frame is retained. A decimal parser: it reads a1
 * digits from the string at a0, weighting each digit by
 * 10^(remaining-1) and accumulating; a non-digit byte
 * (after the -0x30, low-byte > 9 test) returns 0.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ6 / adjudication-ij6.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_08230bc2(uint32_t str, uint32_t ndigits, uint32_t arg2, uint32_t arg3)
{
    (void)arg2; (void)arg3;
    uint32_t p = str - 1;
    uint32_t lim = ndigits - 1;
    uint32_t acc = 0;
    for (;;) {
        if (lim + 1 == 0)
            return acc;
        p += 1;
        uint32_t d = *(volatile uint8_t *)(uintptr_t)p - 0x30u;
        if ((d & 0xFFu) > 9u)
            return 0;
        uint32_t t = d;
        for (uint32_t k = 0; k < lim; k++)
            t *= 10u;
        acc += t;
        lim -= 1;
    }
}

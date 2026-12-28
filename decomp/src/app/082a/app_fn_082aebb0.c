/*
 * app_fn_082AEBB0 -- S865 stock function at 0x082aebb0.
 *
 * Task IJ6 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: behaviour transcribed
 * block by block. The render's frame spill slots are dead,
 * so no frame is retained. Mode dispatch on the entry
 * mode: modes 0 and 1 write a fixed byte/word pair to the
 * output record; modes 2 and 3 first call ext_082aeb7c
 * and only write the pair (mode 2 writes mode 0's pair,
 * mode 3 writes mode 1's) when it does not return 1;
 * a mode above 3 exits with the constant 0x0832E881.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ6 / adjudication-ij6.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082aeb7c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082aebb0(uint32_t mode, uint32_t out, uint32_t arg2, uint32_t arg3)
{
    if (mode > 3)
        return 0x0832E881u;
    switch (mode) {
    case 0:
        *(volatile uint8_t *)(uintptr_t)out = 0;
        *(volatile uint32_t *)(uintptr_t)(out + 4) = 0xB0010300u;
        return 0;
    case 1:
        *(volatile uint8_t *)(uintptr_t)out = 1;
        *(volatile uint32_t *)(uintptr_t)(out + 4) = 0x142424C7u;
        return 1;
    case 2: {
        uint32_t res = ext_082aeb7c(out, out, arg2, arg3);
        if (res == 1)
            return res;
        *(volatile uint8_t *)(uintptr_t)out = 0;
        *(volatile uint32_t *)(uintptr_t)(out + 4) = 0xB0010300u;
        return res;
    }
    default: {
        uint32_t res = ext_082aeb7c(out, out, arg2, arg3);
        if (res == 1)
            return res;
        *(volatile uint8_t *)(uintptr_t)out = 1;
        *(volatile uint32_t *)(uintptr_t)(out + 4) = 0x142424C7u;
        return res;
    }
    }
}

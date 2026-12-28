/*
 * app_fn_08239004 -- S865 stock function at 0x08239004.
 *
 * Task IJ6 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: behaviour transcribed
 * block by block. The render's frame slots only model the
 * preservation of a3 across the calls, so no frame is
 * retained. If the byte at obj+1 is nonzero the function
 * returns obj unchanged; otherwise it zeroes the first
 * two words of the output record and issues two
 * ext_082665c0 calls against out+0xC and out+0x24,
 * returning the second call's result. The entry a2 is
 * overwritten before it is read.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ6 / adjudication-ij6.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082665c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_08239004(uint32_t obj, uint32_t out, uint32_t arg2, uint32_t arg3)
{
    (void)arg2;
    if (*(volatile uint8_t *)(uintptr_t)(obj + 1) != 0)
        return obj;
    *(volatile uint32_t *)(uintptr_t)out = 0;
    *(volatile uint32_t *)(uintptr_t)(out + 4) = 0;
    ext_082665c0(out + 0xCu, 0, 0x18u, arg3);
    return ext_082665c0(out + 0x24u, 0, 0xCu, arg3);
}

/*
 * app_fn_082CE492 -- S865 stock function at 0x082ce492.
 *
 * Task IJ6 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: behaviour transcribed
 * block by block. The render's frame spill slots are dead,
 * so no frame is retained. After a classification call to
 * ext_0829b5ce on the record's +4 byte, a 0x1E tag byte is
 * written at the offset given by the destination's first
 * halfword and the record's +656 halfword is copied two
 * bytes past it; the destination is returned. The entry
 * a2 is overwritten before it is read.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ6 / adjudication-ij6.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0829b5ce(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082ce492(uint32_t rec, uint32_t dst, uint32_t arg2, uint32_t arg3)
{
    (void)arg2;
    ext_0829b5ce(*(volatile uint8_t *)(uintptr_t)(rec + 4), 0, dst, arg3);
    uint32_t len = *(volatile uint16_t *)(uintptr_t)dst;
    *(volatile uint8_t *)(uintptr_t)(dst + len) = 0x1Eu;
    *(volatile uint16_t *)(uintptr_t)(dst + len + 2) =
        *(volatile uint16_t *)(uintptr_t)(rec + 656);
    return dst;
}

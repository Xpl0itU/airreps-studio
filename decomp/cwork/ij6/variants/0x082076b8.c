/*
 * app_fn_082076B8 -- S865 stock function at 0x082076b8.
 *
 * Task IJ6 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: behaviour transcribed
 * block by block. The render's frame spill slots are dead,
 * so no frame is retained. It increments the record's
 * +26 byte (wrapping) and clears +27, then compares the
 * byte at the +72 pointer + 25 against the incremented
 * value: above it, it logs through ext_08309260 (id
 * 0x06068CD4) and stores 5 at +16; otherwise it logs (id
 * 0x06068D4C) and stores 7 at +16. Returns the record.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ6 / adjudication-ij6.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082076b8(uint32_t rec, uint32_t arg1, uint32_t arg2, uint32_t arg3)
{
    (void)arg1; (void)arg2; (void)arg3;
    uint32_t nb = (*(volatile uint8_t *)(uintptr_t)(rec + 26) + 1u) & 0xFFu;
    uint32_t p = *(volatile uint32_t *)(uintptr_t)(rec + 72);
    *(volatile uint8_t *)(uintptr_t)(rec + 26) = (uint8_t)nb;
    *(volatile uint8_t *)(uintptr_t)(rec + 27) = 0;
    uint32_t b25 = *(volatile uint8_t *)(uintptr_t)(p + 25);
    uint32_t code;
    if (b25 > nb) {
        ext_08309260(0x08338CC0u, 0x06068CD4u, 1, nb);
        code = 5;
    } else {
        ext_08309260(0x08338CC0u, 0x06068D4Cu, 0, nb);
        code = 7;
    }
    *(volatile uint32_t *)(uintptr_t)(rec + 16) = code;
    return rec;
}

/*
 * app_fn_082A9CF8 -- S865 stock function at 0x082a9cf8.
 *
 * Task IJ6 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: behaviour transcribed
 * block by block. The render's frame spill slots are dead
 * (restores reload the stored values into registers the
 * epilogue discards), so no frame is retained. Looks up the
 * record for id 0x204A; on success it patches the byte at
 * record+6 to 2 and notifies two listeners, returning 0;
 * on lookup failure it returns 1.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ6 / adjudication-ij6.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082abc2c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082abdb2(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309150(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082a9cf8(uint32_t obj, uint32_t arg1, uint32_t arg2, uint32_t arg3)
{
    (void)arg1;
    uint32_t base = ext_082abdb2(0x204Au, 2u, arg2, arg3);
    if (base == 0)
        return 1;
    uint32_t field = base + *(volatile uint16_t *)(uintptr_t)base;
    *(volatile uint8_t *)(uintptr_t)(field + 6) = 2;
    ext_08309150(obj, 2u, 2u, field);
    ext_082abc2c(base, 2u, 2u, field);
    return 0;
}

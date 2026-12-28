/*
 * app_fn_08265CE4 -- S865 stock function at 0x08265ce4.
 *
 * Task IJ6 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: behaviour transcribed
 * block by block. The render's frame slots are a
 * write-only staging area for the record's first bytes,
 * so no frame is retained. A null record returns 3;
 * otherwise the record is logged through ext_08309260
 * (byte at +6), its +7 byte is cleared, and 0 is
 * returned. Entry a1/a2/a3 are never read.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ6 / adjudication-ij6.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_08265ce4(uint32_t rec, uint32_t arg1, uint32_t arg2, uint32_t arg3)
{
    (void)arg1; (void)arg2; (void)arg3;
    if (rec == 0)
        return 3;
    ext_08309260(0x08339414u, 0x060C1E2Fu, 7,
                 *(volatile uint8_t *)(uintptr_t)(rec + 6));
    *(volatile uint8_t *)(uintptr_t)(rec + 7) = 0;
    return 0;
}

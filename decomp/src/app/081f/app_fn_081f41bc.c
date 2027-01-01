/*
 * app_fn_081F41BC -- S865 stock function at 0x081f41bc.
 *
 * Task IJ4 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: flag bookkeeping
 * dropped as scaffolding; behaviour transcribed block by
 * block. The render's frame record stores are dead
 * (never read back), so no frame is retained. The
 * function returns its first argument only for the two
 * accepted halfword values under the 0x5A type byte, and
 * 0 otherwise.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ4 / adjudication-ij4.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081f3ff8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081f4050(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_081f41bc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a1; (void)a3;
    uint32_t b = *(volatile uint8_t *)((uint8_t *)(uintptr_t)a0 + 1);
    ext_08309260(0x083393DCu, 0x0602476Bu, 0x00000003u, b);
    if (b != 0x0000005Au)
        return 0;
    uint32_t h = *(volatile uint16_t *)((uint8_t *)(uintptr_t)a0 + 4);
    /* OC Phase 1 (NX R1 F13): stock tail-branches on the
     * accepted headers to the real processors with
     * (a0, a2, 3, h) — r1 is the saved entry a2, r2 the
     * log call's 3, r3 the header halfword; restore them. */
    if (h == 0x00000210u)
        return ext_081f4050(a0, a2, 0x00000003u, h);
    if (h == 0x00000211u)
        return ext_081f3ff8(a0, a2, 0x00000003u, h);
    return 0;
}

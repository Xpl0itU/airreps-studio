/*
 * app_fn_082DDBC4 -- S865 stock function at 0x082ddbc4.
 *
 * Task IJ6 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: behaviour transcribed
 * block by block. The render's frame spill slots are dead,
 * so no frame is retained. A two-shot probe around the
 * flag byte at 0x14245CDE: when the first ext_082d5294
 * succeeds and the flag is clear, it sets the flag and
 * returns 1; otherwise it probes again with the first
 * result (returning a nonzero second result), and clears
 * a set flag before returning 0.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ6 / adjudication-ij6.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082d5294(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082ddbc4(uint32_t arg0, uint32_t arg1, uint32_t arg2, uint32_t arg3)
{
    uint32_t v = ext_082d5294(arg0, arg1, arg2, arg3);
    if (v != 0 && *(volatile uint8_t *)(uintptr_t)0x14245CDEu == 0) {
        *(volatile uint8_t *)(uintptr_t)0x14245CDEu = 1;
        return 1;
    }
    uint32_t v2 = ext_082d5294(v, arg1, arg2, arg3);
    if (v2 != 0)
        return v2;
    if (*(volatile uint8_t *)(uintptr_t)0x14245CDEu != 0)
        *(volatile uint8_t *)(uintptr_t)0x14245CDEu = 0;
    return 0;
}

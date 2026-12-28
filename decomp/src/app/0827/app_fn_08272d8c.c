/*
 * app_fn_08272D8C -- S865 stock function at 0x08272d8c.
 *
 * Task IJ6 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: behaviour transcribed
 * block by block. The render's frame spill slots are dead,
 * so no frame is retained. It logs through ext_081fc2e4,
 * then returns 0x03FFFFF5 when the byte at 0x14241518 +
 * 348 is zero, and 3 otherwise.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ6 / adjudication-ij6.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc2e4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_08272d8c(uint32_t arg0, uint32_t arg1, uint32_t arg2, uint32_t arg3)
{
    (void)arg0; (void)arg1; (void)arg2;
    ext_081fc2e4(0x0830F803u, 0x06049088u, 0, arg3);
    if (*(volatile uint8_t *)(uintptr_t)(0x14241518u + 348) == 0)
        return 0x03FFFFF5u;
    return 3;
}

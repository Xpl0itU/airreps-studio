/*
 * app_fn_081F1BE0 -- S865 stock function at 0x081f1be0.
 *
 * Task IJ6 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: behaviour transcribed
 * block by block. The frame is retained: the zeroed word
 * pair at _frame + 1000 is handed to the first
 * ext_0820e03c call. The output byte is set to 1 only
 * when the entry code equals 0x40 and the second
 * ext_0820e03c call (against the entry buffer) does not
 * return 0x03FFFFF1; in every other case it is 0. The
 * function returns 0. The entry a3 is overwritten before
 * it is read.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ6 / adjudication-ij6.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0820e03c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_081f1be0(uint32_t code, uint32_t out, uint32_t buf, uint32_t arg3)
{
    (void)arg3;
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + 1024; _p++) *_p = 0;
    if (code != 0x40u) {
        *(volatile uint8_t *)(uintptr_t)out = 0;
        return 0;
    }
    *(volatile uint8_t *)(uintptr_t)out = 1;
    ext_0820e03c((uint32_t)(uintptr_t)(_frame + 1000), 0, 0, 1);
    if (ext_0820e03c(buf, 0, 0x1FBD0u, 1) == 0x03FFFFF1u)
        *(volatile uint8_t *)(uintptr_t)out = 0;
    return 0;
}

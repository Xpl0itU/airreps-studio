/*
 * app_fn_08285CD8 -- S865 stock function at 0x08285cd8.
 *
 * Task IJ6 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: behaviour transcribed
 * block by block. The render's frame spill slots are dead,
 * so no frame is retained. It probes the record through
 * ext_08286f48 (the +24 byte, the +16 word, tag 0x53): a
 * zero result sets the +26 byte to 4 and returns 0; the
 * specific result 0x03FFFFF2 runs ext_08286714 and
 * returns 0; any other result is returned as-is.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ6 / adjudication-ij6.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08286714(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08286f48(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_08285cd8(uint32_t rec, uint32_t arg1, uint32_t arg2, uint32_t arg3)
{
    (void)arg1; (void)arg2;
    uint32_t v = ext_08286f48(*(volatile uint8_t *)(uintptr_t)(rec + 24),
                              *(volatile uint32_t *)(uintptr_t)(rec + 16),
                              0x53u, arg3);
    if (v == 0) {
        *(volatile uint8_t *)(uintptr_t)(rec + 26) = 4;
        return 0;
    }
    if (v == 0x03FFFFF2u) {
        ext_08286714(rec, 0x082858A5u, 0x53u, 0x03FFFFF2u);
        return 0;
    }
    return v;
}

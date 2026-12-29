/*
 * app_fn_081F061C -- S865 stock function at 0x081f061c.
 *
 * Task IJ2 (2026-12-27) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ2 / adjudication-ij2.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081effd4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081f0514(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_081f061c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a3;
    uint32_t g = *(volatile uint32_t *)(uintptr_t)0x14230E48u;
    uint32_t ret = ext_081effd4(a0, a1, a2, 0x14230E48u);
    if (g == 0 || a0 == 0) return 0x0Bu;
    if (ext_081f0514(0u, a1, a2, 0x14230E48u) == 0) return 0x09u;
    if (ret == 1u) {
        *(volatile uint8_t *)((uint8_t *)(uintptr_t)g + 15) = (uint8_t)ret;
        return 0u;
    }
    return (ret == 3u) ? 0u : 1u;
}

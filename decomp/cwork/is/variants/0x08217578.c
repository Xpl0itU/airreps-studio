/*
 * app_scan_entries_any_flagged_active__08217578 -- S865 stock function at 0x08217578.
 *
 * Task IJ4 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: flag bookkeeping
 * dropped as scaffolding; behaviour transcribed block by
 * block. The render's frame record store is dead, so no
 * frame is retained. The render's shift test on the
 * halfword flag is its bit-1 test (<< 0x1E sign),
 * transcribed as the signed test on the shifted value.
 * The return value is the found flag, also logged.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ4 / adjudication-ij4.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082186b0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t scan_entries_any_flagged_active__08217578(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t base = ext_082186b0(a0, a1, a2, a3);
    uint32_t p = base + 0x000001D8u;
    uint32_t end = base + 0x00000718u;
    uint32_t found = 0;
    while (p != end) {
        if ((int32_t)(*(volatile uint16_t *)((uint8_t *)(uintptr_t)p + 10)
                      << 0x1E) < 0
            && *(volatile uint32_t *)((uint8_t *)(uintptr_t)p + 112) != 0) {
            found = 1;
            break;
        }
        p += 0x000000A8u;
    }
    ext_08309260(0x08339484u, 0x0607A594u, 0x00000002u, found);
    return found;
}

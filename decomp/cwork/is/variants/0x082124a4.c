/*
 * find_record_by_mask__082124a4 -- S865 stock function at 0x082124a4.
 *
 * Task IJ4 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: flag bookkeeping
 * dropped as scaffolding; behaviour transcribed block by
 * block. The render's frame spill slot is dead, so no
 * frame is retained. The scan walks four records of
 * stride 0xAC from 0x14232D58, testing the same mask
 * field the entry test uses; the entry value itself is
 * skipped when it equals the record pointer.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ4 / adjudication-ij4.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08212ec4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t find_record_by_mask__082124a4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t v = ext_08212ec4(a0, a1, a2, a3);
    if (v != 0) {
        uint32_t h = *(volatile uint16_t *)((uint8_t *)(uintptr_t)v + 18);
        if ((a0 & h) != 0)
            return v;
    }
    uint32_t p = 0x14232D58u;
    for (uint32_t i = 0; ; i++, p += 0x000000ACu) {
        if (i == 4u)
            return 0;
        if (v != p) {
            uint32_t h = *(volatile uint16_t *)((uint8_t *)(uintptr_t)p + 18);
            if ((a0 & h) != 0)
                return p;
        }
    }
}

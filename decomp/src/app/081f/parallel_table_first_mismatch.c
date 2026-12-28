/*
 * parallel_table_first_mismatch -- S865 stock function at 0x081fc234.
 *
 * Task IJ4 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: flag bookkeeping
 * dropped as scaffolding; behaviour transcribed block by
 * block. The render's frame spill slots are dead, so no
 * frame is retained. The scan returns the parallel-table
 * word for the first index whose probe fails, resetting
 * the index to 0 at the 0x1A bound exactly as the render
 * does.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ4 / adjudication-ij4.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t scan_loop_app_2(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t scan_loop_bt_11(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t parallel_table_first_mismatch(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    for (uint32_t i = 0;; i++) {
        if (i == 0x0000001Au)
            return *(volatile uint32_t *)(uintptr_t)0x0830F900u;
        uint32_t ent = *(volatile uint32_t *)((uint8_t *)(uintptr_t)0x0830F904u
                                              + (i << 3));
        uint32_t u = scan_loop_app_2(a0, a1, a2, a3);
        uint32_t v = scan_loop_bt_11(ent, a0, u, a3);
        if (v == 0)
            return *(volatile uint32_t *)((uint8_t *)(uintptr_t)0x0830F900u
                                          + (i << 3));
    }
}

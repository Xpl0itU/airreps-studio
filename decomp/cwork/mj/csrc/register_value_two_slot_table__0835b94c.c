/*
 * register_value_two_slot_table__0835b94c -- S865 stock function at 0x0835b94c.
 *
 * Task IJ2 (2026-12-27) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block.
 * The render's two frame-slot stores (the entry value,
 * then the loaded byte) never escape the frame and are
 * dropped as scaffolding.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ2 / adjudication-ij2.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08366168(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t register_value_two_slot_table__0835b94c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a1; (void)a2; (void)a3;
    const uint32_t b = 0x04025B98u;
    uint32_t x = *(volatile uint32_t *)(uintptr_t)(b + 560u);
    uint32_t idx;
    if (x != 0) {
        if (a0 == x) return a0;
        idx = 0xFFu;
    } else {
        idx = 0u;
    }
    uint32_t y = *(volatile uint32_t *)(uintptr_t)(b + 564u);
    if (y == 0) {
        idx = 1u;
    } else {
        if (a0 == y) return a0;
        if (idx == 0xFFu) return a0;
    }
    uint32_t slot = b + (idx << 2);
    *(volatile uint32_t *)(uintptr_t)(slot + 560u) = a0;
    (void)*(volatile uint8_t *)(uintptr_t)a0;
    return ext_08366168(1u, 0x060CDDC1u, 2u, a0);
}

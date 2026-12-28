/*
 * app_fn_08307BB8 -- S865 stock function at 0x08307bb8.
 *
 * Task IJ6 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: behaviour transcribed
 * block by block. The render's frame spill slots are dead,
 * so no frame is retained. It ensures the node at the
 * record's +36 (allocating a zeroed 0x10 block through
 * ext_083096b0 when missing), then, for a nonzero a1,
 * swaps a1 with the entry at the node's +12 array
 * indexed by a1's +4 word. Returns the allocated node,
 * or the record when no allocation was needed.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ6 / adjudication-ij6.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_083096b0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_08307bb8(uint32_t rec, uint32_t arg1, uint32_t arg2, uint32_t arg3)
{
    uint32_t ret = rec;
    uint32_t node = *(volatile uint32_t *)(uintptr_t)(rec + 36);
    if (node == 0) {
        node = ext_083096b0(0x10u, arg1, arg2, arg3);
        *(volatile uint32_t *)(uintptr_t)(node + 4) = 0;
        *(volatile uint32_t *)(uintptr_t)(node + 8) = 0;
        *(volatile uint32_t *)(uintptr_t)(rec + 36) = node;
        *(volatile uint32_t *)(uintptr_t)node = 0;
        *(volatile uint32_t *)(uintptr_t)(node + 12) = 0;
        ret = node;
    }
    if (arg1 != 0) {
        uint32_t arr = *(volatile uint32_t *)(uintptr_t)(
            *(volatile uint32_t *)(uintptr_t)(rec + 36) + 12);
        uint32_t idx = *(volatile uint32_t *)(uintptr_t)(arg1 + 4);
        uint32_t v = *(volatile uint32_t *)(uintptr_t)(arr + (idx << 2));
        *(volatile uint32_t *)(uintptr_t)arg1 = v;
        *(volatile uint32_t *)(uintptr_t)(arr + (idx << 2)) = arg1;
    }
    return ret;
}

/*
 * list_find_node_by_probe__081ec024 -- S865 stock function at 0x081ec024.
 *
 * Task IJ4 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: flag bookkeeping
 * dropped as scaffolding; behaviour transcribed block by
 * block. The render's frame spill slots are dead, so no
 * frame is retained. The walk returns the node whose
 * probe returns 0 (the render's shared exit loads the
 * current node into the return register on that path),
 * and 0 when the list ends or a guard fails.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ4 / adjudication-ij4.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081cb170(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t list_find_node_by_probe__081ec024(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    if (a0 == 0)
        return 0;
    uint32_t node = *(volatile uint32_t *)((uint8_t *)(uintptr_t)a0 + 32);
    if (node == 0 || a1 == 0)
        return 0;
    for (;;) {
        if (node == 0)
            return 0;
        uint32_t v = ext_081cb170(a1,
                                  *(volatile uint32_t *)((uint8_t *)
                                      (uintptr_t)node + 4),
                                  a2, a3);
        if (v == 0)
            return node;
        node = *(volatile uint32_t *)(uintptr_t)node;
    }
}

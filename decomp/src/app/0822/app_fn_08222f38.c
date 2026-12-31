/*
 * app_fn_08222F38 -- S865 stock function at 0x08222f38.
 *
 * Task IJ4 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: flag bookkeeping
 * dropped as scaffolding; behaviour transcribed block by
 * block. The render's frame record store is dead, so no
 * frame is retained. The walk returns the first argument
 * when the list ends; on a state-3 node it claims the
 * node and returns the node's sign-extended type byte, as
 * the render leaves it in the return register.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ4 / adjudication-ij4.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08309850(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309ea0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_08222f38(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a1; (void)a2; (void)a3;
    uint32_t node = *(volatile uint32_t *)((uint8_t *)(uintptr_t)0x14235128u
                                           + 48);
    while (node != 0) {
        int32_t idx = (int32_t)(int8_t)
            *(volatile int8_t *)(uintptr_t)node;
        uint32_t st = *(volatile uint8_t *)((uint8_t *)(uintptr_t)0x14235088u
                                            + (idx << 3));
        if (st != 3) {
            node = *(volatile uint32_t *)((uint8_t *)(uintptr_t)node + 48);
            continue;
        }
        *(volatile uint8_t *)((uint8_t *)(uintptr_t)0x14235088u + (idx << 3))
            = (uint8_t)4u;
        *(volatile uint32_t *)(uintptr_t)0x14235050u = node;
        uint32_t head = *(volatile uint32_t *)(uintptr_t)0x142351F4u;
        uint32_t u = ext_08309ea0(a0, 0x00000004u, (uint32_t)idx,
                                  0x142351F4u);
        ext_08309850(head, 0x00000001u, u, 0u);
        /* OC Phase 1 (NX R1 F23): stock loads ip from the
         * word at node + 0x24 and ends in bx ip with
         * (sign-extended type byte, 1, 0x81, 0); restore
         * the indirect call and return its result. */
        uint32_t fp_addr = *(volatile uint32_t *)((uint8_t *)(uintptr_t)node
                                                  + 0x24);
        uint32_t (*fp)(uint32_t, uint32_t, uint32_t, uint32_t) =
            (uint32_t (*)(uint32_t, uint32_t, uint32_t, uint32_t))
            (uintptr_t)fp_addr;
        return fp((uint32_t)(int32_t)(int8_t)
                  *(volatile int8_t *)(uintptr_t)node,
                  0x00000001u, 0x00000081u, 0u);
    }
    return a0;
}

/*
 * app_fn_0833D9EE -- S865 stock function at 0x0833d9ee.
 *
 * Task IJ3 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block. A sorted doubly-linked list
 * insertion: the walk continues while the next node's key
 * is <= the new key (the render's unsigned test), and the
 * key + 1 == 0 case takes the list head at a0 + 16
 * directly. Returns a0.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ3 / adjudication-ij3.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_0833d9ee(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a2; (void)a3;
    uint32_t key = *(volatile uint32_t *)(uintptr_t)a1;
    uint32_t node;
    if (key + 1u == 0) {
        node = *(volatile uint32_t *)((uint8_t *)(uintptr_t)a0 + 16);
    } else {
        node = a0 + 8u;
        for (;;) {
            uint32_t cur = node;
            node = *(volatile uint32_t *)((uint8_t *)(uintptr_t)cur + 4);
            uint32_t k = *(volatile uint32_t *)(uintptr_t)node;
            if (k > key) {
                node = cur;
                break;
            }
        }
    }
    uint32_t nxt = *(volatile uint32_t *)((uint8_t *)(uintptr_t)node + 4);
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)a1 + 4) = nxt;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)nxt + 8) = a1;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)a1 + 8) = node;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)node + 4) = a1;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)a1 + 16) = a0;
    uint32_t cnt = *(volatile uint32_t *)(uintptr_t)a0;
    *(volatile uint32_t *)(uintptr_t)a0 = cnt + 1u;
    return a0;
}

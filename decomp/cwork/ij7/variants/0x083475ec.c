/*
 * leaf_mov_ldr_cmp_itttt__083475ec — S865 stock function at 0x083475EC.
 *
 * Task IJ7 (2026-12-28) readability rewrite of the shipped
 * C-byte source, under the maintainer's direction of
 * 2026-12-28 to rewrite the C-byte population too: the byte
 * identity the shipped source held is relinquished for
 * readability. Proven by fw-opt formed adjudication at the
 * C-semantic tier (RESULTS-IJ7 / adjudication-ij7.json).
 *
 * Unlinks the node at node+4 from its list neighbours and self-links it; returns it, or 0 when node already points to it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t leaf_mov_ldr_cmp_itttt__083475ec(uint32_t node, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t next = *(uint32_t *)((uint8_t *)(uintptr_t)node + 4);
    uint32_t prev;
    uint32_t next_next;

    if (node == next) {
        return 0;
    }
    prev = *(uint32_t *)((uint8_t *)(uintptr_t)next + 0);
    next_next = *(uint32_t *)((uint8_t *)(uintptr_t)next + 4);
    *(uint32_t *)((uint8_t *)(uintptr_t)prev + 4) = next_next;
    prev = *(uint32_t *)((uint8_t *)(uintptr_t)next + 0);
    *(uint32_t *)((uint8_t *)(uintptr_t)next_next + 0) = prev;
    *(uint32_t *)((uint8_t *)(uintptr_t)next + 0) = next;
    *(uint32_t *)((uint8_t *)(uintptr_t)next + 4) = next;
    return next;
}

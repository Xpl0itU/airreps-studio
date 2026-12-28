/*
 * leaf_ldr_str_ldr_str__0833d9d8 — S865 stock function at 0x0833D9D8.
 *
 * Task IJ7 (2026-12-28) readability rewrite of the shipped
 * C-byte source, under the maintainer's direction of
 * 2026-12-28 to rewrite the C-byte population too: the byte
 * identity the shipped source held is relinquished for
 * readability. Proven by fw-opt formed adjudication at the
 * C-semantic tier (RESULTS-IJ7 / adjudication-ij7.json).
 *
 * Inserts node into the linked list at list: links it after the node at list+4 in both chains, records list at node+0x10 and increments the word at list; returns list.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t leaf_ldr_str_ldr_str__0833d9d8(uint32_t list, uint32_t node, uint32_t a2, uint32_t a3)
{
    uint32_t next = *(uint32_t *)((uint8_t *)(uintptr_t)list + 4);
    uint32_t after;

    *(uint32_t *)((uint8_t *)(uintptr_t)node + 4) = next;
    after = *(uint32_t *)((uint8_t *)(uintptr_t)next + 8);
    *(uint32_t *)((uint8_t *)(uintptr_t)node + 8) = after;
    *(uint32_t *)((uint8_t *)(uintptr_t)after + 4) = node;
    *(uint32_t *)((uint8_t *)(uintptr_t)next + 8) = node;
    *(uint32_t *)((uint8_t *)(uintptr_t)node + 0x10) = list;
    *(uint32_t *)(uintptr_t)list = *(uint32_t *)(uintptr_t)list + 1;
    return list;
}

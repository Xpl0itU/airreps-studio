/*
 * scan_loop__0827c5ae — S865 stock function at 0x0827c5ae.
 *
 * Task IJ5 (2026-12-28) readability rewrite of the shipped
 * C-byte source, under the maintainer's direction of
 * 2026-12-28 to rewrite the C-byte population too: the byte
 * identity the shipped source held is relinquished for
 * readability. Proven by fw-opt formed adjudication at the
 * C-semantic tier (RESULTS-IJ5 / adjudication-ij5.json).
 *
 * Walks the first-word-linked list headed at head + 4 and
 * returns the first node whose halfword at offset 0x16
 * equals key, or 0 when the list ends.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t scan_loop__0827c5ae(uint32_t head, uint32_t key, uint32_t a2, uint32_t a3)
{
    uint32_t node = *(uint32_t *)(uintptr_t)(head + 4);
    while (node != 0) {
        if (*(uint16_t *)(uintptr_t)(node + 0x16) == key) {
            break;
        }
        node = *(uint32_t *)(uintptr_t)node;
    }
    return node;
}

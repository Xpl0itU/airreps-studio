/*
 * word_copy_loop__0820c266 — S865 stock function at 0x0820c266.
 *
 * Task IJ5 (2026-12-28) readability rewrite of the shipped
 * C-byte source, under the maintainer's direction of
 * 2026-12-28 to rewrite the C-byte population too: the byte
 * identity the shipped source held is relinquished for
 * readability. Proven by fw-opt formed adjudication at the
 * C-semantic tier (RESULTS-IJ5 / adjudication-ij5.json).
 *
 * With mode == 1, first advances node to the end of the
 * first-word-linked chain at head; then swaps the node's
 * first word with the word at slot and returns the node.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t word_copy_loop__0820c266(uint32_t head, uint32_t slot, uint32_t mode, uint32_t a3)
{
    uint32_t node = head;
    if (mode == 1) {
        while (*(uint32_t *)(uintptr_t)node != 0) {
            node = *(uint32_t *)(uintptr_t)node;
        }
    }
    *(uint32_t *)(uintptr_t)slot = *(uint32_t *)(uintptr_t)node;
    *(uint32_t *)(uintptr_t)node = slot;
    return node;
}

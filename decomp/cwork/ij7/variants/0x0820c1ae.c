/*
 * word_copy_loop__0820c1ae — S865 stock function at 0x0820C1AE.
 *
 * Task IJ7 (2026-12-28) readability rewrite of the shipped
 * C-byte source, under the maintainer's direction of
 * 2026-12-28 to rewrite the C-byte population too: the byte
 * identity the shipped source held is relinquished for
 * readability. Proven by fw-opt formed adjudication at the
 * C-semantic tier (RESULTS-IJ7 / adjudication-ij7.json).
 *
 * Appends node to the word-linked list at head: when walk_flag is 1 it first walks to the tail node; the node takes the tail's old link word and the tail links to it; returns the tail.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t word_copy_loop__0820c1ae(uint32_t head, uint32_t node, uint32_t walk_flag, uint32_t a3)
{
    uint32_t tail = head;

    if (walk_flag == 1) {
        uint32_t cur = head;

        for (;;) {
            uint32_t next = *(uint32_t *)((uint8_t *)(uintptr_t)cur + 0);

            if (next == 0) {
                tail = cur;
                break;
            }
            cur = next;
        }
    }
    *(uint32_t *)((uint8_t *)(uintptr_t)node + 0) = *(uint32_t *)((uint8_t *)(uintptr_t)tail + 0);
    *(uint32_t *)((uint8_t *)(uintptr_t)tail + 0) = node;
    return tail;
}

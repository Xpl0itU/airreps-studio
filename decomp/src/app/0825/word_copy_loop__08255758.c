/*
 * Conversion proof (Task CX, 2026-12-14): C-byte — byte-identical: gcc13@-Os, gcc13@-O2, gcc13@-O1, gcc15@-Os, gcc15@-O2, gcc15@-O1
 * Proof tools: decomp/cwork/tools/ae2_probe.py; record: decomp/cwork/results-residue2-full.json.
 * word_copy_loop__08255758 — S865 CM4 image, flash 0x08255758, 20 bytes.
 * Module: unassigned [unassigned]. Names registry: names.json.
 * Candidate generated externally (Freebuff batch 2) from the original disassembly and proof-gated by Task CX; candidate source: decomp/cwork/residue2/fn_08255758__08255758.c.
 *
 * Original disassembly:
 *   ldrb r3, [r0]
 *   cmp r3, #0x53
 *   bne .L825576a_08255758
 *   ldr r3, [r0, #0x10]
 *   ldr r3, [r3]
 *   str r3, [r1]
 *   ldr r3, [r0, #0x10]
 *   ldr r3, [r3, #4]
 *   str r3, [r2]
 *   .L825576a_08255758:
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t word_copy_loop__08255758(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = *(uint8_t *)((uint8_t *)(uintptr_t)a0 + 0);

    if (r3 != 0x53) {
        goto L825576a_08255758;
    }
    r3 = *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 0x10);
    r3 = *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 0);
    *(uint32_t *)((uint8_t *)(uintptr_t)a1 + 0) = r3;
    r3 = *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 0x10);
    r3 = *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 4);
    *(uint32_t *)((uint8_t *)(uintptr_t)a2 + 0) = r3;

L825576a_08255758:
    return a0;
}

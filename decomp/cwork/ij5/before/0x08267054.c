/*
 * Conversion proof (Task CX, 2026-12-14): C-byte — byte-identical: gcc13@-Os, gcc15@-Os
 * Proof tools: decomp/cwork/tools/ae2_probe.py; record: decomp/cwork/results-residue2-full.json.
 * leaf_cbz_movs_str_movs__08267054 — S865 CM4 image, flash 0x08267054, 10 bytes.
 * Module: unassigned [unassigned]. Names registry: names.json.
 * Candidate generated externally (Freebuff batch 2) from the original disassembly and proof-gated by Task CX; candidate source: decomp/cwork/residue2/fn_08267054__08267054.c.
 *
 * Original disassembly:
 *   cbz r0, .L826705c_08267054
 *   movs r3, #2
 *   str r3, [r0]
 *   movs r0, #1
 *   .L826705c_08267054:
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t leaf_cbz_movs_str_movs__08267054(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3;

    if (a0 == 0) {
        goto L826705c_08267054;
    }
    r3 = 2;
    *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 0) = r3;
    a0 = 1;

L826705c_08267054:
    return a0;
}

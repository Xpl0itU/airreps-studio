/*
 * Conversion proof (Task CX, 2026-12-14): C-byte — byte-identical: gcc13@-Os, gcc15@-Os
 * Proof tools: decomp/cwork/tools/ae2_probe.py; record: decomp/cwork/results-residue2-full.json.
 * app_fn_081fc618 — S865 CM4 image, flash 0x081FC618, 8 bytes.
 * Module: unassigned [unassigned]. Names registry: names.json.
 * Candidate generated externally (Freebuff batch 2) from the original disassembly and proof-gated by Task CX; candidate source: decomp/cwork/residue2/fn_081fc618__081fc618.c.
 *
 * Original disassembly:
 *   cbz r0, .L81fc61e_081fc618
 *   b.w ext_08309510
 *   .L81fc61e_081fc618:
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08309510(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t app_fn_081fc618(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    if (a0 == 0) {
        return a0;
    }
    return ext_08309510(a0, a1, a2, a3);
}

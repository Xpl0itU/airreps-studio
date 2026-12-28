/*
 * Conversion proof (Task CX, 2026-12-14): C-byte — byte-identical: gcc15@-Os
 * Proof tools: decomp/cwork/tools/ae2_probe.py; record: decomp/cwork/results-residue2-full.json.
 * leaf_subs_cmp_it_add__081ed034 — S865 CM4 image, flash 0x081ED034, 14 bytes.
 * Module: unassigned [unassigned]. Names registry: names.json.
 * Candidate generated externally (Freebuff batch 2) from the original disassembly and proof-gated by Task CX; candidate source: decomp/cwork/residue2/fn_081ed034__081ed034.c.
 *
 * Original disassembly:
 *   subs r3, r1, r0
 *   cmp r1, r0
 *   it lo
 *   addlo.w r3, r3, #0x7d00000
 *   mov r0, r3
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t leaf_subs_cmp_it_add__081ed034(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = a1 - a0;

    if (a1 < a0) {
        r3 = r3 + 0x07d00000u;
    }
    return r3;
}

/*
 * Conversion proof (Task CV, 2026-12-14): C-byte — byte-identical: gcc13@-Os, gcc13@-O2, gcc13@-O1, gcc15@-Os, gcc15@-O2, gcc15@-O1
 * Proof tools: decomp/cwork/tools/ae2_probe.py; record: decomp/cwork/results-residue-full.json.
 * field_shuffle__081e9376 — S865 CM4 image, flash 0x081E9376, 8 bytes.
 * Module: unassigned [unassigned]. Names registry: names.json.
 * Candidate generated externally (Freebuff batch 1) from the original disassembly and proof-gated by Task CV; candidate source: decomp/cwork/residue/fn_081e9376__081e9376.c.
 *
 * Original disassembly:
 *   movs r3, #0xc
 *   strb r3, [r1]
 *   movs r0, #0
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t field_shuffle__081e9376(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0xc;

    *(uint8_t *)(uintptr_t)a1 = (uint8_t)r3;
    return 0;
}

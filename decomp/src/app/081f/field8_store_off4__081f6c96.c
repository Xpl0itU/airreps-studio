/*
 * Conversion proof (Task CX, 2026-12-14): C-byte — byte-identical: gcc13@-Os, gcc13@-O2, gcc13@-O1, gcc15@-Os, gcc15@-O2, gcc15@-O1
 * Proof tools: decomp/cwork/tools/ae2_probe.py; record: decomp/cwork/results-residue2-full.json.
 * field8_store_off4__081f6c96 — S865 CM4 image, flash 0x081F6C96, 8 bytes.
 * Module: unassigned [unassigned]. Names registry: names.json.
 * Candidate generated externally (Freebuff batch 2) from the original disassembly and proof-gated by Task CX; candidate source: decomp/cwork/residue2/fn_081f6c96__081f6c96.c.
 *
 * Original disassembly:
 *   cbz r0, .L81f6c9c_081f6c96
 *   movs r3, #0
 *   strb r3, [r0, #4]
 *   .L81f6c9c_081f6c96:
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t field8_store_off4__081f6c96(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    if (a0 != 0) {
        uint32_t r3 = 0;
        *(uint8_t *)((uint8_t *)(uintptr_t)a0 + 4) = (uint8_t)r3;
    }
    return a0;
}

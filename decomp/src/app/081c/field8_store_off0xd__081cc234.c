/*
 * Conversion proof (Task CX, 2026-12-14): C-byte — byte-identical: gcc13@-Os, gcc13@-O1, gcc15@-Os, gcc15@-O1
 * Proof tools: decomp/cwork/tools/ae2_probe.py; record: decomp/cwork/results-residue2-full.json.
 * field8_store_off0xd__081cc234 — S865 CM4 image, flash 0x081CC234, 6 bytes.
 * Module: unassigned [unassigned]. Names registry: names.json.
 * Candidate generated externally (Freebuff batch 2) from the original disassembly and proof-gated by Task CX; candidate source: decomp/cwork/residue2/fn_081cc234__081cc234.c.
 *
 * Original disassembly:
 *   movs r3, #3
 *   strb r3, [r0, #0xd]
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t field8_store_off0xd__081cc234(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 3;
    *(uint8_t *)((uint8_t *)(uintptr_t)a0 + 0xd) = (uint8_t)r3;
    return a0;
}

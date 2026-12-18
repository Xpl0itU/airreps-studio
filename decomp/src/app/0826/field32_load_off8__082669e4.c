/*
 * Conversion proof (Task CX, 2026-12-14): C-byte — byte-identical: gcc13@-Os, gcc13@-O2, gcc13@-O1, gcc15@-Os, gcc15@-O2, gcc15@-O1
 * Proof tools: decomp/cwork/tools/ae2_probe.py; record: decomp/cwork/results-residue2-full.json.
 * field32_load_off8__082669e4 — S865 CM4 image, flash 0x082669E4, 8 bytes.
 * Module: unassigned [unassigned]. Names registry: names.json.
 * Candidate generated externally (Freebuff batch 2) from the original disassembly and proof-gated by Task CX; candidate source: decomp/cwork/residue2/fn_082669e4__082669e4.c.
 *
 * Original disassembly:
 *   mov.w r3, #-0x5e000000
 *   ldr r0, [r3, #8]
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t field32_load_off8__082669e4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = (uint32_t)-0x5e000000; /* 0xa2000000 */

    return *(uint32_t *)(uintptr_t)(r3 + 8u);
}

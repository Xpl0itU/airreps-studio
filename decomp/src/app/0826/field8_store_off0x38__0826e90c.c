/*
 * Conversion proof (Task CX, 2026-12-14): C-byte — byte-identical: gcc15@-Os, gcc15@-O2
 * Proof tools: decomp/cwork/tools/ae2_probe.py; record: decomp/cwork/results-residue2-full.json.
 * field8_store_off0x38__0826e90c — S865 CM4 image, flash 0x0826E90C, 8 bytes.
 * Module: unassigned [unassigned]. Names registry: names.json.
 * Candidate generated externally (Freebuff batch 2) from the original disassembly and proof-gated by Task CX; candidate source: decomp/cwork/residue2/fn_0826e90c__0826e90c.c.
 *
 * Original disassembly:
 *   movs r3, #0
 *   strb.w r3, [r0, #0x38]
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t field8_store_off0x38__0826e90c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0;

    *(uint8_t *)((uint8_t *)(uintptr_t)a0 + 0x38) = (uint8_t)r3;
    return a0;
}

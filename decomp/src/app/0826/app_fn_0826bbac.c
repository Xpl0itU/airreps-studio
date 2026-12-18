/*
 * Conversion proof (Task CX, 2026-12-14): C-byte — byte-identical: gcc13@-O1, gcc15@-O1
 * Proof tools: decomp/cwork/tools/ae2_probe.py; record: decomp/cwork/results-residue2-full.json.
 * app_fn_0826bbac — S865 CM4 image, flash 0x0826BBAC, 8 bytes.
 * Module: unassigned [unassigned]. Names registry: names.json.
 * Candidate generated externally (Freebuff batch 2) from the original disassembly and proof-gated by Task CX; candidate source: decomp/cwork/residue2/fn_0826bbac__0826bbac.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   bl ext_0826bba8
 *   pop {r3, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0826bba8(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t app_fn_0826bbac(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    return ext_0826bba8(a0, a1, a2, a3);
}

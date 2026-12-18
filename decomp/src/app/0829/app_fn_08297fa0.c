/*
 * Conversion proof (Task CX, 2026-12-14): C-byte — byte-identical: gcc13@-O1, gcc15@-O1
 * Proof tools: decomp/cwork/tools/ae2_probe.py; record: decomp/cwork/results-residue2-full.json.
 * app_fn_08297fa0 — S865 CM4 image, flash 0x08297FA0, 8 bytes.
 * Module: unassigned [unassigned]. Names registry: names.json.
 * Candidate generated externally (Freebuff batch 2) from the original disassembly and proof-gated by Task CX; candidate source: decomp/cwork/residue2/fn_08297fa0__08297fa0.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   bl ext_0828dcce
 *   pop {r3, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0828dcce(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t app_fn_08297fa0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    return ext_0828dcce(a0, a1, a2, a3);
}

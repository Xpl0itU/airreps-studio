/*
 * Conversion proof (Task EK, 2026-12-16): C-byte — byte-identical: gcc13@-O1, gcc15@-O1
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image); record: decomp/cwork/results-s705-full.json.
 * fn_081e5462 — S705 CM4 image, flash 0x081E5462, 8 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_081e5462__081e5462.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   bl ext_081cf478
 *   pop {r3, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081cf478(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081e5462(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    return ext_081cf478(a0, a1, a2, a3);
}

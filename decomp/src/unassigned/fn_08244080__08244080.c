/*
 * Conversion proof (Task EO, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc13@-O1, gcc15@-Os, gcc15@-O1
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image); record: decomp/cwork/results-s605-full.json.
 * fn_08244080 — S605 CM4 image, flash 0x08244080, 10 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_08244080__08244080.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   bl ext_08243312
 *   movs r0, #0
 *   pop {r3, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08243312(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08244080(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)ext_08243312(a0, a1, a2, a3);
    return 0;
}

/*
 * Conversion proof (Task EO, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc15@-Os
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image); record: decomp/cwork/results-s605-full.json.
 * fn_081fd186 — S605 CM4 image, flash 0x081FD186, 10 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_081fd186__081fd186.c.
 *
 * Original disassembly:
 *   movs r2, #3
 *   movs r1, #0
 *   movs r0, #1
 *   b.w ext_08305148
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08305148(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081fd186(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    return ext_08305148(1u, 0u, 3u, a3);
}

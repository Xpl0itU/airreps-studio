/*
 * Conversion proof (Task EO, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc15@-Os
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image); record: decomp/cwork/results-s605-full.json.
 * fn_081e4b3c — S605 CM4 image, flash 0x081E4B3C, 10 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_081e4b3c__081e4b3c.c.
 *
 * Original disassembly:
 *   movs r2, #0
 *   movs r1, #0xd
 *   uxtb r0, r0
 *   b.w ext_081e2f74
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081e2f74(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081e4b3c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    return ext_081e2f74(a0 & 0xffu, 0xd, 0, a3);
}

/*
 * Conversion proof (Task EO, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc15@-Os, clang-sys@-Os, llvm-et@-Os
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image); record: decomp/cwork/results-s605-full.json.
 * fn_08255182 — S605 CM4 image, flash 0x08255182, 6 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_08255182__08255182.c.
 *
 * Original disassembly:
 *   movs r0, #0xa
 *   b.w ext_08255058
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08255058(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08255182(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    return ext_08255058(0xa, a1, a2, a3);
}

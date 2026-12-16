/*
 * Conversion proof (Task EK, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc15@-Os, clang-sys@-Os, llvm-et@-Os
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image); record: decomp/cwork/results-s705-full.json.
 * fn_0823abba — S705 CM4 image, flash 0x0823ABBA, 6 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_0823abba__0823abba.c.
 *
 * Original disassembly:
 *   movs r0, #0
 *   b.w ext_0823ab86
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0823ab86(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0823abba(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    return ext_0823ab86(0u, a1, a2, a3);
}

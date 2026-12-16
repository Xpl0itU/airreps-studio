/*
 * Conversion proof (Task EK, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc15@-Os, clang-sys@-Os, clang-sys@-O2, clang-sys@-O1, llvm-et@-Os, llvm-et@-O2, llvm-et@-O1
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image); record: decomp/cwork/results-s705-full.json.
 * fn_0826c93c — S705 CM4 image, flash 0x0826C93C, 6 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_0826c93c__0826c93c.c.
 *
 * Original disassembly:
 *   movs r1, #0x1f
 *   b.w ext_082766b8
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082766b8(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0826c93c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    return ext_082766b8(a0, 0x1f, a2, a3);
}

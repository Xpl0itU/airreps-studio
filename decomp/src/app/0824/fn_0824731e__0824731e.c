/*
 * Conversion proof (Task EK, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc15@-Os, clang-sys@-Os, llvm-et@-Os
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image); record: decomp/cwork/results-s705-full.json.
 * fn_0824731e — S705 CM4 image, flash 0x0824731E, 10 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_0824731e__0824731e.c.
 *
 * Original disassembly:
 *   mov r2, r1
 *   mov r1, r0
 *   movs r0, #1
 *   b.w ext_0824713c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0824713c(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0824731e(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    return ext_0824713c(1, a0, a1, a3);
}

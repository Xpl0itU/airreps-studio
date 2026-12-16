/*
 * Conversion proof (Task EK, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc15@-Os, clang-sys@-Os, llvm-et@-Os
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image); record: decomp/cwork/results-s705-full.json.
 * fn_081fd26a — S705 CM4 image, flash 0x081FD26A, 8 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_081fd26a__081fd26a.c.
 *
 * Original disassembly:
 *   mov r1, r0
 *   movs r0, #2
 *   b.w ext_081d6b70
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081d6b70(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081fd26a(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    return ext_081d6b70(2, a0, a2, a3);
}

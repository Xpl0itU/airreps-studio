/*
 * Conversion proof (Task EK, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc15@-Os, clang-sys@-Os, llvm-et@-Os
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image); record: decomp/cwork/results-s705-full.json.
 * fn_081d0f3e — S705 CM4 image, flash 0x081D0F3E, 4 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_081d0f3e__081d0f3e.c.
 *
 * Original disassembly:
 *   b.w ext_081d40b0
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081d40b0(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081d0f3e(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    return ext_081d40b0(a0, a1, a2, a3);
}

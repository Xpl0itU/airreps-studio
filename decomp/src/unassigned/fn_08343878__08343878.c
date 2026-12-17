/*
 * Conversion proof (Task EO, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc13@-O2, gcc15@-Os, gcc15@-O2, clang-sys@-Os, clang-sys@-O2, clang-sys@-O1, llvm-et@-Os, llvm-et@-O2, llvm-et@-O1
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image); record: decomp/cwork/results-s605-full.json.
 * fn_08343878 — S605 CM4 image, flash 0x08343878, 12 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_08343878__08343878.c.
 *
 * Original disassembly:
 *   adds r1, #1
 *   adds r0, #1
 *   uxtb r1, r1
 *   uxtb r0, r0
 *   b.w ext_08343850
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08343850(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08343878(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r1 = a1 + 1;
    uint32_t r0 = a0 + 1;
    r1 = r1 & 0xffu;
    r0 = r0 & 0xffu;
    return ext_08343850(r0, r1, a2, a3);
}

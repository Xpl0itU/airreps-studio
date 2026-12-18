/*
 * Conversion proof (Task EO, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc13@-O1, gcc15@-Os, gcc15@-O1, clang-sys@-Os, clang-sys@-O2, clang-sys@-O1, llvm-et@-Os, llvm-et@-O2, llvm-et@-O1
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image); record: decomp/cwork/results-s605-full.json.
 * fn_081dbb50 — S605 CM4 image, flash 0x081DBB50, 14 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_081dbb50__081dbb50.c.
 *
 * Original disassembly:
 *   rsb.w r0, r0, #0x10
 *   lsls r1, r0
 *   sxth r1, r1
 *   asr.w r0, r1, r0
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081dbb50(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = 0x10U - a0;
    uint32_t r1 = a1;
    r1 <<= r0;
    r1 = (uint32_t)(int32_t)(int16_t)r1;
    r0 = (uint32_t)((int32_t)r1 >> r0);
    return r0;
}

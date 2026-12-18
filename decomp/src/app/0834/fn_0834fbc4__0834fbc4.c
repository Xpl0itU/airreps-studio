/*
 * Conversion proof (Task EK, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc15@-Os, clang-sys@-Os, clang-sys@-O2, clang-sys@-O1, llvm-et@-Os, llvm-et@-O2, llvm-et@-O1
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image); record: decomp/cwork/results-s705-full.json.
 * fn_0834fbc4 — S705 CM4 image, flash 0x0834FBC4, 10 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_0834fbc4__0834fbc4.c.
 *
 * Original disassembly:
 *   add.w r1, r0, #0x38
 *   adds r0, #0x70
 *   b.w ext_08356a70
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08356a70(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0834fbc4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    a1 = a0 + 0x38;
    a0 = a0 + 0x70;
    return ext_08356a70(a0, a1, a2, a3);
}

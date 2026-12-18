/*
 * Conversion proof (Task EK, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc15@-Os, clang-sys@-Os, llvm-et@-Os
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image); record: decomp/cwork/results-s705-full.json.
 * fn_0825be02 — S705 CM4 image, flash 0x0825BE02, 8 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_0825be02__0825be02.c.
 *
 * Original disassembly:
 *   lsls r1, r0, #8
 *   movs r0, #0x3b
 *   b.w ext_082407d4
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082407d4(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0825be02(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r1 = a0 << 8;
    uint32_t r0 = 0x3b;
    return ext_082407d4(r0, r1, a2, a3);
}

/*
 * Conversion proof (Task EK, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc15@-Os, clang-sys@-Os, clang-sys@-O2, clang-sys@-O1, llvm-et@-Os, llvm-et@-O2, llvm-et@-O1
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image); record: decomp/cwork/results-s705-full.json.
 * fn_08347bcc — S705 CM4 image, flash 0x08347BCC, 6 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_08347bcc__08347bcc.c.
 *
 * Original disassembly:
 *   ldr r0, [r0, #8]
 *   rev r0, r0
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_08347bcc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t v = *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 8);
    return ((v & 0x000000ffu) << 24) |
           ((v & 0x0000ff00u) << 8) |
           ((v & 0x00ff0000u) >> 8) |
           ((v & 0xff000000u) >> 24);
}

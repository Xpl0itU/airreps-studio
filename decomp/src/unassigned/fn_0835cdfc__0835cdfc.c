/*
 * Conversion proof (Task EK, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc13@-O1, gcc15@-Os, gcc15@-O1, clang-sys@-Os, clang-sys@-O2, clang-sys@-O1, llvm-et@-Os, llvm-et@-O2, llvm-et@-O1
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image); record: decomp/cwork/results-s705-full.json.
 * fn_0835cdfc — S705 CM4 image, flash 0x0835CDFC, 8 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_0835cdfc__0835cdfc.c.
 *
 * Original disassembly:
 *   strb r1, [r0, #6]
 *   subs r1, #1
 *   strb r1, [r0, #5]
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_0835cdfc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    *(uint8_t *)((uint8_t *)(uintptr_t)a0 + 6) = a1;
    a1 -= 1;
    *(uint8_t *)((uint8_t *)(uintptr_t)a0 + 5) = a1;
    return a0;
}

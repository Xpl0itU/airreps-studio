/*
 * Conversion proof (Task EK, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc13@-O2, gcc13@-O1, gcc15@-Os, gcc15@-O2, gcc15@-O1, clang-sys@-Os, clang-sys@-O2, clang-sys@-O1, llvm-et@-Os, llvm-et@-O2, llvm-et@-O1
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image); record: decomp/cwork/results-s705-full.json.
 * fn_0828b3be — S705 CM4 image, flash 0x0828B3BE, 8 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_0828b3be__0828b3be.c.
 *
 * Original disassembly:
 *   ldrb.w r0, [r0, #0x2c]
 *   lsrs r0, r0, #4
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_0828b3be(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    (void)a1;
    (void)a2;
    (void)a3;
    r0 = *(uint8_t *)((uint8_t *)(uintptr_t)r0 + 0x2c);
    r0 = r0 >> 4;
    return r0;
}

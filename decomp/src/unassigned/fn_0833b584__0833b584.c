/*
 * Conversion proof (Task EK, 2026-12-16): C-byte — byte-identical: clang-sys@-Os, clang-sys@-O2, clang-sys@-O1, llvm-et@-Os, llvm-et@-O2, llvm-et@-O1
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image); record: decomp/cwork/results-s705-full.json.
 * fn_0833b584 — S705 CM4 image, flash 0x0833B584, 18 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_0833b584__0833b584.c.
 *
 * Original disassembly:
 *   cmp r0, #0x3f
 *   bhi .L833b590_0833b584
 *   cmp r0, #1
 *   beq .L833b590_0833b584
 *   b.w ext_0833b4b4
 *   .L833b590_0833b584:
 *   mvn.w r0, #2
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0833b4b4(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0833b584(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    if (a0 > 0x3f) {
        goto L833b590_0833b584;
    }
    if (a0 == 1) {
        goto L833b590_0833b584;
    }
    return ext_0833b4b4(a0, a1, a2, a3);
L833b590_0833b584:
    return 0xfffffffd;
}

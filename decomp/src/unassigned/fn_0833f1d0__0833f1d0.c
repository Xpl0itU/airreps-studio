/*
 * Conversion proof (Task EO, 2026-12-16): C-byte — byte-identical: clang-sys@-Os, clang-sys@-O2, clang-sys@-O1, llvm-et@-Os, llvm-et@-O2, llvm-et@-O1
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image); record: decomp/cwork/results-s605-full.json.
 * fn_0833f1d0 — S605 CM4 image, flash 0x0833F1D0, 18 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_0833f1d0__0833f1d0.c.
 *
 * Original disassembly:
 *   cmp r0, #0x3f
 *   bhi .L833f1dc_0833f1d0
 *   cmp r0, #1
 *   beq .L833f1dc_0833f1d0
 *   b.w ext_0833f100
 *   .L833f1dc_0833f1d0:
 *   mvn.w r0, #2
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0833f100(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0833f1d0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    if (a0 > 0x3f) {
        return 0xfffffffd;
    }
    if (a0 == 1) {
        return 0xfffffffd;
    }
    return ext_0833f100(a0, a1, a2, a3);
}

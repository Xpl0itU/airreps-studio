/*
 * Conversion proof (Task EK, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc13@-O2, gcc13@-O1, gcc15@-Os, gcc15@-O2, gcc15@-O1, clang-sys@-Os, llvm-et@-Os
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image); record: decomp/cwork/results-s705-full.json.
 * fn_0824e57c — S705 CM4 image, flash 0x0824E57C, 12 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_0824e57c__0824e57c.c.
 *
 * Original disassembly:
 *   cbz r0, .L824e580_0824e57c
 *   strb r2, [r0]
 *   .L824e580_0824e57c:
 *   cbz r1, .L824e586_0824e57c
 *   lsrs r2, r2, #8
 *   strb r2, [r1]
 *   .L824e586_0824e57c:
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_0824e57c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r2 = a2;
    if (a0 != 0) {
        *(uint8_t *)(uintptr_t)a0 = (uint8_t)r2;
    }
    if (a1 != 0) {
        r2 >>= 8;
        *(uint8_t *)(uintptr_t)a1 = (uint8_t)r2;
    }
    return a0;
}

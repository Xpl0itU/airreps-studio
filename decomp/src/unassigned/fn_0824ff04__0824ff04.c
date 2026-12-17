/*
 * Conversion proof (Task EO, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc13@-O2, gcc13@-O1, gcc15@-Os, gcc15@-O2, gcc15@-O1, clang-sys@-Os, llvm-et@-Os
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image); record: decomp/cwork/results-s605-full.json.
 * fn_0824ff04 — S605 CM4 image, flash 0x0824FF04, 12 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_0824ff04__0824ff04.c.
 *
 * Original disassembly:
 *   cbz r0, .L824ff08_0824ff04
 *   strb r2, [r0]
 *   .L824ff08_0824ff04:
 *   cbz r1, .L824ff0e_0824ff04
 *   lsrs r2, r2, #8
 *   strb r2, [r1]
 *   .L824ff0e_0824ff04:
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_0824ff04(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r2 = a2;
    if (a0 != 0) {
        *(uint8_t *)(uintptr_t)a0 = (uint8_t)r2;
    }
    if (a1 != 0) {
        r2 = r2 >> 8;
        *(uint8_t *)(uintptr_t)a1 = (uint8_t)r2;
    }
    return a0;
}

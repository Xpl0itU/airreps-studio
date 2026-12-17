/*
 * Conversion proof (Task EO, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc15@-Os, clang-sys@-Os, clang-sys@-O2, clang-sys@-O1, llvm-et@-Os, llvm-et@-O2, llvm-et@-O1
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image); record: decomp/cwork/results-s605-full.json.
 * fn_08248c40 — S605 CM4 image, flash 0x08248C40, 10 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_08248c40__08248c40.c.
 *
 * Original disassembly:
 *   mov r2, r1
 *   mov r1, r0
 *   movs r0, #0
 *   b.w ext_08248a68
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08248a68(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08248c40(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0;
    uint32_t r1;
    uint32_t r2;

    r2 = a1;
    r1 = a0;
    r0 = 0;
    return ext_08248a68(r0, r1, r2, a3);
}

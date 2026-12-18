/*
 * Conversion proof (Task EO, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc15@-Os, clang-sys@-Os, llvm-et@-Os
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image); record: decomp/cwork/results-s605-full.json.
 * fn_081fdd8a — S605 CM4 image, flash 0x081FDD8A, 8 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_081fdd8a__081fdd8a.c.
 *
 * Original disassembly:
 *   mov r1, r0
 *   movs r0, #2
 *   b.w ext_081d6b70
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081d6b70(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081fdd8a(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = 2;
    uint32_t r1 = a0;
    return ext_081d6b70(r0, r1, a2, a3);
}

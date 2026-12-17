/*
 * Conversion proof (Task EO, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc15@-Os, clang-sys@-Os, llvm-et@-Os
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image); record: decomp/cwork/results-s605-full.json.
 * fn_0825df5e — S605 CM4 image, flash 0x0825DF5E, 8 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_0825df5e__0825df5e.c.
 *
 * Original disassembly:
 *   lsls r1, r0, #8
 *   movs r0, #0x3b
 *   b.w ext_08242100
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08242100(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0825df5e(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r1 = a0 << 8;
    uint32_t r0 = 0x3b;

    return ext_08242100(r0, r1, a2, a3);
}

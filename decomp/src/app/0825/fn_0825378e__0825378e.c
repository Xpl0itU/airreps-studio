/*
 * Conversion proof (Task EK, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc15@-Os, clang-sys@-Os, llvm-et@-Os
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image); record: decomp/cwork/results-s705-full.json.
 * fn_0825378e — S705 CM4 image, flash 0x0825378E, 6 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_0825378e__0825378e.c.
 *
 * Original disassembly:
 *   movs r0, #0xa
 *   b.w ext_08253664
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08253664(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0825378e(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    return ext_08253664(0xa, a1, a2, a3);
}

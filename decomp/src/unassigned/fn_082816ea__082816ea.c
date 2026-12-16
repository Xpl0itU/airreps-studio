/*
 * Conversion proof (Task EK, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc15@-Os, clang-sys@-Os, llvm-et@-Os
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image); record: decomp/cwork/results-s705-full.json.
 * fn_082816ea — S705 CM4 image, flash 0x082816EA, 10 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_082816ea__082816ea.c.
 *
 * Original disassembly:
 *   movs r3, #9
 *   strb.w r3, [r0], #1
 *   b.w ext_082816c0
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082816c0(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082816ea(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 9;
    *(uint8_t *)(uintptr_t)a0 = (uint8_t)r3;
    return ext_082816c0(a0 + 1, a1, a2, r3);
}

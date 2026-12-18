/*
 * Conversion proof (Task EK, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc15@-Os, clang-sys@-Os, clang-sys@-O2, clang-sys@-O1, llvm-et@-Os, llvm-et@-O2, llvm-et@-O1
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image); record: decomp/cwork/results-s705-full.json.
 * fn_08294368 — S705 CM4 image, flash 0x08294368, 6 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_08294368__08294368.c.
 *
 * Original disassembly:
 *   ldrh r0, [r0, #0x16]
 *   b.w ext_082e266a
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082e266a(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08294368(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = *(uint16_t *)((uint8_t *)(uintptr_t)a0 + 0x16);
    return ext_082e266a(r0, a1, a2, a3);
}

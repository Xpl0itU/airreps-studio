/*
 * Conversion proof (Task EK, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc13@-O2, gcc15@-Os, gcc15@-O2, clang-sys@-Os, clang-sys@-O2, clang-sys@-O1, llvm-et@-Os, llvm-et@-O2, llvm-et@-O1
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image); record: decomp/cwork/results-s705-full.json.
 * fn_08332860 — S705 CM4 image, flash 0x08332860, 12 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_08332860__08332860.c.
 *
 * Original disassembly:
 *   ldr.w r3, [r0, #0xb0]
 *   movs r2, #1
 *   ldrb r1, [r3, #1]
 *   b.w ext_08332830
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08332830(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08332860(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0, r1, r2, r3;
    r3 = *(uint32_t *)((uint8_t *)(uintptr_t)r0 + 0xb0);
    r2 = 1;
    r1 = *(uint8_t *)((uint8_t *)(uintptr_t)r3 + 1);
    return ext_08332830(r0, r1, r2, r3);
}

/*
 * Conversion proof (Task EK, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc15@-Os, clang-sys@-Os, clang-sys@-O2, clang-sys@-O1, llvm-et@-Os, llvm-et@-O2, llvm-et@-O1
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image); record: decomp/cwork/results-s705-full.json.
 * fn_08359d38 — S705 CM4 image, flash 0x08359D38, 10 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_08359d38__08359d38.c.
 *
 * Original disassembly:
 *   ldrh r3, [r0]
 *   add r3, r0
 *   strb r1, [r3, #1]
 *   b.w ext_0835a590
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0835a590(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08359d38(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = *(uint16_t *)(uintptr_t)a0;
    r3 = r3 + a0;
    *(uint8_t *)((uint8_t *)(uintptr_t)r3 + 1) = (uint8_t)a1;
    return ext_0835a590(a0, a1, a2, r3);
}

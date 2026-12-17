/*
 * Conversion proof (Task EO, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc15@-Os, clang-sys@-Os, clang-sys@-O2, clang-sys@-O1, llvm-et@-Os, llvm-et@-O2, llvm-et@-O1
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image); record: decomp/cwork/results-s605-full.json.
 * fn_0835d984 — S605 CM4 image, flash 0x0835D984, 10 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_0835d984__0835d984.c.
 *
 * Original disassembly:
 *   ldrh r3, [r0]
 *   add r3, r0
 *   strb r1, [r3, #1]
 *   b.w ext_0835e1dc
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0835e1dc(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0835d984(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = *(uint16_t *)((uint8_t *)(uintptr_t)a0);
    r3 = r3 + a0;
    *(uint8_t *)((uint8_t *)(uintptr_t)r3 + 1) = (uint8_t)a1;
    return ext_0835e1dc(a0, a1, a2, r3);
}

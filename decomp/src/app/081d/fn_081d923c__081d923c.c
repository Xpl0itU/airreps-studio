/*
 * Conversion proof (Task EK, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc13@-O2, gcc13@-O1, gcc15@-Os, gcc15@-O2, gcc15@-O1, clang-sys@-Os, clang-sys@-O2, clang-sys@-O1
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image); record: decomp/cwork/results-s705-full.json.
 * fn_081d923c — S705 CM4 image, flash 0x081D923C, 20 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_081d923c__081d923c.c.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   mov r4, r0
 *   mov.w r0, #0x208
 *   bl ext_082e2848
 *   add.w r0, r0, #0x118
 *   str r0, [r4, #0x1c]
 *   pop {r4, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082e2848(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081d923c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    uint32_t r4;
    r4 = r0;
    r0 = 0x208;
    r0 = ext_082e2848(r0, r1, r2, r3);
    r0 = r0 + 0x118;
    *(uint32_t *)((uint8_t *)(uintptr_t)r4 + 0x1c) = r0;
    return r0;
}

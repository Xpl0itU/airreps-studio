/*
 * Conversion proof (Task EO, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc13@-O2, gcc13@-O1, gcc15@-Os, gcc15@-O2, gcc15@-O1
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image); record: decomp/cwork/results-s605-full.json.
 * fn_081d9240 — S605 CM4 image, flash 0x081D9240, 20 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_081d9240__081d9240.c.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   mov r4, r0
 *   mov.w r0, #0x208
 *   bl ext_082e49a8
 *   add.w r0, r0, #0x118
 *   str r0, [r4, #0x1c]
 *   pop {r4, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082e49a8(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081d9240(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = a0;
    uint32_t r0 = ext_082e49a8(0x208, a1, a2, a3);
    r0 += 0x118;
    *(uint32_t *)((uint8_t *)(uintptr_t)r4 + 0x1c) = r0;
    return r0;
}

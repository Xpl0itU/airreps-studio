/*
 * Conversion proof (Task EO, 2026-12-16): C-byte — byte-identical: gcc13@-Os, gcc13@-O1, gcc15@-Os, gcc15@-O1
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image); record: decomp/cwork/results-s605-full.json.
 * fn_08239ac6 — S605 CM4 image, flash 0x08239AC6, 14 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_08239ac6__08239ac6.c.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   mov r4, r1
 *   bl ext_082e6740
 *   str r0, [r4]
 *   movs r0, #0
 *   pop {r4, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082e6740(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08239ac6(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0;
    uint32_t r4 = a1;

    r0 = ext_082e6740(a0, a1, a2, a3);
    *(uint32_t *)(uintptr_t)r4 = r0;
    return 0;
}

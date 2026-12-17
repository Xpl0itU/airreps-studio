/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_082952f4 — S605 CM4 image, flash 0x082952F4, 16 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_082952f4__082952f4.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   bl ext_082e48f4
 *   cmp r0, #0
 *   ldr r0, [pc, #4]
 *   it ne
 *   movne r0, #0
 *   pop {r3, pc}
 *   .word 0x03fffff1  @ pool +0x10
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082e48f4(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082952f4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = ext_082e48f4(a0, a1, a2, a3);
    uint32_t cond = (r0 != 0);
    r0 = 0x03fffff1u;
    if (cond) {
        r0 = 0;
    }
    return r0;
}

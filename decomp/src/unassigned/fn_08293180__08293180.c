/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_08293180 — S705 CM4 image, flash 0x08293180, 16 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_08293180__08293180.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   bl ext_082e276c
 *   cmp r0, #0
 *   ldr r0, [pc, #4]
 *   it ne
 *   movne r0, #0
 *   pop {r3, pc}
 *   .word 0x03fffff1  @ pool +0x10
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082e276c(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08293180(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r = ext_082e276c(a0, a1, a2, a3);
    uint32_t r0 = 0x03fffff1;
    if (r != 0) {
        r0 = 0;
    }
    return r0;
}

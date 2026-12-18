/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_08292ef0 — S605 CM4 image, flash 0x08292EF0, 20 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_08292ef0__08292ef0.c.
 *
 * Original disassembly:
 *   mov r1, r0
 *   push {r3, lr}
 *   ldr r2, [pc, #0xc]
 *   movs r0, #0
 *   bl ext_08283d4c
 *   subs r0, #0
 *   it ne
 *   movne r0, #1
 *   pop {r3, pc}
 *   .word 0x08292bcd  @ pool +0x14
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08283d4c(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08292ef0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r1 = a0;
    uint32_t r2 = 0x08292bcdu;
    uint32_t r0 = 0u;
    r0 = ext_08283d4c(r0, r1, r2, a3);
    r0 = r0 - 0u;
    if (r0 != 0u) {
        r0 = 1u;
    }
    return r0;
}

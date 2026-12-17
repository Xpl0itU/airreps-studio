/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_0825c284 — S605 CM4 image, flash 0x0825C284, 24 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_0825c284__0825c284.c.
 *
 * Original disassembly:
 *   ldr r1, [pc, #0x14]
 *   push {r3, lr}
 *   add.w r2, r1, #0xc
 *   add.w r0, r1, #0x20
 *   bl ext_0824429c
 *   subs r0, #0
 *   it ne
 *   movne r0, #1
 *   pop {r3, pc}
 *   .word 0x1423ae60  @ pool +0x18
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0824429c(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0825c284(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r1 = 0x1423ae60;
    uint32_t r2 = r1 + 0xc;
    uint32_t r0 = r1 + 0x20;
    r0 = ext_0824429c(r0, r1, r2, a3);
    if (r0 != 0) {
        r0 = 1;
    }
    return r0;
}

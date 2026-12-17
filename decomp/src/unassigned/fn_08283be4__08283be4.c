/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_08283be4 — S605 CM4 image, flash 0x08283BE4, 16 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_08283be4__08283be4.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   bl ext_08283be0
 *   ldr r3, [pc, #8]
 *   cmp r0, #0
 *   it eq
 *   moveq r0, r3
 *   pop {r3, pc}
 *   .word 0x08329064  @ pool +0x10
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08283be0(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08283be4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    r0 = ext_08283be0(r0, r1, r2, r3);
    r3 = 0x08329064;
    if (r0 == 0)
        r0 = r3;
    return r0;
}

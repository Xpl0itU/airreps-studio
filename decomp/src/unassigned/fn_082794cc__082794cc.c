/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_082794cc — S605 CM4 image, flash 0x082794CC, 24 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_082794cc__082794cc.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   movs r1, #2
 *   subs r0, #0x38
 *   bl ext_0827947c
 *   ldr r2, [pc, #0xc]
 *   ldr r3, [pc, #0xc]
 *   cmp r0, r2
 *   ite eq
 *   moveq r0, r3
 *   movne r0, #0
 *   pop {r3, pc}
 *   .word 0x03fffff2  @ pool +0x18
 *   .word 0x03fffff1  @ pool +0x1c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0827947c(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082794cc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0 - 0x38;
    r0 = ext_0827947c(r0, 2, a2, a3);
    uint32_t r2 = 0x03fffff2;
    uint32_t r3 = 0x03fffff1;
    if (r0 == r2) {
        r0 = r3;
    } else {
        r0 = 0;
    }
    return r0;
}

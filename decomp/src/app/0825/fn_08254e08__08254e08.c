/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_08254e08 — S705 CM4 image, flash 0x08254E08, 16 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_08254e08__08254e08.c.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   mov r4, r0
 *   bl ext_08237d44
 *   ldr r3, [pc, #4]
 *   strb.w r4, [r3, #0x20]
 *   pop {r4, pc}
 *   .word 0x1423ad20  @ pool +0x10
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08237d44(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08254e08(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0, r1 = a1, r2 = a2, r3 = a3, r4;
    r4 = r0;
    r0 = ext_08237d44(r0, r1, r2, r3);
    r3 = 0x1423ad20;
    *(uint8_t *)((uint8_t *)(uintptr_t)r3 + 0x20) = (uint8_t)r4;
    return r0;
}

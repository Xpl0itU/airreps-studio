/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_081fad8c — S605 CM4 image, flash 0x081FAD8C, 30 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_081fad8c__081fad8c.c.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   ldr r4, [pc, #0x1c]
 *   ldr r1, [pc, #0x1c]
 *   ldr r0, [pc, #0x20]
 *   movs r2, #0
 *   bl ext_08305298
 *   ldr r0, [r4, #0x24]
 *   bl ext_081fad40
 *   ldr r0, [r4, #0x28]
 *   pop.w {r4, lr}
 *   b.w ext_081fad40
 *   .word 0x14231bc4  @ pool +0x20
 *   .word 0x06027593  @ pool +0x24
 *   .word 0x08334c74  @ pool +0x28
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fad40(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08305298(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081fad8c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    uint32_t r1 = a1;
    uint32_t r2 = a2;
    uint32_t r3 = a3;
    uint32_t r4;

    r4 = 0x14231bc4u;
    r1 = 0x06027593u;
    r0 = 0x08334c74u;
    r2 = 0;
    r0 = ext_08305298(r0, r1, r2, r3);
    r0 = *(uint32_t *)((uint8_t *)(uintptr_t)r4 + 0x24);
    r0 = ext_081fad40(r0, r1, r2, r3);
    r0 = *(uint32_t *)((uint8_t *)(uintptr_t)r4 + 0x28);
    return ext_081fad40(r0, r1, r2, r3);
}

/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 58 seeded input cases (70 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_0825afd0 — S605 CM4 image, flash 0x0825AFD0, 12 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_0825afd0__0825afd0.c.
 *
 * Original disassembly:
 *   ldr r3, [pc, #8]
 *   ldr r3, [r3]
 *   ldr r3, [r3, #0x18]
 *   cbz r3, .L825afda_0825afd0
 *   bx r3
 *   .L825afda_0825afd0:
 *   bx lr
 *   .word 0x1423ae04  @ pool +0xc
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_0825afd0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    uint32_t r1 = a1;
    uint32_t r2 = a2;
    uint32_t r3 = *(uint32_t *)(uintptr_t)0x1423ae04u;
    r3 = *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 0x18);
    if (r3 != 0) {
        return ((uint32_t (*)(uint32_t, uint32_t, uint32_t, uint32_t))(uintptr_t)r3)(r0, r1, r2, r3);
    }
    return r0;
}

/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_08339018 — S605 CM4 image, flash 0x08339018, 24 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_08339018__08339018.c.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0x14]
 *   ldr r3, [r3]
 *   cbz r3, .L833902c_08339018
 *   ldr r3, [pc, #0x14]
 *   ldr r3, [r3]
 *   cmp r3, #0
 *   ite eq
 *   moveq r0, #2
 *   movne r0, #0
 *   bx lr
 *   .L833902c_08339018:
 *   movs r0, #1
 *   bx lr
 *   .word 0x1420b104  @ pool +0x18
 *   .word 0x1420b0ac  @ pool +0x1c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_08339018(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = *(uint32_t *)(uintptr_t)0x1420b104;
    if (r3 == 0) {
        goto L833902c_08339018;
    }
    r3 = *(uint32_t *)(uintptr_t)0x1420b0ac;
    if (r3 == 0) {
        return 2;
    }
    return 0;
L833902c_08339018:
    return 1;
}

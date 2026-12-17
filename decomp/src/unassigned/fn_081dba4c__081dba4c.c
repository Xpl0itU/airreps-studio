/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_081dba4c — S605 CM4 image, flash 0x081DBA4C, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_081dba4c__081dba4c.c.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0x18]
 *   ldr r2, [r3]
 *   orr.w r0, r0, r0, lsl #16
 *   ldr r3, [r2]
 *   cbz r1, .L81dba62_081dba4c
 *   orrs r3, r0
 *   .L81dba5a_081dba4c:
 *   str r3, [r2]
 *   movs r0, #1
 *   b.w ext_083058e8
 *   .L81dba62_081dba4c:
 *   bic.w r3, r3, r0
 *   b .L81dba5a_081dba4c
 *   .word 0x14206d88  @ pool +0x1c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_083058e8(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081dba4c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0x14206d88U;
    uint32_t r2 = *(uint32_t *)(uintptr_t)r3;
    uint32_t r0 = a0 | (a0 << 16);
    r3 = *(uint32_t *)(uintptr_t)r2;
    if (a1 == 0) {
        r3 &= ~r0;
    } else {
        r3 |= r0;
    }
    *(uint32_t *)(uintptr_t)r2 = r3;
    return ext_083058e8(1, a1, r2, r3);
}

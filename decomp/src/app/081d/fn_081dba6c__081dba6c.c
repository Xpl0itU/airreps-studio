/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_081dba6c — S605 CM4 image, flash 0x081DBA6C, 24 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_081dba6c__081dba6c.c.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0x14]
 *   ldr r2, [r3]
 *   ldr r3, [r2]
 *   cbz r1, .L81dba7e_081dba6c
 *   orrs r0, r3
 *   .L81dba76_081dba6c:
 *   str r0, [r2]
 *   movs r0, #1
 *   b.w ext_083058e8
 *   .L81dba7e_081dba6c:
 *   bic.w r0, r3, r0
 *   b .L81dba76_081dba6c
 *   .word 0x14206d88  @ pool +0x18
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_083058e8(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081dba6c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0x14206d88U;
    uint32_t r2 = *(uint32_t *)(uintptr_t)r3;
    r3 = *(uint32_t *)(uintptr_t)r2;
    uint32_t r0 = a0;
    if (a1 == 0) {
        r0 = r3 & ~r0;
    } else {
        r0 |= r3;
    }
    *(uint32_t *)(uintptr_t)r2 = r0;
    return ext_083058e8(1, a1, r2, r3);
}

/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_082816c4 — S605 CM4 image, flash 0x082816C4, 12 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_082816c4__082816c4.c.
 *
 * Original disassembly:
 *   ldr r3, [pc, #8]
 *   ldr r0, [r3]
 *   cbz r0, .L82816ce_082816c4
 *   b.w ext_081fd158
 *   .L82816ce_082816c4:
 *   bx lr
 *   .word 0x142413bc  @ pool +0xc
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fd158(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082816c4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0x142413bc;
    uint32_t r0 = *(uint32_t *)(uintptr_t)r3;
    if (r0 == 0)
        return r0;
    return ext_081fd158(r0, a1, a2, r3);
}

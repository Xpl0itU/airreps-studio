/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_081cc058 — S605 CM4 image, flash 0x081CC058, 16 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_081cc058__081cc058.c.
 *
 * Original disassembly:
 *   cmp r0, #2
 *   ittte ls
 *   ldrls r3, [pc, #8]
 *   ldrbls r0, [r3, r0]
 *   ubfxls.w r0, r0, #1, #1
 *   movhi r0, #0
 *   bx lr
 *   .word 0x14208e96  @ pool +0x10
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081cc058(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    if (r0 <= 2) {
        uint32_t r3 = 0x14208e96u;
        r0 = *(uint8_t *)((uint8_t *)(uintptr_t)r3 + r0);
        r0 = (r0 >> 1) & 1u;
    } else {
        r0 = 0;
    }
    return r0;
}

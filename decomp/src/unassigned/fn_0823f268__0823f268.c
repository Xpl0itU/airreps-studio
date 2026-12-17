/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_0823f268 — S605 CM4 image, flash 0x0823F268, 12 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_0823f268__0823f268.c.
 *
 * Original disassembly:
 *   cmp r0, #9
 *   itte ls
 *   ldrls r3, [pc, #4]
 *   ldrbls r0, [r3, r0]
 *   movhi r0, #0xff
 *   bx lr
 *   .word 0x08311fe0  @ pool +0xc
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_0823f268(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0;
    if (a0 <= 9) {
        uint32_t r3 = 0x08311fe0;
        r0 = *(uint8_t *)((uint8_t *)(uintptr_t)r3 + a0);
    } else {
        r0 = 0xff;
    }
    return r0;
}

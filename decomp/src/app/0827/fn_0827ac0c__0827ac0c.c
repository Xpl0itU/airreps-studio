/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_0827ac0c — S605 CM4 image, flash 0x0827AC0C, 18 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_0827ac0c__0827ac0c.c.
 *
 * Original disassembly:
 *   ldrh r3, [r0, #6]
 *   add r3, r0
 *   ldrh r0, [r3, #2]
 *   subs r0, #8
 *   cmp r0, #1
 *   ite hi
 *   movhi r0, #0
 *   movls r0, #1
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_0827ac0c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = *(uint16_t *)((uint8_t *)(uintptr_t)a0 + 6);
    r3 = r3 + a0;
    uint32_t r0 = *(uint16_t *)((uint8_t *)(uintptr_t)r3 + 2);
    r0 = r0 - 8;
    if (r0 > 1) {
        r0 = 0;
    } else {
        r0 = 1;
    }
    return r0;
}

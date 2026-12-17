/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_0828aaf2 — S605 CM4 image, flash 0x0828AAF2, 14 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_0828aaf2__0828aaf2.c.
 *
 * Original disassembly:
 *   ldrb r3, [r0, #0x1e]
 *   cmp r3, #2
 *   bls .L828aafc_0828aaf2
 *   b.w ext_082840b0
 *   .L828aafc_0828aaf2:
 *   b.w ext_08283ea4
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08283ea4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082840b0(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0828aaf2(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = *(uint8_t *)((uint8_t *)(uintptr_t)a0 + 0x1e);
    if (r3 <= 2) {
        goto L828aafc_0828aaf2;
    }
    return ext_082840b0(a0, a1, a2, r3);
L828aafc_0828aaf2:
    return ext_08283ea4(a0, a1, a2, r3);
}

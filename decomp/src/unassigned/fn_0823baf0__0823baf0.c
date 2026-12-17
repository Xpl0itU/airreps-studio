/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_0823baf0 — S605 CM4 image, flash 0x0823BAF0, 16 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_0823baf0__0823baf0.c.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0xc]
 *   ldr r0, [r3]
 *   cbz r0, .L823bafe_0823baf0
 *   movs r2, #0x28
 *   movs r1, #0
 *   b.w ext_08264998
 *   .L823bafe_0823baf0:
 *   bx lr
 *   .word 0x1423a060  @ pool +0x10
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08264998(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0823baf0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0;
    uint32_t r1;
    uint32_t r2;
    uint32_t r3 = 0x1423a060;

    r0 = *(uint32_t *)(uintptr_t)r3;
    if (r0 == 0) {
        return r0;
    }
    r2 = 0x28;
    r1 = 0;
    return ext_08264998(r0, r1, r2, r3);
}

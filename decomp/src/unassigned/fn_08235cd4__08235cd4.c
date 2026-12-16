/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_08235cd4 — S705 CM4 image, flash 0x08235CD4, 18 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_08235cd4__08235cd4.c.
 *
 * Original disassembly:
 *   mov r2, r0
 *   ldrd.w r0, r3, [r0, #0xc]
 *   subs r3, r3, r0
 *   subs r0, r3, #1
 *   itt mi
 *   ldrmi r3, [r2, #8]
 *   addmi r0, r0, r3
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_08235cd4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r2 = a0;
    uint32_t r0 = *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 0xc);
    uint32_t r3 = *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 0x10);
    r3 = r3 - r0;
    r0 = r3 - 1;
    if ((int32_t)r0 < 0) {
        r3 = *(uint32_t *)((uint8_t *)(uintptr_t)r2 + 8);
        r0 = r0 + r3;
    }
    return r0;
}

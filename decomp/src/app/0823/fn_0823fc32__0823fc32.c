/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_0823fc32 — S705 CM4 image, flash 0x0823FC32, 10 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_0823fc32__0823fc32.c.
 *
 * Original disassembly:
 *   ldr r3, [r0]
 *   .L823fc34_0823fc32:
 *   cbnz r3, .L823fc38_0823fc32
 *   bx lr
 *   .L823fc38_0823fc32:
 *   ldr r3, [r3, #0x20]
 *   b .L823fc34_0823fc32
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_0823fc32(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = *(uint32_t *)(uintptr_t)a0;
L823fc34_0823fc32:
    if (r3 != 0) {
        r3 = *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 0x20);
        goto L823fc34_0823fc32;
    }
    return a0;
}

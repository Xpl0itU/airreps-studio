/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_0824155e — S605 CM4 image, flash 0x0824155E, 10 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_0824155e__0824155e.c.
 *
 * Original disassembly:
 *   ldr r3, [r0]
 *   .L8241560_0824155e:
 *   cbnz r3, .L8241564_0824155e
 *   bx lr
 *   .L8241564_0824155e:
 *   ldr r3, [r3, #0x20]
 *   b .L8241560_0824155e
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_0824155e(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = *(uint32_t *)(uintptr_t)a0;
L8241560_0824155e:
    if (r3 != 0) {
        r3 = *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 0x20);
        goto L8241560_0824155e;
    }
    return a0;
}

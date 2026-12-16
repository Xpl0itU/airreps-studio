/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_081d9b7e — S705 CM4 image, flash 0x081D9B7E, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_081d9b7e__081d9b7e.c.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   mov r4, r0
 *   cbz r1, .L81d9b90_081d9b7e
 *   mov.w r0, #0x208
 *   bl ext_082e2848
 *   str r0, [r4, #0x1c]
 *   pop {r4, pc}
 *   .L81d9b90_081d9b7e:
 *   pop.w {r4, lr}
 *   b.w ext_081d923c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081d923c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082e2848(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081d9b7e(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    uint32_t r4;
    r4 = r0;
    if (r1 == 0)
        return ext_081d923c(r0, r1, r2, r3);
    r0 = 0x208;
    r0 = ext_082e2848(r0, r1, r2, r3);
    *(uint32_t *)((uint8_t *)(uintptr_t)r4 + 0x1c) = r0;
    return r0;
}

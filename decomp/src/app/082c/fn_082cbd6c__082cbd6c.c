/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_082cbd6c — S705 CM4 image, flash 0x082CBD6C, 24 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_082cbd6c__082cbd6c.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   movs r0, #2
 *   bl ext_082ab872
 *   cbz r0, .L82cbd82_082cbd6c
 *   ldrh r3, [r0]
 *   movs r1, #2
 *   adds r2, r0, r3
 *   strb r1, [r0, r3]
 *   movs r3, #0x44
 *   strb r3, [r2, #1]
 *   .L82cbd82_082cbd6c:
 *   pop {r3, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082ab872(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082cbd6c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0, r1, r2, r3;
    r0 = 2;
    r0 = ext_082ab872(r0, a1, a2, a3);
    if (r0 != 0) {
        r3 = *(uint16_t *)((uint8_t *)(uintptr_t)r0);
        r1 = 2;
        r2 = r0 + r3;
        *(uint8_t *)((uint8_t *)(uintptr_t)r0 + r3) = (uint8_t)r1;
        r3 = 0x44;
        *(uint8_t *)((uint8_t *)(uintptr_t)r2 + 1) = (uint8_t)r3;
    }
    return r0;
}

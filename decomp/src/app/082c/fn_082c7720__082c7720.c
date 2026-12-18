/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_082c7720 — S705 CM4 image, flash 0x082C7720, 24 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_082c7720__082c7720.c.
 *
 * Original disassembly:
 *   ldrh r2, [r1]
 *   mov r3, r1
 *   orr.w r0, r0, #0x40
 *   add r1, r2
 *   strb r0, [r3, r2]
 *   movs r2, #0
 *   strb r2, [r1, #1]
 *   mov r0, r3
 *   movs r1, #1
 *   b.w ext_082cd418
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082cd418(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082c7720(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0, r1 = a1, r2, r3;
    r2 = *(uint16_t *)(uintptr_t)r1;
    r3 = r1;
    r0 = r0 | 0x40;
    r1 = r1 + r2;
    *(uint8_t *)(uintptr_t)(r3 + r2) = (uint8_t)r0;
    r2 = 0;
    *(uint8_t *)(uintptr_t)(r1 + 1) = (uint8_t)r2;
    r0 = r3;
    r1 = 1;
    return ext_082cd418(r0, r1, r2, r3);
}

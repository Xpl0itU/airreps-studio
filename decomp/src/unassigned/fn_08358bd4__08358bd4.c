/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_08358bd4 — S705 CM4 image, flash 0x08358BD4, 18 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_08358bd4__08358bd4.c.
 *
 * Original disassembly:
 *   movs r3, #8
 *   strb r3, [r0]
 *   movs r3, #0x28
 *   strb r3, [r0, #1]
 *   movs r2, #7
 *   adds r1, #1
 *   adds r0, #2
 *   b.w ext_0833acd8
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0833acd8(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08358bd4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    *(uint8_t *)(uintptr_t)a0 = 8;
    *(uint8_t *)((uint8_t *)(uintptr_t)a0 + 1) = 0x28;
    uint32_t r2 = 7;
    return ext_0833acd8(a0 + 2, a1 + 1, r2, a3);
}

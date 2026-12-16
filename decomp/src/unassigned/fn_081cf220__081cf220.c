/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_081cf220 — S705 CM4 image, flash 0x081CF220, 10 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_081cf220__081cf220.c.
 *
 * Original disassembly:
 *   ldr r3, [pc, #8]
 *   mov r1, r0
 *   ldr r0, [r3, #8]
 *   b.w ext_083012b8
 *   .word 0x14209864  @ pool +0xc
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_083012b8(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081cf220(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0x14209864u;
    uint32_t r1 = a0;
    uint32_t r0 = *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 8);
    return ext_083012b8(r0, r1, a2, r3);
}

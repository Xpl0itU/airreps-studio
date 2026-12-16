/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_081cf7f8 — S705 CM4 image, flash 0x081CF7F8, 24 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_081cf7f8__081cf7f8.c.
 *
 * Original disassembly:
 *   push {r3, r4, r5, lr}
 *   ldr.w r5, [r1, #0xac]
 *   bl ext_081cf6dc
 *   movs r0, #0
 *   strb r0, [r5, #2]
 *   strb r0, [r5, #3]
 *   movs r3, #0x16
 *   strb.w r3, [r1, #0xc0]
 *   pop {r3, r4, r5, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081cf6dc(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081cf7f8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r5 = *(uint32_t *)((uint8_t *)(uintptr_t)a1 + 0xac);
    (void)ext_081cf6dc(a0, a1, a2, a3);
    uint32_t r0 = 0;
    *(uint8_t *)((uint8_t *)(uintptr_t)r5 + 2) = (uint8_t)r0;
    *(uint8_t *)((uint8_t *)(uintptr_t)r5 + 3) = (uint8_t)r0;
    uint32_t r3 = 0x16;
    *(uint8_t *)((uint8_t *)(uintptr_t)a1 + 0xc0) = (uint8_t)r3;
    return r0;
}

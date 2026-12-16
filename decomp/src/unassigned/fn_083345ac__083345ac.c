/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_083345ac — S705 CM4 image, flash 0x083345AC, 12 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_083345ac__083345ac.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   bl ext_083372d4
 *   ldr r3, [pc, #4]
 *   ldr r0, [r3]
 *   pop {r3, pc}
 *   .word 0x1420b668  @ pool +0xc
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_083372d4(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_083345ac(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3;
    (void)ext_083372d4(a0, a1, a2, a3);
    r3 = 0x1420b668;
    return *(uint32_t *)(uintptr_t)r3;
}

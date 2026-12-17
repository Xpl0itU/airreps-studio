/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_08205b88 — S605 CM4 image, flash 0x08205B88, 22 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_08205b88__08205b88.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   bl ext_082054b4
 *   ldr r1, [pc, #0x10]
 *   mov r3, r0
 *   movs r2, #1
 *   ldr r0, [pc, #0xc]
 *   bl ext_08305298
 *   movs r0, #0
 *   pop {r3, pc}
 *   .word 0x060657c0  @ pool +0x18
 *   .word 0x08334b94  @ pool +0x1c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082054b4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08305298(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08205b88(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    uint32_t r1 = a1;
    uint32_t r2 = a2;
    uint32_t r3 = a3;

    r0 = ext_082054b4(r0, r1, r2, r3);
    r1 = 0x060657c0;
    r3 = r0;
    r2 = 1;
    r0 = 0x08334b94;
    (void)ext_08305298(r0, r1, r2, r3);
    r0 = 0;
    return r0;
}

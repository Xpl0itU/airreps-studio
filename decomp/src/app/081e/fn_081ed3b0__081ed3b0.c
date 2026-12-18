/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_081ed3b0 — S705 CM4 image, flash 0x081ED3B0, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_081ed3b0__081ed3b0.c.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   cmp r0, #0
 *   ite eq
 *   moveq r4, #0x2a
 *   movne r4, #0
 *   ldr r1, [pc, #0x10]
 *   ldr r0, [pc, #0x10]
 *   mov r3, r4
 *   movs r2, #1
 *   bl ext_08302348
 *   mov r0, r4
 *   pop {r4, pc}
 *   .word 0x06021784  @ pool +0x1c
 *   .word 0x08331184  @ pool +0x20
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08302348(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081ed3b0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = (a0 == 0) ? 0x2a : 0;
    uint32_t r1 = 0x06021784u;
    uint32_t r0 = 0x08331184u;
    uint32_t r3 = r4;
    uint32_t r2 = 1;
    (void)ext_08302348(r0, r1, r2, r3);
    return r4;
}

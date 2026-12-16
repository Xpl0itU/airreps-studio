/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_08214630 — S705 CM4 image, flash 0x08214630, 20 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_08214630__08214630.c.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   ldr r4, [pc, #0x10]
 *   ldr r1, [pc, #0x10]
 *   ldr r3, [r4]
 *   ldr r0, [pc, #0x10]
 *   movs r2, #1
 *   bl ext_08302348
 *   ldr r0, [r4]
 *   pop {r4, pc}
 *   .word 0x14233484  @ pool +0x14
 *   .word 0x0607776c  @ pool +0x18
 *   .word 0x0833122c  @ pool +0x1c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08302348(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08214630(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = 0x14233484;
    uint32_t r1 = 0x0607776c;
    uint32_t r3 = *(uint32_t *)(uintptr_t)r4;
    uint32_t r0 = 0x0833122c;
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    (void)ext_08302348(r0, r1, 1, r3);
    return *(uint32_t *)(uintptr_t)r4;
}

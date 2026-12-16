/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_08261ae0 — S705 CM4 image, flash 0x08261AE0, 24 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_08261ae0__08261ae0.c.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   ldr r0, [pc, #0x14]
 *   bl ext_081ff798
 *   pop.w {r4, lr}
 *   mov r3, r0
 *   ldr r1, [pc, #0xc]
 *   ldr r0, [pc, #0xc]
 *   movs r2, #1
 *   b.w ext_08302348
 *   .word 0x08261965  @ pool +0x18
 *   .word 0x060c09ca  @ pool +0x1c
 *   .word 0x083311a0  @ pool +0x20
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081ff798(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08302348(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08261ae0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = 0x08261965;
    uint32_t r1;
    uint32_t r2;
    uint32_t r3;

    r0 = ext_081ff798(r0, a1, a2, a3);
    r3 = r0;
    r1 = 0x060c09ca;
    r0 = 0x083311a0;
    r2 = 1;
    return ext_08302348(r0, r1, r2, r3);
}

/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_081d4164 — S705 CM4 image, flash 0x081D4164, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_081d4164__081d4164.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   ldr r0, [pc, #0x18]
 *   ldr r1, [pc, #0x18]
 *   movs r2, #0
 *   bl ext_08302348
 *   ldr r3, [pc, #0x14]
 *   movs r2, #1
 *   strb r2, [r3]
 *   pop.w {r3, lr}
 *   movs r0, #0
 *   b.w ext_081d40b0
 *   .word 0x083310c0  @ pool +0x1c
 *   .word 0x0600786d  @ pool +0x20
 *   .word 0x1420a280  @ pool +0x24
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081d40b0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08302348(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081d4164(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = 0x083310c0;
    uint32_t r1 = 0x0600786d;
    uint32_t r2 = 0;
    uint32_t r3 = a3;
    r0 = ext_08302348(r0, r1, r2, r3);
    r3 = 0x1420a280;
    r2 = 1;
    *(uint8_t *)(uintptr_t)r3 = (uint8_t)r2;
    r3 = a3;
    r0 = 0;
    return ext_081d40b0(r0, r1, r2, r3);
}

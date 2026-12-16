/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_081d4e88 — S705 CM4 image, flash 0x081D4E88, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_081d4e88__081d4e88.c.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   bl ext_081cedb0
 *   ldr r3, [pc, #0x14]
 *   ldr r1, [pc, #0x14]
 *   strb r0, [r3]
 *   pop.w {r4, lr}
 *   mov r3, r0
 *   movs r2, #1
 *   ldr r0, [pc, #0xc]
 *   b.w ext_08302348
 *   .word 0x1420a2b4  @ pool +0x1c
 *   .word 0x060086ed  @ pool +0x20
 *   .word 0x083310c0  @ pool +0x24
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081cedb0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08302348(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081d4e88(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = ext_081cedb0(a0, a1, a2, a3);
    *(uint8_t *)(uintptr_t)0x1420a2b4 = (uint8_t)r0;
    uint32_t r3 = r0;
    return ext_08302348(0x083310c0, 0x060086ed, 1, r3);
}

/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_081f3a70 — S705 CM4 image, flash 0x081F3A70, 22 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_081f3a70__081f3a70.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   movs r2, #0
 *   ldr r1, [pc, #0x10]
 *   ldr r0, [pc, #0x14]
 *   bl ext_08302348
 *   ldr r3, [pc, #0x10]
 *   movs r2, #0
 *   strb r2, [r3, #0x14]
 *   str r2, [r3, #0x18]
 *   pop {r3, pc}
 *   .word 0x0602437f  @ pool +0x18
 *   .word 0x08331184  @ pool +0x1c
 *   .word 0x14206fe4  @ pool +0x20
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08302348(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081f3a70(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r2 = 0;
    uint32_t r1 = 0x0602437f;
    uint32_t r0 = 0x08331184;
    r0 = ext_08302348(r0, r1, r2, a3);
    *(uint8_t *)((uint8_t *)(uintptr_t)0x14206fe4 + 0x14) = 0;
    *(uint32_t *)((uint8_t *)(uintptr_t)0x14206fe4 + 0x18) = 0;
    return r0;
}

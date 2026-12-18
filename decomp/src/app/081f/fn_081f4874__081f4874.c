/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_081f4874 — S705 CM4 image, flash 0x081F4874, 24 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_081f4874__081f4874.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   movs r2, #0
 *   ldr r1, [pc, #0x10]
 *   ldr r0, [pc, #0x14]
 *   bl ext_08302348
 *   ldr r3, [pc, #0x10]
 *   ldr r2, [r3]
 *   cbz r2, .L81f488a_081f4874
 *   movs r2, #0
 *   str r2, [r3]
 *   .L81f488a_081f4874:
 *   pop {r3, pc}
 *   .word 0x06024941  @ pool +0x18
 *   .word 0x08331184  @ pool +0x1c
 *   .word 0x14231640  @ pool +0x20
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08302348(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081f4874(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r2 = 0;
    uint32_t r1 = 0x06024941;
    uint32_t r0 = 0x08331184;
    r0 = ext_08302348(r0, r1, r2, a3);
    uint32_t r3 = 0x14231640;
    r2 = *(uint32_t *)(uintptr_t)r3;
    if (r2 != 0) {
        r2 = 0;
        *(uint32_t *)(uintptr_t)r3 = r2;
    }
    return r0;
}

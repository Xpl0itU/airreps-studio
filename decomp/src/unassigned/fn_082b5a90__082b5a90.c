/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_082b5a90 — S705 CM4 image, flash 0x082B5A90, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_082b5a90__082b5a90.c.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0x18]
 *   ldrb r2, [r3]
 *   cmp r0, #0
 *   add.w r3, r2, #-1
 *   it lt
 *   movlt r3, #0
 *   add r0, r3
 *   sdiv.w r0, r0, r2
 *   smulbb.w r0, r0, r2
 *   sxtb r0, r0
 *   bx lr
 *   .word 0x14208cad  @ pool +0x1c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_082b5a90(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r2 = *(uint8_t *)(uintptr_t)0x14208cadu;
    uint32_t r3 = r2 - 1;
    if ((int32_t)a0 < 0) {
        r3 = 0;
    }
    uint32_t r0 = a0 + r3;
    r0 = (uint32_t)((int32_t)r0 / (int32_t)r2);
    r0 = (uint32_t)((int32_t)(int16_t)r0 * (int32_t)(int16_t)r2);
    r0 = (uint32_t)(int32_t)(int8_t)r0;
    return r0;
}

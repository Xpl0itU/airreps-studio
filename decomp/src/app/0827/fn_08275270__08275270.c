/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_08275270 — S705 CM4 image, flash 0x08275270, 16 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_08275270__08275270.c.
 *
 * Original disassembly:
 *   ldr r2, [pc, #0xc]
 *   ldr r3, [r2, #0x10]
 *   str r3, [r0]
 *   cbz r3, .L827527c_08275270
 *   ldrb r0, [r2]
 *   bx lr
 *   .L827527c_08275270:
 *   mov r0, r3
 *   bx lr
 *   .word 0x14240f68  @ pool +0x10
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_08275270(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r2 = 0x14240f68;
    uint32_t r3 = *(uint32_t *)((uint8_t *)(uintptr_t)r2 + 0x10);
    *(uint32_t *)(uintptr_t)a0 = r3;
    if (r3 == 0)
        return r3;
    return *(uint8_t *)(uintptr_t)r2;
}

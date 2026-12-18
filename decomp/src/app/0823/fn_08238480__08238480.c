/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_08238480 — S705 CM4 image, flash 0x08238480, 18 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_08238480__08238480.c.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0x10]
 *   ldrb r2, [r3]
 *   cbz r2, .L823848c_08238480
 *   movs r0, #0
 *   strb r0, [r3]
 *   bx lr
 *   .L823848c_08238480:
 *   mov.w r0, #-1
 *   bx lr
 *   .word 0x14235c15  @ pool +0x14
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_08238480(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0x14235c15u;
    uint32_t r2 = *(uint8_t *)(uintptr_t)r3;
    if (r2 == 0u)
        return 0xffffffffu;
    *(uint8_t *)(uintptr_t)r3 = 0u;
    return 0u;
}

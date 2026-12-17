/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_08295b3c — S605 CM4 image, flash 0x08295B3C, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_08295b3c__08295b3c.c.
 *
 * Original disassembly:
 *   ldr r1, [pc, #0x18]
 *   ldrb r3, [r1]
 *   cbz r3, .L8295b56_08295b3c
 *   ldr r3, [pc, #0x18]
 *   ldrb r2, [r3]
 *   cbz r2, .L8295b56_08295b3c
 *   movs r2, #0
 *   strb r2, [r1]
 *   ldr r0, [pc, #0x10]
 *   strb r2, [r3]
 *   mov r1, r2
 *   b.w ext_081fe058
 *   .L8295b56_08295b3c:
 *   bx lr
 *   .word 0x14241505  @ pool +0x1c
 *   .word 0x14241504  @ pool +0x20
 *   .word 0x24000016  @ pool +0x24
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fe058(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08295b3c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r1, r3, r2, r0;
    r1 = 0x14241505;
    r3 = *(uint8_t *)(uintptr_t)r1;
    if (r3 == 0) return a0;
    r3 = 0x14241504;
    r2 = *(uint8_t *)(uintptr_t)r3;
    if (r2 == 0) return a0;
    r2 = 0;
    *(uint8_t *)(uintptr_t)r1 = (uint8_t)r2;
    r0 = 0x24000016;
    *(uint8_t *)(uintptr_t)r3 = (uint8_t)r2;
    r1 = r2;
    return ext_081fe058(r0, r1, r2, r3);
}

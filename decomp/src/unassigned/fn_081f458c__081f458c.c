/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_081f458c — S605 CM4 image, flash 0x081F458C, 22 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_081f458c__081f458c.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   movs r2, #0
 *   ldr r1, [pc, #0x10]
 *   ldr r0, [pc, #0x14]
 *   bl ext_08305298
 *   ldr r3, [pc, #0x10]
 *   movs r2, #0
 *   strb r2, [r3, #0x14]
 *   str r2, [r3, #0x18]
 *   pop {r3, pc}
 *   .word 0x06024b62  @ pool +0x18
 *   .word 0x08335320  @ pool +0x1c
 *   .word 0x14206fe4  @ pool +0x20
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08305298(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081f458c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = ext_08305298(0x08335320, 0x06024b62, 0, a3);
    uint32_t r3 = 0x14206fe4;
    uint32_t r2 = 0;
    *(uint8_t *)((uint8_t *)(uintptr_t)r3 + 0x14) = (uint8_t)r2;
    *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 0x18) = r2;
    return r0;
}

/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_0820668c — S605 CM4 image, flash 0x0820668C, 20 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_0820668c__0820668c.c.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0x10]
 *   ldrb r2, [r3]
 *   cbnz r2, .L820669a_0820668c
 *   ldr r1, [pc, #0x10]
 *   ldr r0, [pc, #0x10]
 *   b.w ext_08305298
 *   .L820669a_0820668c:
 *   movs r0, #1
 *   b.w ext_082055e4
 *   .word 0x14232829  @ pool +0x14
 *   .word 0x06066850  @ pool +0x18
 *   .word 0x08334b94  @ pool +0x1c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082055e4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08305298(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0820668c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    uint32_t r1 = a1;
    uint32_t r2 = a2;
    uint32_t r3 = a3;

    r3 = 0x14232829;
    r2 = *(uint8_t *)(uintptr_t)r3;
    if (r2 == 0) {
        r1 = 0x06066850;
        r0 = 0x08334b94;
        return ext_08305298(r0, r1, r2, r3);
    }
    r0 = 1;
    return ext_082055e4(r0, r1, r2, r3);
}

/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_082076e8 — S605 CM4 image, flash 0x082076E8, 16 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_082076e8__082076e8.c.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0xc]
 *   ldr r1, [pc, #0x10]
 *   strh r0, [r3]
 *   movs r2, #1
 *   mov r3, r0
 *   ldr r0, [pc, #0xc]
 *   b.w ext_08305298
 *   .word 0x14207158  @ pool +0x10
 *   .word 0x06068805  @ pool +0x14
 *   .word 0x08334c04  @ pool +0x18
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08305298(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082076e8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    uint32_t r1 = a1;
    uint32_t r2 = a2;
    uint32_t r3;

    r3 = 0x14207158;
    r1 = 0x06068805;
    *(uint16_t *)(uintptr_t)r3 = (uint16_t)r0;
    r2 = 1;
    r3 = r0;
    r0 = 0x08334c04;
    return ext_08305298(r0, r1, r2, r3);
}

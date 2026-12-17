/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_081e49a0 — S605 CM4 image, flash 0x081E49A0, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_081e49a0__081e49a0.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   ldr r3, [pc, #0x18]
 *   movs r2, #1
 *   str r2, [r3]
 *   bl ext_08264f8c
 *   pop.w {r3, lr}
 *   ldr r1, [pc, #0xc]
 *   ldr r0, [pc, #0x10]
 *   movs r2, #0
 *   b.w ext_08305298
 *   .word 0x14230184  @ pool +0x1c
 *   .word 0x06019cdb  @ pool +0x20
 *   .word 0x083353e4  @ pool +0x24
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08264f8c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08305298(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081e49a0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0, r1 = a1, r2 = a2, r3 = a3;

    r3 = 0x14230184;
    r2 = 1;
    *(uint32_t *)(uintptr_t)r3 = r2;
    r0 = ext_08264f8c(r0, r1, r2, r3);
    r3 = a3;
    r1 = 0x06019cdb;
    r0 = 0x083353e4;
    r2 = 0;
    return ext_08305298(r0, r1, r2, r3);
}

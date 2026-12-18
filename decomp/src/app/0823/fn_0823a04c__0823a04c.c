/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_0823a04c — S605 CM4 image, flash 0x0823A04C, 30 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_0823a04c__0823a04c.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   mov r1, r0
 *   movs r3, #1
 *   movs r2, #0
 *   movw.w r0, #0x2c03
 *   bl ext_081d942c
 *   ldr r1, [pc, #0xc]
 *   ldr r0, [pc, #0x10]
 *   movs r2, #0
 *   bl ext_08305298
 *   movs r0, #0
 *   pop {r3, pc}
 *   .word 0x0609cfb5  @ pool +0x20
 *   .word 0x08335128  @ pool +0x24
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081d942c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08305298(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0823a04c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    uint32_t r1 = a1;
    uint32_t r2 = a2;
    uint32_t r3 = a3;

    r1 = r0;
    r3 = 1;
    r2 = 0;
    r0 = 0x2c03;
    (void)ext_081d942c(r0, r1, r2, r3);
    r1 = 0x0609cfb5;
    r0 = 0x08335128;
    r2 = 0;
    (void)ext_08305298(r0, r1, r2, r3);
    return 0;
}

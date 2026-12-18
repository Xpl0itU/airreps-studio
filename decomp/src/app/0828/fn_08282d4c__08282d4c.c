/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_08282d4c — S705 CM4 image, flash 0x08282D4C, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_08282d4c__08282d4c.c.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   movs r1, #3
 *   bl ext_082766b8
 *   ldr r1, [pc, #0x10]
 *   mov r4, r0
 *   mov r3, r0
 *   movs r2, #1
 *   ldr r0, [pc, #0xc]
 *   bl ext_081fc2c4
 *   mov r0, r4
 *   pop {r4, pc}
 *   .word 0x0603a6e8  @ pool +0x1c
 *   .word 0x08307943  @ pool +0x20
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc2c4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082766b8(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08282d4c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = ext_082766b8(a0, 3, a2, a3);
    uint32_t r1 = 0x0603a6e8;
    uint32_t r4 = r0;
    uint32_t r3 = r0;
    uint32_t r2 = 1;
    r0 = 0x08307943;
    (void)ext_081fc2c4(r0, r1, r2, r3);
    r0 = r4;
    return r0;
}

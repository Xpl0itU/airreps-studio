/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_0829350c — S705 CM4 image, flash 0x0829350C, 30 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_0829350c__0829350c.c.
 *
 * Original disassembly:
 *   subs r3, r1, #1
 *   rsbs r1, r3, #0
 *   adcs r1, r3
 *   push {r4, lr}
 *   bl ext_081fc7f6
 *   ldr r1, [pc, #0x10]
 *   mov r4, r0
 *   mov r3, r0
 *   movs r2, #1
 *   ldr r0, [pc, #0xc]
 *   bl ext_081fc2c4
 *   mov r0, r4
 *   pop {r4, pc}
 *   .word 0x0604fe39  @ pool +0x20
 *   .word 0x083079d1  @ pool +0x24
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc2c4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fc7f6(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0829350c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    uint32_t r1 = a1;
    uint32_t r2 = a2;
    uint32_t r3 = a3;
    uint32_t r4;

    r3 = r1 - 1;
    r1 = 0u - r3;
    r1 = r1 + r3 + (r3 == 0u ? 1u : 0u);
    r0 = ext_081fc7f6(r0, r1, r2, r3);
    r1 = 0x0604fe39u;
    r4 = r0;
    r3 = r0;
    r2 = 1;
    r0 = 0x083079d1u;
    (void)ext_081fc2c4(r0, r1, r2, r3);
    r0 = r4;
    return r0;
}

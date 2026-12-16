/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_0820e472 — S705 CM4 image, flash 0x0820E472, 24 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_0820e472__0820e472.c.
 *
 * Original disassembly:
 *   push {r0, r1, r4, lr}
 *   str r0, [sp, #4]
 *   bl ext_08301578
 *   ldr r2, [sp, #4]
 *   movs r1, #0
 *   mov r4, r0
 *   bl ext_0820e46e
 *   mov r0, r4
 *   add sp, #8
 *   pop {r4, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0820e46e(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08301578(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0820e472(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0, r1 = a1, r2 = a2, r3 = a3, r4;
    r2 = r0;
    r0 = ext_08301578(r0, r1, r2, r3);
    r1 = 0;
    r4 = r0;
    (void)ext_0820e46e(r0, r1, r2, r3);
    r0 = r4;
    return r0;
}

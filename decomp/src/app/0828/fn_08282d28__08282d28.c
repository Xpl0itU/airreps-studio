/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_08282d28 — S705 CM4 image, flash 0x08282D28, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_08282d28__08282d28.c.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   mov r3, r0
 *   mov r4, r0
 *   ldr r1, [pc, #0x14]
 *   ldr r0, [pc, #0x14]
 *   movs r2, #1
 *   bl ext_081fc2f0
 *   mov r0, r4
 *   pop.w {r4, lr}
 *   b.w ext_0827611a
 *   .word 0x06039a8c  @ pool +0x1c
 *   .word 0x08307943  @ pool +0x20
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc2f0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0827611a(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08282d28(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = a0;
    uint32_t r4 = a0;
    uint32_t r1 = 0x06039a8c;
    uint32_t r0 = 0x08307943;
    uint32_t r2 = 1;
    (void)ext_081fc2f0(r0, r1, r2, r3);
    r0 = r4;
    return ext_0827611a(r0, r1, r2, r3);
}

/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_0821f470 — S605 CM4 image, flash 0x0821F470, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_0821f470__0821f470.c.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   ldr r4, [pc, #0x18]
 *   ldr r1, [pc, #0x18]
 *   ldr r0, [pc, #0x1c]
 *   movs r2, #0
 *   bl ext_08305298
 *   mov r1, r4
 *   movs r0, #0
 *   bl ext_0821f138
 *   mov r0, r4
 *   pop {r4, pc}
 *   .word 0x14233d58  @ pool +0x1c
 *   .word 0x060826a0  @ pool +0x20
 *   .word 0x08334bb0  @ pool +0x24
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0821f138(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08305298(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0821f470(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = 0x14233d58u;
    (void)ext_08305298(0x08334bb0u, 0x060826a0u, 0u, a3);
    (void)ext_0821f138(0u, r4, 0u, a3);
    return r4;
}

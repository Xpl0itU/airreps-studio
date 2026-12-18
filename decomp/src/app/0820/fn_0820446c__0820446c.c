/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_0820446c — S605 CM4 image, flash 0x0820446C, 30 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_0820446c__0820446c.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   ldr r1, [pc, #0x1c]
 *   ldr r0, [pc, #0x1c]
 *   movs r2, #0
 *   bl ext_08305298
 *   movs r1, #1
 *   mov r0, r1
 *   bl ext_082018e0
 *   pop.w {r3, lr}
 *   ldr r0, [pc, #0xc]
 *   b.w ext_081fd90c
 *   .word 0x06063b86  @ pool +0x20
 *   .word 0x08334b78  @ pool +0x24
 *   .word 0x8801000e  @ pool +0x28
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fd90c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082018e0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08305298(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0820446c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    uint32_t r1 = a1;
    uint32_t r2 = a2;
    uint32_t r3 = a3;

    r1 = 0x06063b86;
    r0 = 0x08334b78;
    r2 = 0;
    (void)ext_08305298(r0, r1, r2, r3);
    r1 = 1;
    r0 = r1;
    (void)ext_082018e0(r0, r1, r2, r3);
    r0 = 0x8801000e;
    return ext_081fd90c(r0, r1, r2, r3);
}

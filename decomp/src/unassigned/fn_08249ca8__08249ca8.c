/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_08249ca8 — S605 CM4 image, flash 0x08249CA8, 30 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_08249ca8__08249ca8.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   bl ext_0824b778
 *   bl ext_0824b920
 *   ldr r1, [pc, #0x14]
 *   mov r3, r0
 *   movs r2, #1
 *   ldr r0, [pc, #0x10]
 *   bl ext_08305298
 *   pop.w {r3, lr}
 *   b.w ext_08228208
 *   .word 0x060a7ab1  @ pool +0x20
 *   .word 0x08334f30  @ pool +0x24
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08228208(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0824b778(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0824b920(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08305298(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08249ca8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = ext_0824b778(a0, a1, a2, a3);
    r0 = ext_0824b920(r0, a1, a2, a3);
    uint32_t r1 = 0x060a7ab1u;
    uint32_t r3 = r0;
    uint32_t r2 = 1u;
    r0 = 0x08334f30u;
    r0 = ext_08305298(r0, r1, r2, r3);
    return ext_08228208(r0, r1, r2, a3);
}

/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_0820ed48 — S605 CM4 image, flash 0x0820ED48, 22 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_0820ed48__0820ed48.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   ldr r1, [pc, #0x14]
 *   movs r0, #0x31
 *   bl ext_0820d270
 *   pop.w {r3, lr}
 *   ldr r1, [pc, #0xc]
 *   movs r0, #0x32
 *   b.w ext_0820d270
 *   .word 0x0821d0f1  @ pool +0x18
 *   .word 0x082143b1  @ pool +0x1c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0820d270(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0820ed48(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r2 = a2, r3 = a3;
    (void)ext_0820d270(0x31, 0x0821d0f1u, r2, r3);
    uint32_t r1 = 0x082143b1u;
    uint32_t r0 = 0x32;
    return ext_0820d270(r0, r1, r2, r3);
}

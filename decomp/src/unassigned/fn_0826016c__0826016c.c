/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_0826016c — S605 CM4 image, flash 0x0826016C, 24 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_0826016c__0826016c.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   movs r0, #2
 *   bl ext_0822c4ec
 *   bl ext_082604bc
 *   bl ext_081d73e0
 *   pop.w {r3, lr}
 *   b.w ext_08236084
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081d73e0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0822c4ec(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08236084(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082604bc(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0826016c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0;
    r0 = ext_0822c4ec(2u, a1, a2, a3);
    r0 = ext_082604bc(r0, a1, a2, a3);
    r0 = ext_081d73e0(r0, a1, a2, a3);
    return ext_08236084(r0, a1, a2, a3);
}

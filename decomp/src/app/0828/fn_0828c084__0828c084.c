/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_0828c084 — S605 CM4 image, flash 0x0828C084, 24 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_0828c084__0828c084.c.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   mov r4, r0
 *   bl ext_082816a8
 *   uxth r1, r4
 *   movs r0, #0x19
 *   bl ext_08279bd4
 *   pop.w {r4, lr}
 *   b.w ext_082816c4
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08279bd4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082816a8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082816c4(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0828c084(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    uint32_t r1 = a1;
    uint32_t r2 = a2;
    uint32_t r3 = a3;
    uint32_t r4 = a0;
    r0 = ext_082816a8(r0, r1, r2, r3);
    r1 = r4 & 0xffff;
    r0 = 0x19;
    r0 = ext_08279bd4(r0, r1, r2, r3);
    return ext_082816c4(r0, r1, r2, r3);
}

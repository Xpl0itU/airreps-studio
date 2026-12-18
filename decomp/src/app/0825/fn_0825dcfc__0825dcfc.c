/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_0825dcfc — S705 CM4 image, flash 0x0825DCFC, 22 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_0825dcfc__0825dcfc.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   bl ext_08301728
 *   ldr r1, [pc, #0x10]
 *   pop.w {r3, lr}
 *   movs r2, #0xa2
 *   add.w r0, r1, #0x3e
 *   b.w ext_08264098
 *   .word 0x060bd48a  @ pool +0x18
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08264098(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08301728(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0825dcfc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)ext_08301728(a0, a1, a2, a3);
    uint32_t r1 = 0x060bd48a;
    uint32_t r0 = r1 + 0x3e;
    return ext_08264098(r0, r1, 0xa2, a3);
}

/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_0825a246 — S605 CM4 image, flash 0x0825A246, 24 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_0825a246__0825a246.c.
 *
 * Original disassembly:
 *   movs r1, #0
 *   push {r4, lr}
 *   mov r0, r1
 *   bl ext_0822ae48
 *   mov r4, r0
 *   bl ext_0825a234
 *   orr.w r0, r0, r4, lsl #4
 *   uxtb r0, r0
 *   pop {r4, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0822ae48(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0825a234(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0825a246(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0, r1, r4;
    r1 = 0;
    r0 = r1;
    r0 = ext_0822ae48(r0, r1, a2, a3);
    r4 = r0;
    r0 = ext_0825a234(r0, r1, a2, a3);
    r0 = r0 | (r4 << 4);
    r0 = r0 & 0xffu;
    return r0;
}

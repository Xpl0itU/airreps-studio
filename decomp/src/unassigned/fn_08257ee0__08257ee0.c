/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_08257ee0 — S705 CM4 image, flash 0x08257EE0, 24 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_08257ee0__08257ee0.c.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   bl ext_0825b624
 *   mov r4, r0
 *   bl ext_0821f5c4
 *   cbz r0, .L8257ef4_08257ee0
 *   orr.w r4, r4, #2
 *   uxtb r4, r4
 *   .L8257ef4_08257ee0:
 *   mov r0, r4
 *   pop {r4, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0821f5c4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0825b624(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08257ee0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    uint32_t r4;
    r0 = ext_0825b624(r0, r1, r2, r3);
    r4 = r0;
    r0 = ext_0821f5c4(r0, r1, r2, r3);
    if (r0 == 0) goto L8257ef4_08257ee0;
    r4 = r4 | 2;
    r4 = r4 & 0xff;
L8257ef4_08257ee0:
    r0 = r4;
    return r0;
}

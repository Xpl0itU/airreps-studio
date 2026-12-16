/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_0833dd8e — S705 CM4 image, flash 0x0833DD8E, 20 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_0833dd8e__0833dd8e.c.
 *
 * Original disassembly:
 *   push {r0, r1, r4, lr}
 *   movs r4, #0
 *   mov r3, r2
 *   str r4, [sp]
 *   mov r2, r1
 *   mov r1, r4
 *   bl ext_0835e8d0
 *   add sp, #8
 *   pop {r4, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0835e8d0(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0833dd8e(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    return ext_0835e8d0(a0, 0, a1, a2);
}

/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_0833dd40 — S705 CM4 image, flash 0x0833DD40, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_0833dd40__0833dd40.c.
 *
 * Original disassembly:
 *   push {r0, r1, r4, lr}
 *   mov r4, r0
 *   bl ext_0835e960
 *   movs r3, #0
 *   mov r2, r0
 *   str r3, [sp]
 *   movs r1, #1
 *   mov r0, r4
 *   bl ext_0835e470
 *   add sp, #8
 *   pop {r4, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0835e470(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0835e960(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0833dd40(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = a0;
    uint32_t r0 = ext_0835e960(a0, a1, a2, a3);
    uint32_t r2 = r0;
    uint32_t r3 = 0;
    uint32_t slot = r3;
    (void)slot;
    return ext_0835e470(r4, 1, r2, r3);
}

/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_082e72e0 — S705 CM4 image, flash 0x082E72E0, 22 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_082e72e0__082e72e0.c.
 *
 * Original disassembly:
 *   push {r0, r1, r4, lr}
 *   mov r4, r1
 *   str r3, [sp]
 *   mov r1, r2
 *   mov r3, r4
 *   mov.w r2, #0x140
 *   bl ext_082e72a8
 *   add sp, #8
 *   pop {r4, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082e72a8(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082e72e0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = a1;
    uint32_t sp0 = a3;
    (void)sp0;
    uint32_t r1 = a2;
    uint32_t r3 = r4;
    uint32_t r2 = 0x140;
    return ext_082e72a8(a0, r1, r2, r3);
}

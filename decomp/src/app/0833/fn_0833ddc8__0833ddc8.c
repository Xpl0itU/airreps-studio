/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_0833ddc8 — S705 CM4 image, flash 0x0833DDC8, 12 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_0833ddc8__0833ddc8.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   mov r1, r0
 *   ldr r0, [pc, #4]
 *   bl ext_0835e260
 *   pop {r3, pc}
 *   .word 0x01020001  @ pool +0xc
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0835e260(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0833ddc8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    return ext_0835e260(0x01020001, a0, a2, a3);
}

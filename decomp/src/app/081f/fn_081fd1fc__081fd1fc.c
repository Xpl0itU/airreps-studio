/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_081fd1fc — S705 CM4 image, flash 0x081FD1FC, 30 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_081fd1fc__081fd1fc.c.
 *
 * Original disassembly:
 *   push {r3, r4, r5, lr}
 *   mov r5, r0
 *   ldr r0, [pc, #0x18]
 *   mov r4, r1
 *   bl ext_081fbf8c
 *   bl ext_081fbfa0
 *   mov r1, r5
 *   mov r2, r0
 *   mov r0, r4
 *   pop.w {r3, r4, r5, lr}
 *   b.w ext_081fbfa8
 *   .word 0x081fd0b5  @ pool +0x20
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fbf8c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fbfa0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fbfa8(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081fd1fc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = a1;
    uint32_t r0 = ext_081fbf8c(0x081fd0b5, a1, a2, a3);
    r0 = ext_081fbfa0(r0, a1, a2, a3);
    return ext_081fbfa8(r4, a0, r0, a3);
}

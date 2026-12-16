/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_082cc4f0 — S705 CM4 image, flash 0x082CC4F0, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_082cc4f0__082cc4f0.c.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   ldr r0, [pc, #0x18]
 *   bl ext_08301aa8
 *   mov r4, r0
 *   ldr r0, [pc, #0x14]
 *   bl ext_08301aa8
 *   cmn r4, r0
 *   ite eq
 *   moveq r0, #1
 *   movne r0, #0
 *   pop {r4, pc}
 *   .word 0x14244668  @ pool +0x1c
 *   .word 0x1424465c  @ pool +0x20
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08301aa8(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082cc4f0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0, r4;
    r0 = 0x14244668;
    r0 = ext_08301aa8(r0, a1, a2, a3);
    r4 = r0;
    r0 = 0x1424465c;
    r0 = ext_08301aa8(r0, a1, a2, a3);
    if ((uint32_t)(r4 + r0) == 0) {
        r0 = 1;
    } else {
        r0 = 0;
    }
    return r0;
}

/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_082ce650 — S605 CM4 image, flash 0x082CE650, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_082ce650__082ce650.c.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   ldr r0, [pc, #0x18]
 *   bl ext_083050f8
 *   mov r4, r0
 *   ldr r0, [pc, #0x14]
 *   bl ext_083050f8
 *   cmn r4, r0
 *   ite eq
 *   moveq r0, #1
 *   movne r0, #0
 *   pop {r4, pc}
 *   .word 0x14244648  @ pool +0x1c
 *   .word 0x1424463c  @ pool +0x20
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_083050f8(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082ce650(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    a0 = 0x14244648;
    a0 = ext_083050f8(a0, a1, a2, a3);
    uint32_t r4 = a0;
    a0 = 0x1424463c;
    a0 = ext_083050f8(a0, a1, a2, a3);
    if ((uint32_t)(r4 + a0) == 0) {
        a0 = 1;
    } else {
        a0 = 0;
    }
    return a0;
}

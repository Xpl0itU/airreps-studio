/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_08283198 — S605 CM4 image, flash 0x08283198, 22 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_08283198__08283198.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   bl ext_082816a8
 *   ldr r3, [pc, #0x10]
 *   movs r2, #1
 *   strb.w r2, [r3, #0x134]
 *   bl ext_082816c4
 *   movs r0, #0
 *   pop {r3, pc}
 *   .word 0x14241014  @ pool +0x18
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082816a8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082816c4(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08283198(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    r0 = ext_082816a8(r0, r1, r2, r3);
    r3 = 0x14241014;
    r2 = 1;
    *(uint8_t *)((uint8_t *)(uintptr_t)r3 + 0x134) = (uint8_t)r2;
    r0 = ext_082816c4(r0, r1, r2, r3);
    r0 = 0;
    return r0;
}

/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_08296ef8 — S605 CM4 image, flash 0x08296EF8, 22 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_08296ef8__08296ef8.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   bl ext_08305da8
 *   ldrb r3, [r0]
 *   ldr r2, [pc, #0xc]
 *   movs r1, #0xc
 *   subs r3, #0x30
 *   mla.w r3, r1, r3, r2
 *   ldrb r0, [r3, #8]
 *   pop {r3, pc}
 *   .word 0x142415b0  @ pool +0x18
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08305da8(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08296ef8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = ext_08305da8(a0, a1, a2, a3);
    uint32_t r3 = *(uint8_t *)(uintptr_t)r0;
    uint32_t r2 = 0x142415b0u;
    uint32_t r1 = 0xcu;
    r3 = r3 - 0x30u;
    r3 = r1 * r3 + r2;
    r0 = *(uint8_t *)((uint8_t *)(uintptr_t)r3 + 8);
    return r0;
}

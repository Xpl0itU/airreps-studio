/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_081e4fd8 — S605 CM4 image, flash 0x081E4FD8, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_081e4fd8__081e4fd8.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   ldr r3, [pc, #0x18]
 *   movs r1, #0
 *   ldr r0, [r3]
 *   bl ext_08305278
 *   cbz r0, .L81e4ff0_081e4fd8
 *   pop.w {r3, lr}
 *   ldr r0, [pc, #0xc]
 *   b.w ext_08265b24
 *   .L81e4ff0_081e4fd8:
 *   pop {r3, pc}
 *   .word 0x14206ea8  @ pool +0x1c
 *   .word 0x0830a4ea  @ pool +0x20
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08265b24(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08305278(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081e4fd8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    uint32_t r1 = a1;
    uint32_t r2 = a2;
    uint32_t r3;
    r3 = 0x14206ea8u;
    r1 = 0u;
    r0 = *(uint32_t *)(uintptr_t)r3;
    r0 = ext_08305278(r0, r1, r2, r3);
    if (r0 == 0u) {
        return r0;
    }
    r0 = 0x0830a4eau;
    return ext_08265b24(r0, r1, r2, r3);
}

/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 127 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_0827c97c — S605 CM4 image, flash 0x0827C97C, 30 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_0827c97c__0827c97c.c.
 *
 * Original disassembly:
 *   ldrb.w r3, [r0, #0x56]
 *   cmp r3, #1
 *   beq .L827c98e_0827c97c
 *   cmp r3, #2
 *   beq .L827c992_0827c97c
 *   cbnz r3, .L827c996_0827c97c
 *   b.w ext_0827c478
 *   .L827c98e_0827c97c:
 *   b.w ext_0827c764
 *   .L827c992_0827c97c:
 *   b.w ext_0827c638
 *   .L827c996_0827c97c:
 *   movs r0, #0
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0827c478(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0827c638(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0827c764(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0827c97c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = *(uint8_t *)((uint8_t *)(uintptr_t)a0 + 0x56);
    if (r3 == 1) {
        return ext_0827c764(a0, a1, a2, a3);
    }
    if (r3 == 2) {
        return ext_0827c638(a0, a1, a2, a3);
    }
    if (r3 != 0) {
        return 0;
    }
    return ext_0827c478(a0, a1, a2, a3);
}

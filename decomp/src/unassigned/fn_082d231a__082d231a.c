/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_082d231a — S605 CM4 image, flash 0x082D231A, 22 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_082d231a__082d231a.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   ldrb r3, [r0, #4]
 *   bfc.w r3, #1, #1
 *   strb r3, [r0, #4]
 *   bl ext_082d21e8
 *   pop.w {r3, lr}
 *   b.w ext_082d22b0
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082d21e8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d22b0(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082d231a(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = *(uint8_t *)((uint8_t *)(uintptr_t)a0 + 4);
    r3 &= ~2u;
    *(uint8_t *)((uint8_t *)(uintptr_t)a0 + 4) = (uint8_t)r3;
    uint32_t r0 = ext_082d21e8(a0, a1, a2, r3);
    return ext_082d22b0(r0, a1, a2, a3);
}

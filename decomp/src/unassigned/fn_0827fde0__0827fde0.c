/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_0827fde0 — S605 CM4 image, flash 0x0827FDE0, 24 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_0827fde0__0827fde0.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   mov r2, r1
 *   ldr r1, [pc, #0x10]
 *   bl ext_082802ca
 *   cbz r0, .L827fdf6_0827fde0
 *   pop.w {r3, lr}
 *   movs r1, #0
 *   b.w ext_08280292
 *   .L827fdf6_0827fde0:
 *   pop {r3, pc}
 *   .word 0x082802c1  @ pool +0x18
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08280292(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082802ca(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0827fde0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r2 = a1;
    uint32_t r1 = 0x082802c1u;
    uint32_t r0 = ext_082802ca(a0, r1, r2, a3);
    if (r0 == 0) {
        return 0;
    }
    return ext_08280292(r0, 0, r2, a3);
}

/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_0827dc80 — S705 CM4 image, flash 0x0827DC80, 24 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_0827dc80__0827dc80.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   mov r2, r1
 *   ldr r1, [pc, #0x10]
 *   bl ext_0827e16a
 *   cbz r0, .L827dc96_0827dc80
 *   pop.w {r3, lr}
 *   movs r1, #0
 *   b.w ext_0827e132
 *   .L827dc96_0827dc80:
 *   pop {r3, pc}
 *   .word 0x0827e161  @ pool +0x18
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0827e132(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0827e16a(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0827dc80(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r2 = a1;
    uint32_t r1 = 0x0827e161;
    uint32_t r0 = ext_0827e16a(a0, r1, r2, a3);
    if (r0 == 0) {
        return r0;
    }
    return ext_0827e132(r0, 0, r2, a3);
}

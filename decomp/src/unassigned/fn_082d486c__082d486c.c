/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_082d486c — S605 CM4 image, flash 0x082D486C, 16 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_082d486c__082d486c.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   ldr r0, [pc, #0xc]
 *   bl ext_08304fb8
 *   cmp r0, #0
 *   it lo
 *   movlo r0, #0
 *   pop {r3, pc}
 *   .word 0x04026de8  @ pool +0x10
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08304fb8(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082d486c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = 0x04026de8u;
    r0 = ext_08304fb8(r0, a1, a2, a3);
    if ((uint32_t)r0 < 0u) {
        r0 = 0;
    }
    return r0;
}

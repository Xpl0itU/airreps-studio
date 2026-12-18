/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_0824d0b0 — S605 CM4 image, flash 0x0824D0B0, 20 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_0824d0b0__0824d0b0.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   mov r3, r0
 *   mov r0, r1
 *   cbnz r3, .L824d0c0_0824d0b0
 *   ldr r1, [pc, #8]
 *   movs r2, #8
 *   bl ext_08305718
 *   .L824d0c0_0824d0b0:
 *   movs r0, #0
 *   pop {r3, pc}
 *   .word 0x1423aab1  @ pool +0x14
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08305718(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0824d0b0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = a0;
    uint32_t r0 = a1;
    if (r3 == 0u) {
        uint32_t r1 = 0x1423aab1u;
        uint32_t r2 = 8u;
        r0 = ext_08305718(r0, r1, r2, r3);
    }
    r0 = 0;
    return r0;
}

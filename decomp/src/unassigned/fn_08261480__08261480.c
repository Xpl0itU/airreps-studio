/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_08261480 — S605 CM4 image, flash 0x08261480, 16 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_08261480__08261480.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   cbz r0, .L826148c_08261480
 *   bl ext_0823d360
 *   movs r0, #0
 *   .L826148a_08261480:
 *   pop {r3, pc}
 *   .L826148c_08261480:
 *   ldr r0, [pc, #0]
 *   b .L826148a_08261480
 *   .word 0x03fffff1  @ pool +0x10
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0823d360(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08261480(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    if (a0 == 0) {
        return 0x03fffff1u;
    }
    (void)ext_0823d360(a0, a1, a2, a3);
    return 0;
}

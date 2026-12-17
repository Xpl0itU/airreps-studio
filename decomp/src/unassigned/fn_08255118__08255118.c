/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_08255118 — S605 CM4 image, flash 0x08255118, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_08255118__08255118.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   ldr r1, [pc, #0x18]
 *   ldr r0, [pc, #0x18]
 *   movs r2, #0
 *   bl ext_08305298
 *   movs r2, #0
 *   mov r0, r2
 *   movs r1, #5
 *   bl ext_082541b4
 *   movs r0, #0
 *   pop {r3, pc}
 *   .word 0x060b410d  @ pool +0x1c
 *   .word 0x08334ec0  @ pool +0x20
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082541b4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08305298(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08255118(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)ext_08305298(0x08334ec0, 0x060b410d, 0, a3);
    (void)ext_082541b4(0, 5, 0, a3);
    return 0;
}

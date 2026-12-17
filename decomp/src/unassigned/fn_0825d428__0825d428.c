/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_0825d428 — S605 CM4 image, flash 0x0825D428, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_0825d428__0825d428.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   ldr r1, [pc, #0x18]
 *   ldr r0, [pc, #0x18]
 *   movs r2, #0
 *   bl ext_08305298
 *   movs r0, #1
 *   bl ext_0825bc7c
 *   pop.w {r3, lr}
 *   movs r0, #0
 *   b.w ext_0825d2e0
 *   .word 0x060bbdde  @ pool +0x1c
 *   .word 0x08334f30  @ pool +0x20
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0825bc7c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0825d2e0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08305298(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0825d428(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r1 = 0x060bbdde;
    uint32_t r0 = 0x08334f30;
    uint32_t r2 = 0;
    (void)ext_08305298(r0, r1, r2, a3);
    r0 = 1;
    (void)ext_0825bc7c(r0, r1, r2, a3);
    r0 = 0;
    return ext_0825d2e0(r0, r1, r2, a3);
}

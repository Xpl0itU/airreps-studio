/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_08241d4c — S605 CM4 image, flash 0x08241D4C, 18 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_08241d4c__08241d4c.c.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   ldr r4, [pc, #0x10]
 *   movs r2, #0x18
 *   movs r1, #0
 *   mov r0, r4
 *   bl ext_08264998
 *   mov r0, r4
 *   pop {r4, pc}
 *   .word 0x1423a3ac  @ pool +0x14
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08264998(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08241d4c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = 0x1423a3ac;
    uint32_t r2 = 0x18;
    uint32_t r1 = 0;
    uint32_t r0 = r4;
    r0 = ext_08264998(r0, r1, r2, a3);
    r0 = r4;
    return r0;
}

/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_0823e2ac — S605 CM4 image, flash 0x0823E2AC, 16 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_0823e2ac__0823e2ac.c.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   ldr r1, [pc, #0xc]
 *   mov r4, r0
 *   movs r2, #0xb8
 *   bl ext_08305718
 *   mov r0, r4
 *   pop {r4, pc}
 *   .word 0x1423a0a4  @ pool +0x10
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08305718(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0823e2ac(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r1 = 0x1423a0a4;
    uint32_t r4 = a0;
    (void)ext_08305718(a0, r1, 0xb8, a3);
    return r4;
}

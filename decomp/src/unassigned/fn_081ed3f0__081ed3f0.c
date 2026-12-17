/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_081ed3f0 — S605 CM4 image, flash 0x081ED3F0, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_081ed3f0__081ed3f0.c.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   cmp r0, #0
 *   ite eq
 *   moveq r4, #0x2a
 *   movne r4, #0
 *   ldr r1, [pc, #0x10]
 *   ldr r0, [pc, #0x10]
 *   mov r3, r4
 *   movs r2, #1
 *   bl ext_08305298
 *   mov r0, r4
 *   pop {r4, pc}
 *   .word 0x060217e8  @ pool +0x1c
 *   .word 0x08335320  @ pool +0x20
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08305298(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081ed3f0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4;

    if (a0 == 0) {
        r4 = 0x2a;
    } else {
        r4 = 0;
    }
    (void)ext_08305298(0x08335320u, 0x060217e8u, 1, r4);
    return r4;
}

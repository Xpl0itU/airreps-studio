/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_081ed144 — S605 CM4 image, flash 0x081ED144, 30 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_081ed144__081ed144.c.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   mov r3, r0
 *   mov r4, r0
 *   ldr r1, [pc, #0x18]
 *   ldr r0, [pc, #0x18]
 *   movs r2, #1
 *   bl ext_08305298
 *   cbz r4, .L81ed160_081ed144
 *   mov r0, r4
 *   pop.w {r4, lr}
 *   b.w ext_08306148
 *   .L81ed160_081ed144:
 *   pop {r4, pc}
 *   .word 0x06021660  @ pool +0x20
 *   .word 0x08335320  @ pool +0x24
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08305298(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08306148(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081ed144(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = a0;
    uint32_t r0 = ext_08305298(0x08335320u, 0x06021660u, 1, a0);

    if (r4 == 0) {
        return r0;
    }
    return ext_08306148(r4, a1, a2, a3);
}

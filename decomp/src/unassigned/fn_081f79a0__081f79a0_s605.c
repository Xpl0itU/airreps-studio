/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_081f79a0 — S605 CM4 image, flash 0x081F79A0, 30 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_081f79a0__081f79a0.c.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   mov r4, r0
 *   bl ext_081f76e8
 *   cbz r0, .L81f79bc_081f79a0
 *   ldr r0, [r0, #4]
 *   cbz r0, .L81f79b2_081f79a0
 *   bl ext_081ed144
 *   .L81f79b2_081f79a0:
 *   mov r0, r4
 *   pop.w {r4, lr}
 *   b.w ext_081f7694
 *   .L81f79bc_081f79a0:
 *   pop {r4, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081ed144(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081f7694(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081f76e8(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081f79a0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = a0;
    uint32_t r0 = ext_081f76e8(a0, a1, a2, a3);
    if (r0 == 0) {
        return r0;
    }
    r0 = *(uint32_t *)((uint8_t *)(uintptr_t)r0 + 4);
    if (r0 != 0) {
        r0 = ext_081ed144(r0, a1, a2, a3);
    }
    r0 = r4;
    return ext_081f7694(r0, a1, a2, a3);
}

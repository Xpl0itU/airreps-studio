/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_081ee0b8 — S605 CM4 image, flash 0x081EE0B8, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_081ee0b8__081ee0b8.c.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   cbz r0, .L81ee0d2_081ee0b8
 *   ldr r4, [r0, #4]
 *   cbz r4, .L81ee0d2_081ee0b8
 *   ldrb r1, [r4, #4]
 *   ldr r0, [r4]
 *   bl ext_081ecd78
 *   mov r0, r4
 *   pop.w {r4, lr}
 *   b.w ext_081ed144
 *   .L81ee0d2_081ee0b8:
 *   pop {r4, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081ecd78(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081ed144(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081ee0b8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    if (a0 == 0) {
        return a0;
    }
    uint32_t r4 = *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 4);
    if (r4 == 0) {
        return a0;
    }
    uint32_t r1 = *(uint8_t *)((uint8_t *)(uintptr_t)r4 + 4);
    uint32_t r0 = *(uint32_t *)(uintptr_t)r4;
    (void)ext_081ecd78(r0, r1, a2, a3);
    return ext_081ed144(r4, r1, a2, a3);
}

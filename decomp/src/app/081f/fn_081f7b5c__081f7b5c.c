/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_081f7b5c — S605 CM4 image, flash 0x081F7B5C, 30 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_081f7b5c__081f7b5c.c.
 *
 * Original disassembly:
 *   push {r3, r4, r5, lr}
 *   ldr r5, [pc, #0x1c]
 *   ldr r4, [r5]
 *   cbnz r4, .L81f7b76_081f7b5c
 *   movs r0, #0xcc
 *   bl ext_081ed128
 *   str r0, [r5]
 *   cbz r0, .L81f7b78_081f7b5c
 *   movs r2, #0xcc
 *   mov r1, r4
 *   bl ext_08264998
 *   .L81f7b76_081f7b5c:
 *   movs r0, #1
 *   .L81f7b78_081f7b5c:
 *   pop {r3, r4, r5, pc}
 *   .word 0x14231650  @ pool +0x20
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081ed128(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08264998(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081f7b5c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = *(uint32_t *)(uintptr_t)0x14231650;
    if (r4 != 0) {
        return 1;
    }
    uint32_t r0 = ext_081ed128(0xcc, a1, a2, a3);
    *(uint32_t *)(uintptr_t)0x14231650 = r0;
    if (r0 == 0) {
        return r0;
    }
    (void)ext_08264998(r0, r4, 0xcc, a3);
    return 1;
}

/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_082ca434 — S605 CM4 image, flash 0x082CA434, 16 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_082ca434__082ca434.c.
 *
 * Original disassembly:
 *   ldr r3, [r1]
 *   push {r4, lr}
 *   mov r4, r1
 *   cbnz r3, .L82ca442_082ca434
 *   bl ext_082ca410
 *   str r0, [r4]
 *   .L82ca442_082ca434:
 *   pop {r4, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082ca410(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082ca434(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    uint32_t r1 = a1;
    uint32_t r2 = a2;
    uint32_t r3 = *(uint32_t *)(uintptr_t)r1;
    uint32_t r4 = r1;
    if (r3 != 0)
        goto L82ca442_082ca434;
    r0 = ext_082ca410(r0, r1, r2, r3);
    *(uint32_t *)(uintptr_t)r4 = r0;
L82ca442_082ca434:
    return r0;
}

/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_081db9f4 — S605 CM4 image, flash 0x081DB9F4, 30 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_081db9f4__081db9f4.c.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   ldr r3, [pc, #0x1c]
 *   ldr r4, [r3]
 *   adds r0, #8
 *   movs r2, #1
 *   ldr r3, [r4, #4]
 *   lsl.w r0, r2, r0
 *   cbz r1, .L81dba0c_081db9f4
 *   orrs r3, r0
 *   .L81dba08_081db9f4:
 *   str r3, [r4, #4]
 *   pop {r4, pc}
 *   .L81dba0c_081db9f4:
 *   bic.w r3, r3, r0
 *   b .L81dba08_081db9f4
 *   .word 0x14206d88  @ pool +0x20
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081db9f4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0x14206d88U;
    uint32_t r4 = *(uint32_t *)(uintptr_t)r3;
    uint32_t r0 = a0 + 8;
    uint32_t r2 = 1;
    r3 = *(uint32_t *)((uint8_t *)(uintptr_t)r4 + 4);
    r0 = r2 << r0;
    if (a1 != 0) {
        r3 |= r0;
    } else {
        r3 &= ~r0;
    }
L81dba08_081db9f4:
    *(uint32_t *)((uint8_t *)(uintptr_t)r4 + 4) = r3;
    return r0;
}

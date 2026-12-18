/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_081de2ec — S705 CM4 image, flash 0x081DE2EC, 24 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_081de2ec__081de2ec.c.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   ldr r4, [pc, #0x14]
 *   ldrb r3, [r4]
 *   cbnz r3, .L81de302_081de2ec
 *   movw.w r1, #0x103
 *   movs r0, #2
 *   bl ext_081de250
 *   movs r3, #1
 *   strb r3, [r4]
 *   .L81de302_081de2ec:
 *   pop {r4, pc}
 *   .word 0x1420abed  @ pool +0x18
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081de250(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081de2ec(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = 0x1420abed;
    uint32_t r3 = *(uint8_t *)(uintptr_t)r4;
    uint32_t r0 = a0;
    if (r3 != 0)
        goto L81de302_081de2ec;
    r0 = ext_081de250(2, 0x103, a2, r3);
    r3 = 1;
    *(uint8_t *)(uintptr_t)r4 = r3;
L81de302_081de2ec:
    return r0;
}

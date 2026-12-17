/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_081de32c — S605 CM4 image, flash 0x081DE32C, 24 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_081de32c__081de32c.c.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   ldr r4, [pc, #0x14]
 *   ldrb r3, [r4]
 *   cbnz r3, .L81de342_081de32c
 *   movw.w r1, #0x103
 *   movs r0, #2
 *   bl ext_081de290
 *   movs r3, #1
 *   strb r3, [r4]
 *   .L81de342_081de32c:
 *   pop {r4, pc}
 *   .word 0x1420a6b1  @ pool +0x18
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081de290(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081de32c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    uint32_t r1 = a1;
    uint32_t r3;
    uint32_t r4 = 0x1420a6b1u;

    r3 = *(uint8_t *)(uintptr_t)r4;
    if (r3 == 0) {
        r1 = 0x103u;
        r0 = 2;
        r0 = ext_081de290(r0, r1, a2, a3);
        r3 = 1;
        *(uint8_t *)(uintptr_t)r4 = (uint8_t)r3;
    }
    return r0;
}

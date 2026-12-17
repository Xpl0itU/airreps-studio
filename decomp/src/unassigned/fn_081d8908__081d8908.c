/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_081d8908 — S605 CM4 image, flash 0x081D8908, 22 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_081d8908__081d8908.c.
 *
 * Original disassembly:
 *   cmp r0, #1
 *   bne .L81d891c_081d8908
 *   ldr r3, [pc, #0x10]
 *   ldrb r3, [r3]
 *   cmp r3, #1
 *   beq .L81d891a_081d8908
 *   cmp r3, #2
 *   it ne
 *   movne r3, #0
 *   .L81d891a_081d8908:
 *   strb r3, [r1]
 *   .L81d891c_081d8908:
 *   bx lr
 *   .word 0x14209f80  @ pool +0x18
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081d8908(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3;

    if (a0 != 1) {
        goto L81d891c_081d8908;
    }
    r3 = *(uint32_t *)(uintptr_t)0x14209f80;
    r3 = *(uint8_t *)(uintptr_t)r3;
    if (r3 == 1) {
        goto L81d891a_081d8908;
    }
    if (r3 != 2) {
        r3 = 0;
    }
L81d891a_081d8908:
    *(uint8_t *)(uintptr_t)a1 = (uint8_t)r3;
L81d891c_081d8908:
    return a0;
}

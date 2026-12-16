/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_08277f44 — S705 CM4 image, flash 0x08277F44, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_08277f44__08277f44.c.
 *
 * Original disassembly:
 *   push {r3, r4, r5, lr}
 *   mov r4, r0
 *   mov r5, r1
 *   bl ext_082763e8
 *   ldrb r3, [r0, #0x18]
 *   cbz r3, .L8277f5a_08277f44
 *   strb.w r5, [r4, #0x21]
 *   movs r0, #0
 *   .L8277f58_08277f44:
 *   pop {r3, r4, r5, pc}
 *   .L8277f5a_08277f44:
 *   ldr r0, [pc, #4]
 *   b .L8277f58_08277f44
 *   .word 0x03fffff1  @ pool +0x1c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082763e8(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08277f44(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = a0;
    uint32_t r5 = a1;
    uint32_t r0 = ext_082763e8(a0, a1, a2, a3);
    uint32_t r3 = *(uint8_t *)((uint8_t *)(uintptr_t)r0 + 0x18);
    if (r3 == 0)
        return 0x03fffff1;
    *(uint8_t *)((uint8_t *)(uintptr_t)r4 + 0x21) = (uint8_t)r5;
    return 0;
}

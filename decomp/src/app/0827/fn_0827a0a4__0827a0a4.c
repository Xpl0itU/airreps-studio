/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_0827a0a4 — S605 CM4 image, flash 0x0827A0A4, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_0827a0a4__0827a0a4.c.
 *
 * Original disassembly:
 *   push {r3, r4, r5, lr}
 *   mov r4, r0
 *   mov r5, r1
 *   bl ext_08278548
 *   ldrb r3, [r0, #0x18]
 *   cbz r3, .L827a0ba_0827a0a4
 *   strb.w r5, [r4, #0x21]
 *   movs r0, #0
 *   .L827a0b8_0827a0a4:
 *   pop {r3, r4, r5, pc}
 *   .L827a0ba_0827a0a4:
 *   ldr r0, [pc, #4]
 *   b .L827a0b8_0827a0a4
 *   .word 0x03fffff1  @ pool +0x1c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08278548(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0827a0a4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = a0;
    uint32_t r5 = a1;
    uint32_t r0 = ext_08278548(a0, a1, a2, a3);
    uint32_t r3 = *(uint8_t *)((uint8_t *)(uintptr_t)r0 + 0x18);
    if (r3 == 0) {
        goto L827a0ba_0827a0a4;
    }
    *(uint8_t *)((uint8_t *)(uintptr_t)r4 + 0x21) = (uint8_t)r5;
    r0 = 0;
L827a0b8_0827a0a4:
    return r0;
L827a0ba_0827a0a4:
    r0 = 0x03fffff1;
    goto L827a0b8_0827a0a4;
}

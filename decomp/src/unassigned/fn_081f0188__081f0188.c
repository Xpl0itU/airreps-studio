/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_081f0188 — S605 CM4 image, flash 0x081F0188, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_081f0188__081f0188.c.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   ldr r4, [pc, #0x18]
 *   ldr r3, [r4]
 *   cbz r3, .L81f01a0_081f0188
 *   bl ext_081f0172
 *   cbnz r0, .L81f019a_081f0188
 *   ldr r3, [r4]
 *   strb r0, [r3, #3]
 *   .L81f019a_081f0188:
 *   ldr r3, [r4]
 *   ldrb r0, [r3, #3]
 *   .L81f019e_081f0188:
 *   pop {r4, pc}
 *   .L81f01a0_081f0188:
 *   movs r0, #0xc
 *   b .L81f019e_081f0188
 *   .word 0x14230ca0  @ pool +0x1c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081f0172(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081f0188(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = *(uint32_t *)(uintptr_t)0x14230ca0;
    if (r3 == 0) {
        return 0xc;
    }
    uint32_t r0 = ext_081f0172(a0, a1, a2, a3);
    if (r0 == 0) {
        r3 = *(uint32_t *)(uintptr_t)0x14230ca0;
        *(uint8_t *)((uint8_t *)(uintptr_t)r3 + 3) = (uint8_t)r0;
    }
    r3 = *(uint32_t *)(uintptr_t)0x14230ca0;
    r0 = *(uint8_t *)((uint8_t *)(uintptr_t)r3 + 3);
    return r0;
}

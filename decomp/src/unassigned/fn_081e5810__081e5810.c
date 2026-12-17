/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_081e5810 — S605 CM4 image, flash 0x081E5810, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_081e5810__081e5810.c.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   ldr r3, [pc, #0x18]
 *   ldrb r3, [r3]
 *   cmp r3, #8
 *   mov r4, r0
 *   bhi .L81e5822_081e5810
 *   strb r3, [r0]
 *   .L81e581e_081e5810:
 *   movs r0, #1
 *   pop {r4, pc}
 *   .L81e5822_081e5810:
 *   bl ext_081e5598
 *   strb r0, [r4]
 *   b .L81e581e_081e5810
 *   .word 0x14206eb0  @ pool +0x1c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081e5598(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081e5810(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    uint32_t r1 = a1;
    uint32_t r2 = a2;
    uint32_t r3;
    uint32_t r4;
    r3 = 0x14206eb0u;
    r3 = *(uint8_t *)(uintptr_t)r3;
    r4 = r0;
    if (r3 > 8u) {
        r0 = ext_081e5598(r0, r1, r2, r3);
        *(uint8_t *)((uint8_t *)(uintptr_t)r4) = (uint8_t)r0;
    } else {
        *(uint8_t *)((uint8_t *)(uintptr_t)r0) = (uint8_t)r3;
    }
    return 1u;
}

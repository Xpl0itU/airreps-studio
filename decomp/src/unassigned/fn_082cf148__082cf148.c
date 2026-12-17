/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_082cf148 — S605 CM4 image, flash 0x082CF148, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_082cf148__082cf148.c.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   mov r4, r0
 *   bl ext_082afd2c
 *   cbz r0, .L82cf160_082cf148
 *   ldr r3, [pc, #0x10]
 *   adds r4, #0xb2
 *   ldr.w r3, [r3, r4, lsl #2]
 *   cmp r3, #0
 *   it eq
 *   moveq r0, #0
 *   .L82cf160_082cf148:
 *   pop {r4, pc}
 *   .word 0x14241f00  @ pool +0x1c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082afd2c(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082cf148(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = a0;
    a0 = ext_082afd2c(a0, a1, a2, a3);
    if (a0 != 0) {
        uint32_t r3 = 0x14241f00;
        r4 += 0xb2;
        r3 = *(uint32_t *)((uint8_t *)(uintptr_t)r3 + (r4 << 2));
        if (r3 == 0) {
            a0 = 0;
        }
    }
    return a0;
}

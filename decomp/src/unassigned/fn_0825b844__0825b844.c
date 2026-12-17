/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_0825b844 — S605 CM4 image, flash 0x0825B844, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_0825b844__0825b844.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   ldr r3, [pc, #0x18]
 *   ldrb r3, [r3]
 *   cbz r3, .L825b858_0825b844
 *   bl ext_0825b824
 *   .L825b850_0825b844:
 *   subs r0, #0
 *   it ne
 *   movne r0, #1
 *   pop {r3, pc}
 *   .L825b858_0825b844:
 *   bl ext_0825b450
 *   b .L825b850_0825b844
 *   .word 0x1423ae08  @ pool +0x1c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0825b450(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0825b824(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0825b844(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0x1423ae08;
    uint32_t r0;
    r3 = *(uint8_t *)((uint8_t *)(uintptr_t)r3);
    if (r3 != 0) {
        r0 = ext_0825b824(a0, a1, a2, r3);
    } else {
        r0 = ext_0825b450(a0, a1, a2, r3);
    }
    if (r0 != 0) {
        r0 = 1;
    }
    return r0;
}

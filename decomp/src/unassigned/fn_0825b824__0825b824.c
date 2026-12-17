/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_0825b824 — S605 CM4 image, flash 0x0825B824, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_0825b824__0825b824.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   bl ext_0825b450
 *   ldr r3, [pc, #0x14]
 *   ldrb r2, [r3, #1]
 *   cmp r2, r0
 *   blo .L825b83a_0825b824
 *   bls .L825b836_0825b824
 *   strb r0, [r3, #1]
 *   .L825b836_0825b824:
 *   movs r0, #0
 *   b .L825b83c_0825b824
 *   .L825b83a_0825b824:
 *   movs r0, #1
 *   .L825b83c_0825b824:
 *   pop {r3, pc}
 *   .word 0x1423ae08  @ pool +0x1c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0825b450(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0825b824(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = ext_0825b450(a0, a1, a2, a3);
    uint32_t r3 = 0x1423ae08;
    uint32_t r2 = *(uint8_t *)((uint8_t *)(uintptr_t)r3 + 1);
    if (r2 < r0) {
        goto L825b83a_0825b824;
    }
    if (r2 <= r0) {
        goto L825b836_0825b824;
    }
    *(uint8_t *)((uint8_t *)(uintptr_t)r3 + 1) = (uint8_t)r0;
L825b836_0825b824:
    r0 = 0;
    goto L825b83c_0825b824;
L825b83a_0825b824:
    r0 = 1;
L825b83c_0825b824:
    return r0;
}

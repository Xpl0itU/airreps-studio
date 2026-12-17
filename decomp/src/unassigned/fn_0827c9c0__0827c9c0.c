/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 127 seeded input cases (1 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_0827c9c0 — S605 CM4 image, flash 0x0827C9C0, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_0827c9c0__0827c9c0.c.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0x18]
 *   movs r2, #0xc
 *   mla.w r0, r2, r0, r3
 *   ldr r3, [r0, #8]
 *   ldr r0, [r3]
 *   .L827c9cc_0827c9c0:
 *   cbnz r0, .L827c9d0_0827c9c0
 *   .L827c9ce_0827c9c0:
 *   bx lr
 *   .L827c9d0_0827c9c0:
 *   ldrh r3, [r0, #4]
 *   cmp r3, r1
 *   beq .L827c9ce_0827c9c0
 *   ldr r0, [r0]
 *   b .L827c9cc_0827c9c0
 *   .word 0x08328dc4  @ pool +0x1c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_0827c9c0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r2 = 0xcu;
    uint32_t r0 = r2 * a0 + 0x08328dc4u;
    uint32_t r3 = *(uint32_t *)((uint8_t *)(uintptr_t)r0 + 8);
    r0 = *(uint32_t *)(uintptr_t)r3;

    for (;;) {
        if (r0 == 0) {
            return r0;
        }
        r3 = *(uint16_t *)((uint8_t *)(uintptr_t)r0 + 4);
        if (r3 == a1) {
            return r0;
        }
        r0 = *(uint32_t *)(uintptr_t)r0;
    }
}

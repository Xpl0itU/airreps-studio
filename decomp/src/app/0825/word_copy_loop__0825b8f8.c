/*
 * Conversion proof (Task CX, 2026-12-14): C-semantic — semantic PASS (gcc13@-Os): 49 seeded input cases (79 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 49 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/ae2_probe.py + verify_band.py; record: decomp/cwork/results-residue2-full.json, decomp/cwork/adjudication-residue2.json.
 * word_copy_loop__0825b8f8 — S865 CM4 image, flash 0x0825B8F8, 30 bytes.
 * Module: unassigned [unassigned]. Names registry: names.json.
 * Candidate generated externally (Freebuff batch 2) from the original disassembly and proof-gated by Task CX; candidate source: decomp/cwork/residue2/fn_0825b8f8__0825b8f8.c.
 *
 * Original disassembly:
 *   push {r4, r5, r6, lr}
 *   movs r3, #0
 *   movs r5, #0x2a
 *   .L825b8fe_0825b8f8:
 *   cmp r3, r2
 *   bne .L825b904_0825b8f8
 *   pop {r4, r5, r6, pc}
 *   .L825b904_0825b8f8:
 *   ldrb r4, [r0, r3]
 *   sub.w r6, r4, #0x30
 *   cmp r6, #0x4a
 *   ite hi
 *   strbhi r5, [r1, r3]
 *   strbls r4, [r1, r3]
 *   adds r3, #1
 *   b .L825b8fe_0825b8f8
 */
#include <stdint.h>
#include <stddef.h>

uint32_t word_copy_loop__0825b8f8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0;
    uint32_t r5 = 0x2a;
    uint32_t r4;
    uint32_t r6;

L825b8fe_0825b8f8:
    if (r3 != a2) {
        goto L825b904_0825b8f8;
    }
    return a0;

L825b904_0825b8f8:
    r4 = *(uint8_t *)((uint8_t *)(uintptr_t)a0 + r3);
    r6 = r4 - 0x30;
    if (r6 > 0x4a) {
        *(uint8_t *)((uint8_t *)(uintptr_t)a1 + r3) = (uint8_t)r5;
    } else {
        *(uint8_t *)((uint8_t *)(uintptr_t)a1 + r3) = (uint8_t)r4;
    }
    r3 = r3 + 1;
    goto L825b8fe_0825b8f8;
}

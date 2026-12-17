/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_0827a96a — S605 CM4 image, flash 0x0827A96A, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_0827a96a__0827a96a.c.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   ubfx.w r4, r0, #0x10, #8
 *   uxth r0, r0
 *   bl ext_0827364c
 *   cbz r0, .L827a984_0827a96a
 *   adds r0, #4
 *   .L827a97a_0827a96a:
 *   ldr r0, [r0]
 *   cbz r0, .L827a984_0827a96a
 *   ldrb r3, [r0, #0x1f]
 *   cmp r3, r4
 *   bne .L827a97a_0827a96a
 *   .L827a984_0827a96a:
 *   pop {r4, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0827364c(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0827a96a(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = (a0 >> 0x10) & 0xff;
    uint32_t r0 = ext_0827364c(a0 & 0xffff, a1, a2, a3);
    if (r0 == 0) {
        goto L827a984_0827a96a;
    }
    r0 += 4;
L827a97a_0827a96a:
    r0 = *(uint32_t *)(uintptr_t)r0;
    if (r0 == 0) {
        goto L827a984_0827a96a;
    }
    uint32_t r3 = *(uint8_t *)((uint8_t *)(uintptr_t)r0 + 0x1f);
    if (r3 != r4) {
        goto L827a97a_0827a96a;
    }
L827a984_0827a96a:
    return r0;
}

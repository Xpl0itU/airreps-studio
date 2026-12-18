/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_0827880a — S705 CM4 image, flash 0x0827880A, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_0827880a__0827880a.c.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   ubfx.w r4, r0, #0x10, #8
 *   uxth r0, r0
 *   bl ext_082714ec
 *   cbz r0, .L8278824_0827880a
 *   adds r0, #4
 *   .L827881a_0827880a:
 *   ldr r0, [r0]
 *   cbz r0, .L8278824_0827880a
 *   ldrb r3, [r0, #0x1f]
 *   cmp r3, r4
 *   bne .L827881a_0827880a
 *   .L8278824_0827880a:
 *   pop {r4, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082714ec(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0827880a(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = (a0 >> 16) & 0xff;
    uint32_t r0 = ext_082714ec((uint16_t)a0, a1, a2, a3);
    if (r0 != 0) {
        r0 += 4;
L827881a_0827880a:
        r0 = *(uint32_t *)(uintptr_t)r0;
        if (r0 != 0) {
            uint32_t r3 = *(uint8_t *)((uint8_t *)(uintptr_t)r0 + 0x1f);
            if (r3 != r4) {
                goto L827881a_0827880a;
            }
        }
    }
    return r0;
}

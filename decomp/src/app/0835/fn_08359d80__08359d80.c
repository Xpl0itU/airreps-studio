/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_08359d80 — S605 CM4 image, flash 0x08359D80, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_08359d80__08359d80.c.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   ldr r4, [pc, #0x18]
 *   ldrb.w r3, [r4, #0x30b]
 *   cbz r3, .L8359d9a_08359d80
 *   ldrb.w r3, [r4, #0x154]
 *   cbz r3, .L8359d9a_08359d80
 *   bl ext_0836206c
 *   movs r3, #0
 *   strb.w r3, [r4, #0x30b]
 *   .L8359d9a_08359d80:
 *   pop {r4, pc}
 *   .word 0x04025b98  @ pool +0x1c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0836206c(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08359d80(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = 0x04025b98u;
    uint32_t r0 = a0;

    if (*(uint8_t *)((uint8_t *)(uintptr_t)r4 + 0x30b) == 0) {
        goto L8359d9a_08359d80;
    }
    if (*(uint8_t *)((uint8_t *)(uintptr_t)r4 + 0x154) == 0) {
        goto L8359d9a_08359d80;
    }
    r0 = ext_0836206c(a0, a1, a2, a3);
    *(uint8_t *)((uint8_t *)(uintptr_t)r4 + 0x30b) = 0;
L8359d9a_08359d80:;
    return r0;
}

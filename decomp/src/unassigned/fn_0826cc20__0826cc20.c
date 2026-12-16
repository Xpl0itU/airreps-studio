/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_0826cc20 — S705 CM4 image, flash 0x0826CC20, 22 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_0826cc20__0826cc20.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   bl ext_08271534
 *   cbz r0, .L826cc34_0826cc20
 *   ldrb.w r3, [r0, #0x44]
 *   ldr r0, [pc, #8]
 *   cmp r3, #0
 *   it eq
 *   moveq r0, #0
 *   .L826cc34_0826cc20:
 *   pop {r3, pc}
 *   .word 0x03fffffa  @ pool +0x18
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08271534(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0826cc20(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = ext_08271534(a0, a1, a2, a3);

    if (r0 != 0) {
        uint32_t r3 = *(uint8_t *)((uint8_t *)(uintptr_t)r0 + 0x44);
        r0 = 0x03fffffa;
        if (r3 == 0)
            r0 = 0;
    }
    return r0;
}

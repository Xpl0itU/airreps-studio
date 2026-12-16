/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_08356738 — S705 CM4 image, flash 0x08356738, 24 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_08356738__08356738.c.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0x14]
 *   .L835673a_08356738:
 *   ldr.w r2, [r3, #0x10c]
 *   str r2, [r0]
 *   ldrh.w r1, [r3, #0x110]
 *   strh r1, [r0, #4]
 *   ldr.w r1, [r3, #0x10c]
 *   cmp r1, r2
 *   bne .L835673a_08356738
 *   bx lr
 *   .word 0xb0010000  @ pool +0x18
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_08356738(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    a3 = 0xb0010000;
L835673a_08356738:
    a2 = *(uint32_t *)((uint8_t *)(uintptr_t)a3 + 0x10c);
    *(uint32_t *)(uintptr_t)a0 = a2;
    a1 = *(uint16_t *)((uint8_t *)(uintptr_t)a3 + 0x110);
    *(uint16_t *)((uint8_t *)(uintptr_t)a0 + 4) = (uint16_t)a1;
    a1 = *(uint32_t *)((uint8_t *)(uintptr_t)a3 + 0x10c);
    if (a1 != a2) {
        goto L835673a_08356738;
    }
    return a0;
}

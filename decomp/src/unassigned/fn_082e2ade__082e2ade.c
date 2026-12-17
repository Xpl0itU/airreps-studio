/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 36 seeded input cases (92 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_082e2ade — S605 CM4 image, flash 0x082E2ADE, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_082e2ade__082e2ade.c.
 *
 * Original disassembly:
 *   ldr r3, [r1, #0x44]
 *   cbz r3, .L82e2af0_082e2ade
 *   mov r2, r3
 *   .L82e2ae4_082e2ade:
 *   cmp r2, r0
 *   beq .L82e2af4_082e2ade
 *   ldr.w r2, [r2, #0x238]
 *   cmp r3, r2
 *   bne .L82e2ae4_082e2ade
 *   .L82e2af0_082e2ade:
 *   movs r0, #0
 *   bx lr
 *   .L82e2af4_082e2ade:
 *   movs r0, #1
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_082e2ade(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = *(uint32_t *)((uint8_t *)(uintptr_t)a1 + 0x44);
    uint32_t r2;
    if (r3 == 0) goto L82e2af0_082e2ade;
    r2 = r3;
L82e2ae4_082e2ade:
    if (r2 == a0) goto L82e2af4_082e2ade;
    r2 = *(uint32_t *)((uint8_t *)(uintptr_t)r2 + 0x238);
    if (r3 != r2) goto L82e2ae4_082e2ade;
L82e2af0_082e2ade:
    return 0;
L82e2af4_082e2ade:
    return 1;
}

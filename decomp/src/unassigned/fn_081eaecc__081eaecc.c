/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 52 seeded input cases (76 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 51 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_081eaecc — S605 CM4 image, flash 0x081EAECC, 14 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_081eaecc__081eaecc.c.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0xc]
 *   ldrb r2, [r3]
 *   cbz r2, .L81eaed8_081eaecc
 *   ldr r3, [r3, #4]
 *   cbz r3, .L81eaed8_081eaecc
 *   bx r3
 *   .L81eaed8_081eaecc:
 *   bx lr
 *   .word 0x14230c24  @ pool +0x10
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081eaecc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    uint32_t r1 = a1;
    uint32_t r2 = a2;
    uint32_t r3 = a3;
    r3 = 0x14230c24u;
    r2 = *(uint8_t *)((uint8_t *)(uintptr_t)r3);
    if (r2 == 0) {
        goto L81eaed8_081eaecc;
    }
    r3 = *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 4);
    if (r3 == 0) {
        goto L81eaed8_081eaecc;
    }
    return ((uint32_t (*)(uint32_t, uint32_t, uint32_t, uint32_t))(uintptr_t)r3)(r0, r1, r2, r3);
L81eaed8_081eaecc:
    return r0;
}

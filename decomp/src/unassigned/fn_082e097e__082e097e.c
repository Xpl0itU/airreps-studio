/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 34 seeded input cases (94 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_082e097e — S705 CM4 image, flash 0x082E097E, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_082e097e__082e097e.c.
 *
 * Original disassembly:
 *   ldr r3, [r1, #0x44]
 *   cbz r3, .L82e0990_082e097e
 *   mov r2, r3
 *   .L82e0984_082e097e:
 *   cmp r2, r0
 *   beq .L82e0994_082e097e
 *   ldr.w r2, [r2, #0x238]
 *   cmp r3, r2
 *   bne .L82e0984_082e097e
 *   .L82e0990_082e097e:
 *   movs r0, #0
 *   bx lr
 *   .L82e0994_082e097e:
 *   movs r0, #1
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_082e097e(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    uint32_t r2, r3;

    r3 = *(uint32_t *)((uint8_t *)(uintptr_t)a1 + 0x44);
    if (r3 == 0) {
        goto L82e0990_082e097e;
    }
    r2 = r3;
L82e0984_082e097e:
    if (r2 == r0) {
        goto L82e0994_082e097e;
    }
    r2 = *(uint32_t *)((uint8_t *)(uintptr_t)r2 + 0x238);
    if (r3 != r2) {
        goto L82e0984_082e097e;
    }
L82e0990_082e097e:
    return 0;
L82e0994_082e097e:
    return 1;
}

/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 72 seeded input cases (56 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_082e2310 — S705 CM4 image, flash 0x082E2310, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_082e2310__082e2310.c.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0x18]
 *   ldrb r3, [r3]
 *   cbz r3, .L82e2328_082e2310
 *   mov.w r3, #-0x50000000
 *   movs r2, #0
 *   str.w r2, [r3, #0x118]
 *   .L82e2320_082e2310:
 *   ldr.w r2, [r3, #0x11c]
 *   lsls r2, r2, #0x1f
 *   bmi .L82e2320_082e2310
 *   .L82e2328_082e2310:
 *   bx lr
 *   .word 0x1424155c  @ pool +0x1c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_082e2310(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0x1424155c;
    r3 = *(uint8_t *)(uintptr_t)r3;
    if (r3 == 0) {
        return a0;
    }
    r3 = 0xb0000000u;
    uint32_t r2 = 0;
    *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 0x118) = r2;
L82e2320_082e2310:
    r2 = *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 0x11c);
    r2 <<= 0x1f;
    if ((int32_t)r2 < 0) {
        goto L82e2320_082e2310;
    }
    return a0;
}

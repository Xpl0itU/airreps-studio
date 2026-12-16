/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 38 seeded input cases (90 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_081eed24 — S705 CM4 image, flash 0x081EED24, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_081eed24__081eed24.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   cbz r0, .L81eed3c_081eed24
 *   ldrb r2, [r0, #6]
 *   cbz r2, .L81eed34_081eed24
 *   subs r2, #1
 *   cmp r2, #2
 *   bls .L81eed3c_081eed24
 *   .L81eed32_081eed24:
 *   b .L81eed32_081eed24
 *   .L81eed34_081eed24:
 *   ldr r1, [pc, #8]
 *   ldr r0, [pc, #0xc]
 *   bl ext_08301288
 *   .L81eed3c_081eed24:
 *   movs r0, #0
 *   pop {r3, pc}
 *   .word 0x0602208f  @ pool +0x1c
 *   .word 0x08331184  @ pool +0x20
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08301288(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081eed24(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    if (a0 == 0) {
        return 0;
    }
    uint32_t r0 = a0;
    uint32_t r1 = a1;
    uint32_t r2 = *(uint8_t *)((uint8_t *)(uintptr_t)a0 + 6);
    uint32_t r3 = a3;
    if (r2 == 0) {
        goto L81eed34_081eed24;
    }
    r2 = r2 - 1;
    if (r2 <= 2) {
        return 0;
    }
L81eed32_081eed24:
    goto L81eed32_081eed24;
L81eed34_081eed24:
    r1 = 0x0602208fu;
    r0 = 0x08331184u;
    (void)ext_08301288(r0, r1, r2, r3);
    return 0;
}

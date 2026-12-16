/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_081cbec0 — S705 CM4 image, flash 0x081CBEC0, 30 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_081cbec0__081cbec0.c.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   ldr r4, [pc, #0x1c]
 *   add.w r3, r1, r1, lsl #1
 *   add r3, r4
 *   mov r1, r2
 *   ldrb r0, [r3, r0]
 *   bl ext_081ccde0
 *   cmp r0, #0
 *   ite ne
 *   mvnne.w r0, #3
 *   moveq r0, #0
 *   pop {r4, pc}
 *   .word 0x083043bc  @ pool +0x20
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081ccde0(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081cbec0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    uint32_t r1 = a1;
    uint32_t r2 = a2;
    uint32_t r3 = a3;
    uint32_t r4 = 0x083043bc;
    r3 = r1 + (r1 << 1);
    r3 = r3 + r4;
    r1 = r2;
    r0 = *(uint8_t *)((uint8_t *)(uintptr_t)r3 + r0);
    r0 = ext_081ccde0(r0, r1, r2, r3);
    if (r0 != 0) {
        r0 = ~(uint32_t)3;
    } else {
        r0 = 0;
    }
    return r0;
}

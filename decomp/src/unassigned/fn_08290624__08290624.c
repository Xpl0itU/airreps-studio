/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_08290624 — S605 CM4 image, flash 0x08290624, 30 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_08290624__08290624.c.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0x1c]
 *   ldrb r3, [r3]
 *   cbnz r3, .L829063e_08290624
 *   ldr r3, [pc, #0x1c]
 *   ldr r0, [pc, #0x1c]
 *   ldr r3, [r3]
 *   ldrb r3, [r3, #8]
 *   tst.w r3, #1
 *   ldr r3, [pc, #0x18]
 *   it eq
 *   moveq r0, r3
 *   bx lr
 *   .L829063e_08290624:
 *   movs r0, #0
 *   bx lr
 *   .word 0x14241434  @ pool +0x20
 *   .word 0x14208530  @ pool +0x24
 *   .word 0x08329eac  @ pool +0x28
 *   .word 0x08329f3c  @ pool +0x2c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_08290624(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = *(uint8_t *)(uintptr_t)0x14241434u;
    if (r3 != 0u) {
        return 0u;
    }
    r3 = 0x14208530u;
    uint32_t r0 = 0x08329eacu;
    r3 = *(uint32_t *)(uintptr_t)r3;
    r3 = *(uint8_t *)((uint8_t *)(uintptr_t)r3 + 8);
    uint32_t eq = ((r3 & 1u) == 0u);
    r3 = 0x08329f3cu;
    if (eq) {
        r0 = r3;
    }
    return r0;
}

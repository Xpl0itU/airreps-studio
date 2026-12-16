/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_0828e4f4 — S705 CM4 image, flash 0x0828E4F4, 30 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_0828e4f4__0828e4f4.c.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0x1c]
 *   ldrb r3, [r3]
 *   cbnz r3, .L828e50e_0828e4f4
 *   ldr r3, [pc, #0x1c]
 *   ldr r0, [pc, #0x1c]
 *   ldr r3, [r3]
 *   ldrb r3, [r3, #8]
 *   tst.w r3, #1
 *   ldr r3, [pc, #0x18]
 *   it eq
 *   moveq r0, r3
 *   bx lr
 *   .L828e50e_0828e4f4:
 *   movs r0, #0
 *   bx lr
 *   .word 0x14241454  @ pool +0x20
 *   .word 0x14208b30  @ pool +0x24
 *   .word 0x08325fc4  @ pool +0x28
 *   .word 0x08326084  @ pool +0x2c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_0828e4f4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0;
    uint32_t r3 = *(uint8_t *)(uintptr_t)0x14241454;
    if (r3 != 0) {
        return 0;
    }
    r3 = *(uint32_t *)(uintptr_t)0x14208b30;
    r0 = 0x08325fc4;
    r3 = *(uint32_t *)(uintptr_t)r3;
    r3 = *(uint8_t *)((uint8_t *)(uintptr_t)r3 + 8);
    if ((r3 & 1) == 0) {
        r0 = 0x08326084;
    }
    return r0;
}

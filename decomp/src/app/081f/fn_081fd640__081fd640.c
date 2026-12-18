/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 50 seeded input cases (78 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_081fd640 — S705 CM4 image, flash 0x081FD640, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_081fd640__081fd640.c.
 *
 * Original disassembly:
 *   push {r4, r5, r6, lr}
 *   ldr r4, [pc, #0x18]
 *   movs r0, #0xe
 *   ldr r5, [r4, #0x6c]
 *   bl ext_081fd578
 *   ldrb.w r0, [r4, #0x68]
 *   cbz r0, .L81fd65a_081fd640
 *   mov r3, r5
 *   pop.w {r4, r5, r6, lr}
 *   bx r3
 *   .L81fd65a_081fd640:
 *   pop {r4, r5, r6, pc}
 *   .word 0x1423219c  @ pool +0x1c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fd578(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081fd640(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = 0x1423219cu;
    uint32_t r0 = 0xe;
    uint32_t r5 = *(uint32_t *)((uint8_t *)(uintptr_t)r4 + 0x6c);
    r0 = ext_081fd578(r0, a1, a2, a3);
    r0 = *(uint8_t *)((uint8_t *)(uintptr_t)r4 + 0x68);
    if (r0 == 0) {
        return r0;
    }
    uint32_t r3 = r5;
    return ((uint32_t (*)(uint32_t, uint32_t, uint32_t, uint32_t))(uintptr_t)r3)(r0, a1, a2, r3);
}

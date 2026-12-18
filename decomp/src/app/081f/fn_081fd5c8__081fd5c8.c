/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 55 seeded input cases (73 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 55 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_081fd5c8 — S705 CM4 image, flash 0x081FD5C8, 30 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_081fd5c8__081fd5c8.c.
 *
 * Original disassembly:
 *   push {r4, r5, r6, lr}
 *   ldr r5, [pc, #0x1c]
 *   mov r4, r0
 *   movs r0, #3
 *   ldr r6, [r5, #0x14]
 *   bl ext_081fd578
 *   ldrb r3, [r5, #0x10]
 *   cbz r3, .L81fd5e4_081fd5c8
 *   mov r0, r4
 *   mov r3, r6
 *   pop.w {r4, r5, r6, lr}
 *   bx r3
 *   .L81fd5e4_081fd5c8:
 *   pop {r4, r5, r6, pc}
 *   .word 0x1423219c  @ pool +0x20
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fd578(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081fd5c8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r5 = 0x1423219cu;
    uint32_t r4 = a0;
    uint32_t r0 = 3;
    uint32_t r6 = *(uint32_t *)((uint8_t *)(uintptr_t)r5 + 0x14);
    r0 = ext_081fd578(r0, a1, a2, a3);
    uint32_t r3 = *(uint8_t *)((uint8_t *)(uintptr_t)r5 + 0x10);
    if (r3 == 0) {
        return r0;
    }
    r0 = r4;
    r3 = r6;
    return ((uint32_t (*)(uint32_t, uint32_t, uint32_t, uint32_t))(uintptr_t)r3)(r0, a1, a2, r3);
}

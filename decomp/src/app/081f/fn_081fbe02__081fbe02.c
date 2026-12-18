/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 45 seeded input cases (83 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_081fbe02 — S605 CM4 image, flash 0x081FBE02, 30 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_081fbe02__081fbe02.c.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   movs r3, #0
 *   mov r2, r3
 *   .L81fbe08_081fbe02:
 *   sxtb r4, r3
 *   cmp r1, r4
 *   bgt .L81fbe16_081fbe02
 *   clz.w r0, r2
 *   lsrs r0, r0, #5
 *   pop {r4, pc}
 *   .L81fbe16_081fbe02:
 *   ldr.w r4, [r0, r3, lsl #2]
 *   adds r3, #1
 *   orrs r2, r4
 *   b .L81fbe08_081fbe02
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081fbe02(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0;
    uint32_t r2 = 0;
    uint32_t r4;
    uint32_t tmp;
    uint32_t clz;

L81fbe08_081fbe02:
    r4 = (uint32_t)(int32_t)(int8_t)(uint8_t)r3;
    if ((int32_t)a1 <= (int32_t)r4) {
        tmp = r2;
        clz = 0;
        if (tmp == 0) {
            clz = 32;
        } else {
            while ((tmp & 0x80000000u) == 0) {
                tmp = tmp << 1;
                clz = clz + 1;
            }
        }
        return clz >> 5;
    }
L81fbe16_081fbe02:
    r4 = *(uint32_t *)((uint8_t *)(uintptr_t)a0 + (r3 << 2));
    r3 = r3 + 1;
    r2 = r2 | r4;
    goto L81fbe08_081fbe02;
}

/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 127 seeded input cases (1 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 127 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_081ebf3c — S705 CM4 image, flash 0x081EBF3C, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_081ebf3c__081ebf3c.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   mov r1, r0
 *   uxtb r0, r0
 *   bl ext_081ebeb0
 *   cbz r0, .L81ebf56_081ebf3c
 *   ldr r0, [r0, #0x20]
 *   .L81ebf4a_081ebf3c:
 *   cbz r0, .L81ebf56_081ebf3c
 *   ldr r3, [r0, #8]
 *   cmp r3, r1
 *   beq .L81ebf56_081ebf3c
 *   ldr r0, [r0]
 *   b .L81ebf4a_081ebf3c
 *   .L81ebf56_081ebf3c:
 *   pop {r3, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081ebeb0(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081ebf3c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r1 = a0;
    uint32_t r0 = ext_081ebeb0(a0 & 0xff, r1, a2, a3);
    if (r0 != 0) {
        r0 = *(uint32_t *)((uint8_t *)(uintptr_t)r0 + 0x20);
        for (;;) {
            if (r0 == 0) {
                break;
            }
            uint32_t r3 = *(uint32_t *)((uint8_t *)(uintptr_t)r0 + 8);
            if (r3 == r1) {
                break;
            }
            r0 = *(uint32_t *)(uintptr_t)r0;
        }
    }
    return r0;
}

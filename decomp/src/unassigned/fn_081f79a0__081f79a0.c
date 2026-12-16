/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_081f79a0 — S705 CM4 image, flash 0x081F79A0, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_081f79a0__081f79a0.c.
 *
 * Original disassembly:
 *   push {r4, r5, lr}
 *   ldr r5, [pc, #0x18]
 *   ldm r5!, {r0, r1, r2, r3}
 *   sub sp, #0x1c
 *   add r4, sp, #4
 *   stm r4!, {r0, r1, r2, r3}
 *   ldr r3, [r5]
 *   str r3, [r4]
 *   add r1, sp, #4
 *   movs r0, #8
 *   bl ext_081fa44c
 *   add sp, #0x1c
 *   pop {r4, r5, pc}
 *   .word 0x083028d0  @ pool +0x1c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fa44c(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081f79a0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t buf[5];
    for (uint32_t i = 0; i < 5; i++) {
        buf[i] = *(uint32_t *)(uintptr_t)(0x083028d0u + i * 4u);
    }
    return ext_081fa44c(8, (uint32_t)(uintptr_t)buf, buf[2], buf[4]);
}

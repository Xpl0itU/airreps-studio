/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_081db8ac — S705 CM4 image, flash 0x081DB8AC, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_081db8ac__081db8ac.c.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   ldr r3, [pc, #0x18]
 *   ldr r4, [r3]
 *   lsls r0, r0, #3
 *   ldr r3, [r4, #0xc]
 *   movs r2, #0x1f
 *   lsls r2, r0
 *   bic.w r3, r3, r2
 *   lsls r1, r0
 *   orrs r1, r3
 *   str r1, [r4, #0xc]
 *   pop {r4, pc}
 *   .word 0x14206d88  @ pool +0x1c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081db8ac(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = *(uint32_t *)(uintptr_t)0x14206d88;
    a0 = a0 << 3;
    uint32_t r3 = *(uint32_t *)((uint8_t *)(uintptr_t)r4 + 0xc);
    uint32_t r2 = 0x1f << a0;
    r3 = r3 & ~r2;
    a1 = a1 << a0;
    a1 = a1 | r3;
    *(uint32_t *)((uint8_t *)(uintptr_t)r4 + 0xc) = a1;
    return a0;
}

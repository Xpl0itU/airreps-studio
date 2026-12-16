/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_082313c4 — S705 CM4 image, flash 0x082313C4, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_082313c4__082313c4.c.
 *
 * Original disassembly:
 *   ldr r1, [pc, #0x18]
 *   push {r4, lr}
 *   mov r0, r1
 *   mov r4, r2
 *   bl ext_081cb184
 *   ldr r1, [pc, #0xc]
 *   mov r2, r0
 *   mov r0, r4
 *   pop.w {r4, lr}
 *   b.w ext_082fe796
 *   .word 0x08302ac0  @ pool +0x1c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081cb184(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082fe796(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082313c4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r1 = *(uint32_t *)(uintptr_t)0x08302ac0;
    uint32_t r0 = r1;
    uint32_t r4 = a2;
    r0 = ext_081cb184(r0, r1, a2, a3);
    r1 = *(uint32_t *)(uintptr_t)0x08302ac0;
    uint32_t r2 = r0;
    r0 = r4;
    return ext_082fe796(r0, r1, r2, a3);
}

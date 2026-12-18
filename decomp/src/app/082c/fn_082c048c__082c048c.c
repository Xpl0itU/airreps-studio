/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_082c048c — S705 CM4 image, flash 0x082C048C, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_082c048c__082c048c.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   ldr r3, [pc, #0x18]
 *   ldr r0, [r3]
 *   movw.w r1, #0x411
 *   add.w r0, r0, #0x334
 *   bl ext_082ced3c
 *   cbz r0, .L82c04a6_082c048c
 *   bl ext_08301ba8
 *   movs r0, #2
 *   .L82c04a6_082c048c:
 *   pop {r3, pc}
 *   .word 0x142428e8  @ pool +0x1c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082ced3c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08301ba8(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082c048c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = *(uint32_t *)(uintptr_t)0x142428e8u;
    r0 = r0 + 0x334;
    r0 = ext_082ced3c(r0, 0x411, a2, 0x142428e8u);
    if (r0 != 0) {
        r0 = ext_08301ba8(r0, 0x411, a2, 0x142428e8u);
        r0 = 2;
    }
    return r0;
}

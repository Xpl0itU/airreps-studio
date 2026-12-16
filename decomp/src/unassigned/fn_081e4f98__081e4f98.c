/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_081e4f98 — S705 CM4 image, flash 0x081E4F98, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_081e4f98__081e4f98.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   ldr r3, [pc, #0x18]
 *   movs r1, #0
 *   ldr r0, [r3]
 *   bl ext_08301468
 *   cbz r0, .L81e4fb0_081e4f98
 *   pop.w {r3, lr}
 *   ldr r0, [pc, #0xc]
 *   b.w ext_082639c4
 *   .L81e4fb0_081e4f98:
 *   pop {r3, pc}
 *   .word 0x14206ea8  @ pool +0x1c
 *   .word 0x083066ee  @ pool +0x20
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082639c4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08301468(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081e4f98(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0x14206ea8u;
    uint32_t r1 = 0;
    uint32_t r0 = *(uint32_t *)(uintptr_t)r3;
    r0 = ext_08301468(r0, r1, a2, r3);
    if (r0 == 0) {
        return 0;
    }
    r3 = a3;
    return ext_082639c4(0x083066eeu, r1, a2, r3);
}

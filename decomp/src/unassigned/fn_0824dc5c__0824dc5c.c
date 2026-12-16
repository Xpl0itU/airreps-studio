/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 127 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_0824dc5c — S705 CM4 image, flash 0x0824DC5C, 30 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_0824dc5c__0824dc5c.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   movs r1, #0x12
 *   movs r0, #1
 *   bl ext_082407d4
 *   ldr r3, [pc, #0x14]
 *   ldrh r1, [r3]
 *   cbz r1, .L824dc78_0824dc5c
 *   pop.w {r3, lr}
 *   movs r2, #0
 *   movs r0, #0xb
 *   b.w ext_08253684
 *   .L824dc78_0824dc5c:
 *   pop {r3, pc}
 *   .word 0x1423ab34  @ pool +0x20
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082407d4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08253684(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0824dc5c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t res = ext_082407d4(1, 0x12, a2, a3);
    uint16_t r1 = *(uint16_t *)(uintptr_t)0x1423ab34;
    if (r1 != 0) {
        return ext_08253684(0xb, r1, 0, a3);
    }
    return res;
}

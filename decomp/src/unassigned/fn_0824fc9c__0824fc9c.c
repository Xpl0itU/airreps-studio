/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_0824fc9c — S705 CM4 image, flash 0x0824FC9C, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_0824fc9c__0824fc9c.c.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   bl ext_08221b64
 *   cmp r0, #0x40
 *   bne .L824fcb6_0824fc9c
 *   pop.w {r4, lr}
 *   ldr r2, [pc, #0xc]
 *   movs r3, #8
 *   movs r1, #0x48
 *   movs r0, #1
 *   b.w ext_08252188
 *   .L824fcb6_0824fc9c:
 *   pop {r4, pc}
 *   .word 0x1423ab54  @ pool +0x1c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08221b64(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08252188(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0824fc9c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = ext_08221b64(a0, a1, a2, a3);
    if (r0 == 0x40) {
        return ext_08252188(1, 0x48, 0x1423ab54, 8);
    }
    return r0;
}
